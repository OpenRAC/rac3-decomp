#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_0050DE78.c, which this file was cut from */
typedef struct {
    u8 *data;
    u32 remaining;
} Cursor;

/* declared by functions of L39_0050DFA0.c, which this file was cut from */
extern s32 days_in_month_by_number[];
extern void mem_set_checked(void *, s32, s32);
extern s32 date_record_normalise_to_utc(void *);

/* localdecomp:start func_L39_0050EC58 */
typedef struct {
    u16 year;
    u16 month;
    u16 day;
    u16 hour;
    u16 minute;
    u16 second;
    u32 fraction;
    s16 offset;
    s16 pad;
} DateRecord;

extern s32 generalized_time_parse_fraction(void *, const u8 *, u32, u32 *, u32);

/* generalized_time_parse: Parses a GeneralizedTime string (YYYYMMDDHH, then optional minutes and seconds, an optional fraction after . or , and a zone of Z or +/-HHMM) into a date record, checking each field. The record is validated at the end with `date_record_normalise_to_utc`.
 * Parameters: out the date record, s the text, len its length. Returns 0 or 0x804. */
s32 generalized_time_parse(DateRecord *out, const u8 *text, u32 len)
{
    u32 pos;
    s32 state;
    s32 end;
    s32 rc;

    end = 0;
    ((s32 (*)(void *, s32, s32))mem_set_checked)(out, 0, 0x14);
    rc = 0;
    state = 1;
    if (!((u8)(text[0] - '0') < 10 && (u8)(text[1] - '0') < 10 && (u8)(text[2] - '0') < 10 && (u8)(text[3] - '0') < 10 &&
          (u8)(text[4] - '0') < 10 && (u8)(text[5] - '0') < 10 && (u8)(text[6] - '0') < 10 && (u8)(text[7] - '0') < 10 &&
          (u8)(text[8] - '0') < 10 && (u8)(text[9] - '0') < 10))
        return 0x804;
    out->year = (text[0] - '0') * 1000;
    out->year += (text[1] - '0') * 100;
    out->year += (text[2] - '0') * 10;
    out->year += text[3] - '0';
    out->month = (text[4] - '0') * 10;
    out->month += text[5] - '0';
    out->day = (text[6] - '0') * 10;
    out->day += text[7] - '0';
    out->hour = (text[8] - '0') * 10;
    out->hour += text[9] - '0';
    if (out->year >= 10000 || out->month == 0 || out->month > 12 || out->day == 0 ||
        out->day > ((out->year % 4 == 0 && out->month == 2) ? 29 : (u32)days_in_month_by_number[out->month]) ||
        out->hour >= 24)
        return 0x804;
    pos = 10;
    while (pos < len) {
        if (end) {
            rc = 0x804;
            break;
        }
        switch (text[pos]) {
        case ',':
        case '.':
            pos++;
            rc = generalized_time_parse_fraction(out, text, len, &pos, state);
            if (rc)
                return 0x804;
            state = 3;
            break;
        case 'Z':
            pos++;
            end = 1;
            break;
        case '+':
        case '-':
            pos++;
            if ((u8)(text[pos] - '0') >= 10 || (u8)(text[pos + 1] - '0') >= 10 || (u8)(text[pos + 2] - '0') >= 10 ||
                (u8)(text[pos + 3] - '0') >= 10) {
                rc = 0x804;
                break;
            }
            {
                u32 h = (text[pos] - '0') * 10 + (text[pos + 1] - '0');
                u32 m = (text[pos + 2] - '0') * 10 + (text[pos + 3] - '0');
                if (h < 24 && m < 60) {
                    s32 off;
                    out->offset = m + h * 60;
                    off = out->offset;
                    if (text[pos - 1] == '-')
                        off = -off;
                    out->offset = off;
                    pos += 4;
                    end = 1;
                } else {
                    rc = 0x804;
                }
            }
            break;
        default:
            if ((u8)(text[pos] - '0') >= 10 || (u8)(text[pos + 1] - '0') >= 10) {
                rc = 0x804;
                break;
            }
            switch (state) {
            case 1:
                out->minute = (text[pos] - '0') * 10;
                out->minute += text[pos + 1] - '0';
                if (out->minute >= 60) {
                    rc = 0x804;
                    break;
                }
                pos += 2;
                state = 2;
                break;
            case 2:
                out->second = (text[pos] - '0') * 10;
                out->second += text[pos + 1] - '0';
                if (out->second >= 60) {
                    rc = 0x804;
                    break;
                }
                pos += 2;
                state = 3;
                break;
            default:
                rc = 0x804;
                break;
            }
            break;
        }
        if (rc)
            return rc;
    }
    if (rc)
        return rc;
    return date_record_normalise_to_utc(out);
}
/* localdecomp:end func_L39_0050EC58 */
