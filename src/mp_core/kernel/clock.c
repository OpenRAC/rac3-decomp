#include "common.h"
#include "structs/mp_kernel_clock.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start clock_pack_bcd */
/* from rac4-decomp's func_00155730 */
/* clock_pack_bcd: Convert the low byte of value to packed decimal. Return the low eight bits. */
s32 clock_pack_bcd(u32 value) {
    u32 decimal = value & 0xFF;
    return (decimal / 10 * 6 + decimal) & 0xFF;
}
/* localdecomp:end clock_pack_bcd */

/* localdecomp:start clock_unpack_bcd */
/* clock_unpack_bcd: Return the integer represented by packed decimal byte packed. Subtract six
 * for each unit in the high nibble. */
u8 clock_unpack_bcd(u8 packed) {
    u32 tens = packed >> 4;
    u8 correction = (u8)(tens * 6);
    return packed - correction;
}
/* localdecomp:end clock_unpack_bcd */

/* localdecomp:start clock_decode_reading */
typedef struct {
    u8 status;
    u8 second;
    u8 minute;
    u8 hour;
    u8 reserved;
    u8 day;
    u8 month;
    u8 year;
} ConsoleClock;
/* clock_decode_reading: Convert the date and time fields in clock from packed decimal to integers
 * in place. */
void clock_decode_reading(ConsoleClock *clock) {
    clock->year = clock_unpack_bcd(clock->year);
    clock->month = clock_unpack_bcd(clock->month);
    clock->day = clock_unpack_bcd(clock->day);
    clock->hour = clock_unpack_bcd(clock->hour);
    clock->minute = clock_unpack_bcd(clock->minute);
    clock->second = clock_unpack_bcd(clock->second);
}
/* localdecomp:end clock_decode_reading */

/* localdecomp:start clock_encode_reading */
/* clock_encode_reading: Convert the six date and time fields in clock back to packed decimal for
 * the caller. */
void clock_encode_reading(u8 *clock) {
    clock[7] = clock_pack_bcd(clock[7]);
    clock[6] = clock_pack_bcd(clock[6]);
    clock[5] = clock_pack_bcd(clock[5]);
    clock[3] = clock_pack_bcd(clock[3]);
    clock[2] = clock_pack_bcd(clock[2]);
    clock[1] = clock_pack_bcd(clock[1]);
}
/* localdecomp:end clock_encode_reading */

/* localdecomp:start clock_next_day */

extern MonthLengths clock_month_lengths;

/* clock_next_day: Advance clock one day. Allow February 29 every fourth year and wrap year 99 to
 * 00. */
void clock_next_day(u8 *clock)
{
    MonthLengths days;
    s32 year;

    year = clock[7];
    days = clock_month_lengths;
    clock[5]++;
    if ((year & 3) == 0) {
        days.days[1] = 29;
    }
    if (days.days[clock[6] - 1] < clock[5]) {
        clock[5] = 1;
        clock[6]++;
        if (clock[6] == 13) {
            if (clock[7] == 99) {
                clock[7] = 0;
            } else {
                clock[7]++;
            }
            clock[6] = 1;
        }
    }
}
/* localdecomp:end clock_next_day */

/* localdecomp:start clock_previous_day */
extern MonthLengths clock_month_lengths;
/* clock_previous_day: Move clock back one day. Borrow the last day of the preceding month and
 * wrap year 00 to 99. */
void clock_previous_day(u8 *clock)
{
    MonthLengths days;
    s32 year;

    year = clock[7];
    days = clock_month_lengths;
    clock[5]--;
    if ((year & 3) == 0) {
        days.days[1] = 29;
    }
    if (clock[5] == 0) {
        clock[6]--;
        if (clock[6] == 0) {
            if (clock[7] == 0) {
                clock[7] = 99;
            } else {
                clock[7]--;
            }
            clock[6] = 12;
        }
        clock[5] = days.days[clock[6] - 1];
    }
}
/* localdecomp:end clock_previous_day */

/* localdecomp:start clock_next_hour */
extern void clock_next_day(u8 *t);

/* clock_next_hour: Advance clock one hour and carry midnight into the date. */
void clock_next_hour(u8 *clock)
{
    clock[3]++;
    if (clock[3] == 24) {
        clock[3] = 0;
        clock_next_day(clock);
    }
}
/* localdecomp:end clock_next_hour */

/* localdecomp:start clock_previous_hour */
/* clock_previous_hour: Subtract an hour from clock and borrow from the date at midnight. */
void clock_previous_hour(u8 *clock) {
    if (clock[3] == 0) {
        clock[3] = 0x17;
        clock_previous_day(clock);
    } else {
        clock[3]--;
    }
}
/* localdecomp:end clock_previous_hour */

/* localdecomp:start clock_adjust_minutes */
extern void clock_decode_reading(ConsoleClock *);
extern void clock_encode_reading(u8 *p);
extern void clock_next_hour(u8 *p);
extern void clock_previous_hour(u8 *p);
/* clock_adjust_minutes: Add a signed minute offset to packed clock in place. Normalize hours and
 * dates before repacking. */
void clock_adjust_minutes(u8 *clock, s32 offset) {
    s32 minutes;
    clock_decode_reading(clock);
    minutes = clock[2] + offset;
    if (minutes >= 0) {
        if (minutes >= 60) {
            do {
                minutes -= 60;
                clock_next_hour(clock);
            } while (minutes >= 60);
        }
    } else {
        do {
            minutes += 60;
            clock_previous_hour(clock);
        } while (minutes < 0);
    }
    clock[2] = minutes;
    clock_encode_reading(clock);
}
/* localdecomp:end clock_adjust_minutes */

/* localdecomp:start clock_to_local_time */
extern void clock_adjust_minutes(u8 *, s32);
/* clock_to_local_time: Adjust the packed console clock to local time using the time zone and
 * daylight saving settings. */
void clock_to_local_time(void *clock) {
    s32 zoneMinutes = console_get_timezone_minutes();
    s32 daylight = console_has_daylight_saving();
    /* The hardware clock runs 540 minutes ahead of UTC. Daylight saving adds 60 minutes. */
    clock_adjust_minutes(clock, zoneMinutes - 0x21C + daylight * 0x3C);
}
/* localdecomp:end clock_to_local_time */
