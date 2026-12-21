#include "common.h"
#include "structs/mp_mc.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sce_mc_init */
typedef struct {
    int count;
    int maximum;
    int initial;
    int waitingThreads;
    u32 attributes;
    u32 option;
} CardSemaphore_12DA60;
extern int mp_card_lock;
extern int mp_card_completion;
extern char mp_card_lock_option[];
extern char mp_card_completion_option[];
extern char mp_card_bind_message[];
extern char mp_card_first_version_message[];
extern char mp_card_second_version_message[];
extern CardClient_12DA60 mp_card_client;
extern u8 mp_card_request[];
extern int mp_card_reply_0013AF60[];
extern int func_00126260();
extern int func_00126270();
extern int func_00126280();
extern int func_001262A0();
extern int sce_mc_sync();
extern int sce_sif_init_rpc_0013AF60();
extern s32 sce_sif_bind_rpc(void *, s32, s32);
extern s32 sce_sif_call_rpc();
extern int func_00128BF0();

/* sce_mc_init: Create the command lock and completion event, then bind to the memory card
 * server. Return its status or a negative setup, transport or version error. */
int sce_mc_init(void)
{
    CardSemaphore_12DA60 semaphore;
    int attempts;
    int delay;
    int status;

    attempts = 0;
    if (mp_card_lock < 0) {
        semaphore.initial = 1;
        semaphore.maximum = 1;
        semaphore.option = (u32)mp_card_lock_option;
        mp_card_lock = func_00126260(&semaphore);
        if (mp_card_lock == -1) {
            return -101;
        }
        semaphore.maximum = 1;
        semaphore.initial = 0;
        semaphore.option = (u32)mp_card_completion_option;
        mp_card_completion = func_00126260(&semaphore);
        if (mp_card_completion == -1) {
            func_00126270(mp_card_lock);
            mp_card_lock = -1;
            return -101;
        }
    }
    sce_mc_sync(0, 0, 0);
    func_001262A0(mp_card_lock);
    sce_sif_init_rpc_0013AF60(0);
    for (;;) {
        /* A bind error halts here. A successful bind with no server retries up to 512 times. */
        if (sce_sif_bind_rpc(&mp_card_client, 0x80000400, 0) < 0) {
            func_00128BF0(mp_card_bind_message);
            for (;;) {
            }
        }
        if (mp_card_client.server != 0) {
            break;
        }
        delay = 0x100000;
        while (--delay) {
        }
        attempts++;
        if (attempts >= 0x200) {
            func_00128BF0(mp_card_bind_message);
            return -91;
        }
    }
    status = sce_sif_call_rpc(&mp_card_client, 0xFE, 0, mp_card_request, 0x30, mp_card_reply_0013AF60, 0xC, 0, 0);
    func_00126280(mp_card_lock);
    if (status < 0) {
        mp_card_client.server = 0;
        return -91;
    }
    /* The reply holds a result and two module versions. Both must meet their minimum. */
    if (mp_card_reply_0013AF60[1] < 0x20A) {
        func_00128BF0(mp_card_first_version_message);
        mp_card_client.server = 0;
        return -120;
    }
    if (mp_card_reply_0013AF60[2] < 0x20E) {
        func_00128BF0(mp_card_second_version_message);
        mp_card_client.server = 0;
        return -121;
    }
    return mp_card_reply_0013AF60[0];
}
/* localdecomp:end sce_mc_init */

extern s32 mp_card_lock;
extern s32 mp_card_completion;
extern s32 sce_mc_sync(s32 mode, s32 *cmd, s32 *result);
extern s32 func_00126270(s32);

/* localdecomp:start sce_mc_end */
/* sce_mc_end: Drain the pending card request before deleting both semaphores. Return one even
 * if the client was already down. */
s32 sce_mc_end(void) {
    if (mp_card_lock >= 0) {
        sce_mc_sync(0, 0, 0);
        func_00126270(mp_card_lock);
        mp_card_lock = -1;
        func_00126270(mp_card_completion);
    }
    return 1;
}
/* localdecomp:end sce_mc_end */

