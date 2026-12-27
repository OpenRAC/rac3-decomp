#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_scf_get_local_time_from_rtc.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"
#include "structs/sound_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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

/* localdecomp:start func_0013AD58 */
extern void scf_adjust_clock_minutes(void *, s32);
/* Converts a clock reading in Japan time (UTC+9), as the real-time clock keeps it, into local
   time using the console's time zone and summer time settings. */
void sce_scf_get_local_time_from_rtc(void *time) {
    s32 time_zone = sce_scf_get_time_zone();
    s32 summer_time = sce_scf_get_summer_time();
    scf_adjust_clock_minutes(time, time_zone - 0x21C + summer_time * 0x3C);
}
/* localdecomp:end func_0013AD58 */
TEXT_PADDING(2);
