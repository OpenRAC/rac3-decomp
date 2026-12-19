#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00152028(char *dst, u32 address);
extern u32 func_00151FA8(const char *text);
extern void func_00152028(char *dst, u32 addr);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00151FA8 */
u32 func_00151FA8(const char *text) {
    u32 address = 0;
    u32 value = 0;
    char ch;

    if (text) {
        while ((ch = *text++)) {
            if (ch == '.') {
                address = (address >> 8) + (value << 24);
                value = 0;
            } else if ((u8)(ch - '0') < 10) {
                /* Accumulate a decimal digit by doubling, then multiplying by five. */
                value += value;
                value += value << 2;
                value += (ch - '0');
            }
        }
        address = (address >> 8) + (value << 24);
    }
    return address;
}
/* localdecomp:end func_00151FA8 */

/* localdecomp:start func_00152028 */
void func_00152028(char *dst, u32 address) {
    u32 i;
    u32 value;

    if (!dst) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (i) {
            *dst++ = '.';
        }
        value = address & 255;
        address >>= 8;
        if (value >= 100) {
            *dst++ = '0' + value / 100;
            value %= 100;
        } else if (value < 10) {
            goto ones;
        }
        *dst++ = '0' + value / 10;
        value %= 10;
ones:
        *dst++ = '0' + value;
    }
    *dst = 0;
}
/* localdecomp:end func_00152028 */
TEXT_FILL(1);
