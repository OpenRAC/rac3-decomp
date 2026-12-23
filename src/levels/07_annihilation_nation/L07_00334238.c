#include "common.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_00334238 */
typedef int Q_00334238 __attribute__((mode(TI)));
typedef struct Camera_00334238 {
    Vec4f origin;
    u8 pad_10[0x370];
    Vec4f direction;
} Camera_00334238;
extern Camera_00334238 D_L07_001E1EC0;
extern struct Hero D_001A4BE0;
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L05_0043F7E0(void *, void *, void *, void *, void *, void *, void *, f32);
extern f32 func_0038D160(f32, f32);
/* Returns the heading from the arena controller to where the camera's view leaves a circle of
   radius 40 around it, or to the hero if the view does not cross the circle. */
f32 func_L07_00334238(void *controller) {
    struct Moby *moby = controller;
    Vec4f ray_start __attribute__((aligned(16)));
    Vec4f ray_end __attribute__((aligned(16)));
    Vec4f entry_point __attribute__((aligned(16)));
    Vec4f exit_point __attribute__((aligned(16)));
    Vec4f centre __attribute__((aligned(16)));
    f32 entry_fraction, exit_fraction;
    f32 x, y;
    *(Q_00334238 *)&ray_start = *(Q_00334238 *)&D_L07_001E1EC0.origin;
    *(Q_00334238 *)&ray_end = *(Q_00334238 *)&D_L07_001E1EC0.direction;
    func_0038CF68(&ray_end, &ray_end, 100.0f);
    vec_add_ab(&ray_end, &ray_start, &ray_end);
    *(Q_00334238 *)&centre = *(Q_00334238 *)&moby->position;
    if (func_L05_0043F7E0(&entry_point, &exit_point, &entry_fraction, &exit_fraction, &ray_start, &ray_end, &centre, 40.0f)) {
        x = moby->position.x;
        x = exit_point.x - x;
        y = exit_point.y;
        y -= moby->position.y;
    } else {
        x = D_001A4BE0.pos.x;
        y = D_001A4BE0.pos.y;
        x -= moby->position.x;
        y -= moby->position.y;
    }
    return func_0038D160(x, y);
}
/* localdecomp:end func_L07_00334238 */

/* localdecomp:start func_L07_00334318 */
typedef struct { u8 b[16]; } B16_00334318;

extern B16_00334318 D_L07_001DD118;
extern f32 func_L07_00334238(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L03_0032FB70(f32);

/* Picks where a wave starts spawning: the spawner (0 to 5) facing the camera's view and the
   direction (1 or -1) to go next, after removing from sixteen sectors those listed as having no
   spawner. */
void func_L07_00334318(void *controller, s32 *spawner, s32 *direction) {
    B16_00334318 skipped;
    s32 *skip;
    s32 sector;
    s32 i;
    f32 angle;

    angle = func_L07_00334238(controller);
    angle = func_0038DAB8(angle, 0.39269909f);
    angle = func_L03_0032FB70(angle);
    sector = (s32)(angle / 0.39269909f);
    skipped = D_L07_001DD118;
    skip = (s32 *)skipped.b;
    for (i = 3; i >= 0; i--) {
        if (*skip < sector) {
            sector--;
        }
        skip++;
    }
    *spawner = sector >> 1;
    *direction = (sector & 1) ? 1 : -1;
}
/* localdecomp:end func_L07_00334318 */

/* localdecomp:start func_L07_003343E8 */
/* Returns 1 for enemy type 6, which is counted apart from the others when a wave is split. */
s32 func_L07_003343E8(s32 type) {
    if (type < 6) {
        return 0;
    }
    return type < 7;
}
/* localdecomp:end func_L07_003343E8 */

/* localdecomp:start func_L07_00334408 */
extern u16 *D_L07_0021C020[];
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 D_L07_001DCE98[2];
__asm__(".extern D_L07_001DCE98, 8");
extern s32 D_001DF458_sda;
__asm__(".extern D_001DF458_sda, 4");

extern u8 *func_L07_00333918(u8 *);
extern void func_L07_00334588(u8 *);

/* Returns the enemy's place in the attack order: -1 in token states 2 and 3 or when its group
   has no limit, its existing place if it has one, else one more than the highest among its
   class's token holders. */
s32 func_L07_00334408(u8 *moby) {
    u8 *block = func_L07_00333918(moby);
    s16 order;
    s16 other_order;
    s32 highest;
    u16 *member;
    u8 *other;
    u8 *other_block;

    if ((u8)(block[0x1C] - 2) < 2) {
        if (*(s16 *)(block + 0xC) != -1) {
            func_L07_00334588(moby);
        }
        return -1;
    }
    order = *(s16 *)(block + 0xC);
    if (order != -1) {
        return order;
    }
    if (D_L07_001DCE98[block[0x1D]] == -1) {
        return -1;
    }
    highest = -1;
    member = D_L07_0021C020[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_001DF458_sda && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L07_0021C020[moby[0x21]])) {
        other = D_L07_001DF41C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && *(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA) && other[0x20] != 1) {
            other_block = func_L07_00333918(other);
            if (other_block[0x1C] == 1) {
                other_order = *(s16 *)(other_block + 0xC);
                highest = highest < other_order ? other_order : highest;
            }
        }
        member++;
    }
    return highest + 1;
}
/* localdecomp:end func_L07_00334408 */
