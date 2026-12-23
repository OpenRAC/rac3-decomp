#include "common.h"

/* localdecomp:start func_L03_003D0120 */
extern s32 func_L01_00447490(u8 *, s32, s32);
extern void func_L03_003D02A0(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* If func_L01_00447490 returns a record for the moby (probably a hit on it), breaks it apart
   with func_L03_003D02A0; no replacement moby is left and only the glint pieces are thrown. */
void func_L03_003D0120(u8 *moby) {
    if (func_L01_00447490(moby, -1, 0)) {
        func_L03_003D02A0(moby, 15, 0, 0, 1, 0, 0, 0, 0xC050C020, -20.0f, 0.0f);
    }
}
/* localdecomp:end func_L03_003D0120 */

/* localdecomp:start func_L03_003D0190 */
typedef int u128_003D0190 __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern s32 func_00382468(s32);
extern void func_0038D328(void *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_003C48A8(void *, void *);
extern void func_003C7C38(void *);

/* Spawns a moby of the class at the source's position with the same relative scale, angles and
   color field; with flip set, half the time it is turned half a turn first. Returns it, or 0. */
u8 *func_L03_003D0190(u8 *source, s32 moby_class, s32 flip) {
    f32 matrix[4][4];
    u8 *moby = func_003C24B0(moby_class, 0x80);
    if (moby != 0) {
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        *(f32 *)(moby + 0x2C) *= *(f32 *)(source + 0x2C) / *(f32 *)(*(u8 **)(source + 0x24) + 0x24);
        *(u128_003D0190 *)(moby + 0x10) = *(u128_003D0190 *)(source + 0x10);
        if (flip != 0 && func_00382468(2) != 0) {
            func_0038D328(matrix, source + 0xF0);
            func_0038D890(matrix[1], matrix[1], matrix, 3.1415927f);
            func_0038D890(matrix[2], matrix[2], matrix, 3.1415927f);
            func_003C48A8(matrix, moby + 0xF0);
        } else {
            *(u128_003D0190 *)(moby + 0xF0) = *(u128_003D0190 *)(source + 0xF0);
        }
        *(long *)(moby + 0x38) = *(long *)(source + 0x38);
        *(s16 *)(moby + 0x34) = 0;
        func_003C7C38(moby);
        return moby;
    }
    return 0;
}
/* localdecomp:end func_L03_003D0190 */
