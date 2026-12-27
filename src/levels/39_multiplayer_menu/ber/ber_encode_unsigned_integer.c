#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/ber_types.h"

/* declared by functions of L39_0050DE78.c, which this file was cut from */

/* localdecomp:start func_L39_0050DFA0 */
extern s32 cert_list_add_checked(void *, u32, u32, u8 *, u32);
extern u8 ber_zero_byte[];

/*
 * Encodes an unsigned INTEGER from its big endian bytes: leading zeros are dropped, and a zero
 * byte is added in front when the top bit would make it negative (or the value is empty).
 * Parameters: a0 the output, a1 and a2 the type and flag, in the bytes (data, count).
 */
s32 ber_encode_unsigned_integer(void *out, u32 type, u32 flag, const Cursor *value)
{
    Cursor c;
    s32 r;

    c = *value;
    while (c.remaining && *c.data == 0) {
        c.remaining--;
        c.data++;
    }
    if (!c.remaining || (*c.data & 0x80)) {
        r = cert_list_add_checked(out, type | 0x800, flag, ber_zero_byte, 1);
        if (r)
            return r;
    }
    return cert_list_add_checked(out, type, flag, c.data, c.remaining);
}
/* localdecomp:end func_L39_0050DFA0 */

LINKER_REMNANT("asm/levels", func_L39_0050E080);

/* localdecomp:start func_L39_0050E0C8 */
extern s32 days_in_month_from_january[];

/*
 * Formats a time in seconds since 1970 as a 13 byte UTCTime string (YYMMDDHHMMSSZ). The year is
 * found by taking 365 or 366 days off in turn, then the month and day. Years of 2070 or later give
 * 0x804. Parameters: out receives the text, outlen its length (13), t the seconds. Returns 0 or
 * 0x804.
 */
s32 utc_time_from_seconds(u8 *out, s32 *outlen, u32 seconds) {
    s32 year;
    s8 leap;
    u32 cur;
    s32 month;
    s32 *tab;
    u32 mon;
    s32 day;
    s32 hour;
    s32 min;

    year = 70;
    for (;;) {
        cur = (year & 3) ? 31536000 : 31622400;
        if (seconds < cur)
            break;
        seconds -= cur;
        year++;
    }
    if (year >= 170) {
        return 0x804;
    }
    leap = year & 3;
    tab = days_in_month_from_january;
    month = 1;
    for (;;) {
        mon = (leap == 0 && month == 2) ? 29 * 86400 : *tab * 86400;
        if (seconds < mon) {
            break;
        }
        seconds -= mon;
        tab++;
        month++;
    }
    if (year >= 100) {
        year -= 100;
    }
    day = seconds / 86400 + 1;
    seconds -= (day - 1) * 86400;
    hour = seconds / 3600;
    seconds -= hour * 3600;
    min = seconds / 60;
    seconds -= min * 60;
    out[0] = year / 10 + '0';
    out[1] = year % 10 + '0';
    out[2] = month / 10 + '0';
    out[3] = month % 10 + '0';
    out[4] = day / 10 + '0';
    out[5] = day % 10 + '0';
    out[6] = hour / 10 + '0';
    out[7] = hour % 10 + '0';
    out[8] = min / 10 + '0';
    out[9] = min % 10 + '0';
    out[10] = (s32)seconds / 10 + '0';
    out[11] = (s32)seconds % 10 + '0';
    out[12] = 'Z';
    *outlen = 13;
    return 0;
}
/* localdecomp:end func_L39_0050E0C8 */

/* localdecomp:start func_L39_0050E330 */
extern s32 days_in_month_by_number[];

/*
 * Parses a UTCTime string (YYMMDDHHMM[SS] then Z or +/-HHMM) into seconds since 1970, checking
 * every field and applying the zone offset. A bad string gives 0x801. Parameters: out receives the
 * seconds, str the text, len its length.
 */
