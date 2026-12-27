#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/sce_mc_get_info.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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
extern struct McClient mc_client;
extern u8 mc_result_buffer[];
extern s32 mc_command_semaphore;
extern s32 mc_pending_command[];
extern void mc_command_done();
extern void mc_command_done(void);
extern u8 mc_async_reply_buffer[];

/* localdecomp:start func_0012E400 */


extern struct McClient mc_client_0012E400;
extern struct McRequest mc_request;
extern s32 *mc_info_type_out;
extern s32 *mc_info_free_out;
extern s32 *mc_info_format_out;
extern void mc_get_info_complete();

/* Starts an asynchronous query of the card in a port and slot. Only the outputs with non-null
   pointers are requested; they are filled in when the command completes. Returns 0 if sent,
   -100, -200 or -91 on failure. */
s32 sce_mc_get_info(s32 port, s32 slot, s32 *type, s32 *free, s32 *format)
{
    if (mc_client_0012E400.serve == 0) {
        return -100;
    }
    if (poll_sema_syscall(mc_command_semaphore) < 0) {
        return -200;
    }
    mc_request.port = port;
    mc_request.slot = slot;
    mc_request.reply = mc_async_reply_buffer;
    if (type != 0) {
        mc_request.head_size = 1;
    } else {
        mc_request.head_size = 0;
    }
    if (free != 0) {
        mc_request.want_free = 1;
    } else {
        mc_request.want_free = 0;
    }
    if (format != 0) {
        mc_request.tail_size = 1;
    } else {
        mc_request.tail_size = 0;
    }
    mc_info_type_out = type;
    mc_info_free_out = free;
    mc_info_format_out = format;
    cache_write_back(mc_async_reply_buffer, 0xC0);
    if (sif_call_rpc(&mc_client_0012E400, 1, 1, &mc_request, 0x30, mc_result_buffer, 4, mc_get_info_complete, mc_async_reply_buffer) != 0) {
        signal_sema_syscall(mc_command_semaphore);
        return -91;
    }
    mc_pending_command[0] = 1;
    return 0;
}
/* localdecomp:end func_0012E400 */

/* localdecomp:start func_0012E580 */
extern struct McNameRequest mc_name_request;
extern int str_copy_n();

/* Starts an asynchronous directory listing of up to maxent 64-byte entries matching name into
   table. Returns 0 if sent, -210 for an empty name, -100, -200 or -91 on other failures. */
int mc_get_dir(int port, int slot, char *name, int mode, int maxent, void *table)
{
    if (mc_client.serve == 0) {
        return -100;
    }
    if (poll_sema_syscall(mc_command_semaphore) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0) {
        signal_sema_syscall(mc_command_semaphore);
        return -210;
    }
    mc_name_request.port = port;
    mc_name_request.slot = slot;
    mc_name_request.mode = mode;
    mc_name_request.maxent = maxent;
    mc_name_request.table = table;
    str_copy_n(mc_name_request.name, name, 0x3FF);
    mc_name_request.unk_413 = 0;
    if (maxent >= 0) {
        cache_write_back(table, maxent << 6);
    }
    if (sif_call_rpc(&mc_client, 0xD, 1, &mc_name_request, 0x414, mc_result_buffer, 4, mc_command_done, 0)) {
        signal_sema_syscall(mc_command_semaphore);
        return -91;
    }
    mc_pending_command[0] = 0xD;
    return 0;
}
/* localdecomp:end func_0012E580 */
