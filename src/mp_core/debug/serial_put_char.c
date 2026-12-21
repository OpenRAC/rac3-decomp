#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start serial_put_char */
extern s32 serial_write_byte(s32);
/* serial_put_char: Send character through the serial port, adding a carriage return before a
 * newline. */
void serial_put_char(s32 character) {
    if (character == '\n') {
        serial_write_byte('\r');
        serial_write_byte('\n');
    } else {
        serial_write_byte(character);
    }
}
/* localdecomp:end serial_put_char */

/* localdecomp:start debug_round_mantissa */
/* debug_round_mantissa: Convert the raw double bits of a scaled positive mantissa to integer
 * digits. Return zero for small exponents and 9999 for an oversized exponent. */
int debug_round_mantissa(long rawBits) {
    unsigned long significand = rawBits;
    long exponent = (long)((significand << 1) >> 53);
    exponent -= 1075;
    if (exponent < -53) return 0;
    if (exponent >= 13) return 9999;
    significand = (significand << 12) >> 12;
    significand |= 1UL << 52;
    if (exponent < 0) {
        exponent = -exponent;
        significand >>= (int)(exponent - 2);
        if ((significand & 3) == 3) significand = (significand >> 2) + 1;
        else significand >>= 2;
    } else {
        significand <<= (int)exponent;
    }
    { int result = significand; return result; }
}
/* localdecomp:end debug_round_mantissa */

/* localdecomp:start debug_format_float */
typedef s32 (*Out_127BC0)(s32, s32 *, s32);
extern double D_001B40F8;
extern double D_001B4100;
extern double D_001B4108;
extern char mp_debug_mantissa_format[];
extern char mp_debug_positive_exponent_format[];
extern char mp_debug_negative_exponent_format[];
extern s32 debug_round_mantissa(long);
extern s32 debug_format_part(Out_127BC0, s32, s32 *, char *, ...);

/* debug_format_float: Normalize a nonzero value and print its sign, six scaled digits and
 * decimal exponent through emit with cookie. Update remaining and return the output count. */
s32 debug_format_float(Out_127BC0 emit, s32 cookie, s32 *remaining, double value) {
    s32 exponent = 0;
    s32 count = 0;
    s32 digits;

    if (*remaining == 0) {
        return 0;
    }
    if (value < 0.0) {
        value = 0.0 - value;
        emit(cookie, remaining, '-');
        *remaining -= 1;
        count = 1;
    }
    if (value < 0.1) {
        while (value < 0.1) {
            value *= 10.0;
            exponent--;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            exponent++;
        }
    }
    digits = debug_round_mantissa((unsigned long)(value * 1000000.0));
    count += debug_format_part(emit, cookie, remaining, mp_debug_mantissa_format, digits);
    if (exponent >= 0) {
        count += debug_format_part(emit, cookie, remaining, mp_debug_positive_exponent_format, exponent);
    } else {
        count += debug_format_part(emit, cookie, remaining, mp_debug_negative_exponent_format, exponent);
    }
    return count;
}
/* localdecomp:end debug_format_float */