extern s32 func_00126290(s32);
extern s32 mp_card_completion;

/* localdecomp:start card_signal_completion */
/* card_signal_completion: Post the completion semaphore from the RPC callback so the waiting
 * card sync can read the result. */
void card_signal_completion(void) {
    func_00126290(mp_card_completion);
}
/* localdecomp:end card_signal_completion */

LINKER_REMNANT("asm/mp_core/remnants", func_0013B1F0);

/* localdecomp:start sce_mc_open */
typedef struct {
    u8 pad0[0x24];
    s32 server;
} CardClient_12DCA0;

typedef struct {
    s32 port;
    s32 slot;
    s32 mode;
    u8 padC[0x14 - 0xC];
    char path[0x400];
} CardPathRequest_12DCA0;

extern CardClient_12DCA0 mp_card_client_0013B1F8;
extern CardPathRequest_12DCA0 mp_card_path_request;
extern u8 mp_card_reply[];
extern s32 mp_card_lock;
extern s32 mp_card_pending_command[];
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern char *func_00120D28(char *, char *, s32);
extern s32 sce_sif_call_rpc();
extern void card_signal_completion();

/* sce_mc_open: Queue an open of path on port and slot with the requested mode. Return zero on
 * submission or a negative error. Sync returns the descriptor through its result pointer. */
s32 sce_mc_open(s32 port, s32 slot, char *path, s32 mode)
{
    if (mp_card_client_0013B1F8.server == 0) {
        return -100;
    }
    /* A busy client returns -200. Only sync or a failed submission releases the lock. */
    if (func_001262B0(mp_card_lock) < 0) {
        return -200;
    }
    if (path == 0 || *path == 0) {
        func_00126280(mp_card_lock);
        return -210;
    }
    func_00120D28(mp_card_path_request.path, path, 0x3FF);
    mp_card_path_request.port = port;
    mp_card_path_request.mode = mode;
    mp_card_path_request.slot = slot;
    mp_card_path_request.path[0x3FF] = 0;
    if (sce_sif_call_rpc(&mp_card_client_0013B1F8, 2, 1, &mp_card_path_request, 0x414, mp_card_reply, 4, card_signal_completion, 0) != 0) {
        func_00126280(mp_card_lock);
        return -91;
    }
    mp_card_pending_command[0] = 2;
    return 0;
}
/* localdecomp:end sce_mc_open */

/* localdecomp:start mp_sce_mc_mkdir */
extern s32 sce_mc_open();
extern s32 mp_card_pending_command[];
/* mp_sce_mc_mkdir: Open path on port and slot with directory creation mode 0x40. Report
 * command 11 to sync. Return zero if queued or the open error. */
s32 mp_sce_mc_mkdir(s32 port, s32 slot, s32 path) {
    s32 status = sce_mc_open(port, slot, path, 0x40);
    if (status == 0) {
        mp_card_pending_command[0] = 0xB;
    }
    return status;
}
/* localdecomp:end mp_sce_mc_mkdir */

extern CardClient mp_card_client_0013B358;
extern CardRequest mp_card_request_0013B358;
extern s32 mp_card_reply_0013B358;
extern s32 mp_card_lock;
extern s32 mp_card_pending_command_0013B358;
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void card_signal_completion(void);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start sce_mc_close */
/* sce_mc_close: Submit a close for the card file descriptor. Return zero if queued or a
 * negative client, lock or RPC error. */
s32 sce_mc_close(s32 descriptor) {
    CardClient *client = &mp_card_client_0013B358;

    if (!client->server) {
        return -100;
    }

    if (func_001262B0(mp_card_lock) < 0) {
        return -200;
    }

    mp_card_request_0013B358.descriptor = descriptor;
    if (sce_sif_call_rpc(client, 3, 1, &mp_card_request_0013B358, 0x30, &mp_card_reply_0013B358, 4, card_signal_completion, 0) != 0) {
        func_00126280(mp_card_lock);
        return -91;
    }

    mp_card_pending_command_0013B358 = 3;
    return 0;
}
/* localdecomp:end sce_mc_close */

