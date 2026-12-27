#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/decode_bcd_time_fields.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"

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

/* localdecomp:start func_0013AA40 */
typedef struct {
    u8 unk_00;
    u8 second;
    u8 minute;
    u8 hour;
    u8 unk_04;
    u8 day;
    u8 month;
    u8 year;
} ScfBcdClock;
/* Converts the second, minute, hour, day, month and year of a real-time clock reading from
   binary-coded decimal to binary, in place. */
void decode_bcd_time_fields(ScfBcdClock *time) {
    time->year = scf_bcd_to_bin(time->year);
    time->month = scf_bcd_to_bin(time->month);
    time->day = scf_bcd_to_bin(time->day);
    time->hour = scf_bcd_to_bin(time->hour);
    time->minute = scf_bcd_to_bin(time->minute);
    time->second = scf_bcd_to_bin(time->second);
}
/* localdecomp:end func_0013AA40 */

/* localdecomp:start func_0013AAA8 */
/* Converts the second, minute, hour, day, month and year (bytes 1-3 and 5-7) of a clock time
   from binary to binary-coded decimal, in place. */
void encode_bcd_time_fields(u8 *time) {
    time[7] = scf_bin_to_bcd(time[7]);
    time[6] = scf_bin_to_bcd(time[6]);
    time[5] = scf_bin_to_bcd(time[5]);
    time[3] = scf_bin_to_bcd(time[3]);
    time[2] = scf_bin_to_bcd(time[2]);
    time[1] = scf_bin_to_bcd(time[1]);
}
/* localdecomp:end func_0013AAA8 */

/* localdecomp:start func_0013AB10 */
typedef struct {
    s8 days[12];
} ScfMonthDays;

extern ScfMonthDays scf_month_days;

/* Advances a binary clock time by one day, carrying into the month and the two-digit year (99
   wraps to 0). Every fourth year is a leap year. */
void scf_add_day(u8 *time)
{
    ScfMonthDays month_days;
    s32 year;

    year = time[7];
    month_days = scf_month_days;
    /* Bytes 5, 6 and 7 are the day, month and year. */
    time[5]++;
    if ((year & 3) == 0) {
        month_days.days[1] = 29;
    }
    if (month_days.days[time[6] - 1] < time[5]) {
        time[5] = 1;
        time[6]++;
        if (time[6] == 13) {
            if (time[7] == 99) {
                time[7] = 0;
            } else {
                time[7]++;
            }
            time[6] = 1;
        }
    }
}
/* localdecomp:end func_0013AB10 */
