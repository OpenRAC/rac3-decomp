#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/mc_read.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int mc_sync();
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void cache_write_back();
extern s32 sif_call_rpc();
extern int signal_sema_syscall();
extern int poll_sema_syscall();
extern void cache_write_back(void *, s32);
extern s32 sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);
extern int mc_command_semaphore;
extern int mc_completion_semaphore;
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern void mc_command_done();
extern void mc_command_done(void);

/* localdecomp:start func_0012E050 */
/* libmc: asynchronous memory card RPC (function 5); 2.9-ee-991111 */

extern void mc_read_complete();
extern struct McClient mc_client_0012E050;
extern struct McRequest mc_request_0012E050;
extern u8 mc_async_reply_buffer[];

/* Starts an asynchronous read of size bytes from a memory card file into buf; `mc_read_complete`
   finishes the copy when the reply arrives. Returns 0 if sent, -100, -200 or -91 on failure. */
s32 mc_read(s32 fd, void *buf, s32 size) {
    if (mc_client_0012E050.serve == 0) {
        return -100;
    }
    if (poll_sema_syscall(mc_command_semaphore) < 0) {
        return -200;
    }
    mc_request_0012E050.unk_00 = fd;
    mc_request_0012E050.tail_addr = buf;
    mc_request_0012E050.tail_size = size;
    mc_request_0012E050.reply = mc_async_reply_buffer;
    cache_write_back(buf, size);
    cache_write_back(mc_async_reply_buffer, 0xC0);
    if (sif_call_rpc(&mc_client_0012E050, 5, 1, &mc_request_0012E050, 0x30, mc_result_buffer, 4, mc_read_complete, mc_async_reply_buffer) != 0) {
        signal_sema_syscall(mc_command_semaphore);
        return -91;
    }
    mc_pending_command[0] = 5;
    return 0;
}
/* localdecomp:end func_0012E050 */

/* localdecomp:start func_0012E168 */

typedef struct {
    s32 fd;
    u8 pad4[0xC - 4];
    s32 tail_size;
    u8 pad10[0x14 - 0x10];
    u32 head_size;
    u8 *tail_addr;
    u8 pad1C[0x20 - 0x1C];
    u8 head_bytes[16];
} McWriteRequest;

extern struct McClient mc_client_12E168;
extern McWriteRequest mc_request_12E168;
extern void flush_cache_syscall(s32);

/* Starts an asynchronous write of size bytes from buf to a memory card file. The bytes before
   the first 16-byte boundary (or the whole write, if 16 bytes or fewer) travel inside the
   request; the rest is sent by address. Returns 0 if sent, -100, -200 or -91 on failure. */
s32 mc_write(s32 fd, u8 *buf, s32 size)
{
    u32 i;
    s32 head_size;

    if (mc_client_12E168.serve == 0) {
        return -100;
    }
    if (poll_sema_syscall(mc_command_semaphore) < 0) {
        return -200;
    }
    mc_request_12E168.fd = fd;
    if (size < 0x11) {
        mc_request_12E168.head_size = size;
        mc_request_12E168.tail_size = 0;
        mc_request_12E168.tail_addr = 0;
    } else {
        {
            u8 *before_buf = buf - 0x10;
            head_size = (u8 *)((u32)(buf - 1) & ~0xF) - before_buf;
        }
        mc_request_12E168.head_size = head_size;
        mc_request_12E168.tail_size = size - head_size;
        mc_request_12E168.tail_addr = buf + head_size;
    }
    for (i = 0; i < mc_request_12E168.head_size; i++) {
        mc_request_12E168.head_bytes[i] = buf[i];
    }
    flush_cache_syscall(0);
    if (sif_call_rpc(&mc_client_12E168, 6, 1, &mc_request_12E168, 0x30, mc_result_buffer, 4, mc_command_done, 0) != 0) {
        signal_sema_syscall(mc_command_semaphore);
        return -91;
    }
    mc_pending_command[0] = 6;
    return 0;
}
/* localdecomp:end func_0012E168 */

/* localdecomp:start func_0012E2E0 */
/* libmc: wait for or poll the pending memory card command (sceMcSync-style); 2.9-ee-991111 */
extern void wait_sema_syscall(s32);
extern s32 mc_completion_semaphore;

/* Waits for (mode 0) or polls (other modes) the pending memory card command. Stores the command
   number in cmd and, once finished, its result. Returns 1 when finished, 0 while still running
   and -1 if nothing is pending. */
s32 mc_sync(s32 mode, s32 *cmd, s32 *result) {
    s32 busy;

    if (mc_pending_command[0] == 0) {
        return -1;
    }
    busy = 0;
    if (poll_sema_syscall(mc_completion_semaphore) < 0) {
        busy = 1;
    }
    if (mode == 0 && busy) {
        wait_sema_syscall(mc_completion_semaphore);
        busy = 0;
    }
    /* From here on the flag means the command has finished. */
    busy = !busy;
    if (cmd != 0) {
        *cmd = mc_pending_command[0];
    }
    if (busy != 0) {
        mc_pending_command[0] = 0;
        if (result != 0) {
            *result = *(s32 *)mc_result_buffer;
        }
        signal_sema_syscall(mc_command_semaphore);
    }
    return busy;
}
/* localdecomp:end func_0012E2E0 */