/* localdecomp:start sce_mc_seek */
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
typedef struct {
    u8 pad[0x24];
    s32 server;
} CardClient_12B1A8;
extern int func_00126280();
extern int func_001262B0();
extern s32 mp_card_pending_command[];
typedef struct {
    s32 descriptor;
    u8 pad4[0xC];
    s32 offset;
    s32 origin;
    u8 pad18[0x18];
} CardSeekRequest_12DEC0;

extern CardClient_12B1A8 mp_card_client_0013B418;
extern CardSeekRequest_12DEC0 mp_card_request_0013B418;
extern s32 mp_card_lock;
extern u8 mp_card_reply[];
extern void card_signal_completion(void);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* sce_mc_seek: Queue a seek by offset from origin on the card file descriptor. Return zero if
 * queued or a negative error. Sync supplies the resulting position. */
s32 sce_mc_seek(s32 descriptor, s32 offset, s32 origin) {
    if (mp_card_client_0013B418.server == 0) {
        return -100;
    }
    if (func_001262B0(mp_card_lock) < 0) {
        return -200;
    }
    mp_card_request_0013B418.descriptor = descriptor;
    mp_card_request_0013B418.offset = offset;
    mp_card_request_0013B418.origin = origin;
    if (sce_sif_call_rpc(&mp_card_client_0013B418, 4, 1, &mp_card_request_0013B418, 0x30, mp_card_reply, 4, card_signal_completion, 0) != 0) {
        func_00126280(mp_card_lock);
        return -91;
    }
    mp_card_pending_command[0] = 4;
    return 0;
}
/* localdecomp:end sce_mc_seek */

/* localdecomp:start card_finish_read */
extern s32 func_00126290(s32);
typedef struct CardReadEdges_12DFA0 {
    s32 leadingSize;
    s32 trailingSize;
    u8 *leadingDest;
    u8 *trailingDest;
    u8 leadingBytes[0x40];
    u8 trailingBytes[0x40];
} CardReadEdges_12DFA0;
extern s32 mp_card_completion;

/* card_finish_read: Copy both partial cache lines from the uncached reply at replyAddress to
 * the cached and uncached destinations. Signal completion once the read buffer is whole. */
void card_finish_read(u32 replyAddress) {
    extern s32 func_00126290(s32);
    CardReadEdges_12DFA0 *reply = (CardReadEdges_12DFA0 *)(replyAddress | 0x20000000);
    u8 *destination;
    u8 *uncached;
    s32 index;

    if (reply->leadingSize != 0) {
        destination = reply->leadingDest;
        uncached = (u8 *)((u32)destination | 0x20000000);
        for (index = 0; index < reply->leadingSize; index++) {
            u8 byte = reply->leadingBytes[index];
            *destination++ = byte;
            *uncached++ = byte;
        }
    }
    if (reply->trailingSize != 0) {
        destination = reply->trailingDest;
        uncached = (u8 *)((u32)destination | 0x20000000);
        for (index = 0; index < reply->trailingSize; index++) {
            u8 byte = reply->trailingBytes[index];
            *destination++ = byte;
            *uncached++ = byte;
        }
    }
    func_00126290(mp_card_completion);
}
/* localdecomp:end card_finish_read */

