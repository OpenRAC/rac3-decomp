#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_missile_update.h"

/* declared by functions of L13_003C5E20.c, which this file was cut from */
extern void moby_point_position(u8 *a0, s32 a1, u8 *a2);

/* localdecomp:start func_L13_003C5EA8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C5EA8;

extern u8 zero_vector[8] __attribute__((section(".sdata")));
extern u8 *D_L13_0021EF74[];
extern u8 *coll_result[];
extern void moby_point_position(u8 *, s32, u8 *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void draw_callback_add(void *, void *);
extern void tyhrranoid_missile_trail_draw(u8 *);

static __inline__ void steer_003C5EA8(u8 *s) {
    V4_003C5EA8 a;
    V4_003C5EA8 b;
    *(vu0_q *)&a = *(vu0_q *)s;
    *(vu0_q *)&b = *(vu0_q *)(s + 0x10);
    math_lerp_vec4(s, &a, &b, 0.005f);
    if (0.6f < vec_length(s)) {
        vec_set_length(s, s, 0.6f);
    }
    if (*(s32 *)(s + 0x20) == 1) {
        vec_set_length(s, s, 0.6f);
    }
}

/* Update of a homing projectile. It leaves embers, after 60 frames steers towards the wanted
   velocity, turns to face its motion and moves. It explodes when it hits something or after 100
   frames, and keeps a short history of nose positions for its trail. */
void tyhrranoid_missile_update(u8 *moby) {
    V4_003C5EA8 tip_pos;
    u8 *pvars;
    u8 *ember;
    s32 ember_arg;
    s32 hit_something;
    s32 owner_moby;
    f32 ember_size;
    s32 i;
    u8 *trail_point;

    pvars = *(u8 **)(moby + 0x68);
    if (*(u16 *)(moby + 0x96) >= 0x65) {
        explosion_spawn(moby + 0x10, 0, 6, 6, 6, 6, 10, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
        return;
    }
    moby_point_position(moby, 0, (u8 *)&tip_pos);
    ember_arg = rand_below(0x28);
    ember_size = rand_range(500.0f, 1500.0f);
    ember = particle_spawn_ember(&tip_pos, zero_vector, 0x11, 0x60, 0x101010, ember_arg, 252000.016f, ember_size, 1.0f, 0.0f, 0.0f);
    if (ember != 0) {
        ember[2] = *D_L13_0021EF74[0];
        ember[3] = 0x44;
    }
    if (*(u16 *)(moby + 0x96) >= 0x3D) {
        if (*(s32 *)(pvars + 0x20) != 0) {
            steer_003C5EA8(pvars);
        }
    }
    {
        V4_003C5EA8 a;
        u8 *pos;
        *(vu0_q *)&a = *(vu0_q *)(moby + 0x10);
        pos = moby + 0x10;
        vec_rotate_axis(pvars, pvars, pvars + 0x10, 0.13962635f);
        *(f32 *)(moby + 0xF4) = -fast_atan2(vec_length_xy(pvars), *(f32 *)(pvars + 8));
        *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)pvars, *(f32 *)(pvars + 4));
        *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), 0.13962635f);
        vec_add_ba(moby + 0x10, moby + 0x10, pvars);
        owner_moby = *(s32 *)(moby + 0xB8);
        moby_list_coll_on();
        hit_something = coll_line(&a, pos, 0, owner_moby, 0);
    }
    if (hit_something != 0) {
        u8 *g = coll_result[0x18 / 4];
        if (g != 0 && *(s16 *)(g + 0xAA) == 0x186D && g[0x20] != 2 && g[0x20] != 5) {
            g[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (hit_something != 0) {
        u8 *g = coll_result[0x18 / 4];
        if (g == 0 || (u32)(*(u16 *)(g + 0xAA) - 0x199A) >= 3) {
            explosion_spawn(&coll_result[0x20 / 4], 0, 6, 6, 6, 6, 10, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
            return;
        }
    }
    {
        V4_003C5EA8 b;
        *(vu0_q *)&b = *(vu0_q *)&tip_pos;
        /* Shift the trail history along and put the newest point first. */
        i = 3;
        trail_point = pvars + 0x50;
        for (; i > 0; i--) {
            *(vu0_q *)(trail_point + 0x10) = *(vu0_q *)trail_point;
            trail_point -= 0x10;
        }
        *(vu0_q *)(pvars + 0x30) = *(vu0_q *)&b;
    }
    *(s32 *)(pvars + 0x24) = *(s32 *)(pvars + 0x24) + 1;
    if (*(s32 *)(pvars + 0x24) >= 4) {
        draw_callback_add(tyhrranoid_missile_trail_draw, moby);
    }
    *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
}
/* localdecomp:end func_L13_003C5EA8 */