s32 utc_time_to_seconds(u32 *out, u8 *str, s32 len)
{
    s32 tzMin = 0;
    s32 tzHour = 0;
    s32 year;
    s32 month;
    s32 day;
    s32 hour;
    s32 minute;
    s32 second;
    s32 idx;
    s32 sign;

    if ((u8)(str[0] - '0') >= 10 || (u8)(str[1] - '0') >= 10 || (u8)(str[2] - '0') >= 10 ||
        (u8)(str[3] - '0') >= 10 || (u8)(str[4] - '0') >= 10 || (u8)(str[5] - '0') >= 10 ||
        (u8)(str[6] - '0') >= 10 || (u8)(str[7] - '0') >= 10 || (u8)(str[8] - '0') >= 10 ||
        (u8)(str[9] - '0') >= 10) {
        return 0x801;
    }

    year = str[0] * 10 + str[1] - 528;
    month = str[2] * 10 + str[3] - 528;
    day = str[4] * 10 + str[5] - 528;
    hour = str[6] * 10 + str[7] - 528;
    minute = str[8] * 10 + str[9] - 528;
    if ((u8)(str[10] - '0') < 10) {
        if ((u8)(str[11] - '0') >= 10) return 0x801;
        second = str[10] * 10 + str[11] - 528;
        idx = 12;
    } else {
        second = 0;
        idx = 10;
    }

    if (year < 0 || year >= 100 || month <= 0 || month >= 13 || day <= 0 ||
        day > (((year & 3) != 0 || month != 2) ? days_in_month_by_number[month] : 29) ||
        hour < 0 || hour >= 24 || minute < 0 || minute >= 60 || second < 0 || second >= 60) {
        return 0x801;
    }

    sign = (s8)str[idx++];
    if (sign == '+' || sign == '-') {
        if ((u8)(str[idx] - '0') >= 10 || (u8)(str[idx + 1] - '0') >= 10 ||
            (u8)(str[idx + 2] - '0') >= 10 || (u8)(str[idx + 3] - '0') >= 10) {
            return 0x801;
        }
        tzHour = (str[idx++] - '0') * 10;
        tzHour = tzHour + (str[idx++] - '0');
        tzMin = (str[idx++] - '0') * 10;
        tzMin = tzMin + (str[idx++] - '0');
        if (tzHour < 0 || tzHour >= 24 || tzMin < 0 || tzMin >= 60) return 0x801;
    } else if (sign != 'Z') {
        return 0x801;
    }
    if (idx != len) return 0x801;

    if (sign == '+') {
        hour -= tzHour;
        minute -= tzMin;
    } else if (sign == '-') {
        hour += tzHour;
        minute += tzMin;
    }
    if (year < 70) year += 100;
    if (minute < 0) {
        minute += 60;
        hour--;
    } else if (minute >= 60) {
        minute -= 60;
        hour++;
    }
    if (hour < 0) {
        hour += 24;
        day--;
        if (day <= 0) {
            month--;
            if (month <= 0) {
                month += 12;
                year--;
            }
            day += (((year & 3) != 0 || month != 2) ? days_in_month_by_number[month] : 29);
        }
    } else if (hour >= 24) {
        hour -= 24;
        day++;
        if (day > (((year & 3) != 0 || month != 2) ? days_in_month_by_number[month] : 29)) {
            day -= (((year & 3) != 0 || month != 2) ? days_in_month_by_number[month] : 29);
            month++;
            if (month >= 13) {
                year++;
                month -= 12;
                if (year >= 170) return 0x801;
            }
        }
    }

    *out = (u32)second + minute * 60 + hour * 3600 + (day - 1) * 86400;
    for (; month >= 2; month--) {
        *out += (((year & 3) != 0 || month - 1 != 2) ? days_in_month_by_number[month - 1] : 29) * 86400;
    }
    while (year > 70) {
        *out += (((year - 1) & 3) != 0 ? 365 : 366) * 86400;
        year--;
    }
    return 0;
}
/* localdecomp:end func_L39_0050E330 */

/* localdecomp:start func_L39_0050E948 */
extern void mem_set_checked(void *, s32, s32);
extern s32 date_record_normalise_to_utc(void *);

typedef struct {
    u16 year;
    u16 month;
    u16 day;
    u16 hour;
    u16 minute;
    u16 second;
    u32 micro;
    s16 zone;
} DateRecord;

/*
 * Formats a date record as a GeneralizedTime string (YYYYMMDDHHMMSS, an optional fraction of up to
 * six digits with trailing zeros removed, then Z) after validating it with
 * `date_record_normalise_to_utc`. Parameters: out the 26 byte buffer, outLen receives the length,
 * in the date record. Returns 0 or the validation error.
 */
s32 generalized_time_format(struct GeneralizedTimeFormatRecord *out, s32 *outLen, DateRecord *in)
{
    s32 status;
    s32 len;

    mem_set_checked(out, 0, 26);
    status = date_record_normalise_to_utc(in);
    if (status != 0) return status;

    out->unk_00 = in->year / 1000 + '0';
    out->unk_01 = in->year % 1000 / 100 + '0';
    out->unk_02 = in->year % 100 / 10 + '0';
    out->unk_03 = in->year % 10 + '0';
    out->unk_04 = in->month / 10 + '0';
    out->unk_05 = in->month % 10 + '0';
    out->unk_06 = in->day / 10 + '0';
    out->unk_07 = in->day % 10 + '0';
    out->unk_08 = in->hour / 10 + '0';
    out->unk_09 = in->hour % 10 + '0';
    out->unk_0A = in->minute / 10 + '0';
    out->unk_0B = in->minute % 10 + '0';
    out->unk_0C = in->second / 10 + '0';
    out->unk_0D = in->second % 10 + '0';
    len = 14;
    if (in->micro != 0) {
        out->unk_0E = '.';
        out->unk_0F = in->micro / 100000 + '0';
        out->unk_10 = in->micro % 100000 / 10000 + '0';
        out->unk_11 = in->micro % 10000 / 1000 + '0';
        out->unk_12 = in->micro % 1000 / 100 + '0';
        out->unk_13 = in->micro % 100 / 10 + '0';
        out->unk_14 = in->micro % 10 + '0';
        len = 21;
        while (((u8 *)out)[len - 1] == '0') {
            len--;
        }
    }
    ((u8 *)out)[len++] = 'Z';
    *outLen = len;
    return 0;
}
/* localdecomp:end func_L39_0050E948 */
