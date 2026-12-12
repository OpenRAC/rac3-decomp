#include "common.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void func_L39_004EACC8_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void func_L39_004EACD8_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void func_L39_004EACE8_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EC830 */
extern s32 func_11D2EC(void *, void *, s32);

s32 func_L39_004EC830(u8 *a, u8 *b) {
    if (*(s32 *)a != *(s32 *)b || *(s32 *)(a + 0x44) != *(s32 *)(b + 0x44)) {
        return 1;
    }
    return func_11D2EC(a + 0x48, b + 0x48, *(s32 *)(a + 0x44));
}
/* localdecomp:end func_L39_004EC830 */
