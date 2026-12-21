#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_0011D380(void *, const void *, u32);
extern void func_00126290(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start file_init_locks */
typedef struct { s32 count; s32 maximum; s32 initial; s32 waiters; s32 attributes; s32 option; } SemaphoreParams_122A68;
extern s32 mp_file_descriptor_lock_0012A070[];
extern s32 mp_file_async_lock_0012A070[];
extern char mp_file_descriptor_option[];
extern char mp_file_async_option[];
extern int func_00126260();

/* file_init_locks: Create binary semaphores for descriptor allocation and asynchronous
 * completion tracking on first use. */
void file_init_locks(void) {
    SemaphoreParams_122A68 semaphore;
    if (mp_file_descriptor_lock_0012A070[0] == -1) {
        semaphore.initial = 1;
        semaphore.option = (s32)mp_file_descriptor_option;
        semaphore.maximum = 1;
        mp_file_descriptor_lock_0012A070[0] = func_00126260(&semaphore);
        semaphore.option = (s32)mp_file_async_option;
        mp_file_async_lock_0012A070[0] = func_00126260(&semaphore);
    }
}
/* localdecomp:end file_init_locks */

LINKER_REMNANT("asm/mp_core/remnants", func_0012A0E0);

/* localdecomp:start file_reserve_descriptor */
extern s32 func_00126280(s32);
extern s32 mp_file_descriptor_lock;
extern s32 func_001262A0_0012A0E8(s32);
typedef struct { s32 handle; s32 flags; s32 reserved08; s32 reserved0C; } FileDescriptor_122AE0;
extern FileDescriptor_122AE0 mp_file_descriptors_0012A0E8[32];
/* file_reserve_descriptor: Claim the first unused descriptor under the table lock. Return its
 * address or null if all 32 slots are busy. */
void *file_reserve_descriptor(void) {
    FileDescriptor_122AE0 *entry;
    file_init_locks();
    func_001262A0_0012A0E8(mp_file_descriptor_lock);
    for (entry = mp_file_descriptors_0012A0E8; entry < &mp_file_descriptors_0012A0E8[32]; entry++) {
        if (entry->flags == 0) {
            entry->flags = 0x10000000;
            func_00126280(mp_file_descriptor_lock);
            return entry;
        }
    }
    func_00126280(mp_file_descriptor_lock);
    return 0;
}
/* localdecomp:end file_reserve_descriptor */

/* localdecomp:start file_call_rpc */
typedef struct {
    void *packet;
    s32 serial;
    s32 semaphore;
    u8 pad[0x8];
    s32 buffer;
    s32 globalPointer;
    void *callback;
    void *argument;
    s32 server;
} RpcClient_122810;
extern s32 func_00127108(s32);

/* file_call_rpc: Call the file service function on client with mode, send and receive spans
 * and a completion callback and argument. Back off between failed submissions unless noRetry
 * is set. Return zero on success or one on failure. */
s32 file_call_rpc(void *client, s32 function, s32 mode, void *send, s32 sendSize, void *receive, s32 receiveSize,
                  void *callback, void *argument, s32 noRetry) {
    s32 attempts;
    s32 delay;
    s32 failed;

    delay = 1;
    attempts = 0;
    do {
        failed = sce_sif_call_rpc((RpcClient_122810 *)client, function, mode, send, sendSize, receive, receiveSize, callback, argument) < 0;
        if (!failed) {
            break;
        }
        if (noRetry) {
            break;
        }
        func_00127108(delay * 1000);
        /* Double the delay from one millisecond up to 128 milliseconds. */
        if (delay < 0x7F) {
            delay *= 2;
        }
        attempts++;
    } while (attempts < 0x65);
    return failed;
}
/* localdecomp:end file_call_rpc */

/* localdecomp:start file_lookup_descriptor */
/* func_0012A260 (boot_elf, 0x6C bytes). MATCH with @ee29 -O2 -G0 (2.9-ee-991111, libkernl).
 * Earlier near miss: the compare temp was $v0 instead of $v1 because the file declares func_0011EE60 void.
 * The permuter showed that an s32 callee (result discarded) gives retail's $v1. The per-function alias
 * func_001262A0_0012A260 keeps the file's void declaration for the other blocks.
 */
extern void file_init_locks(void);
extern s32 func_001262A0_0012A260(s32);
extern s32 func_00126280(s32);
extern s32 mp_file_descriptor_lock;
extern u8 mp_file_descriptors[];

/* file_lookup_descriptor: Return the table entry for descriptor or null for an invalid index.
 * The caller checks whether the slot is open. */
u8 *file_lookup_descriptor(s32 descriptor) {
    u8 *entry;
    file_init_locks();
    func_001262A0_0012A260(mp_file_descriptor_lock);
    if ((u32)descriptor >= 0x20) {
        func_00126280(mp_file_descriptor_lock);
        return 0;
    }
    entry = mp_file_descriptors + (descriptor << 4);
    func_00126280(mp_file_descriptor_lock);
    return entry;
}
/* localdecomp:end file_lookup_descriptor */

/* localdecomp:start file_complete */
typedef struct {
    s32 value;
} __attribute__((packed)) Word_12A2D0;
typedef struct {
    Word_12A2D0 semaphore;
    Word_12A2D0 operation;
    Word_12A2D0 destination;
    Word_12A2D0 size;
} RcvHead_12A2D0;
typedef struct {
    void *destination;
} __attribute__((packed)) RcvPtr_12A2D0;
typedef struct {
    Word_12A2D0 destination;
    Word_12A2D0 size;
} RcvBuf_12A2D0;
typedef struct {
    s32 headSize;
    s32 tailSize;
    u8 *headDestination;
    u8 *tailDestination;
    u8 head[0x40];
    u8 tail[0x40];
} RcvRead_12A2D0;
typedef struct {
    u8 bytes[0x144];
} __attribute__((packed)) Dirent_12A2D0;
typedef struct {
    u8 bytes[0x40];
} __attribute__((packed)) Stat_12A2D0;
extern volatile s32 mp_file_async_requests[];
extern u32 mp_file_reply_bank[];
extern s32 mp_file_double_buffered[];
extern u8 mp_file_replies[];

/* file_complete: Handle a file completion command. Copy returned data and any operation
 * specific fragments, then release a waiter or retire an asynchronous request. */
void file_complete(s32 *command)
{
    extern void *func_0011D380();
    extern void func_00126290(s32);
    RcvHead_12A2D0 header;
    RcvHead_12A2D0 *incoming;
    RcvBuf_12A2D0 *span;
    union {
        RcvPtr_12A2D0 pointer;
        RcvBuf_12A2D0 span;
    } target;
    RcvRead_12A2D0 *edges;
    u8 *packet;
    u8 *buffers;
    u8 *destination;
    u8 *uncached;
    u32 *activeBank = mp_file_reply_bank;
    s32 bankIndex;
    s32 index;
    s64 result;
    u32 length;
    u32 address;

    bankIndex = mp_file_double_buffered[0] != 0 ? command[3] : 0;
    *activeBank = bankIndex;
    buffers = mp_file_replies;
    address = (u32)buffers;
    address += (u32)bankIndex * 0x440;
    packet = (u8 *)(address | 0x20000000);
    incoming = (RcvHead_12A2D0 *)packet;
    header.semaphore = incoming->semaphore;
    header.operation = incoming->operation;
    header.destination = incoming->destination;
    header.size = incoming->size;
    if (header.semaphore.value >= 0) {
        func_0011D380((void *)header.destination.value, packet + 0x10, header.size.value);
    }
    switch (header.operation.value) {
    /* Read DMA handles whole cache lines. Copy both edge fragments through cached and
     * uncached addresses. */
    case 2:
        edges = (RcvRead_12A2D0 *)(packet + 0x14);
        if (edges->headSize > 0) {
            destination = edges->headDestination;
            uncached = (u8 *)((u32)destination | 0x20000000);
            for (index = 0; index < edges->headSize; index++) {
                u8 byte = edges->head[index];
                uncached[index] = byte;
                destination[index] = byte;
            }
        }
        if (edges->tailSize > 0) {
            destination = edges->tailDestination;
            uncached = (u8 *)((u32)destination | 0x20000000);
            for (index = 0; index < edges->tailSize; index++) {
                u8 byte = edges->tail[index];
                uncached[index] = byte;
                destination[index] = byte;
            }
        }
        break;
    case 11:
        if (*(s32 *)header.destination.value > 0) {
            target.pointer = *(RcvPtr_12A2D0 *)(packet + 0x14);
            *(Dirent_12A2D0 *)target.pointer.destination = *(Dirent_12A2D0 *)(packet + 0x18);
        }
        break;
    case 12:
        target.pointer = *(RcvPtr_12A2D0 *)(packet + 0x14);
        *(Stat_12A2D0 *)target.pointer.destination = *(Stat_12A2D0 *)(packet + 0x18);
        break;
    case 23:
    case 25:
    case 26:
        span = (RcvBuf_12A2D0 *)(packet + 0x14);
        target.span.destination = span->destination;
        target.span.size = span->size;
        length = target.span.size.value;
        if (length > 0x400) {
            target.span.size.value = 0x400;
            length = 0x400;
        }
        func_0011D380((void *)target.span.destination.value, packet + 0x1C, length);
        break;
    }
    /* A negative semaphore identifies a pending asynchronous request. */
    if (header.semaphore.value < 0) {
        u32 semaphore = 0u - (u32)header.semaphore.value;
        result = (s32)semaphore;
        header.semaphore.value = (s32)semaphore;
        for (index = 0; index < 32; index++) {
            if (((s32 *)mp_file_async_requests)[index] == result) {
                mp_file_async_requests[index] = -1;
                break;
            }
        }
        return;
    }
    func_00126290(header.semaphore.value);
}
/* localdecomp:end file_complete */

/* localdecomp:start file_init_call_lock */
typedef struct { s32 pad0; s32 maximum; s32 initial; s32 waiters; s32 attributes; void *option; } SemaphoreParams_00123080;
extern s32 mp_file_call_lock[];
extern u8 mp_file_call_option[];
extern s32 func_00126260(void *);
/* file_init_call_lock: Create the binary semaphore that serializes access to the file request
 * buffer if it is still uninitialized. */
void file_init_call_lock(void) {
    SemaphoreParams_00123080 semaphore;
    if (mp_file_call_lock[0] == -1) {
        semaphore.initial = 1;
        semaphore.maximum = 1;
        semaphore.option = mp_file_call_option;
        mp_file_call_lock[0] = func_00126260(&semaphore);
    }
}
/* localdecomp:end file_init_call_lock */

extern void file_init_call_lock(void);
extern s32 func_001262A0(s32);
extern s32 mp_file_call_lock_0012A6E0;

/* localdecomp:start file_lock_request */
/* file_lock_request: Ensure the file request semaphore exists, wait for it and return zero. */
s32 file_lock_request(void) {
    file_init_call_lock();
    func_001262A0(mp_file_call_lock_0012A6E0);
    return 0;
}
/* localdecomp:end file_lock_request */

extern s32 func_00126280(s32);
extern s32 mp_file_call_lock_0012A6E0;

/* localdecomp:start file_unlock_request */
/* file_unlock_request: Release the shared file request buffer by signalling its semaphore. */
void file_unlock_request(void) {
    func_00126280(mp_file_call_lock_0012A6E0);
}
/* localdecomp:end file_unlock_request */

/* localdecomp:start file_event_callback */
typedef struct FileCallback_00123118 {
    void (*callback)(void *);
    void *argument;
} FileCallback_00123118;
extern void *mp_file_callback_gp;

/* file_event_callback: Invoke the callback and argument in event with the saved global
 * pointer, then enable interrupts. The packet itself is unused. */
void file_event_callback(void *unusedPacket, FileCallback_00123118 *event) {
    void (*callback)(void *) = event->callback;

    if (callback != 0) {
        void *savedGp = CpuLoadGp(&mp_file_callback_gp);
        callback(event->argument);
        CpuSetGp(savedGp);
    }
    CpuSync();
    CpuEnableInt();
}
/* localdecomp:end file_event_callback */

/* localdecomp:start file_service_init */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
extern void file_init_locks(void);
extern s32 func_001262A0_0012A768(s32);
extern s32 func_00126280(s32);
extern s32 mp_file_descriptor_lock;
extern u8 mp_file_descriptors[];
typedef struct {
    void (*handler)(void *);
    void *userData;
} FileEvent_123160;
typedef struct {
    char bytes[4];
} ReplyWord_123160;
extern FileEvent_123160 mp_file_callback;
extern char mp_file_completion_context[];
extern char mp_file_rpc_client[];
extern char mp_file_rpc_result[];
extern char mp_file_replies_0012A720[];
extern char *mp_file_reply_addresses[];
extern char mp_file_service_tag[];
extern s32 mp_file_initialized;
extern s32 mp_file_double_buffered[];

/* file_service_init: Bind file service 0x80000001, install completion handlers and register
 * two reply buffers. Return zero on success or a negative bind or setup error. */
s32 file_service_init(void)
{
    extern void sce_sif_init_rpc(s32);
    extern s32 func_0012CD60(void);
    extern s32 func_0012CDB0(void);
    extern void sif_register_handler();
    extern void file_complete();
    extern void file_event_callback();
    extern s32 sce_sif_bind_rpc();
    extern void file_init_locks(void);
    extern s32 file_call_rpc();
    s32 result, delay;
    char *descriptor;
    ReplyWord_123160 replyMode;

    FileEvent_123160 *event = &mp_file_callback;
    sce_sif_init_rpc(0);
    mp_file_callback.handler = 0;
    event->userData = 0;
    result = func_0012CD60();
    sif_register_handler(0x80000011, file_complete, mp_file_completion_context);
    sif_register_handler(0x80000013, file_event_callback, event);
    if (result != 0) {
        func_0012CDB0();
    }
    for (;;) {
        result = sce_sif_bind_rpc(mp_file_rpc_client, 0x80000001, 0);
        if (result < 0) {
            return -0x16;
        }
        if (*(s32 *)(mp_file_rpc_client + 0x24) != 0) {
            break;
        }
        for (delay = 0x100000; delay != -1; delay--) {
        }
    }
    file_init_locks();
    func_001262A0_0012A768(mp_file_descriptor_lock);
    for (descriptor = (char *)mp_file_descriptors; descriptor < (char *)mp_file_descriptors + 0x200; descriptor += 0x10) {
        *(s32 *)(descriptor + 4) = 0;
    }
    func_00126280(mp_file_descriptor_lock);
    mp_file_reply_addresses[0] = mp_file_replies_0012A720;
    mp_file_reply_addresses[1] = mp_file_replies_0012A720 + 0x440;
    result = file_call_rpc(mp_file_rpc_client, 0xFF, 0, mp_file_reply_addresses, 8, mp_file_rpc_result, 8, 0, 0, 0);
    if (result < 0) {
        return (s32)0xFFFEFFFF;
    }
    *(ReplyWord_123160 *)mp_file_service_tag = *(ReplyWord_123160 *)((u32)mp_file_rpc_result | 0x20000000);
    replyMode = *(ReplyWord_123160 *)((u32)(mp_file_rpc_result + 4) | 0x20000000);
    mp_file_double_buffered[0] = (*(s32 *)&replyMode == 2);
    mp_file_initialized = 1;
    return 0;
}
/* localdecomp:end file_service_init */

/* localdecomp:start file_tag_mismatch */
extern u8 mp_file_service_tag_0012A970[];
extern u8 mp_runtime_tag[];
extern s32 mp_file_wildcard_tag[];
extern s32 func_0011D2EC();
/* file_tag_mismatch: Return one only if the four byte file service tags differ and neither is
 * the wildcard. Zero permits opening a file. */
s32 file_tag_mismatch(void) {
    u8 *localTag = mp_runtime_tag;
    u8 *remoteTag = mp_file_service_tag_0012A970;
    s32 mismatch = 0;
    if (func_0011D2EC(remoteTag, localTag, 4) != 0) {
        if (func_0011D2EC(remoteTag, mp_file_wildcard_tag[0], 4) != 0) {
            mismatch = func_0011D2EC(localTag, mp_file_wildcard_tag[0], 4) != 0;
        }
    }
    return mismatch;
}
/* localdecomp:end file_tag_mismatch */

/* localdecomp:start mp_sce_fs_reset */
extern s32 func_0011D534(s32, s32, s32);
extern s32 mp_file_initialized_0012AA00[];
extern u8 mp_file_service_tag_0012A970[];
/* mp_sce_fs_reset: Clear the file service startup flag and saved tag before rebinding. Return
 * zero. */
s32 mp_sce_fs_reset(void) {
    mp_file_initialized_0012AA00[0] = 0;
    ((void (*)(void *, s32, s32))func_0011D534)(mp_file_service_tag_0012A970, 0, 4);
    return 0;
}
/* localdecomp:end mp_sce_fs_reset */
