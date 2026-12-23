#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L32_003A1E58 */
extern u8 *D_L32_001DFF00;
__asm__(".extern D_L32_001DFF00, 16");
extern f32 D_L32_001DE6AC;
__asm__(".extern D_L32_001DE6AC, 4");
extern u8 D_1A4C60[];
extern s32 func_00382380(void *, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_L30_0034CE78(u8 *);
extern void func_L02_003BA9F8(void *, void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);

typedef struct {
    u8 pad0[0x30];
    vu0_v4 pos;
    u8 pad40[0x40];
} Cuboid_003A1E58;

/* Chooses the point the ring boss will strike and stores it at pvars +0x1C0. Among up to eight
   points whose area holds the hero and that the boss can see, it prefers a line that passes well
   clear of him, and among those the point farthest from him. */
void func_L32_003A1E58(void *moby_ptr) {
    u8 *moby = moby_ptr;
    vu0_v4 best_point;
    vu0_v4 to_point;
    vu0_v4 to_hero;
    vu0_v4 hero_top;
    vu0_v4 along;
    vu0_v4 across;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 *points;
    s32 i;
    s32 off;
    f32 best_clearance;
    f32 best_distance;

    points = (s32 *)(pvars + 0xA0);
    best_distance = 0.0f;
    best_clearance = best_distance;
    best_point = ((Cuboid_003A1E58 *)D_L32_001DFF00)[*points].pos;
    for (i = 0, off = 0; i < 8; points++, i++, off += 4) {
        if (*points == -1 || *(s32 *)(pvars + off + 0xC0) == -1) {
            continue;
        }
        if (func_00382380(D_1A4C60, *(s32 *)(pvars + off + 0xC0), 0) == 0) {
            continue;
        }
        if (func_003D3CB0(moby + 0x10, &((Cuboid_003A1E58 *)D_L32_001DFF00)[*points].pos, 2, moby, 0) != 0) {
            continue;
        }
        hero_top = *(vu0_v4 *)D_1A4C60;
        hero_top.z += func_L30_0034CE78(*(u8 **)(D_1A4C60 + 0x2540));
        vec_sub_ab(&to_point, &((Cuboid_003A1E58 *)D_L32_001DFF00)[*points].pos, moby + 0x10);
        vec_sub_ab(&to_hero, &hero_top, moby + 0x10);
        func_L02_003BA9F8(&to_hero, &to_point, &along, &across);
        if ((D_L32_001DE6AC <= best_clearance && D_L32_001DE6AC <= func_0038CEA8(&across) &&
             best_distance < func_0038CF00(D_1A4C60, &((Cuboid_003A1E58 *)D_L32_001DFF00)[*points].pos)) ||
            (best_clearance < D_L32_001DE6AC && best_clearance < func_0038CEA8(&across))) {
            best_point = ((Cuboid_003A1E58 *)D_L32_001DFF00)[*points].pos;
            best_clearance = func_0038CEA8(&across);
            best_distance = func_0038CF00(D_1A4C60, &((Cuboid_003A1E58 *)D_L32_001DFF00)[*points].pos);
        }
    }
    *(vu0_v4 *)(pvars + 0x1C0) = best_point;
}
/* localdecomp:end func_L32_003A1E58 */
