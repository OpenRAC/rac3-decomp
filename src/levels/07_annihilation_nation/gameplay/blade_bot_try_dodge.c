#include "common.h"

typedef struct {
    f32 f0;
    s32 f4;
} S_003CD938;

/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void func_L07_003CD2E8(void *, s32);
extern void func_L07_003CD2E8(void *, s32);
extern s32 func_00382498(s32, s32);

/* localdecomp:start func_L07_003CDB30 */
extern s32 func_00382498(s32, s32);
extern s32 func_L01_003F8470_003CDB30(void *, s32, s32, f32);
extern void func_L07_003CD2E8(void *, s32);

/* Tries the three leaping moves in random order and starts the first one that func_L01_003F8470
   accepts. Returns 1 if one was started. */
s32 func_L07_003CDB30(void *moby) {
    u8 tried = 0;
    s32 count;
    s32 move;
    s32 i;
    s32 kind;
    s32 direction;
    f32 distance_scale;

    for (count = 3; count > 0; count--) {
        move = func_00382498(0, count - 1);
        for (i = 0; i < 3; i++) {
            if (move < i) continue;
            move += (tried >> i) & 1;
        }
        if (move == 2) {
            distance_scale = 1.5f;
            kind = 0;
            direction = -1;
        } else {
            direction = move == 1 ? -1 : 1;
            distance_scale = 1.8f;
            kind = 1;
        }
        if (func_L01_003F8470_003CDB30(moby, kind, direction, distance_scale) != 0) {
            func_L07_003CD2E8(moby, move + 0x12);
            return 1;
        }
        tried = (tried | (1 << move)) & 0xFF;
    }
    return 0;
}
/* localdecomp:end func_L07_003CDB30 */
