#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/effects/fx_ring_spawn.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* declared by functions of L01_003002A8.c, which this file was cut from */
extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern void moby_update_bounds(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void moby_remove(u8 *);

/* localdecomp:start func_L01_00301558 */

extern s32 level_custom_gravity_00301558;
extern u8 *moby_spawn(s32, s32);
extern void moby_lights_from_hero(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern f32 rand_angle(void);
extern void gravity_direction(u8 *, Vec4 *, s32);
extern void matrix_align_to_down(u8 *, Vec4 *, Vec4 *);
extern void matrix_to_angles(u8 *, u8 *);
extern void moby_update_bounds(u8 *);

/* Spawns a ring effect (class 0x307) at pos, sized scale times its class scale, that grows by
   the factor grow and fades by fade each frame. It takes rotation if all three components are
   nonzero; otherwise, where the level has its own gravity, it lies flat to the local up. Returns
   the moby, or 0. */
u8 *fx_ring_spawn(Vec4 *pos, Vec4 *rotation, u8 fade, f32 scale, f32 grow) {
    Vec4 up;
    Vec4 basis[3];
    u8 *moby;
    u8 *pvars;

    moby = moby_spawn(775, 128);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 104);
        moby_lights_from_hero(moby);
        moby_set_colour(moby, 40, 40, 70);
        moby[48] = 255;
        *(s16 *)(moby + 50) = 64;
        *(f32 *)(moby + 44) *= scale;
        *(f32 *)pvars = grow;
        pvars[4] = fade;
        *(u128_t *)(moby + 16) = pos->q;
        *(f32 *)(moby + 248) = rand_angle();
        if (rotation->f[0] != 0.0f && rotation->f[1] != 0.0f && rotation->f[2] != 0.0f) {
            *(u128_t *)(moby + 240) = rotation->q;
        } else if (level_custom_gravity_00301558 != 0) {
            gravity_direction(moby + 16, &up, 0);
            matrix_align_to_down(moby + 192, &up, basis);
            matrix_to_angles(moby + 192, moby + 240);
        }
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_00301558 */

/* localdecomp:start func_L01_003016B0 */
extern u8 *fx_ring_spawn(Vec4 *pos, Vec4 *dir, u8 type, f32 scale, f32 f13);
extern u8 zero_vector[];

/* Spawns a ring effect at position with the fixed rotation at `zero_vector` (zero, so it stands
   level) and the given fade. The scale and growth floats are passed through from the caller. */
void fx_ring_spawn_level(s32 position, u8 fade) {
    ((void (*)(s32 position, u8 *fade, u8 a2))fx_ring_spawn)(position, zero_vector, fade);
}
/* localdecomp:end func_L01_003016B0 */

/* localdecomp:start func_L01_003016D8 */
extern s32 level_custom_gravity[];
extern void moby_remove(u8 *);

/* Update of the ring effect: multiplies its size by its growth, realigns it to the local up
   where the level has its own gravity, and lowers its opacity by the fade, removing it when it
   runs out. */
void fx_ring_update(u8 *moby) {
    s32 own_gravity;
    u8 *pvars;
    u8 *matrix;
    Vec4 up;
    Vec4 basis[3];
    f32 scale;
    s32 opacity;

    own_gravity = level_custom_gravity[0];
    pvars = *(u8 **)(moby + 0x68);
    scale = *(f32 *)(moby + 0x2C) * *(f32 *)pvars;
    *(f32 *)(moby + 0x2C) = scale;
    if (own_gravity != 0) {
        matrix = moby + 0xC0;
        gravity_direction(moby + 0x10, &up, 0);
        matrix_align_to_down(matrix, &up, &basis[0]);
        matrix_to_angles(matrix, moby + 0xF0);
    }
    opacity = moby[0x23] - pvars[4];
    moby[0x23] = opacity;
    if (!(pvars[4] < (u8)opacity)) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003016D8 */

/* localdecomp:start func_L01_00301788 */
/* Returns 1 while the moby is in state 1, which for a nanotech holder means it is still riding
   its crate. */
s32 nanotech_holder_is_riding(u8 *moby) {
    return moby[32] == 1;
}
/* localdecomp:end func_L01_00301788 */
