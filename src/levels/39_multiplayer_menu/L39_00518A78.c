#include "common.h"

/* localdecomp:start func_L39_00518A78 */
/*
 * strtoul_r: Parses an unsigned number from the string nptr in the given base (0 means detect:
 * 0x for hex, 0 for octal, else decimal), as newlib's _strtoul_r does. Skips white space and
 * takes a sign. Stores the first unparsed character in *endptr when endptr is not 0. On
 * overflow it returns 0xFFFFFFFF and stores 0x22 (ERANGE) in *err. Its caller is inet_aton
 * (func_L39_00518C30).
 */
/* newlib-style _strtoul_r (args: nptr, endptr, base, errno ptr) */
u32 func_L39_00518A78(const char *nptr, char **endptr, s32 base, s32 *err) {
    const char *cur = nptr;
    u32 accum;
    u8 ch;
    u32 cutoff_value;
    s32 negative = 0, digits_state, cutoff_digit;

    do {
        ch = (u8)*cur++;
    } while ((u32)(ch - 9) < 5 || ch == ' ');
    if (ch == '-') {
        negative = 1;
        ch = (u8)*cur++;
    } else if (ch == '+') {
        ch = (u8)*cur++;
    }
    if ((base == 0 || base == 16) && ch == '0' && (*cur == 'x' || *cur == 'X')) {
        ch = (u8)cur[1];
        cur += 2;
        base = 16;
    }
    if (base == 0)
        base = ch == '0' ? 8 : 10;
    cutoff_value = (u32)0xFFFFFFFF / (u32)base;
    cutoff_digit = (u32)0xFFFFFFFF % (u32)base;
    for (accum = 0, digits_state = 0; (s8)ch >= 0; ch = *cur++) {
        if ((u8)(ch - '0') < 10)
            ch -= '0';
        else if ((u8)(ch - 'A') < 26 || (u8)(ch - 'a') < 26)
            ch -= (u8)(ch - 'A') < 26 ? 'A' - 10 : 'a' - 10;
        else
            break;
        if (ch >= base)
            break;
        if (digits_state < 0 || accum > cutoff_value || (accum == cutoff_value && ch > cutoff_digit))
            digits_state = -1;
        else {
            digits_state = 1;
            accum *= base;
            accum += ch;
        }
    }
    if (digits_state < 0) {
        accum = 0xFFFFFFFF;
        *err = 0x22;
    } else if (negative)
        accum = -accum;
    if (endptr != 0)
        *endptr = (char *)(digits_state ? cur - 1 : nptr);
    return accum;
}
/* localdecomp:end func_L39_00518A78 */
