#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* localdecomp:start func_L40_003F1958 */
extern f32 ranger_bot_height_spring_gain;
extern f32 ranger_bot_height_spring_max_speed;
__asm__(".extern D_L40_00246E70, 4");
__asm__(".extern D_L40_00246E74, 4");
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern s32 unit_position_is_clear(u8 *a0, u128_3F1460 *a1);

/* ranger_bot_height_spring: springs the unit's height (pos.z) towards the target height at pVar +0x268 (rate +0x2E8); undoes it when the new position is blocked (`unit_position_is_clear`). */
void ranger_bot_height_spring(Moby *moby) {
    u8 *vars = moby->pVar;
    f32 old_z = moby->pos.z;
    f32 gain = ranger_bot_height_spring_gain * 0.00040000002f;
    u128_3F1460 tmp;

    game_spring(&moby->pos.z, (f32 *)(vars + 0x268), *(f32 *)(vars + 0x2E8), gain, gain, ranger_bot_height_spring_max_speed * 0.020000001f);
    tmp = *(u128_3F1460 *)&moby->pos;
    if (unit_position_is_clear((u8 *)moby, &tmp) == 0) {
        moby->pos.z = old_z;
    }
}
/* localdecomp:end func_L40_003F1958 */
