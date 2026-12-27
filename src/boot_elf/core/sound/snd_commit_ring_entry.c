#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sound/snd_commit_ring_entry.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"
#include "structs/sound_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 snd_CommitRingEntry(void);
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
extern u8 *snd_batch_reply_buffers[2];
extern s32 snd_load_pending;
extern SndRpcClientView snd_command_rpc_client;
extern void libc_printf();
extern s32 snd_send_command_sync(s32, s32, void *);
extern s32 snd_current_command_buffer;
extern void snd_FlushCommandRing(void);
extern s32 snd_CheckLoadInProgress(s32);
extern s32 sif_check_stat_rpc(void *);
extern char snd_rpc_busy_message[];
extern s32 sif_call_rpc();
extern s32 snd_Pump(void);
extern s32 sif_check_stat_rpc();
extern s32 snd_queue_command(s32, s32, void *, s32, long);

/* localdecomp:start func_0013C8D0 */
/* Counts the command just written into the current buffer and services the sound server link. */
s32 snd_CommitRingEntry(void) {
    s32 *count = snd_command_buffers[snd_current_command_buffer];
    *count = *count + 1;
    return snd_Pump();
}
/* localdecomp:end func_0013C8D0 */

/* localdecomp:start func_0013C908 */
__asm__(".extern D_1D4900, 16");
/* Sends the current command buffer to the sound server (request 0x4D), then switches to the
   other buffer and empties it. */
void snd_FlushCommandRing(void) {
    extern void snd_SetupDmaTransfer(void *, s32, void *);
    extern s32 sif_check_stat_rpc(void *);
    extern void libc_printf();
    extern void flush_cache_syscall(s32);
    extern s32 sif_call_rpc();
    snd_SetupDmaTransfer(snd_batch_reply_buffers[snd_current_command_buffer], *snd_command_buffers[snd_current_command_buffer], snd_command_buffers[snd_current_command_buffer]);
    while (sif_check_stat_rpc(&snd_command_rpc_client)) {
        if (snd_quiet_errors == 0)
            libc_printf(snd_rpc_busy_message);
        flush_cache_syscall(0);
    }
    sif_call_rpc(&snd_command_rpc_client, 0x4D, 1, snd_command_buffers[snd_current_command_buffer], 0x1000-snd_command_buffer_free[snd_current_command_buffer], snd_batch_reply_buffers[snd_current_command_buffer], (*snd_command_buffers[snd_current_command_buffer] << 2)+8, 0, 0);
    {
        int next = (snd_current_command_buffer ^ 1) != 0;
        snd_current_command_buffer = next;
        *snd_command_buffers[next] = 0;
        snd_command_buffer_free[next] = 0xFFC;
    }
}
/* localdecomp:end func_0013C908 */

/* localdecomp:start func_0013CA20 */
/* Empty function. */
void func_0013CA20(void) {
}
/* localdecomp:end func_0013CA20 */

/* localdecomp:start func_0013CA28 */
/* Empty function. */
void func_0013CA28(void) {
}
/* localdecomp:end func_0013CA28 */

/* localdecomp:start func_0013CA30 */
extern s32 snd_streaming_active;
/* Sends command 0x2A with four words and stores the reply in `snd_streaming_active`, which makes the disc
   functions go through the sound server; probably this hands disc streaming to it. Returns the
   reply, or 0 if it is already set. */
s32 snd_init_streaming(s32 a, s32 b, s32 c, s32 d) {
    s32 data[4];
    if (snd_streaming_active == 1) return 0;
    if (snd_load_pending != 0) {
        while (snd_Pump() != 0);
    }
    snd_CheckLoadInProgress(0);
    data[0] = a;
    data[1] = b;
    data[2] = c;
    data[3] = d;
    return snd_streaming_active = snd_send_command_sync(0x2A, 0x10, data);
}
/* localdecomp:end func_0013CA30 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013CAD8);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013CAE0);

/* localdecomp:start func_0013CAE8 */
/* Queues sound server command 0x34 with no data. Returns the result of queuing it. */
s32 snd_queue_command_34(void) {
    return snd_queue_command(0x34, 0, 0, 0, 0);
}
/* localdecomp:end func_0013CAE8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013CB18);
