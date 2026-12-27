#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_read.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern int delete_sema_syscall();
extern void cache_write_back(void *, s32);
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(FsCallSemaWaitView *p);
s32 sif_rpc_get_fpacket_by_index(SceReadView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ SifRpcQueue *unk_28;
} S_1224D0;
extern s32 sif_rpc_get_fpacket(FsCallSemaWaitView *);
extern s32 delete_sema_syscall(s32);
extern void wait_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern s32 fs_initialized[];
extern u8 fs_rpc_client[];
extern void fs_call_sema_signal(void);
extern s32 sif_call_rpc_retry(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
extern struct FsFileTable *fs_get_iob(s32);
extern s32 sif_call_rpc_retry();
extern struct FsFileTable fs_file_table[];

LINKER_REMNANT("asm/boot_elf/remnants", func_00123838);

/* localdecomp:start func_00123840 */
extern s32 create_sema_syscall(SceSifLoadModuleBufferView *);
extern s32 fs_call_sema_wait(s32);
extern struct FsRequestBuffer fs_request_buffer;
extern s32 fs_async_sema_table[];
extern s32 D_0013DC94_00123840[];
extern s32 fs_reply_buffer[];
extern char fs_read_sema_name[];

/* Reads up to size bytes from descriptor fd into buf through the file server. If the file was
   opened with flag 0x8000 it returns 0 without waiting; otherwise it returns the server's
   result. Returns -9 if the descriptor is not open and -11 if the request fails. */
s32 sceRead(s32 fd, void *buf, s32 size) {
    struct FsFileTable *file;
    SceSifLoadModuleBufferView sema_param;
    s32 reply;
    s32 sema;
    s32 accepted;
    s32 flags;
    s32 async;
    s32 i;
    s32 sema_id;
    s32 *slot;
    struct FsRequestBuffer *request = &fs_request_buffer;

    file = fs_get_iob(fd);
    fs_call_sema_wait(2);
    if (fs_initialized[0] == 0 || file == 0 || (flags = file->flags) == 0) {
        fs_call_sema_signal();
        return -9;
    }
    request->flags = file->flags2;
    request->unk_1C = file - fs_file_table;
    sema_param.max = 1;
    sema_param.option = fs_read_sema_name;
    request->unk_10 = buf;
    request->name = size;
    sema_param.init = 0;
    sema = create_sema_syscall(&sema_param);
    request->res = &reply;
    request->unk_08 = 4;
    request->sema = sema;
    if (flags & 0x8000) {
        wait_sema_syscall(D_0013DC94_00123840[0]);
        /* Dead initialisation: slot is set again in the loop and flow deletes this store. Until then its
         * high(`fs_async_sema_table`) is the first one after the call, and gcse's PRE reuses it for the loop test that
         * jump.c copies above the loop, so the lui leads i = 0 as in retail. Dead initialisers kept for
         * gcse/cse: rac3 func_L01_0036B670 (#254), func_L05_0032A4D8. */
        /* FAKEMATCH: dead store of slot; gcse PRE reuses its high(`fs_async_sema_table`) so the lui leads i = 0 */
        slot = fs_async_sema_table;
        /* FAKEMATCH: nested do { } while (0) groups keep the async copy below the call (sched barriers) */
        do { /* nested do-while(0) groups: their loop notes keep the async copy below the call and after
              * i = 0 (sched1/sched2 barriers; reorg then fills the first bne slot with it) and weight its
              * references for global.c's priority (async in $s2, s in $s3), as in rac2
              * src/pal/game/002CD520-hud-g8.c */
            i = 0;
            do {
                async = flags & 0x8000;
            } while (0);
        } while (0);
        for (; i < 0x20; i++) {
            if (fs_async_sema_table[i] == -1) {
                slot = &fs_async_sema_table[i];
                sema_id = request->sema;
                *slot = sema_id;
                request->sema = -sema_id;
                break;
            }
        }
        signal_sema_syscall(D_0013DC94_00123840[0]);
    } else {
        /* Dead store (flow deletes it): high(D_155840) computed here, before async = 0, is what gcse's PRE
         * copies for the receive buffer of `sif_call_rpc_retry` below. Without it PRE inserts that high part on
         * the edge into the join, after async = 0, and the schedulers' LUID tie-break keeps async = 0 first.
         * A dead store kept for a pass: rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c. */
        /* FAKEMATCH: dead store of slot; its high(D_155840) comes before async = 0 for gcse PRE */
        slot = fs_reply_buffer;
        async = 0;
    }
    if (!(flags & 0x20000000)) {
        cache_write_back(buf, size);
    }
    cache_write_back(request, 0x20);
    if (sif_call_rpc_retry(fs_rpc_client, 2, 0, &fs_request_buffer, 0x20, fs_reply_buffer, 4, 0, 0, async) < 0) {
        delete_sema_syscall(sema);
        fs_call_sema_signal();
        return -11;
    }
    accepted = *(s32 *)((u32)fs_reply_buffer | 0x20000000);
    fs_call_sema_signal();
    if (accepted == 0) {
        delete_sema_syscall(sema);
        return -11;
    }
    if (async) {
        delete_sema_syscall(sema);
        return 0;
    }
    wait_sema_syscall(sema);
    delete_sema_syscall(sema);
    return reply;
}
/* localdecomp:end func_00123840 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00123AB0);

LINKER_REMNANT("asm/boot_elf/remnants", func_00123B08);

/* localdecomp:start func_00123B10 */
typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ s32 unk_24;
} Q_123B10;
extern Q_123B10 iop_heap_rpc_client;
extern s32 iop_heap_bound;
/* Binds to the IOP heap server (RPC id 0x80000003), retrying until the server appears, and marks
   it bound. Returns 0, or -1 if binding fails. */
s32 sce_sif_init_iop_heap(void) {
    extern s32 sif_bind_rpc(Q_123B10 *, s32, s32);
    s32 i;

    while (1) {
        if (sif_bind_rpc(&iop_heap_rpc_client, 0x80000003, 0) < 0) {
            return -1;
        }
        if (iop_heap_rpc_client.unk_24 != 0) {
            iop_heap_bound = 0;
            break;
        }
        i = 0x100000;
        while (--i != -1) {
        }
    }
    return 0;
}
/* localdecomp:end func_00123B10 */
