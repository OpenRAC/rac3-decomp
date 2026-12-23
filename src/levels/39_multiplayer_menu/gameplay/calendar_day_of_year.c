#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");
extern s32 calendar_day_of_year(s32, s32, s32);

/* localdecomp:start func_L39_004ECAD8 */
extern const u16 calendar_month_offsets[][13];

/* calendar_day_of_year: Return the one-based day of year for the zero-based month and supplied
 * day, accounting for leap years. */
s32 calendar_day_of_year(s32 year, s32 month, s32 day) {
    return calendar_month_offsets[(year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))][month] + day;
}
/* localdecomp:end func_L39_004ECAD8 */

/* localdecomp:start func_L39_004ECB48 */
/* from glibc's mktime.c __mktime_internal (timegm part: probe against a 1970 tm) */
extern const u16 calendar_month_offsets[][13];

typedef struct {
    s32 tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_yday, tm_isdst;
} CalendarTime;

extern long calendar_seconds_difference(s32, s32, s32, s32, s32, void *);

/* calendar_epoch_seconds: Normalize the month and clamp seconds in the supplied calendar. Return
 * seconds relative to January 1, 1970. */
long calendar_epoch_seconds(s32 *calendar) {
    CalendarTime *input = (CalendarTime *)calendar;
    CalendarTime epoch;
    long elapsed;
    s32 sec = input->tm_sec;
    s32 min = input->tm_min;
    s32 hour = input->tm_hour;
    s32 mday = input->tm_mday;
    s32 mon = input->tm_mon;
    s32 year_requested = input->tm_year;
    s32 mon_remainder = mon % 12;
    s32 negative_mon_remainder = mon_remainder < 0;
    s32 mon_years = mon / 12 - negative_mon_remainder;
    s32 year = year_requested + mon_years;
    s32 yday = ((calendar_month_offsets[((year + 1900) % 4 == 0 && ((year + 1900) % 100 != 0 || (year + 1900) % 400 == 0))]
                [mon_remainder + 12 * negative_mon_remainder]) + mday - 1);

    if (sec < 0)
        sec = 0;
    if (59 < sec)
        sec = 59;

    epoch.tm_year = 70;
    epoch.tm_yday = epoch.tm_hour = epoch.tm_min = epoch.tm_sec = 0;
    elapsed = calendar_seconds_difference(year, yday, hour, min, sec, &epoch);
    return elapsed;
}
/* localdecomp:end func_L39_004ECB48 */

/* localdecomp:start func_L39_004ECC60 */
/* from glibc's mktime.c ydhms_tm_diff */
typedef struct {
    s32 sec, min, hour, mday, mon, year, yday;
} CalendarReferenceTime;

/* calendar_seconds_difference: Return the difference in seconds between year, yday, hour, min,
 * sec and base, including leap days. Return 1 if base is null. */
long calendar_seconds_difference(s32 year, s32 yday, s32 hour, s32 min, s32 sec, void *base) {
    CalendarReferenceTime *reference = base;

    if (!reference) {
        return 1;
    } else {
        s32 target_quads = (year >> 2) + (1900 >> 2) - !(year & 3);
        s32 base_quads = (reference->year >> 2) + (1900 >> 2) - !(reference->year & 3);
        s32 target_centuries = target_quads / 25 - (target_quads % 25 < 0);
        s32 base_centuries = base_quads / 25 - (base_quads % 25 < 0);
        s32 target_cycles = target_centuries >> 2;
        s32 base_cycles = base_centuries >> 2;
        s32 intervening_leap_days = (target_quads - base_quads) - (target_centuries - base_centuries) + (target_cycles - base_cycles);
        long years = year - (long)reference->year;
        long days = 365 * years + intervening_leap_days + (yday - reference->yday);
        return 60 * (60 * (24 * days + (hour - reference->hour)) + (min - reference->min)) + (sec - reference->sec);
    }
}
/* localdecomp:end func_L39_004ECC60 */

/* localdecomp:start func_L39_004ECD80 */
extern u8 des_odd_parity_table[];

/* des_check_key_parity: Return 1 if all eight bytes of key have the required odd parity,
 * otherwise zero. */
s32 des_check_key_parity(u8 *key) {
    u32 i;
    for (i = 0; i < 8; i++) {
        if (key[i] != des_odd_parity_table[key[i]]) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004ECD80 */

/* localdecomp:start func_L39_004ECDC8 */
extern s32 mp_memcmp(void *, void *, s32);
extern u8 des_weak_keys[];

/* OpenSSL's des_is_weak_key: memcmp against the 16 weak keys */
/* des_is_weak_key: Return 1 if key matches one of the 16 listed weak or semi-weak DES keys,
 * otherwise zero. */
s32 des_is_weak_key(void *key) {
    s32 i;
    u8 *entry = des_weak_keys;
    for (i = 0; i < 16; i++, entry += 8) {
        if (mp_memcmp(entry, key, 8) == 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004ECDC8 */
