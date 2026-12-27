#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_open.h"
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
extern s32 fs_iob_sema;
extern u8 fs_file_table[];
extern s32 fs_initialized[];

/* localdecomp:start func_00123430 */
typedef struct {
    s32 sema;
    void *res;
    s32 unk_08;
    s32 flags;
    s32 mode;
    char name[0x400];
    s32 fd;
} FsOpenRequest;


extern FsOpenRequest fs_request_buffer;
extern u8 fs_rpc_client[];
extern u8 fs_reply_buffer[];
extern char fs_open_sema_name[];
extern s32 fs_call_sema_wait(void);
extern void sceFsInit(void);
extern s32 lf_version_mismatch(void);
extern void fs_call_sema_signal(void);
extern SceOpenView *fs_new_iob(void);
extern s32 create_sema_syscall_00123430(SemaCreateParams *);
extern s32 wait_sema_syscall_00123430(s32);
extern s32 sif_call_rpc_retry(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);

/* Opens the file name on the IOP file server, initializing file I/O if needed; a third argument
   gives the mode. Waits for the reply and returns a descriptor (the file slot index) or a
   negative error: 0xFFFEFFFC for a server version mismatch, -0x13 with no free slot, -0xB if the
   request fails, or the server's own error. */
s32 sceOpen(const char *name, s32 flags, ...) {
    char *args;
    FsOpenRequest *request;
    SceOpenView *file;
    s32 slot;
    s32 i;
    s32 sema;
    s32 result;
    s32 mode;
    SemaCreateParams sema_param;
    s32 reply[4];

    request = &fs_request_buffer;
    ((s32 (*)(s32))fs_call_sema_wait)(0);
    if (fs_initialized[0] == 0) {
        sceFsInit();
    }
    if (lf_version_mismatch() != 0) {
        fs_call_sema_signal();
        return 0xFFFEFFFC;
    }
    file = fs_new_iob();
    if (file == 0) {
        fs_call_sema_signal();
        return -0x13;
    }
    args = (char *)__builtin_next_arg(flags)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    mode = *(s32 *)args;
    i = 0;
    if ((request->name[0] = name[0]) != 0) {
        while (++i < 0x400) {
            if ((request->name[i] = name[i]) == 0) break;
        }
    }
    if (i == 0x400) {
        request->name[0x3FF] = 0;
    }
    slot = ((u8 *)file - fs_file_table) >> 4;
    request->flags = flags & 0x7FFFFFFF;
    request->mode = mode;
    sema_param.option = 1;
    sema_param.name = fs_open_sema_name;
    request->fd = slot;
    sema_param.init_count = 0;
    sema = create_sema_syscall_00123430(&sema_param);
    request->res = reply;
    request->sema = sema;
    request->unk_08 = 4;
    if (sif_call_rpc_retry(fs_rpc_client, 0, 0, &fs_request_buffer, 0x418, fs_reply_buffer, 4, 0, 0, 0) < 0) {
        delete_sema_syscall(sema);
        fs_call_sema_signal();
        return -0xB;
    }
    result = *(s32 *)((u32)fs_reply_buffer | 0x20000000);
    fs_call_sema_signal();
    if (result == 0) {
        delete_sema_syscall(sema);
        return -0xB;
    }
    wait_sema_syscall_00123430(sema);
    delete_sema_syscall(sema);
    if (reply[0] < 0) {
        wait_sema_syscall_00123430(fs_iob_sema);
        file->flags = 0;
        signal_sema_syscall(fs_iob_sema);
        return reply[0];
    }
    result = slot;
    wait_sema_syscall_00123430(fs_iob_sema);
    file->res = reply[0];
    file->flags |= flags;
    signal_sema_syscall(fs_iob_sema);
    return result;
}
/* localdecomp:end func_00123430 */

/* localdecomp:start func_001236C0 */

extern struct FsFileTable *fs_get_iob(s32);
extern s32 fs_call_sema_wait_001236C0(s32);
extern s32 create_sema_syscall_001236C0(SceSifLoadModuleBufferView *);
extern s32 sif_call_rpc_retry();
extern struct FsFileTable fs_file_table_001236C0[];
extern struct FsRequestBuffer fs_request_buffer_001236C0;
extern s32 fs_reply_buffer_001236C0[];
extern char fs_close_sema_name[];

/*
 * Closes descriptor fd: sends the request to the file server, waits for the reply and frees the
 * file slot. Returns 0, -9 if the descriptor is not open, -11 if the request fails, or the
 * server's negative result. `fs_call_sema_wait` takes an argument here, the file declares it
 * (void).
 */
s32 sceClose(s32 fd) {
    struct FsFileTable *file;
    SceSifLoadModuleBufferView sema_param;
    s32 reply;
    s32 sema;
    s32 accepted;
    struct FsRequestBuffer *request = &fs_request_buffer_001236C0;

    file = fs_get_iob(fd);
    fs_call_sema_wait_001236C0(1);
    if (fs_initialized[0] == 0 || file == 0 || file->flags == 0) {
        fs_call_sema_signal();
        return -9;
    }
    request->flags = file->flags2;
    *(s32 *)&request->unk_10 = file - fs_file_table_001236C0;
    sema_param.max = 1;
    sema_param.init = 0;
    sema_param.option = fs_close_sema_name;
    sema = create_sema_syscall_001236C0(&sema_param);
    request->sema = sema;
    request->res = &reply;
    request->unk_08 = 4;
    if (sif_call_rpc_retry(fs_rpc_client, 1, 0, request, 0x14, fs_reply_buffer_001236C0, 4, 0, 0, 0) < 0) {
        delete_sema_syscall(sema);
        fs_call_sema_signal();
        return -11;
    }
    file->flags = 0;
    accepted = *(s32 *)((u32)fs_reply_buffer_001236C0 | 0x20000000);
    fs_call_sema_signal();
    if (accepted == 0) {
        delete_sema_syscall(sema);
        return -11;
    }
    wait_sema_syscall(sema);
    delete_sema_syscall(sema);
    if (reply < 0) {
        return reply;
    }
    return 0;
}
/* localdecomp:end func_001236C0 */