extern CardClient mp_card_client_0013B358;
extern CardRequest mp_card_request_0013B358;
extern u8 mp_card_reply_buffer[0xC0];
extern s32 mp_card_reply_0013B358;
extern s32 mp_card_pending_command_0013B358;
extern s32 mp_card_lock;
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void func_001293E0(void *, s32);
extern void card_finish_read(u32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start sce_mc_read */
/* sce_mc_read: Queue a read of size bytes from descriptor into buffer. Return zero if queued
 * or a negative error. The callback restores the two edges of the DMA transfer. */
s32 sce_mc_read(s32 descriptor, void *buffer, s32 size) {
    if (!mp_card_client_0013B358.server) {
        return -100;
    }
    if (func_001262B0(mp_card_lock) < 0) {
        return -200;
    }
    mp_card_request_0013B358.descriptor = descriptor;
    mp_card_request_0013B358.buffer = buffer;
    mp_card_request_0013B358.size = size;
    mp_card_request_0013B358.replyBuffer = mp_card_reply_buffer;
    func_001293E0(buffer, size);
    func_001293E0(mp_card_reply_buffer, 0xC0);
    if (sce_sif_call_rpc(&mp_card_client_0013B358, 5, 1, &mp_card_request_0013B358, 0x30, &mp_card_reply_0013B358, 4, card_finish_read, mp_card_reply_buffer) != 0) {
        func_00126280(mp_card_lock);
        return -91;
    }
    mp_card_pending_command_0013B358 = 5;
    return 0;
}
/* localdecomp:end sce_mc_read */

/* localdecomp:start sce_mc_write */
typedef struct {
    u8 pad0[0x24];
    s32 server;
} CardClient_12E168;

typedef struct {
    s32 descriptor;
    u8 pad4[0xC - 4];
    s32 transferSize;
    u8 pad10[0x14 - 0x10];
    u32 inlineSize;
    u8 *transferBuffer;
    u8 pad1C[0x20 - 0x1C];
    u8 inlineData[16];
} CardWriteRequest_12E168;

extern CardClient_12E168 mp_card_client_0013B6C0;
extern CardWriteRequest_12E168 mp_card_request_0013B6C0;
extern u8 mp_card_reply[];
extern s32 mp_card_lock;
extern s32 mp_card_pending_command[];
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void func_001264E0(s32);
extern s32 sce_sif_call_rpc();
extern void card_signal_completion();

/* sce_mc_write: Queue size bytes from buffer for the card file descriptor. Return zero if
 * queued or a negative error. Sync supplies the write result. */
s32 sce_mc_write(s32 descriptor, u8 *buffer, s32 size)
{
    u32 index;
    s32 inlineBytes;

    if (mp_card_client_0013B6C0.server == 0) {
        return -100;
    }
    if (func_001262B0(mp_card_lock) < 0) {
        return -200;
    }
    mp_card_request_0013B6C0.descriptor = descriptor;
    /* Up to 16 bytes fit in the packet. For longer writes, inline just enough to align the
     * DMA source. */
    if (size < 0x11) {
        mp_card_request_0013B6C0.inlineSize = size;
        mp_card_request_0013B6C0.transferSize = 0;
        mp_card_request_0013B6C0.transferBuffer = 0;
    } else {
        {
            u8 *precedingBlock = buffer - 0x10;
            inlineBytes = (u8 *)((u32)(buffer - 1) & ~0xF) - precedingBlock;
        }
        mp_card_request_0013B6C0.inlineSize = inlineBytes;
        mp_card_request_0013B6C0.transferSize = size - inlineBytes;
        mp_card_request_0013B6C0.transferBuffer = buffer + inlineBytes;
    }
    for (index = 0; index < mp_card_request_0013B6C0.inlineSize; index++) {
        mp_card_request_0013B6C0.inlineData[index] = buffer[index];
    }
    func_001264E0(0);
    if (sce_sif_call_rpc(&mp_card_client_0013B6C0, 6, 1, &mp_card_request_0013B6C0, 0x30, mp_card_reply, 4, card_signal_completion, 0) != 0) {
        func_00126280(mp_card_lock);
        return -91;
    }
    mp_card_pending_command[0] = 6;
    return 0;
}
/* localdecomp:end sce_mc_write */

/* localdecomp:start sce_mc_sync */
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern int func_00126280();
extern int func_001262B0();
extern int mp_card_lock;
extern u8 mp_card_reply[];
extern s32 mp_card_lock;
extern s32 mp_card_pending_command[];
/* libmc: wait for or poll the pending memory card command (sceMcSync-style); 2.9-ee-991111 */
extern void func_001262A0_0013B838(s32);
extern s32 mp_card_completion;

/* sce_mc_sync: Wait in mode zero or poll otherwise. Return -1 if idle, zero if pending and
 * one if complete. Optionally store the command and, on completion, its result. */
s32 sce_mc_sync(s32 mode, s32 *commandOut, s32 *resultOut) {
    s32 pending;

    if (mp_card_pending_command[0] == 0) {
        return -1;
    }
    pending = 0;
    if (func_001262B0(mp_card_completion) < 0) {
        pending = 1;
    }
    if (mode == 0 && pending) {
        func_001262A0_0013B838(mp_card_completion);
        pending = 0;
    }
    /* Invert the pending flag to form the completion status returned to the caller. */
    pending = !pending;
    if (commandOut != 0) {
        *commandOut = mp_card_pending_command[0];
    }
    if (pending != 0) {
        mp_card_pending_command[0] = 0;
        if (resultOut != 0) {
            *resultOut = *(s32 *)mp_card_reply;
        }
        func_00126280(mp_card_lock);
    }
    return pending;
}
/* localdecomp:end sce_mc_sync */

/* localdecomp:start card_finish_info */
extern s32 func_00126290(s32);
extern s32 *mp_card_type_output;
extern s32 *mp_card_free_output;
extern s32 *mp_card_format_output;
extern s32 mp_card_completion;
/* card_finish_info: Read the uncached reply at replyAddress and fill the requested type, free
 * cluster count and format flag before waking sync. */
void card_finish_info(u32 replyAddress) {
    s32 *reply = (s32 *)(replyAddress | 0x20000000);
    if (mp_card_type_output) *mp_card_type_output = reply[0];
    if (mp_card_free_output) *mp_card_free_output = reply[1];
    if (mp_card_format_output) *mp_card_format_output = reply[0x24];
    func_00126290(mp_card_completion);
}
/* localdecomp:end card_finish_info */

/* localdecomp:start mp_sce_mc_get_info */
typedef struct {
    u8 pad0[0x24];
    s32 server;
} CardClient_12E400;

typedef struct {
    s32 descriptor;
    s32 port;
    s32 slot;
    s32 wantFormat;
    s32 wantFreeClusters;
    s32 wantType;
    s32 bufferAddress;
    void *replyBuffer;
} CardInfoRequest_12E400;

extern CardClient_12E400 mp_card_client_0013B958;
extern CardInfoRequest_12E400 mp_card_request_0013B958;
extern u8 mp_card_reply_buffer_0013B958[];
extern u8 mp_card_reply[];
extern s32 *mp_card_type_output;
extern s32 *mp_card_free_output;
extern s32 *mp_card_format_output;
extern s32 mp_card_lock;
extern s32 mp_card_pending_command[];
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void func_001293E0(void *, s32);
extern s32 sce_sif_call_rpc();
extern void card_finish_info();

/* mp_sce_mc_get_info: Query the card in port and slot. Each nonnull output requests that
 * value from the server. Return zero if queued or a negative error. */
s32 mp_sce_mc_get_info(s32 port, s32 slot, s32 *typeOut, s32 *freeClustersOut, s32 *formattedOut)
{
    if (mp_card_client_0013B958.server == 0) {
        return -100;
    }
    if (func_001262B0(mp_card_lock) < 0) {
        return -200;
    }
    mp_card_request_0013B958.port = port;
    mp_card_request_0013B958.slot = slot;
    mp_card_request_0013B958.replyBuffer = mp_card_reply_buffer_0013B958;
    if (typeOut != 0) {
        mp_card_request_0013B958.wantType = 1;
    } else {
        mp_card_request_0013B958.wantType = 0;
    }
    if (freeClustersOut != 0) {
        mp_card_request_0013B958.wantFreeClusters = 1;
    } else {
        mp_card_request_0013B958.wantFreeClusters = 0;
    }
    if (formattedOut != 0) {
        mp_card_request_0013B958.wantFormat = 1;
    } else {
        mp_card_request_0013B958.wantFormat = 0;
    }
    mp_card_type_output = typeOut;
    mp_card_free_output = freeClustersOut;
    mp_card_format_output = formattedOut;
    func_001293E0(mp_card_reply_buffer_0013B958, 0xC0);
    if (sce_sif_call_rpc(&mp_card_client_0013B958, 1, 1, &mp_card_request_0013B958, 0x30, mp_card_reply, 4, card_finish_info, mp_card_reply_buffer_0013B958) != 0) {
        func_00126280(mp_card_lock);
        return -91;
    }
    mp_card_pending_command[0] = 1;
    return 0;
}
/* localdecomp:end mp_sce_mc_get_info */

/* localdecomp:start sce_mc_get_dir */
extern s32 func_00126280(s32);
extern s32 sce_sif_call_rpc();
extern int func_00126280();
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern int mp_card_lock;
extern CardClient_12DA60 mp_card_client;
extern u8 mp_card_reply[];
extern s32 mp_card_lock;
extern s32 mp_card_pending_command[];
typedef struct {
    int port;
    int slot;
    int mode;
    int maxEntries;
    void *entries;
    char pattern[0x400];
} CardDirectoryRequest_12E580;
extern CardDirectoryRequest_12E580 mp_card_path_request_0013BAD8;
extern int func_001262B0();
extern int func_00120D28_0013BAD8();
extern void func_001293E0();
extern void card_signal_completion();

/* sce_mc_get_dir: Queue a directory search by pattern and mode on port and slot. Allow up to
 * maxEntries records in entries. Return zero if queued or a negative error. */
int sce_mc_get_dir(int port, int slot, char *pattern, int mode, int maxEntries, void *entries)
{
    if (mp_card_client.server == 0) {
        return -100;
    }
    if (func_001262B0(mp_card_lock) < 0) {
        return -200;
    }
    if (pattern == 0 || *pattern == 0) {
        func_00126280(mp_card_lock);
        return -210;
    }
    mp_card_path_request_0013BAD8.port = port;
    mp_card_path_request_0013BAD8.slot = slot;
    mp_card_path_request_0013BAD8.mode = mode;
    mp_card_path_request_0013BAD8.maxEntries = maxEntries;
    mp_card_path_request_0013BAD8.entries = entries;
    func_00120D28_0013BAD8(mp_card_path_request_0013BAD8.pattern, pattern, 0x3FF);
    mp_card_path_request_0013BAD8.pattern[0x3FF] = 0;
    /* Each directory record occupies 64 bytes. A negative limit skips buffer preparation. */
    if (maxEntries >= 0) {
        func_001293E0(entries, maxEntries << 6);
    }
    if (sce_sif_call_rpc(&mp_card_client, 0xD, 1, &mp_card_path_request_0013BAD8, 0x414, mp_card_reply, 4, card_signal_completion, 0)) {
        func_00126280(mp_card_lock);
        return -91;
    }
    mp_card_pending_command[0] = 0xD;
    return 0;
}
/* localdecomp:end sce_mc_get_dir */

LINKER_REMNANT("asm/mp_core/remnants", func_0013BC28);

extern CardClient mp_card_client_0013B358;
extern CardRequest mp_card_request_0013B358;
extern s32 mp_card_reply_0013B358;
extern s32 mp_card_lock;
extern s32 mp_card_pending_command_0013B358;
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void card_signal_completion(void);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start sce_mc_format */
/* sce_mc_format: Request formatting of the card in port and slot. Return zero if queued or a
 * negative error. Command 16 completes through sync. */
s32 sce_mc_format(s32 port, s32 slot) {
    if (!mp_card_client_0013B358.server) {
        return -100;
    }
    if (func_001262B0(mp_card_lock) < 0) {
        return -200;
    }
    mp_card_request_0013B358.port = port;
    mp_card_request_0013B358.slot = slot;
    if (sce_sif_call_rpc(&mp_card_client_0013B358, 16, 1, &mp_card_request_0013B358, 48, &mp_card_reply_0013B358, 4, card_signal_completion, 0) != 0) {
        func_00126280(mp_card_lock);
        return -91;
    }
    mp_card_pending_command_0013B358 = 16;
    return 0;
}
/* localdecomp:end sce_mc_format */

/* localdecomp:start sce_mc_delete */
typedef struct {
    u8 pad0[0x24];
    s32 server;
} CardClient_12E7A8;

typedef struct {
    s32 port;
    s32 slot;
    s32 mode;
    u8 padC[0x14 - 0xC];
    char path[0x400];
} CardPathRequest_12E7A8;

extern CardClient_12E7A8 mp_card_client_0013BD00;
extern CardPathRequest_12E7A8 mp_card_path_request_0013BD00;
extern u8 mp_card_reply[];
extern s32 mp_card_lock;
extern s32 mp_card_pending_command[];
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern char *func_00120D28(char *, char *, s32);
extern s32 sce_sif_call_rpc();
extern void card_signal_completion();

/* sce_mc_delete: Queue removal of path from the card in port and slot. Return zero if queued
 * or a negative error for an invalid path, unavailable client or failed RPC. */
s32 sce_mc_delete(s32 port, s32 slot, char *path)
{
    if (mp_card_client_0013BD00.server == 0) {
        return -100;
    }
    if (func_001262B0(mp_card_lock) < 0) {
        return -200;
    }
    if (path == 0 || *path == 0) {
        func_00126280(mp_card_lock);
        return -210;
    }
    func_00120D28(mp_card_path_request_0013BD00.path, path, 0x3FF);
    mp_card_path_request_0013BD00.port = port;
    mp_card_path_request_0013BD00.slot = slot;
    mp_card_path_request_0013BD00.path[0x3FF] = 0;
    mp_card_path_request_0013BD00.mode = 0;
    if (sce_sif_call_rpc(&mp_card_client_0013BD00, 0xF, 1, &mp_card_path_request_0013BD00, 0x414, mp_card_reply, 4, card_signal_completion, 0) != 0) {
        func_00126280(mp_card_lock);
        return -91;
    }
    mp_card_pending_command[0] = 0xF;
    return 0;
}
/* localdecomp:end sce_mc_delete */

LINKER_REMNANT("asm/mp_core/remnants", func_0013BE20);

/* localdecomp:start sce_mc_unformat */
typedef struct {
    u8 pad0[0x24];
    s32 server;
} CardClient_12E8D8;

typedef struct {
    s32 descriptor;
    s32 port;
    s32 slot;
} CardSlotRequest_12E8D8;

extern CardClient_12E8D8 mp_card_client_0013BE30;
extern CardSlotRequest_12E8D8 mp_card_request_0013BE30;
extern u8 mp_card_reply[];
extern s32 mp_card_lock;
extern s32 mp_card_pending_command[];
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern s32 sce_sif_call_rpc();
extern void card_signal_completion();

/* sce_mc_unformat: Queue command 17 to remove the format from the card in port and slot.
 * Return zero if queued or a negative error. */
s32 sce_mc_unformat(s32 port, s32 slot)
{
    if (mp_card_client_0013BE30.server == 0) {
        return -100;
    }
    if (func_001262B0(mp_card_lock) < 0) {
        return -200;
    }
    mp_card_request_0013BE30.port = port;
    mp_card_request_0013BE30.slot = slot;
    if (sce_sif_call_rpc(&mp_card_client_0013BE30, 0x11, 1, &mp_card_request_0013BE30, 0x30, mp_card_reply, 4, card_signal_completion, 0) != 0) {
        func_00126280(mp_card_lock);
        return -91;
    }
    mp_card_pending_command[0] = 0x11;
    return 0;
}
/* localdecomp:end sce_mc_unformat */

LINKER_REMNANT("asm/mp_core/remnants", func_0013BF00);
