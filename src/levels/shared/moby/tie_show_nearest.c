#include "common.h"

/* localdecomp:start func_L41_0048B4B8 */
extern s32 *D_00241120;
extern u8 *D_L41_002490F4;
extern u8 *D_L41_00249148[];
extern s32 func_L40_00489900(void *, s32);
extern s32 func_L03_0043C438(void *, s32);

/* moby_light_hook: hooks a moby to a light (the nearest of its group, else a new one: func_L03_0043C438), clears the light's hidden flag (+0x1E bit 2) and its colour word (+0x10 = 0x7F80) in the main table and in every split-screen copy.
 * @param moby the moby
 * @param point the model point or group */
void func_L41_0048B4B8(void *moby, s32 point) {
    s32 light_index = func_L40_00489900(moby, point);
    s32 j;
    s32 k;
    if (light_index == -1) {
        light_index = func_L03_0043C438(moby, point);
    }
    if (light_index >= 0) {
        D_L41_002490F4[(light_index << 5) + 0x1E] &= 0xFB;
    }
    if (*D_00241120 >= 2) {
        for (j = 1; j < *D_00241120; j++) {
            D_L41_00249148[j][(light_index << 5) + 0x1E] = D_L41_002490F4[(light_index << 5) + 0x1E];
        }
    }
    {
    s32 *cnt = D_00241120;
    *(s16 *)&D_L41_002490F4[(light_index << 5) + 0x10] = 0x7F80;
    if (*cnt >= 2) {
        for (k = 1; k < *cnt; k++) {
            *(s16 *)&D_L41_00249148[k][(light_index << 5) + 0x10] = 0x7F80;
        }
    }
    }
}
/* localdecomp:end func_L41_0048B4B8 */
