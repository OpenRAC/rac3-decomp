#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_0050DE78.c, which this file was cut from */
typedef struct {
    u8 *data;
    u32 remaining;
} Cursor;

/* declared by functions of L39_0050DFA0.c, which this file was cut from */
extern s32 days_in_month_by_number[];
extern s32 date_record_normalise_to_utc(void *);

/* localdecomp:start func_L39_0050F1C0 */
typedef struct {
    u16 year;
    u16 month;
    u16 day;
    u16 hour;
    u16 minute;
    u8 pad[6];
    s16 extra;
} DateRecordUtcView;

extern s32 days_in_month_by_number[];

/* date_record_normalise_to_utc: Applies the zone offset of a date record (in minutes, at +0x12) to its fields so the record is in UTC: minutes and hours are carried into the day, month and year using the month length table `days_in_month_by_number` (29 days for a leap February). A year of 10000 or more gives 0x804. The offset is cleared afterwards. A record with no offset is left alone.
 * Parameter arg is the date record. Returns 0 or 0x804. */
s32 date_record_normalise_to_utc(void *date)
{
    DateRecordUtcView *s = date;
    s32 year;
    s32 month;
    s32 day;
    s32 hour;
    s32 minute;
    s32 t;

    t = s->extra;
    if (t == 0)
        return 0;
    year = s->year;
    month = s->month;
    day = s->day;
    hour = s->hour;
    minute = s->minute;
    minute -= t % 60;
    hour -= t / 60;
    if (minute < 0) {
        minute += 60;
        hour -= 1;
    } else if (minute >= 60) {
        minute -= 60;
        hour += 1;
    }
    if (hour < 0) {
        hour += 24;
        day -= 1;
        if (day <= 0) {
            month -= 1;
            if (month <= 0) {
                month += 12;
                year -= 1;
            }
            if ((year & 3) == 0 && month == 2) {
                day += 29;
            } else {
                day += days_in_month_by_number[month];
            }
        }
    } else if (hour >= 24) {
        hour -= 24;
        day += 1;
        if (day > ((year & 3) == 0 && month == 2 ? 29 : days_in_month_by_number[month])) {
            day -= ((year & 3) == 0 && month == 2 ? 29 : days_in_month_by_number[month]);
            month += 1;
            if (month >= 13) {
                month -= 12;
                year += 1;
                if (year >= 10000) {
                    return 0x804;
                }
            }
        }
    }
    s->year = year;
    s->month = month;
    s->day = day;
    s->hour = hour;
    s->minute = minute;
    s->extra = 0;
    return 0;
}
/* localdecomp:end func_L39_0050F1C0 */

/* localdecomp:start func_L39_0050F358 */
typedef struct DateRecordFractionView {
    char pad0[8];
    u16 f8;
    u16 fA;
    s32 fC;
} DateRecordFractionView;

/* generalized_time_parse_fraction: Parses the digits after the point of a GeneralizedTime into the date record: the fraction is scaled to six digits, then stored as fractional hours (converted to minutes and seconds), fractional minutes (converted to seconds) or microseconds, depending on mode (1, 2 or 3). More than six digits or a stray character gives 0x804.
 * Parameters: out the date record, str the text, len its length, pos the in/out read index, mode which field the fraction belongs to. */
s32 generalized_time_parse_fraction(DateRecordFractionView *out, u8 *text, u32 len, u32 *pos, u32 field) {
    u32 i;
    u32 start;
    u32 val;
    s32 ret;
    u32 n;

    i = *pos;
    val = 0;
    start = i;
    ret = 0;

    if (i < len) {
        do {
            if ((u8)(text[i] - '0') < 10) {
                val = val * 10 + (text[i] - '0');
            } else {
                if (text[i] == '+' || text[i] == '-' || text[i] == 'Z') {
                    break;
                }
                return 0x804;
            }
            i++;
        } while (i < len);
    }
    n = i - start;
    if (n >= 7) {
        return 0x804;
    }
    if (n < 6) {
        do {
            val *= 10;
            n++;
        } while (n < 6);
    }
    *pos = i;
    switch (field) {
    case 1:
        val = (s32)((u64)(val % 1000000) * 3600);
        out->f8 = val / 60;
        out->fA = val % 60;
        break;
    case 2:
        val = (s32)((u64)(val % 1000000) * 60);
        out->fA = val / 60;
        out->fC = val % 60;
        break;
    case 3:
        out->fC = val;
        break;
    default:
        ret = 0x804;
        break;
    }
    return ret;
}
/* localdecomp:end func_L39_0050F358 */
