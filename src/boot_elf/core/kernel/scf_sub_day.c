#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/scf_sub_day.h"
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
extern SndCommitRingEntryScfMonthDays scf_month_days;

/* localdecomp:start func_0013ABC8 */
/* Moves a binary clock time back by one day, borrowing from the month and the two-digit year (0
   wraps to 99). Every fourth year is a leap year. */
void scf_sub_day(u8 *time)
{
    SndCommitRingEntryScfMonthDays month_days;
    s32 year;

    year = time[7];
    month_days = scf_month_days;
    /* Bytes 5, 6 and 7 are the day, month and year. */
    time[5]--;
    if ((year & 3) == 0) {
        month_days.d[1] = 29;
    }
    if (time[5] == 0) {
        time[6]--;
        if (time[6] == 0) {
            if (time[7] == 0) {
                time[7] = 99;
            } else {
                time[7]--;
            }
            time[6] = 12;
        }
        time[5] = month_days.d[time[6] - 1];
    }
}
/* localdecomp:end func_0013ABC8 */

/* localdecomp:start func_0013AC70 */
extern void scf_add_day(u8 *t);

/* Advances a binary clock time by one hour, moving to the next day after 23. */
void scf_add_hour(u8 *time)
{
    time[3]++;
    if (time[3] == 24) {
        time[3] = 0;
        scf_add_day(time);
    }
}
/* localdecomp:end func_0013AC70 */

/* localdecomp:start func_0013ACA0 */
/* Moves a binary clock time back by one hour, going to the previous day from 0. */
void scf_sub_hour(u8 *time) {
    if (time[3] == 0) {
        time[3] = 0x17;
        scf_sub_day(time);
    } else {
        time[3]--;
    }
}
/* localdecomp:end func_0013ACA0 */

/* localdecomp:start func_0013ACC8 */
extern void decode_bcd_time_fields(u8 *p);
extern void encode_bcd_time_fields(u8 *p);
extern void scf_add_hour(u8 *p);
extern void scf_sub_hour(u8 *p);
/* Adds a signed number of minutes to a binary-coded decimal clock time, carrying into hours and
   days. */
void scf_adjust_clock_minutes(u8 *time, s32 minutes) {
    s32 minute;
    decode_bcd_time_fields(time);
    minute = time[2] + minutes;
    if (minute >= 0) {
        if (minute >= 60) {
            do {
                minute -= 60;
                scf_add_hour(time);
            } while (minute >= 60);
        }
    } else {
        do {
            minute += 60;
            scf_sub_hour(time);
        } while (minute < 0);
    }
    time[2] = minute;
    encode_bcd_time_fields(time);
}
/* localdecomp:end func_0013ACC8 */
