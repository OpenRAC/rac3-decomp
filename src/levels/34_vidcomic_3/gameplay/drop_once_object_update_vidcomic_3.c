#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L34_003BB648 */
typedef struct {
    f32 floor_z;
    f32 fall_speed;
    s32 cuboid;
} DropOnceVars;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} C_003BB648;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} DropOncePosition;

typedef struct {
    u8 pad0[0x80];
    DropOncePosition pos;
    u8 pad90[0x360 - 0x90];
    s32 f360;
} DropOnceHeroView;

extern DropOnceHeroView hero;
extern s16 D_001A4DC0[];
extern C_003BB648 D_L34_001E2440;
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 fabsf(f32);

/* Update of an object that drops once: when the hero is in its cuboid and at least 2.5 away in
   x, it falls with rising speed to its target height, plays a sound and probably shakes the
   camera. */
void drop_once_object_update_vidcomic_3(u8 *moby) {
    DropOnceVars *pvars = *(DropOnceVars **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        if (point_in_cuboid(&hero.pos, pvars->cuboid, 0) && hero.f360 != 0
            && fabsf(*(f32 *)(moby + 0x10) - hero.pos.x) > 2.5f) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        D_001A4DC0[0] = 2;
        pvars->fall_speed += 0.016f;
        *(f32 *)(moby + 0x18) -= pvars->fall_speed;
        if (*(f32 *)(moby + 0x18) < pvars->floor_z) {
            moby_play_sound(0, 0, moby);
            D_L34_001E2440.f40 = 0.07f;
            D_L34_001E2440.f48 = 31;
            D_L34_001E2440.f2C = 0;
            *(f32 *)(moby + 0x18) = pvars->floor_z;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L34_003BB648 */
