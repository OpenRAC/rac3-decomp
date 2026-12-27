#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/fs_call_sema_wait.h"
#include "cpu.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 11FA10.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 DIntr();
extern s32 EIntr();
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(FsCallSemaWaitView *p);
s32 sif_rpc_get_fpacket_by_index(SceReadView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ SifRpcQueue *unk_28;
} S_1224D0;
extern s32 sif_rpc_get_fpacket(FsCallSemaWaitView *);
extern void wait_sema_syscall(s32);
extern void fs_init_semaphores(void);
extern s32 wait_sema_syscall_00122C58(s32);
extern s32 signal_sema_syscall(s32);
extern s32 fs_iob_sema;
extern u8 fs_file_table[];
extern s32 fs_call_sema[];

/* localdecomp:start func_001230D8 */
extern void fs_call_sema_init(void);
/* Takes the file I/O semaphore, creating it first if needed. Always returns 0. */
s32 fs_call_sema_wait(void) {
    fs_call_sema_init();
    wait_sema_syscall(fs_call_sema[0]);
    return 0;
}
/* localdecomp:end func_001230D8 */

/* localdecomp:start func_00123108 */
/* Releases the file I/O semaphore. */
void fs_call_sema_signal(void) {
    signal_sema_syscall(fs_call_sema[0]);
}
/* localdecomp:end func_00123108 */

/* localdecomp:start func_00123118 */
typedef struct FsCallback {
    void (*fn)(void *);
    void *arg;
} FsCallback;
extern void *fs_callback_gp;

/* SIF command handler for the file system: calls the callback in cb, if one is set, under the
   global pointer loaded from `fs_callback_gp`, then syncs and re-enables interrupts. The packet itself
   is ignored. */
void fs_callback_handler(void *packet, FsCallback *cb) {
    void (*handler)(void *) = cb->fn;

    if (handler != 0) {
        void *old_gp = CpuLoadGp(&fs_callback_gp);
        handler(cb->arg);
        CpuSetGp(old_gp);
    }
    CpuSync();
    CpuEnableInt();
}
/* localdecomp:end func_00123118 */

/* localdecomp:start func_00123160 */
typedef struct {
    void (*cb)(void *);
    void *data;
} RpcCb;
typedef struct {
    char b[4];
} FsReplyWord;
extern RpcCb fs_callback;
extern char fs_receive_handler_data[];
extern char fs_rpc_client[];
extern char fs_reply_buffer[];
extern char fs_receive_buffer[];
extern char *fs_init_send_data[];
extern char fs_server_version[];
extern s32 fs_initialized;
extern s32 fs_reply_banked[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} FsCallSemaWaitEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} FsRpcClientData;


/* Initializes file I/O: registers the two SIF command handlers, binds to the IOP file server
   (RPC id 0x80000001), creates the semaphores, frees all 32 file slots and reads the server's
   version and reply mode. Returns 0, -0x16 if binding fails, or 0xFFFEFFFF if the version
   request fails. */
s32 sceFsInit(void)
{
    extern void sif_init_rpc(s32);
    extern s32 DIntr(void);
    extern s32 EIntr(void);
    extern void sif_add_cmd_handler();
    extern void fs_receive_handler();
    extern void fs_callback_handler();
    extern s32 sif_bind_rpc();
    extern void fs_init_semaphores(void);
    extern s32 sif_call_rpc_retry();
    s32 result, i;
    char *entry;
    FsReplyWord reply_mode;

    RpcCb *callback = &fs_callback;
    sif_init_rpc(0);
    fs_callback.cb = 0;
    callback->data = 0;
    result = DIntr();
    sif_add_cmd_handler(0x80000011, fs_receive_handler, fs_receive_handler_data);
    sif_add_cmd_handler(0x80000013, fs_callback_handler, callback);
    if (result != 0) {
        EIntr();
    }
    for (;;) {
        result = sif_bind_rpc(fs_rpc_client, 0x80000001, 0);
        if (result < 0) {
            return -0x16;
        }
        if (((FsRpcClientData *)fs_rpc_client)->unk_24 != 0) {
            break;
        }
        for (i = 0x100000; i != -1; i--) {
        }
    }
    fs_init_semaphores();
    wait_sema_syscall_00122C58(fs_iob_sema);
    for (entry = fs_file_table; entry < (char *)fs_file_table + 0x200; entry += 0x10) {
        ((FsCallSemaWaitEntry *)entry)->unk_04 = 0;
    }
    signal_sema_syscall(fs_iob_sema);
    fs_init_send_data[0] = fs_receive_buffer;
    fs_init_send_data[1] = fs_receive_buffer + 0x440;
    result = sif_call_rpc_retry(fs_rpc_client, 0xFF, 0, fs_init_send_data, 8, fs_reply_buffer, 8, 0, 0, 0);
    if (result < 0) {
        return (s32)0xFFFEFFFF;
    }
    *(FsReplyWord *)fs_server_version = *(FsReplyWord *)((u32)fs_reply_buffer | 0x20000000);
    reply_mode = *(FsReplyWord *)((u32)(fs_reply_buffer + 4) | 0x20000000);
    fs_reply_banked[0] = (*(s32 *)&reply_mode == 2);
    fs_initialized = 1;
    return 0;
}
/* localdecomp:end func_00123160 */
