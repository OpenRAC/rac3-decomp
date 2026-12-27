#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sound/snd_send_command_sync.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"
#include "structs/sound_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 snd_send_command_sync(s32, s32, void *);
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
int mpeg_get_bits_001345A8(void *s, int n);
int DIntr(void);
int EIntr(void);
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
void mpeg_output_field_pair(MpegFieldState *s, MpegField *a1, MpegField *a2, int n);
extern s32 EIntr(void);
void ipu_init_set_to_dma_chcr(int x);
#define IPU_CMD_13A598 (*(volatile u32 *)0x10002000)
#define IPU_CTRL_13A598 (*(volatile s32 *)0x10002010)
#define IPU_IN_13A598 (*(volatile vu0_q *)0x10007010)
extern void flush_cache_syscall(s32);
extern s32 snd_quiet_errors;
extern s32 *snd_command_buffers[2];
extern s32 snd_command_buffer_free[2];
extern struct SndCommandCallbacks *snd_command_callbacks[2];
extern SndRpcClientView snd_command_rpc_client;
extern void libc_printf();
extern s32 *snd_reply_buffer;
extern s32 snd_current_command_buffer;
extern s32 snd_flush_hold;
extern s32 snd_ServiceRpcCompletion(void);
extern void snd_FlushCommandRing(void);
extern s32 sif_check_stat_rpc(void *);
extern char snd_rpc_busy_message[];
extern s32 sif_call_rpc();
extern s32 snd_Pump(void);
extern s32 sif_check_stat_rpc();

/* localdecomp:start func_0013C348 */
__asm__(".extern D_001D4DE4, 4");
__asm__(".extern D_001D4E18, 4");
__asm__(".extern D_001D4DE0, 4");
__asm__(".extern D_001D4DC0, 8");
__asm__(".extern D_001D4DC8, 8");
__asm__(".extern D_001D4DD0, 8");
__asm__(".extern D_001D4DA0, 4");
extern s32 snd_command_reply[2];
extern u8 snd_sync_send_buffer[];
extern u8 snd_send_buffer_payload[];
extern char snd_external_command_too_large_message[];
extern void mem_copy(void *, void *, s32);
/* Sends one sound server command and waits for its reply, which it returns. Command 0x68 copies
   a 12-byte header and then appends the block it points to; any command queued meanwhile is sent
   afterwards. */
s32 snd_send_command_sync(s32 cmd, s32 len, void *data) {
    s32 i;
    s32 result;

    if (cmd != 0x68) {
        for (i = 0; i < len; i++) snd_sync_send_buffer[i] = ((u8 *)data)[i];
    } else {
        if ((u32)(((s32 *)data)[2] + 0xC) > 0x200) {
            libc_printf(snd_external_command_too_large_message);
            for (;;) ;
        }
        for (i = 0; i < 0xC; i++) snd_sync_send_buffer[i] = ((u8 *)data)[i];
        mem_copy(snd_send_buffer_payload, ((void **)data)[3], ((s32 *)data)[2]);
    }
    while (snd_reply_buffer != 0) {
        snd_Pump();
        flush_cache_syscall(0);
    }
    snd_SetupDmaTransfer(snd_command_reply, 1);
    while (sif_check_stat_rpc(&snd_command_rpc_client) != 0) {
        if (snd_quiet_errors == 0) libc_printf(snd_rpc_busy_message);
        snd_Pump();
        flush_cache_syscall(0);
    }
    if (len != 0) {
        sif_call_rpc(&snd_command_rpc_client, cmd, 1, snd_sync_send_buffer, len, snd_command_reply, 0xC, 0, 0);
    } else {
        sif_call_rpc(&snd_command_rpc_client, cmd, 1, 0, 0, snd_command_reply, 0xC, 0, 0);
    }
    do {} while (snd_ServiceRpcCompletion() == 0);
    result = snd_command_reply[1];
    if (*snd_command_buffers[snd_current_command_buffer] != 0 && snd_flush_hold == 0) snd_FlushCommandRing();
    return result;
}
/* localdecomp:end func_0013C348 */

/* localdecomp:start func_0013C578 */
extern char snd_command_too_large_message[];
extern char snd_wait_continuing_message[];
extern char snd_command_buffer_full_message[];
extern s32 snd_CommitRingEntry(void);
/* Adds a command (number, length, data, reply callback and argument) to the current command
   buffer, waiting while the buffer is full. A command with no data and no callback is sent
   straight away when the link is idle. */
s32 snd_queue_command(s32 cmd, s32 len, void *data, s32 done_callback, long done_arg) {
    s32 entry_size, i, wait_count, was_held, buffer;
    u8 *write_ptr;

    was_held = 0;
    if (snd_flush_hold == 0 && snd_reply_buffer == 0 && len == 0 && done_callback == 0) {
        snd_SetupDmaTransfer(snd_command_reply, 1);
        while (sif_check_stat_rpc(&snd_command_rpc_client) != 0) {
            if (snd_quiet_errors == 0) libc_printf(snd_rpc_busy_message);
            snd_Pump();
            flush_cache_syscall(0);
        }
        return sif_call_rpc(&snd_command_rpc_client, cmd, 1, 0, 0, snd_command_reply, 0xC, 0, 0);
    }
    entry_size = len + 4;
    wait_count = 0;
    if (entry_size % 4) entry_size += 4 - entry_size % 4;
    if (entry_size > 0x200) {
        libc_printf(snd_command_too_large_message);
        for (;;) ;
    }
    while (*snd_command_buffers[snd_current_command_buffer] == 0x100 || snd_command_buffer_free[snd_current_command_buffer] < entry_size) {
        if (snd_flush_hold != 0) {
            snd_flush_hold = 0;
            was_held = 1;
        }
        snd_Pump();
        if (wait_count == 1 && snd_quiet_errors == 0) {
            libc_printf(snd_command_buffer_full_message, snd_current_command_buffer, *snd_command_buffers[snd_current_command_buffer]);
        }
        wait_count++;
    }
    if (wait_count != 0 && snd_quiet_errors == 0) libc_printf(snd_wait_continuing_message, wait_count);
    if (was_held) snd_flush_hold = 1;
    buffer = snd_current_command_buffer;
    write_ptr = (u8 *)snd_command_buffers[buffer] - (snd_command_buffer_free[buffer] - 0x1000);
    *(s16 *)write_ptr = cmd;
    write_ptr += 2;
    *(s16 *)write_ptr = len;
    write_ptr += 2;
    if (cmd != 0x68) {
        for (i = 0; i < len; i++) write_ptr[i] = ((u8 *)data)[i];
    } else {
        for (i = 0; i < 0xC; i++) write_ptr[i] = ((u8 *)data)[i];
        mem_copy(write_ptr + 0xC, ((void **)data)[3], ((s32 *)data)[2]);
    }
    snd_command_buffer_free[snd_current_command_buffer] -= entry_size;
    snd_command_callbacks[snd_current_command_buffer][*snd_command_buffers[snd_current_command_buffer]].done_callback = done_callback;
    snd_command_callbacks[snd_current_command_buffer][*snd_command_buffers[snd_current_command_buffer]].arg = done_arg;
    return snd_CommitRingEntry();
}
/* localdecomp:end func_0013C578 */
