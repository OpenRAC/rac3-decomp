#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_003CBFB8 */
extern s32 D_L01_001DF0E8, D_L01_001DF0E0, D_L01_001DF0E4;
extern u8 arc_shot_muzzle_colors[1];
extern s32 arc_shot_muzzle_start_sizes[1], D_L01_001DF190_003CBFB8[1];
extern f32 D_L01_001DF150[1], D_L01_001DF170_003CBFB8[1];
extern u8 D_L01_001D66B0_003CBFB8[8];
__asm__(".extern D_L01_001DF0E8, 4");
__asm__(".extern D_L01_001DF0E0, 4");
__asm__(".extern D_L01_001DF0E4, 4");
__asm__(".extern D_L01_001DF0F0, 4");
__asm__(".extern D_L01_001DF130, 4");
__asm__(".extern D_L01_001DF150, 4");
__asm__(".extern D_L01_001DF170_003CBFB8, 4");
__asm__(".extern D_L01_001DF190_003CBFB8, 4");
extern void gravity_direction_us(void *, void *, s32);
extern struct Moby *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern u8 *particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s16, s32);
extern void fx_curve_wobble_init_us(void *, void *);

/* Spawns a moby (class 0x1B3C) at the given position and direction, with kind, value, scale and
 * owner stored in its vars and an orientation matrix built from the direction. Also emits seven
 * sparkle and burst particles. Returns the moby. */
struct Moby *arc_shot_spawn_us(s32 kind, vu0_v4 *position, vu0_v4 *direction, s32 value, f32 scale, s32 owner) {
    vu0_v4 axis, scaled;
    struct Moby *moby;
    struct ArcShotVars *data;
    s32 i;
    s32 *colour, *extra;
    f32 *size, *start;
    s32 a, b;

    gravity_direction_us(position, &axis, 1);
    moby = moby_spawn_us(0x1B3C, 0x100);
    if (moby) {
        data = moby->pvar;
        if (owner == -1) data->owner = D_L01_001DF0E8;
        else data->owner = owner;
        moby->draw_dist = moby->update_dist = 0xFF;
        moby->state = 0;
        *(vu0_v4 *)&moby->position = *position;
        *(vu0_v4 *)&data->velocity = *direction;
        data->owner_point = value;
        data->scale = scale;
        data->scroll_phase = 0;
        vec_set_length_us(&scaled, direction, 1.0f);
        *(vu0_v4 *)&moby->matrix[0] = scaled;
        vec3_cross_us(&moby->matrix[1], moby->matrix, &axis);
        vec_set_length_us(&moby->matrix[1], &moby->matrix[1], 1.0f);
        vec3_cross_us(&moby->matrix[2], &moby->matrix[1], moby->matrix);
        moby->matrix[0].w = moby->matrix[1].w = moby->matrix[2].w = 0.0f;
        data->kind = kind;

        for (i = 0; i < 4; i++) {
            particle_spawn_sparkle(position, 14, D_L01_001DF150[i], D_L01_001DF170_003CBFB8[i], arc_shot_muzzle_start_sizes[i], 2, 1, D_L01_001D66B0_003CBFB8, 0.0f, 1);
        }
        for (; i < 7; i++) {
            particle_spawn_burst(position, 20, D_L01_001DF150[i], D_L01_001DF170_003CBFB8[i], arc_shot_muzzle_start_sizes[i], 2, 2, D_L01_001D66B0_003CBFB8, 0, D_L01_001DF190_003CBFB8[i-4], 6, 1);
        }
        a = D_L01_001DF0E0;
        b = D_L01_001DF0E4;
        data->unk_C0 = arc_shot_muzzle_colors;
        data->unk_20 = a;
        data->unk_28 = b;
        data->unk_24 = a;
        data->c2c = b;
        fx_curve_wobble_init_us(data, arc_shot_muzzle_colors);
    }
    return moby;
}
/* localdecomp:end func_L01_003CBFB8 */
