#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/variants/levels/shared/gameplay/lava_pools_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/globals_weapons.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_003068B8 */

__asm__(".extern D_L01_001DC5C8, 4");
extern struct LavaPools *lava_pools; /* the 10 pools */
extern void vec_copy_unless_flag(void *out, void *pos);
extern f32 game_spring(f32 *value, f32 target, f32 *rate, f32 gain, f32 damping, f32 cap);
extern s32 timer_tick(void *timer);

/*
 * The Lava Gun's 10 burning pools: each one's flames keep to what they stand on and their textures
 * scroll; its strength springs to 0.5 (game_spring 0.0024, 0.00024, at most 0.024 a frame: NTSC's
 * x 1.2), holds 50 frames and springs back to 0.
 */
void lava_pools_update(void)
{
    s32 i;
    s32 j;
    struct LavaPools *pool;
    f32 full;
    f32 none;

    for (i = 0; i < 10; i++) {
        /* the slot's address, index first */
        pool = (struct LavaPools *)(i * sizeof(struct LavaPools) + (u32)lava_pools);
        if (pool->active != 1) {
            continue;
        }
        for (j = 0; j < 2; j++) {
            vec_copy_unless_flag(&pool->flame_pos[j], &pool->flame_pos[j]);
            pool->unk_500[j] += pool->u_speed[j];
            if (pool->unk_500[j] <= -8.0f) {
                pool->unk_500[j] += 8.0f;
            }
        }
        if (pool->phase == 0) {
            full = 0.5f;
            game_spring(&pool->strength, full, &pool->rate, 0.0024f, 0.00024000001f, 0.024f);
            if (pool->strength == full) {
                pool->phase = 2;
                pool->hold = 50;
            }
        } else if (pool->phase == 1) {
            none = 0.0f;
            game_spring(&pool->strength, none, &pool->rate, 0.0024f, 0.00024000001f, 0.024f);
            if (pool->strength == none) {
                pool->active = 0;
            }
        } else if (timer_tick(&pool->hold) != 0) {
            pool->phase = 1;
        }
    }
}
/* localdecomp:end func_L01_003068B8 */

/* localdecomp:start func_L01_00306A98 */
#include "vu0.h"
typedef struct {
    f32 vertex[4][4];
    s32 color[4];
    f32 uv[4][2];
    long tag, texture, mode, clamp;
} LavaPoolQuadPacket;
__asm__(".extern D_L01_001DC5C8, 4");
extern struct LavaPools *lava_pools;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01_00306A98[];
static inline struct WeaponRow *weapon_row_00306A98(s32 item) {
    return weapon_table_l01_00306A98 + item_weapon_rows[item];
}
extern vu0_v4 camera_position;
typedef struct {
    u8 pad0[0x20];
    vu0_q flame_pos[2]; /* 0x20 */
    u8 pad40[0x60 - 0x40];
    LavaPoolQuadPacket model_quads[2];     /* 0x60: the quads' model vertices */
    u8 pad180[0x2A0 - 0x180];
    LavaPoolQuadPacket drawn_quads[2];     /* 0x2A0: the quads drawn */
    u8 pad3C0[0x4E0 - 0x3C0];
    s32 flip[4];                /* 0x4E0 */
    f32 u_speed[4];             /* 0x4F0 */
    f32 u[4];                   /* 0x500 */
    f32 strength;               /* 0x510 */
    s32 active;                 /* 0x514 */
    s32 phase;                  /* 0x518 */
    u8 pad51C[0x530 - 0x51C];
} LavaPoolDrawView;
/* Draws the active Lava Gun pools: two additive glows lying on the surface and two textured
   flame quads that face the camera, scaled by the pool's strength and fading with it while it
   falls. From weapon level 4 on only the glows are drawn, in blue. */
void lava_pools_draw(s32 unused_arg)
{
    extern void lava_pool_glow_draw(s32, f32 *, struct LavaPoolGlowNormal *, s32, f32);
    extern long fx_tex0(s32);
    extern void gravity_direction(void *, void *, s32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void fx_quad_draw();
    f32 matrix[4][4];
    vu0_v4 to_camera;
    vu0_v4 direction;
    s32 i;
    LavaPoolDrawView *pool;
    s32 j;
    s32 fade_alpha;
    for (i = 0; i < 10; i++) {
        pool = (LavaPoolDrawView *)(i * sizeof(LavaPoolDrawView) + (u32)lava_pools);
        if (pool->active != 1) continue;
        if (pool->phase == 1) fade_alpha = (s32)(pool->strength * 64.0f * 2.0f);
        else fade_alpha = 64;
        if (weapon_row_00306A98(0x11)->level >= 4) {
            lava_pool_glow_draw(unused_arg, (f32 *)&pool->flame_pos[0], pool, (fade_alpha << 24) | 0x802020, 0.35f);
            lava_pool_glow_draw(unused_arg, (f32 *)&pool->flame_pos[0], pool, (fade_alpha << 24) | 0xFFFFFF, 0.075f);
            continue;
        }
        lava_pool_glow_draw(unused_arg, (f32 *)&pool->flame_pos[0], pool, (fade_alpha << 24) | 0x103080, 0.35f);
        lava_pool_glow_draw(unused_arg, (f32 *)&pool->flame_pos[0], pool, (fade_alpha << 24) | 0xFFFFFF, 0.075f);
        for (j = 0; j < 2; j++) {
            LavaPoolQuadPacket *dst = &pool->drawn_quads[j];
            f32 *pos;
            dst->texture = fx_tex0(23);
            dst->mode = 0xFF9000000260L;
            dst->tag = 0;
            dst->clamp = ((long)(j % 2 + 1) << 2) | 0x8000000040L;
            if (weapon_row_00306A98(0x11)->level >= 4) {
                pool->drawn_quads[j].color[0] = pool->drawn_quads[j].color[2] = (fade_alpha << 24) + 0x803010;
                pool->drawn_quads[j].color[1] = pool->drawn_quads[j].color[3] = 0x803010;
            } else {
                pool->drawn_quads[j].color[0] = pool->drawn_quads[j].color[2] = (fade_alpha << 24) + 0x103080;
                pool->drawn_quads[j].color[1] = pool->drawn_quads[j].color[3] = 0x103080;
            }
            if (pool->flip[j] != 0) {
                pool->drawn_quads[j].uv[0][0] = pool->u[j] + 0.0f;
                pool->drawn_quads[j].uv[0][1] = 0.0f;
                pool->drawn_quads[j].uv[1][0] = pool->u[j] + 1.0f;
                pool->drawn_quads[j].uv[1][1] = 0.0f;
                pool->drawn_quads[j].uv[2][0] = pool->u[j] + 0.0f;
                pool->drawn_quads[j].uv[2][1] = 1.0f;
                pool->drawn_quads[j].uv[3][0] = pool->u[j] + 1.0f;
                pool->drawn_quads[j].uv[3][1] = 1.0f;
            } else {
                pool->drawn_quads[j].uv[0][0] = pool->u[j] + 0.0f;
                pool->drawn_quads[j].uv[0][1] = 1.0f;
                pool->drawn_quads[j].uv[1][0] = pool->u[j] + 1.0f;
                pool->drawn_quads[j].uv[1][1] = 1.0f;
                pool->drawn_quads[j].uv[2][0] = pool->u[j] + 0.0f;
                pool->drawn_quads[j].uv[2][1] = 0.0f;
                pool->drawn_quads[j].uv[3][0] = pool->u[j] + 1.0f;
                pool->drawn_quads[j].uv[3][1] = 0.0f;
            }
            pos = (f32 *)&pool->flame_pos[j];
            vec_sub_ba(&to_camera, &camera_position, pos);
            gravity_direction(pos, &direction, 1);
            vec_set_length(matrix[0], (f32 *)&to_camera, 1.0f);
            vec3_cross(matrix[1], matrix[0], &direction);
            vec_set_length(matrix[1], matrix[1], 1.0f);
            vec3_cross(matrix[2], matrix[1], matrix[0]);
            matrix[3][0] = pos[0];
            matrix[3][1] = pos[1];
            matrix[3][2] = pos[2];
            matrix[3][3] = 1.0f;
            if (pool->phase == 1) {
                vec_scale(pool->drawn_quads[j].vertex[0], pool->model_quads[j].vertex[0], 0.5f);
                vec_scale(pool->drawn_quads[j].vertex[1], pool->model_quads[j].vertex[1], 0.5f);
                vec_scale(pool->drawn_quads[j].vertex[2], pool->model_quads[j].vertex[2], 0.5f);
                vec_scale(pool->drawn_quads[j].vertex[3], pool->model_quads[j].vertex[3], 0.5f);
            } else {
                vec_scale(pool->drawn_quads[j].vertex[0], pool->model_quads[j].vertex[0], pool->strength);
                vec_scale(pool->drawn_quads[j].vertex[1], pool->model_quads[j].vertex[1], pool->strength);
                vec_scale(pool->drawn_quads[j].vertex[2], pool->model_quads[j].vertex[2], pool->strength);
                vec_scale(pool->drawn_quads[j].vertex[3], pool->model_quads[j].vertex[3], pool->strength);
            }
            fx_quad_draw(&pool->drawn_quads[j], matrix[0], 0);
        }
    }
}
/* localdecomp:end func_L01_00306A98 */

/* localdecomp:start func_L01_00307058 */

extern void fx_quad_init_centered(FxQuadPacket *);
extern long fx_tex0(s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(struct LavaPoolGlowNormal *);
extern void matrix_from_angles(f32 *, f32 *);
extern void vec_scale(f32 *, f32 *, f32);
extern void fx_quad_draw(FxQuadPacket *, f32 *, s32);

/* Draws one of a pool's glows: a quad of texture 11 at pos, turned to lie across the surface
   normal, scaled by scale and tinted color. */
void lava_pool_glow_draw(s32 unused, f32 *pos, struct LavaPoolGlowNormal *normal, s32 color, f32 scale) {
    FxQuadPacket quad;

    fx_quad_init_centered(&quad);
    quad.unk_50 = 0;
    quad.unk_5C = 1.0f;
    quad.unk_60 = 1.0f;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    quad.unk_54 = 0;
    quad.unk_58 = 0;
    quad.unk_64 = 0;
    quad.tex0 = fx_tex0(11);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = 0x8000000048L;
    quad.unk_70 = 0;
    quad.unk_4C = color;
    quad.unk_48 = color;
    quad.unk_44 = color;
    quad.unk_40 = color;
    quad.rot[3] = 0.0f;
    quad.rot[2] = fast_atan2(normal->normal.x, normal->normal.y);
    quad.rot[1] = -fast_atan2(vec_length_xy(normal), normal->normal.z);
    quad.rot[0] = 0.0f;
    matrix_from_angles(quad.r[0], quad.rot);
    quad.r[3][3] = 1.0f;
    quad.r[3][0] = pos[0];
    quad.r[3][1] = pos[1];
    quad.r[3][2] = pos[2];
    vec_scale(quad.m[0], quad.m[0], scale);
    vec_scale(quad.m[1], quad.m[1], scale);
    vec_scale(quad.m[2], quad.m[2], scale);
    vec_scale(quad.m[3], quad.m[3], scale);
    fx_quad_draw(&quad, quad.r[0], 0);
}
/* localdecomp:end func_L01_00307058 */

/* localdecomp:start func_L01_003071C8 */
#include "vu0.h"


extern struct Hero hero_003071C8;
__asm__(".extern D_001A4BE0_003071C8, 16");
extern struct Pad *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern u8 plasma_coil_weapon_row __attribute__((section(".data")));
extern PlasmaStormAimState D_L01_001E1700_003071C8 __attribute__((section(".sdata")));
extern StormArcWobble storm_gun_arc_wobbles_003071C8[];
extern struct WeaponRow weapon_table_l01_003071C8[];
extern u8 camera_forward[];
__asm__(".extern D_L01_001DC5E8_003071C8, 4");
extern s32 D_L01_001DC5E8_003071C8;
__asm__(".extern D_L01_001DC5EC_003071C8, 4");
extern f32 D_L01_001DC5EC_003071C8;
__asm__(".extern D_L01_001DC5F0_003071C8, 4");
extern f32 D_L01_001DC5F0_003071C8;
__asm__(".extern D_L01_001DC5F4_003071C8, 4");
extern f32 plasma_storm_idle_spin_speed_003071C8;
__asm__(".extern D_L01_001DC5F8_003071C8, 4");
extern f32 D_L01_001DC5F8_003071C8;
__asm__(".extern D_L01_001DC5FC_003071C8, 4");
extern f32 D_L01_001DC5FC_003071C8;
__asm__(".extern D_L01_001DC600_003071C8, 4");
extern s32 D_L01_001DC600_003071C8;
__asm__(".extern D_L01_001DC604_003071C8, 4");
extern u8 *D_L01_001DC604_003071C8;
__asm__(".extern D_L01_001DC608_003071C8, 4");
extern s32 D_L01_001DC608_003071C8;

extern void moby_anim_blend(void *, s32, s32, s32);
extern void joint_layer_hook(void *, s32, void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern f32 rand_range_signed_003071C8(f32, f32);
extern f32 rand_range(f32, f32);
extern void hero_change_state(s32, s32);
extern u32 crosshair_colour(f32, f32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 timer_tick_seconds(void *);
extern s32 storm_balls_at_limit_003071C8(void);
extern s32 ammo_use(s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern void aim_at_target(s32, vu0_v4 *, vu0_v4 *, f32);
extern u8 *storm_ball_spawn_003071C8(struct Moby *gun, s32 level, vu0_q *pos, vu0_q *velocity);
extern void draw_callback_add_003071C8(void *, void *);
extern void storm_gun_glow_draw_003071C8(void);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Update of the Plasma Coil's final upgrade (the Plasma Storm) in the hero's hands: draws the
   crosshair, takes the fire button, spins the gun up and, past the spin threshold, throws a
   storm ball from the muzzle along the aim. Without ammo it only plays the empty sound. */
void plasma_storm_update(struct Moby *moby)
{
    extern void vec_set_length(f32 *,f32 *,f32);
    struct PlasmaStormVars *pvars;
    s32 may_fire;
    s32 i;
    s32 fire_phase;
    struct Moby *ball;
    vu0_v4 velocity;
    vu0_v4 muzzle;
    vu0_q buf;
    f32 launch_speed;

    may_fire = 1;
    pvars = moby->pvar;
    if (hero_003071C8.state == 0x1D) {
        if (timer_tick(&hero_003071C8.aim_fire_delay) == 0) {
            may_fire = 0;
        }
    } else {
        hero_003071C8.aim_fire_delay = 0x21;
    }
    if (hero_003071C8.lockon_target != 0) {
        *(s32 *)&hero_003071C8.aimed_target = (s32)hero_003071C8.lockon_target;
    }
    switch (moby->state) {
    case 0:
        pvars->cooldown = 0.366666675f;
        moby->state = 1;
        D_L01_001E1700_003071C8.unk_1C = -1.0f;
        D_L01_001DC600_003071C8 = 0;
        D_L01_001DC5E8_003071C8 = 0;
        if (moby->cur_seq != 0 || (moby->anim_flags & 2)) {
            moby_anim_blend(moby, 1, 0, 0);
        }
        pvars->spin_speed = 0.0f;
        pvars->spin_angle = 0.0f;
        joint_layer_hook(moby, 0, &pvars->unk_14[12]);
        pvars->level = AcquireEntitySlot(moby, 0, &buf);
        pvars->unk_08 = (s32)entity_slot_data(moby->oclass, pvars->level);
        for (i = 0; i < 4; i++) {
            storm_gun_arc_wobbles_003071C8[i].unk_00[0] = 0.0f;
            storm_gun_arc_wobbles_003071C8[i].unk_00[1] = 0.0f;
            storm_gun_arc_wobbles_003071C8[i].unk_00[2] = 0.0f;
            storm_gun_arc_wobbles_003071C8[i].unk_0C[0] = rand_range_signed_003071C8(0.05f, 0.3f);
            storm_gun_arc_wobbles_003071C8[i].unk_0C[1] = rand_range_signed_003071C8(0.05f, 0.3f);
            storm_gun_arc_wobbles_003071C8[i].unk_0C[2] = rand_range_signed_003071C8(0.05f, 0.3f);
            storm_gun_arc_wobbles_003071C8[i].unk_18[0] = rand_range(0.25f, 0.75f);
            storm_gun_arc_wobbles_003071C8[i].unk_18[1] = rand_range(0.25f, 0.75f);
            storm_gun_arc_wobbles_003071C8[i].unk_18[2] = rand_range(0.25f, 0.75f);
            storm_gun_arc_wobbles_003071C8[i].unk_24[0] = 0.0f;
            storm_gun_arc_wobbles_003071C8[i].unk_24[1] = 0.0f;
            storm_gun_arc_wobbles_003071C8[i].unk_24[2] = 0.0f;
            storm_gun_arc_wobbles_003071C8[i].unk_30[0] = rand_range_signed_003071C8(0.05f, 0.3f);
            storm_gun_arc_wobbles_003071C8[i].unk_30[1] = rand_range_signed_003071C8(0.05f, 0.3f);
            storm_gun_arc_wobbles_003071C8[i].unk_30[2] = rand_range_signed_003071C8(0.05f, 0.3f);
            storm_gun_arc_wobbles_003071C8[i].unk_3C[0] = rand_range(0.25f, 0.75f);
            storm_gun_arc_wobbles_003071C8[i].unk_3C[1] = rand_range(0.25f, 0.75f);
            storm_gun_arc_wobbles_003071C8[i].unk_3C[2] = rand_range(0.25f, 0.75f);
            qzero(&storm_gun_arc_wobbles_003071C8[i].unk_50);
            qzero(&storm_gun_arc_wobbles_003071C8[i].unk_60);
        }
        break;
    case 1:
        D_L01_001E1700_003071C8.unk_1C = -1.0f;
        if (D_L01_001DC5E8_003071C8 == 0) {
            pvars->spin_speed = 0.0f;
            D_L01_001DC5E8_003071C8 = 1;
        }
        if (hero_003071C8.state == 1) {
            hero_change_state(0x1D, 1);
        }
        if (hero_003071C8.state == 0x1D || hero_003071C8.look_cam_mode != 0) {
            reticle_marker_add(0, moby, crosshair_colour(1.0f, 150.0f), 0, 0x21, -1, 4,
                              0.800000012f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            hero_003071C8.crosshair_phase = 0;
            hero_003071C8.crosshair_alpha = 0;
        }
        if (timer_tick_seconds(pvars) != 0 && may_fire != 0 && hero_003071C8.no_firing == 0
            && (hero_pad->held & hero_003071C8.item_slots[0].fire_button) != 0 && storm_balls_at_limit_003071C8() == 0
            && hero_003071C8.item_slots[0].ticks >= 0x13) {
            if (ammo_use(-1, 1) != 0) {
                D_L01_001E1700_003071C8.unk_00 = 1;
                moby_play_sound(2, 0, moby);
                switch (D_L01_001DC600_003071C8) {
                case 0:
                    D_L01_001DC600_003071C8 = 1;
                    pvars->spin_speed = plasma_storm_idle_spin_speed_003071C8;
                    pvars->cooldown = 1.0f / (&weapon_table_l01_003071C8[plasma_coil_weapon_row])->shots_per_second;
                    break;
                case 2:
                    D_L01_001DC600_003071C8 = 1;
                    pvars->cooldown = 1.0f / (&weapon_table_l01_003071C8[plasma_coil_weapon_row])->shots_per_second;
                    break;
                }
            } else if ((hero_pad->pressed & hero_003071C8.item_slots[0].fire_button) != 0 || D_L01_001E1700_003071C8.unk_00 == 1) {
                moby_play_sound(6, 0, moby);
                D_L01_001E1700_003071C8.unk_00 = 0;
            }
        }
        fire_phase = D_L01_001DC600_003071C8;
        switch (fire_phase) {
        case 0:
            if (pvars->spin_speed < plasma_storm_idle_spin_speed_003071C8) {
                pvars->spin_speed = pvars->spin_speed + D_L01_001DC5F8_003071C8;
                if (plasma_storm_idle_spin_speed_003071C8 < pvars->spin_speed) {
                    pvars->spin_speed = plasma_storm_idle_spin_speed_003071C8;
                }
            }
            break;
        case 1:
            pvars->spin_speed = pvars->spin_speed + D_L01_001DC5EC_003071C8;
            if (D_L01_001DC5FC_003071C8 < pvars->spin_speed) {
                moby_point_position(moby, 0, &muzzle);
                launch_speed = 0.400000036f;
                if (hero_003071C8.gun_points_up == fire_phase) {
                    vec_set_length((f32 *)&velocity, &moby->matrix[1].x, -launch_speed);
                } else if (hero_003071C8.look_cam_mode == fire_phase) {
                    vec_set_length((f32 *)&velocity, (f32 *)camera_forward, launch_speed);
                } else {
                    vec_set_length((f32 *)&velocity, &hero_003071C8.aim_matrix[3].x, launch_speed);
                }
                if (hero_003071C8.aimed_target != 0) {
                    aim_at_target((s32)hero_003071C8.aimed_target, &muzzle, &velocity, launch_speed);
                }
                ball = (struct Moby *)storm_ball_spawn_003071C8(moby, pvars->level, (vu0_q *)&muzzle, (vu0_q *)&velocity);
                D_L01_001DC604_003071C8 = (u8 *)ball;
                if (ball != 0) {
                    ball->parent = moby;
                }
                D_L01_001DC608_003071C8 = 0x2A;
                D_L01_001DC600_003071C8 = 2;
            }
            break;
        case 2:
            pvars->spin_speed = pvars->spin_speed - D_L01_001DC5F0_003071C8;
            if (pvars->spin_speed <= plasma_storm_idle_spin_speed_003071C8) {
                pvars->spin_speed = plasma_storm_idle_spin_speed_003071C8;
                D_L01_001DC600_003071C8 = 0;
            }
            break;
        }
        if (moby->in_view != 0) {
            draw_callback_add_003071C8(storm_gun_glow_draw_003071C8, moby);
        }
        pvars->spin_angle = angle_add(pvars->spin_angle, pvars->spin_speed * 0.376991153f);
        pvars->unk_30 = fast_sin(pvars->spin_angle * 0.5f);
        pvars->unk_3C = fast_cos(pvars->spin_angle * 0.5f);
        break;
    }
}
/* localdecomp:end func_L01_003071C8 */

/* localdecomp:start func_L01_00307858 */
__asm__(".extern D_L01_001DC60C, 4");
extern f32 storm_gun_glow_angle_a;
__asm__(".extern D_L01_001DC610, 4");
extern f32 storm_gun_glow_angle_b;
__asm__(".extern D_L01_001DC5F4, 4");
extern f32 plasma_storm_idle_spin_speed;
extern f32 storm_gun_glow_offsets[];
extern u8 storm_gun_arc_wobbles[];
extern vu0_v4 storm_gun_core_position __attribute__((section(".sdata")));
extern void moby_pose_chain(void *, s32, void *, void *);
extern void packet_set_gs_register(int, long);
extern s32 random_next(void);
void storm_gun_arc_wobble(s32 a0, f32 *e, s32 n);
void storm_gun_arc_draw(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls);
void moby_ring_normal(struct Moby *object, vu0_v4 *origin, vu0_v4 *out, f32 radius);
void storm_gun_glow_billboard(s32 unused, s32 target, u32 color, s32 n, f32 scale);
void moby_joint_offset_point(struct Moby *obj, s32 idx, f32 *out, f32 *off);
void storm_gun_sparks_spawn(vu0_v4 *position, s32 count, f32 scale);

/* Draw callback of the Plasma Storm gun: draws the glows at its joints, an orange core that
   trails behind them and grows with the spin speed, and jittering arcs from the core to the
   prongs, with a few sparks now and then. */
void storm_gun_glow_draw(struct Moby *moby) {
    extern void vec4_transform(f32 *, f32 *, f32 *);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length_00307858(f32 *, f32 *, f32);
    extern void vec_spring(void *, void *, s32 *, f32, f32, f32);
    vu0_v4 points[5];
    vu0_v4 offsets[5];
    vu0_v4 joint_matrix[4];
    vu0_v4 ring[4];
    s32 joint_index;
    s32 spring_state;
    struct StormGunGlowVars *pvars;
    s32 i;
    s32 random;

    packet_set_gs_register(0x47, 0x53001);
    pvars = moby->pvar;
    storm_gun_arc_wobble((s32)moby, (f32 *)storm_gun_arc_wobbles, 4);
    joint_index = 0;
    moby_pose_chain(moby, 1, &joint_index, joint_matrix);
    joint_matrix[3].w = 1.0f;
    joint_matrix[3].x = 0.0f;
    joint_matrix[3].y = 0.0f;
    joint_matrix[3].z = 0.0f;
    storm_gun_glow_offsets[4] = fast_sin(storm_gun_glow_angle_a) * 0.015f + 0.4f;
    storm_gun_glow_offsets[6] = fast_cos(storm_gun_glow_angle_a) * 0.0149f;
    storm_gun_glow_offsets[5] = -fast_cos(storm_gun_glow_angle_b) * 0.0151f;
    storm_gun_glow_angle_a = angle_add(storm_gun_glow_angle_a, 0.50265485f);
    storm_gun_glow_angle_b = angle_add(storm_gun_glow_angle_b, 0.4956735f);
    for (i = 0; i < 5; i++) {
        vec4_transform((f32 *)&offsets[i], &storm_gun_glow_offsets[i * 4], (f32 *)joint_matrix);
    }
    moby_joint_offset_point(moby, 0, (f32 *)&points[0], (f32 *)&offsets[0]);
    storm_gun_glow_billboard((s32)moby, (s32)&points[0], 0x7F7F2020, 0x40, 0.11f);
    storm_gun_glow_billboard((s32)moby, (s32)&points[0], 0x7FFF4040, 0x78, 0.05f);
    moby_joint_offset_point(moby, 0, (f32 *)&points[1], (f32 *)&offsets[1]);
    if (storm_gun_core_position.w == -1.0f) {
        storm_gun_core_position = points[1];
        storm_gun_core_position.w = 0.0f;
    } else {
        spring_state = 0;
        vec_spring(&storm_gun_core_position, &points[1], &spring_state, 0.3f, 0.24000001f, 0.6f);
    }
    storm_gun_glow_billboard((s32)moby, (s32)&storm_gun_core_position, 0x7F00397F, 0x40, pvars->unk_0C * 2.25f * 0.082499996f);
    storm_gun_glow_billboard((s32)moby, (s32)&storm_gun_core_position, 0x7F0072FF, 0x78, pvars->unk_0C * 2.25f * 0.0375f);
    moby_joint_offset_point(moby, 1, (f32 *)&points[2], (f32 *)&offsets[2]);
    storm_gun_glow_billboard((s32)moby, (s32)&points[2], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)moby, (s32)&points[2], 0x7FFF4040, 0x78, 0.025f);
    moby_joint_offset_point(moby, 2, (f32 *)&points[3], (f32 *)&offsets[3]);
    storm_gun_glow_billboard((s32)moby, (s32)&points[3], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)moby, (s32)&points[3], 0x7FFF4040, 0x78, 0.025f);
    moby_joint_offset_point(moby, 3, (f32 *)&points[4], (f32 *)&offsets[4]);
    storm_gun_glow_billboard((s32)moby, (s32)&points[4], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)moby, (s32)&points[4], 0x7FFF4040, 0x78, 0.025f);
    storm_gun_arc_draw((s32)moby, &points[0], &storm_gun_core_position, storm_gun_arc_wobbles);
    moby_ring_normal(moby, &storm_gun_core_position, &ring[0], pvars->unk_0C * 0.35f);

    vec_sub_ba(&ring[1], &storm_gun_core_position, &points[2]);
    vec_set_length_00307858((f32 *)&ring[1], (f32 *)&ring[1], 1.0f);
    vec3_cross(&ring[1], &ring[1], &ring[0]);
    vec_set_length_00307858((f32 *)&ring[1], (f32 *)&ring[1], 1.0f);
    vec3_cross(&ring[1], &ring[1], &ring[0]);
    vec_set_length_00307858((f32 *)&ring[1], (f32 *)&ring[1], pvars->unk_0C * 0.45f);
    vec_add_ab(&ring[2], &ring[1], &storm_gun_core_position);
    storm_gun_arc_draw((s32)moby, &points[2], &ring[2], storm_gun_arc_wobbles + 0x80);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[2], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[2], 0x7FFF4040, 0x78, 0.025f);
    if (random_next() % 11 == 0 && pvars->unk_0C > plasma_storm_idle_spin_speed) {
        storm_gun_sparks_spawn(&ring[2], 1, 0.0f);
    }

    vec_sub_ba(&ring[1], &storm_gun_core_position, &points[3]);
    vec_set_length_00307858((f32 *)&ring[1], (f32 *)&ring[1], 1.0f);
    vec3_cross(&ring[1], &ring[1], &ring[0]);
    vec_set_length_00307858((f32 *)&ring[1], (f32 *)&ring[1], 1.0f);
    vec3_cross(&ring[1], &ring[1], &ring[0]);
    vec_set_length_00307858((f32 *)&ring[1], (f32 *)&ring[1], pvars->unk_0C * 0.45f);
    vec_add_ab(&ring[2], &ring[1], &storm_gun_core_position);
    storm_gun_arc_draw((s32)moby, &points[3], &ring[2], storm_gun_arc_wobbles + 0x100);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[2], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[2], 0x7FFF4040, 0x78, 0.025f);
    if (random_next() % 11 == 0 && pvars->unk_0C > plasma_storm_idle_spin_speed) {
        storm_gun_sparks_spawn(&ring[2], 1, 0.0f);
    }

    vec_sub_ba(&ring[1], &storm_gun_core_position, &points[4]);
    vec_set_length_00307858((f32 *)&ring[1], (f32 *)&ring[1], 1.0f);
    vec3_cross(&ring[1], &ring[1], &ring[0]);
    vec_set_length_00307858((f32 *)&ring[1], (f32 *)&ring[1], 1.0f);
    vec3_cross(&ring[1], &ring[1], &ring[0]);
    vec_set_length_00307858((f32 *)&ring[1], (f32 *)&ring[1], pvars->unk_0C * 0.45f);
    vec_add_ab(&ring[2], &ring[1], &storm_gun_core_position);
    storm_gun_arc_draw((s32)moby, &points[4], &ring[2], storm_gun_arc_wobbles + 0x180);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[2], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[2], 0x7FFF4040, 0x78, 0.025f);
    if (random_next() % 11 == 0 && pvars->unk_0C > plasma_storm_idle_spin_speed) {
        storm_gun_sparks_spawn(&ring[2], 1, 0.0f);
    }

    moby_point_position(moby, 1, &ring[3]);
    storm_gun_arc_draw((s32)moby, &ring[3], &points[2], storm_gun_arc_wobbles + 0x180);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[3], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[3], 0x7FFF4040, 0x78, 0.025f);
    moby_point_position(moby, 2, &ring[3]);
    storm_gun_arc_draw((s32)moby, &ring[3], &points[3], storm_gun_arc_wobbles + 0x100);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[3], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[3], 0x7FFF4040, 0x78, 0.025f);
    moby_point_position(moby, 3, &ring[3]);
    storm_gun_arc_draw((s32)moby, &ring[3], &points[4], storm_gun_arc_wobbles + 0x80);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[3], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)moby, (s32)&ring[3], 0x7FFF4040, 0x78, 0.025f);
    if (random_next() % 11 == 0) {
        random = random_next();
        storm_gun_sparks_spawn(&points[1 + random % 4], 1, 0.001f);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00307858 */

/* localdecomp:start func_L01_00308238 */

/* Writes to out the point a fraction t of the way from `from` to `to`, copying an end exactly
   when t is 0 or 1. */
void vec_lerp_exact(void *out, void *from, void *to, f32 t) {
    vu0_v4 delta;

    if (t == 0.0f) {
        *(vu0_q *)out = *(vu0_q *)from;
    } else if (t == 1.0f) {
        *(vu0_q *)out = *(vu0_q *)to;
    } else {
        vec_sub_ba(&delta, to, from);
        vec_scale((f32 *)&delta, (f32 *)&delta, t);
        vec_add_ab(out, from, &delta);
    }
}
/* localdecomp:end func_L01_00308238 */

/* localdecomp:start func_L01_003082D0 */
#include "vu0.h"
/* Point at t (0 to 1) on the cubic running from start to end, where control0 and control1 are
   the neighboring points before start and after end. w is set to 0 except when an end is copied. */
void storm_gun_arc_cubic(f32 *out, f32 *start, f32 *end, f32 *control0, f32 *control1, f32 t) {
    f32 t2, t3;
    f32 a, b, c;
    if (t == 0.0f) {
        *(vu0_q *)out = *(vu0_q *)start;
        return;
    }
    if (t == 1.0f) {
        *(vu0_q *)out = *(vu0_q *)end;
        return;
    }
    t2 = t * t;
    t3 = t2 * t;
    a = (control1[0] - end[0]) - (control0[0] - start[0]);
    b = (control0[0] - start[0]) - a;
    c = end[0] - control0[0];
    out[0] = a * t3 + b * t2 + c * t + start[0];
    a = (control1[1] - end[1]) - (control0[1] - start[1]);
    b = (control0[1] - start[1]) - a;
    c = end[1] - control0[1];
    out[1] = a * t3 + b * t2 + c * t + start[1];
    a = (control1[2] - end[2]) - (control0[2] - start[2]);
    b = (control0[2] - start[2]) - a;
    c = end[2] - control0[2];
    out[2] = a * t3 + b * t2 + c * t + start[2];
    out[3] = 0.0f;
}
/* localdecomp:end func_L01_003082D0 */

/* localdecomp:start func_L01_003083E8 */

/* Advances the wobble of count control-point pairs (32 floats each): turns both sets of three
   angles by their rates and rebuilds the two offset vectors from their sines, cosines and sizes. */
void storm_gun_arc_wobble(s32 owner, f32 *controls, s32 count)
{
    s32 i;
    struct StormGunArcRecord *entry;

    for (i = 0; i < count; i++) {
        entry = &controls[i * 32];
        entry->unk_00 = angle_add(entry->unk_00, entry->unk_0C);
        entry->unk_04 = angle_add(entry->unk_04, entry->unk_10);
        entry->unk_08 = angle_add(entry->unk_08, entry->unk_14);
        entry->unk_24 = angle_add(entry->unk_24, entry->unk_30);
        entry->unk_28 = angle_add(entry->unk_28, entry->unk_34);
        entry->unk_2C = angle_add(entry->unk_2C, entry->unk_38);
        entry->unk_50 = fast_cos(entry->unk_00) * entry->unk_18;
        entry->unk_54 = fast_sin(entry->unk_04) * entry->unk_1C;
        entry->unk_58 = -fast_sin(entry->unk_08) * entry->unk_20;
        entry->unk_60 = fast_cos(entry->unk_24) * entry->unk_3C;
        entry->unk_64 = fast_sin(entry->unk_28) * entry->unk_40;
        entry->unk_68 = -fast_sin(entry->unk_2C) * entry->unk_44;
    }
}
/* localdecomp:end func_L01_003083E8 */

/* localdecomp:start func_L01_00308508 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ vu0_q unk_50;
    /* 0x60 */ vu0_q unk_60;
} LavaPoolsUpdateControls;

/* Builds 10 points along the cubic from start to end, whose control points are the offsets at
   controls+0x50 and controls+0x60 from the two ends, moves each 0.04 units in a random direction
   and draws them as an 11-point strip at alpha 0x80. */
void storm_gun_arc_draw(s32 moby, vu0_v4 *start, vu0_v4 *end, u8 *controls) {
    extern void vec_lerp_exact(void *, void *, void *, f32);
    extern void storm_gun_arc_cubic(f32 *, f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void storm_gun_arc_ribbon(s32, s32, void *, s32);
    vu0_v4 points[11];
    vu0_v4 control0, control1, jitter;
    s32 i;
    f32 t;
    for (i = 0; i < 10; i++) {
        t = (f32)i / 9.0f;
        vec_lerp_exact(&points[i], start, end, t);
        *(vu0_q *)&control0 = ((LavaPoolsUpdateControls *)controls)->unk_50;
        *(vu0_q *)&control1 = ((LavaPoolsUpdateControls *)controls)->unk_60;
        vec_add_ba(&control0, &control0, start);
        vec_add_ba(&control1, &control1, end);
        storm_gun_arc_cubic((f32 *)&points[i], (f32 *)start, (f32 *)end, (f32 *)&control0, (f32 *)&control1, t);
        jitter.w = 0.0f;
        jitter.x = rand_range(-1.0f, 1.0f);
        jitter.y = rand_range(-1.0f, 1.0f);
        jitter.z = rand_range(-1.0f, 1.0f);
        vec_set_length((f32 *)&jitter, (f32 *)&jitter, 0.04f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    storm_gun_arc_ribbon(moby, 0x80, points, 11);
}
/* localdecomp:end func_L01_00308508 */

LINKER_REMNANT("asm/levels", func_L01_003086C8);

/* localdecomp:start func_L01_003086D0 */
/* Takes two points on a circle of the given radius around origin, in the object's local XZ
   plane, and writes to out the unit normal of the triangle they make with origin. */
void moby_ring_normal(struct Moby *moby, vu0_v4 *origin, vu0_v4 *out, f32 radius) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length_003086D0(f32 *, f32 *, f32);
    /* Retail reserves 0xD0 bytes for this point workspace. */
    vu0_v4 circle_points[13];
    vu0_v4 edge0, edge1;
    vu0_v4 *point = (vu0_v4 *)&circle_points;
    s32 i;
    f32 angle = 0.0f;
    for (i = 1; i >= 0; i--, point++) {
        angle = angle_add(angle, 0.5711987018585205f);
        point->w = 0.0f;
        point->y = 0.0f;
        point->x = fast_cos(angle) * radius;
        point->z = -fast_sin(angle) * radius;
        vec_rotate_by_matrix(point, point, moby->matrix);
        vec_add_ab(point, point, origin);
    }
    vec_sub_ba(&edge0, &((vu0_v4 *)&circle_points)[0], origin);
    vec_sub_ba(&edge1, &((vu0_v4 *)&circle_points)[1], origin);
    vec3_cross(out, &edge0, &edge1);
    vec_set_length_003086D0((f32 *)out, (f32 *)out, 1.0f);
}
/* localdecomp:end func_L01_003086D0 */

/* localdecomp:start func_L01_00308808 */
/* Sets points[count - 1] by stepping from points[count - 2] by the same amount as from
   points[count - 3], extending a strip of points by one. */
void storm_gun_strip_extrapolate(vu0_v4 *points, s32 count) {
    vu0_v4 step;
    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L01_00308808 */

/* localdecomp:start func_L01_00308848 */
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern void fx_billboard(s32, s32, s32, s32, f32, f32, f32);

/* Draws a glow billboard of texture 44 at position, with a random alpha between half of
   max_alpha and max_alpha, a random size between 1.5 and 2 times scale and a random roll. */
void storm_gun_glow_billboard(s32 unused, s32 position, u32 color, s32 max_alpha, f32 scale) {
    f32 size;
    color |= rand_int(max_alpha >> 1, max_alpha) << 24;
    size = rand_range(scale * 0.75f, scale);
    size = size + size;
    fx_billboard(position, 44, color, 1, size, 0.08f, rand_angle());
}
/* localdecomp:end func_L01_00308848 */

/* localdecomp:start func_L01_003088D8 */
/* Draws a ribbon through count points that faces the camera: a core of texture 43 and a wider
   glow of texture 14 whose u advances along the strip. alpha is the GS fixed alpha (the glow
   uses a third), and points must have room for one extrapolated point. */
void storm_gun_arc_ribbon(s32 unused, s32 alpha, f32 (*points)[4], s32 count) {
    extern unsigned long fx_tex0_003088D8(s32);
    extern void storm_gun_strip_extrapolate_003088D8(f32 (*)[4], s32);
    extern void storm_gun_quad_init_003088D8(f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec4_transform(f32 *, f32 *, f32 *);
    extern void fx_quad_draw();
    f32 core[36] __attribute__((aligned(16)));
    f32 glow[36] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 core_width[4] __attribute__((aligned(16)));
    f32 glow_width[4] __attribute__((aligned(16)));
    s32 i;
    s32 blue = 0x7FFF0000;
    unsigned long texture;
    f32 u, v;
    f32 u_step;
    texture = fx_tex0_003088D8(43);
    *(unsigned long *)&core[28] = 0;
    *(unsigned long *)&core[32] = 0x0000FF9000000260UL;
    *(unsigned long *)&core[34] = ((unsigned long)(u32)alpha << 32) | 104;
    *(s32 *)&core[17] = 0x7F7F7F7F;
    *(s32 *)&core[16] = 0x7F7F7F7F;
    *(unsigned long *)&core[30] = texture;
    texture = fx_tex0_003088D8(14);
    *(unsigned long *)&glow[28] = 0;
    *(unsigned long *)&glow[32] = 0x0000FF9000000260UL;
    *(unsigned long *)&glow[34] = ((unsigned long)(u32)(alpha / 3) << 32) | 104;
    *(unsigned long *)&glow[30] = texture;
    *(vu0_q *)core_width = 0;
    *(vu0_q *)glow_width = 0;
    core_width[2] = 0.0125f;
    glow_width[2] = 0.053125f;
    *(s32 *)&core[17] = blue;
    *(s32 *)&glow[16] = blue;
    core_width[3] = 1.0f; glow_width[3] = 1.0f;
    storm_gun_strip_extrapolate_003088D8(points, count);
    storm_gun_quad_init_003088D8(core);
    storm_gun_quad_init_003088D8(glow);
    core[20]=0.0f; core[21]=0.0f; core[22]=0.0f; core[23]=1.0f;
    core[24]=1.0f; core[25]=0.0f; core[26]=1.0f; core[27]=1.0f;
    glow[20]=0.0f; glow[21]=0.0f; glow[22]=0.0f; glow[23]=1.0f;
    glow[24]=0.33f; glow[25]=0.0f; glow[26]=0.33f; glow[27]=1.0f;
    vec_sub_ba(axis, points[1], points[0]);
    vec_set_length(axis, axis, 1.0f);
    vec_sub_ab(to_camera, (f32 *)&camera_position, points[0]);
    vec3_cross(side, to_camera, axis);
    vec_set_length(side, side, 1.0f);
    vec3_cross(to_camera, axis, side);
    *(vu0_q *)pos = *(vu0_q *)points[0];
    *(vu0_q *)core = *(vu0_q *)core_width;
    vec_scale(core + 4, core, -1.0f);
    vec4_transform(core, core, axis);
    vec4_transform(core + 4, core + 4, axis);
    *(vu0_q *)glow = *(vu0_q *)glow_width;
    vec_scale(glow + 4, glow, -1.0f);
    vec4_transform(glow, glow, axis);
    vec4_transform(glow + 4, glow + 4, axis);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)&core[8] = *(vu0_q *)core_width;
        vec_scale(core + 12, core + 8, -1.0f);
        *(vu0_q *)&glow[8] = *(vu0_q *)glow_width;
        vec_scale(glow + 12, glow + 8, -1.0f);
        vec_sub_ab(axis, points[i + 1], points[i]);
        vec_set_length(axis, axis, 1.0f);
        vec_sub_ab(to_camera, (f32 *)&camera_position, points[i]);
        vec3_cross(side, to_camera, axis);
        vec_set_length(side, side, 1.0f);
        vec3_cross(to_camera, axis, side);
        *(vu0_q *)pos = *(vu0_q *)points[i];
        vec4_transform(core + 8, core + 8, axis);
        vec4_transform(core + 12, core + 12, axis);
        vec4_transform(glow + 8, glow + 8, axis);
        u_step = 0.33f;
        vec4_transform(glow + 12, glow + 12, axis);
        *(s32 *)&core[19] = 0x7F7F7F7F;
        *(s32 *)&core[18] = 0x7F7F7F7F;
        *(s32 *)&glow[19] = blue;
        *(s32 *)&glow[18] = blue;
        fx_quad_draw(core, 0, 0);
        fx_quad_draw(glow, 0, 0);
        u = i * u_step;
        v = u + u_step;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        glow[20] = u; glow[24] = v; glow[22] = u; glow[26] = v;
        *(vu0_q *)core = *(vu0_q *)&core[8];
        *(vu0_q *)&core[4] = *(vu0_q *)&core[12];
        *(vu0_q *)glow = *(vu0_q *)&glow[8];
        *(vu0_q *)&glow[4] = *(vu0_q *)&glow[12];
    }
}
/* localdecomp:end func_L01_003088D8 */

/* localdecomp:start func_L01_00308D50 */

/* Initializes a textured quad packet: a 4 by 4 square in the x = 0 plane with unit UVs and the
   default GS state. */
void storm_gun_quad_init(RibbonQuad *quad) {
    quad->unk_80 = 0xFF9000000260;
    quad->unk_70 = 0;
    quad->w[0][0] = 0;
    quad->w[1][0] = 0;
    quad->w[2][0] = 1.0f;
    quad->w[3][0] = 1.0f;
    quad->w[0][1] = 0;
    quad->w[1][1] = 1.0f;
    quad->w[2][1] = 0;
    quad->w[3][1] = 1.0f;
    quad->v[0][2] = -2.0f;
    quad->v[1][2] = 2.0f;
    quad->v[2][2] = -2.0f;
    quad->v[3][2] = 2.0f;
    quad->v[0][1] = -2.0f;
    quad->v[1][1] = -2.0f;
    quad->v[2][1] = 2.0f;
    quad->v[3][1] = 2.0f;
    quad->v[0][0] = 0;
    quad->v[1][0] = 0;
    quad->v[2][0] = 0;
    quad->v[3][0] = 0;
    quad->v[0][3] = 1.0f;
    quad->v[1][3] = 1.0f;
    quad->v[2][3] = 1.0f;
    quad->v[3][3] = 1.0f;
}
/* localdecomp:end func_L01_00308D50 */

/* localdecomp:start func_L01_00308DE0 */
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Writes to out the world position of a moby joint moved by offset: the joint's position times
   the moby's scale / 1024, plus offset, rotated and translated by the moby. */
void moby_joint_offset_point(struct Moby *moby, s32 joint, f32 *out, f32 *offset) {
    f32 joint_matrix[4][4];
    s32 joint_index = joint;
    f32 joint_scale = moby->scale * 0.0009765625f;

    moby_pose_chain(moby, 1, &joint_index, joint_matrix);
    vec_scale(out, joint_matrix[3], joint_scale);
    vec_add_ba(out, out, offset);
    vec_rotate_by_matrix(out, out, moby->matrix);
    vec_add_ba(out, out, &moby->position);
}
/* localdecomp:end func_L01_00308DE0 */

/* localdecomp:start func_L01_00308E88 */
#include "vu0.h"
extern vu0_v4 hero_gravity_center;
extern s32 level_custom_gravity;
extern f32 storm_gun_spark_speed_min,storm_gun_spark_speed_max,storm_gun_spark_rise_min,storm_gun_spark_rise_max,storm_gun_spark_size_min,storm_gun_spark_size_max;
__asm__(".extern D_L01_001DC614, 4");
__asm__(".extern D_L01_001DC618, 4");
__asm__(".extern D_L01_001DC61C, 4");
__asm__(".extern D_L01_001DC620, 4");
__asm__(".extern D_L01_001DC624, 4");
__asm__(".extern D_L01_001DC628, 4");
/* Spawns count pairs of blue sparkles at position, spread within 60 degrees of the direction to
   the camera, flattened against the up axis. The last argument scales the ninth argument of the
   particle spawn (probably its acceleration). */
void storm_gun_sparks_spawn(vu0_v4 *position, s32 count, f32 accel) {
    extern void vec_set_length(f32 *,f32 *,f32);
    extern f32 vec3_dot(void *,void *);
    extern void vec_scale(f32 *,f32 *,f32);
    extern f32 rand_range(f32,f32);
    extern s32 rand_below(s32);
    extern void vec_rotate_axis(void *,void *,void *,f32);
    extern struct Particle *particle_spawn_sparkle(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    vu0_v4 velocity, direction, axis, scratch;
    f32 size, angle, frame_accel;
    s32 sign;
    s32 i;
    u8 *particle;
    vec_sub_ab(&direction,&camera_position,position);
    if (!level_custom_gravity) {
        direction.z=0;
        axis.x=0;
        axis.y=0;
        axis.z=1;
        axis.w=1;
    } else {
        vec_sub_ab(&scratch,position,&hero_gravity_center);
        vec_set_length((f32 *)&axis,(f32 *)&scratch,1.0f);
        vec_scale((f32 *)&scratch,(f32 *)&axis,vec3_dot(&axis,&direction));
        vec_sub_ab(&direction,&direction,&scratch);
    }
    for (i=0;i<count;i++) {
        size=rand_range(storm_gun_spark_size_min,storm_gun_spark_size_max);
        sign=rand_below(2);
        if (!sign) sign--;
        angle=rand_range(-1.0471976f,1.0471976f);
        vec_rotate_axis(&velocity,&direction,&axis,angle);
        vec_set_length((f32 *)&velocity,(f32 *)&velocity,rand_range(storm_gun_spark_speed_min,storm_gun_spark_speed_max)*0.020000001415610313f);
        velocity.z=rand_range(storm_gun_spark_rise_min,storm_gun_spark_rise_max)*0.020000001415610313f;
        /* The velocity worked out above is discarded: the sparks start at rest. */
        qzero(&velocity);
        frame_accel=accel*1.44f;
        particle=particle_spawn_sparkle(position,50,size*0.1f,size,0x7F7F2020,0,sign,&velocity,frame_accel,1);
        if(particle) particle[9]=116;
        particle=particle_spawn_sparkle(position,50,size*0.07f,size*0.7f,0x7FFF4040,1,-sign,&velocity,frame_accel,1);
        if(particle) particle[9]=116;
    }
}
/* localdecomp:end func_L01_00308E88 */

/* localdecomp:start func_L01_003090E0 */

extern void set_vector_length_xy(void *, void *, f32);
extern void ball_damage(void *, s32, void *, void *, f32);
extern u8 *hero_moby[];

/* Damages everything within a radius (shot_vars+0x30) of center: the damage is shot_vars+0x2C,
   pushed along the flat direction of the vector at the start of shot_vars, on behalf of moby. */
void shot_blast_damage(struct Moby *moby, struct BlastShotVars *shot_vars, void *center) {
    Query damage;

    damage.owner = moby;
    damage.flags = 0x10000;
    damage.unk_1C = shot_vars->unk_2C;
    damage.unk_20 = 1;
    damage.v.q = *(vu0_q *)&shot_vars->shot_vars;
    set_vector_length_xy(&damage, &damage, 1.0f);
    damage.v.f[2] = 1.0f;
    damage.v.f[3] = 5627.9248046875f;
    damage.unk_18 = 3;
    damage.unk_19 = 2;
    damage.oclass = (u16)moby->oclass;
    ball_damage(center, 1, hero_moby[0], &damage, shot_vars->unk_30);
}
/* localdecomp:end func_L01_003090E0 */

/* localdecomp:start func_L01_003091A8 */
#include "vu0.h"
extern struct Hero hero;
extern vu0_q coll_hit_point_l01[];
/* A shot's tick: move by its velocity (state+0x00); on a hit (a ray against the hero's moby, or
   `coll_sphere_push`'s test) throw blast pieces and damage, outside the 2..1021 box just die, and
   when its life (state+0x14) runs out without the stay flag (state+0x34) throw pieces and die. */
void blast_shot_update(struct Moby *obj) {
    extern void dir_from_angles(vu0_v4 *, f32, f32, f32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void vec_reflect(void *, void *, void *);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void blast_pieces_spawn(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
    extern void shot_blast_damage(struct Moby *, struct BlastShotVars *, void *);
    extern s32 timer_tick_short(void *);
    extern void moby_remove(void *);
    extern void blob_shadow_add(void *, f32);
    struct { vu0_q old, direction, hit; } stack;
    struct Hero *ratchet;
    vu0_q *old_position;
    vu0_q *blast_velocity;
    struct BlastShotVars *state;
    u8 *position;
    state = obj->pvar;
    position = &obj->position;
    old_position = &stack.old;
    *old_position = *(vu0_q *)&obj->position;
    stack.direction = 0;
    ((f32 *)&stack.direction)[2] = 0.1600000113248825f; /* 0x3E23D70B, one ulp above 0.16f */
    dir_from_angles((vu0_v4 *)state, state->length, obj->rotation.z, -obj->rotation.y);
    vec_add_ab(&obj->position, &obj->position, state);
    ratchet = (struct Hero *)((u8 *)&hero);
    if (coll_line(old_position, position, 0, ratchet->body_moby, 0) ||
        coll_sphere_push(position, 1, ratchet->body_moby, 0.3f)) {
        blast_velocity = &stack.direction;
        stack.hit = coll_hit_point_l01[0];
        vec_reflect(blast_velocity, state, coll_hit_point_l01 + 2);
        vec_set_length((f32 *)blast_velocity, (f32 *)blast_velocity, 0.04000000283122063f); /* 0x3D23D70B */
        blast_pieces_spawn(obj, blast_velocity, &stack.hit, 0.0f, 0.0f, 0, 0, 4, 0.0f, 0.0f, -1, 9.0f, 0.4f, 0.0f, 0, 0, -1, 0, 0x1010001);
        shot_blast_damage(obj, state, &stack.hit);
        moby_remove(obj);
        return;
    }
    if (obj->position.x < 2.0f || obj->position.x > 1021.0f ||
        obj->position.y < 2.0f || obj->position.y > 1021.0f ||
        obj->position.z < 2.0f || obj->position.z > 1021.0f) {
        moby_remove(obj);
        return;
    }
    if (state->unk_34 == 0 &&
        (timer_tick_short(state->unk_26) || state->unk_14 < 0.0f)) {
        blast_pieces_spawn(obj, &stack.direction, 0, 0.0f, 0.0f, 0, 0, 4, 0.0f, 0.0f, -1, 9.0f, 0.4f, 0.0f, 0, 0, -1, 0, 0x1010001);
        moby_remove(obj);
        return;
    }
    state->unk_14 -= state->length;
    blob_shadow_add(obj, 0.2f);
}
/* localdecomp:end func_L01_003091A8 */

/* localdecomp:start func_L01_003094A0 */
typedef union {
    vu0_q q;
    f32 f[4];
} CameraVolumeDirection;
/* struct CameraVolumeSlot (structs/camera.h) */
typedef struct {
    f32 distance;
    f32 height;
    f32 look_height;
    f32 tilt;
    f32 fov;
    f32 drag;
    u8 look_blend;
    u8 look_blend2;
    s16 stick_lock;
    u8 priority;
    u8 in_use;
    u8 steer;
    u8 steer_idle;
    CameraVolumeDirection direction;
    s16 rest_timer;
    s16 rest_frames;
} CameraVolumeSlot;
/* struct CameraVolumePvars (structs/camera.h) */
typedef struct {
    s32 cuboid;
    f32 distance;
    f32 height;
    f32 look_height;
    f32 tilt;
    f32 fov;
    f32 drag;
    s16 stiff_look;
    s16 stick_lock;
    u8 priority;
    u8 in_use;
    u8 steer;
    u8 steer_idle;
    s16 rest_timer;
    s16 rest_frames;
    s32 inside;
    CameraVolumeSlot *slot;
    CameraVolumeDirection direction;
    s32 group;
} CameraVolumePvars;

/*
 * Copies a camera volume moby's pvars that are set (-1 or 0 meaning unset) into the follow
 * camera's override slot it holds.
 */
void camera_volume_fill(struct Moby *volume)
{
    CameraVolumePvars *pvars = volume->pvar;
    f32 unset = -1.0f;

    if (pvars->distance != unset) {
        pvars->slot->distance = pvars->distance;
    }
    if (pvars->height != unset) {
        pvars->slot->height = pvars->height;
    }
    if (pvars->look_height != unset) {
        pvars->slot->look_height = pvars->look_height;
    }
    if (pvars->tilt != unset) {
        pvars->slot->tilt = pvars->tilt;
    }
    if (pvars->fov != unset) {
        pvars->slot->fov = pvars->fov;
    }
    if (pvars->drag != unset) {
        pvars->slot->drag = pvars->drag;
    }
    if (pvars->stiff_look != -1) {
        pvars->slot->look_blend = pvars->stiff_look;
    }
    if (pvars->stick_lock != -1) {
        pvars->slot->stick_lock = pvars->stick_lock;
    }
    if (pvars->priority != 0) {
        pvars->slot->priority = pvars->priority;
    }
    if (pvars->in_use != 0) {
        pvars->slot->in_use = pvars->in_use;
    }
    if (pvars->steer != 0) {
        pvars->slot->steer = pvars->steer;
    }
    if (pvars->steer_idle != 0) {
        pvars->slot->steer_idle = pvars->steer_idle;
    }
    if (pvars->rest_timer != -1) {
        pvars->slot->rest_timer = pvars->rest_timer;
    }
    if (pvars->rest_frames != -1) {
        pvars->slot->rest_frames = pvars->rest_frames;
    }
    if (pvars->direction.f[0] != unset) {
        pvars->slot->direction.q = pvars->direction.q;
    }
}
/* localdecomp:end func_L01_003094A0 */

/* localdecomp:start func_L01_00309628 */
extern u8 hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 camera_volume_add(s32, s32);
extern void camera_volume_remove(s32, s32);
extern void camera_volume_fill(struct Moby *);

/* Update of a camera volume moby: while the hero is inside its cuboid and its moby group still
   has members, holds a follow camera override slot filled from its settings, and releases it
   otherwise. */
void camera_volume_update(struct Moby *moby) {
    struct CameraVolumeVars *pvars = moby->pvar;
    if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0 && pvars->unk_28 == 0) {
        if (moby_group_count(pvars->group, -1, 0) != 0) {
            pvars->volume = camera_volume_add(0, 5);
            pvars->unk_28 = 1;
            camera_volume_fill(moby);
            return;
        }
    }
    if (pvars->unk_28 != 0) {
        if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) == 0 || moby_group_count(pvars->group, -1, 0) == 0) {
            camera_volume_remove(0, pvars->volume);
            pvars->unk_28 = 0;
        }
    }
}
/* localdecomp:end func_L01_00309628 */

/* localdecomp:start func_L01_00309708 */
extern StormTargetFilter storm_ball_target_filter;
extern struct WeaponRow weapon_table_l01_00309708[];
extern s32 storm_ball_count;
__asm__(".extern D_L01_001DC630, 4");
/* Plasma Storm ball update: flies it while damaging what it meets and sending arcs to up to 15
   nearby targets; when its time runs out it shrinks for 33 frames, then waits for its arcs to
   finish and removes itself, its light and its effects. */
void storm_ball_update(struct Moby *ball) {
    extern u8 *storm_ball_move(struct Moby *);
    extern void vec_set_length_00309708(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void weapon_acid_mod(void *, s32, s32);
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, f32, void *, void *, s32, void *, f32, s32, void *, s32, s32, s32);
    extern s32 target_claimed_free(struct Moby *,u8 *);
    extern void target_claim(struct Moby *,u8 *,s32);
    extern void coil_arc_add(struct Moby *,struct Moby *,s32);
    extern s32 timer_tick(void *);
    extern f32 rand_range(f32,f32);
    extern struct Particle *particle_spawn_sparkle(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    extern void gravity_up(void *,void *);
    extern void coil_arc_sparks(f32 *,f32 *,s32,u32);
    extern void projectile_curve_release(s32);
    extern void target_claims_release(struct Moby *);
    extern void light_remove(s32);
    extern void moby_remove(void *);
    extern void coil_arcs_update(struct Moby *);
    extern void storm_bolts_update(struct Moby *);
    extern void storm_ball_draw(struct Moby *);
    extern void draw_callback_add(void *, void *);
    StormTargetFilter filter=storm_ball_target_filter;
    u8 *targets[15];
    vu0_v4 push;
    Query damage;
    s32 target_count;
    struct StormVars *pvars=ball->pvar;
    u8 *hit_moby;
    s32 i;
    u8 **target_slot;
    switch(ball->state) {
    case 0: case 1:
        pvars->radius+=(0.6f-pvars->radius)*0.125f;
        hit_moby=storm_ball_move(ball);
        if(hit_moby) {
            push=pvars->velocity;
            vec_set_length_00309708(&push,&push,0.04000000283f);
            damage_info_fill(&damage,ball,0x410000,((struct WeaponRow *)((s32)weapon_table_l01_00309708+plasma_coil_weapon_row*0xF0))->damage,&push);
            damage.unk_18=1;damage.unk_19=3;
            damage.oclass=(u16)ball->oclass;
            damage_queue(hit_moby,&damage);
            weapon_acid_mod(hit_moby,0xA0,(s32)ball->parent);
        }
        target_slot=targets;
        gun_aim_target(&ball->position,ball->matrix,6.283185482f,6.283185482f,15.0f,0.0f,&target_count,target_slot,15,0,0.0f,0,&filter,1,-1,0);
        for(i=0;i<target_count;i++,target_slot++) {
            if(pvars->timer2<15 && target_claimed_free(ball,*target_slot)) {
                target_claim(ball,*target_slot,120);
                coil_arc_add(ball,*target_slot,10);
                moby_play_sound(0,0,ball);
            }
        }
        if(timer_tick(&pvars->timer)) { ball->state=2; pvars->timer=33; }
        break;
    case 2:
        storm_ball_move(ball);
        pvars->radius=((f32)pvars->timer/40.0f)*0.59000003338f+0.01f;
        ball->position.x+=rand_range(-0.1f,0.1f);
        ball->position.y+=rand_range(-0.1f,0.1f);
        ball->position.z+=rand_range(-0.1f,0.1f);
        qzero(&push);
        particle_spawn_sparkle(&ball->position,50,0.15f,1.5f,0x4FFF0000,0,2,&push,0.002f,1);
        particle_spawn_sparkle(&ball->position,50,0.125f,1.25f,0x7FFFFFFF,0,2,&push,0.002f,1);
        if(timer_tick(&pvars->timer)) ball->state=3;
        break;
    case 3:
        if(pvars->timer2==0 && pvars->bolt_count==0) {
            gravity_up(&ball->position,&damage);
            coil_arc_sparks(&ball->position.x,(f32 *)&damage,6,0x72FF);
            coil_arc_sparks(&ball->position.x,(f32 *)&damage,6,0xFF0000);
            projectile_curve_release(pvars->curve);
            target_claims_release(ball);
            { s32 light=pvars->light;
            storm_ball_count--;
            if(light!=-1) light_remove(light); }
            moby_remove(ball);
            return;
        }
        break;
    }
    coil_arcs_update(ball);
    storm_bolts_update(ball);
    draw_callback_add(storm_ball_draw,ball);
}
/* localdecomp:end func_L01_00309708 */

/* localdecomp:start func_L01_00309B70 */
/* Ends a storm ball early by putting it in state 3, where it is removed once its arcs have
   finished. */
void storm_ball_end(struct Moby *ball) {
    ball->state = 3;
}
/* localdecomp:end func_L01_00309B70 */

/* localdecomp:start func_L01_00309B80 */
typedef struct {
    vu0_q velocity; /* u a frame */
    u8 pad10[0x10];
    vu0_q start_velocity;
    u8 pad30[4];
    s32 fly_ticks;          /* 0x34 */
    u8 pad38[8];
    s32 level;              /* 0x40 */
    s32 gun_class;          /* 0x44 */
    u8 pad48[4];
    f32 radius;
    s32 curve;
    s32 arc_count;
    s32 bolt_count;
    s32 light;              /* 0x5C */
} StormBallVars;

__asm__(".extern D_L01_001DC630, 4");
extern struct Moby *moby_spawn(s32, s32);
extern f32 vec_length(void *);
extern void aim_bend_to_point(f32 speed, f32 range, f32 max_angle, void *out, void *from);
extern s32 projectile_curve_acquire(struct Moby *ball, s32 a1, f32 x, f32 y, f32 z);
extern s32 light_add_floats(void *pos, f32 radius, f32 x, f32 r, f32 g, f32 b);
extern void mat3_from_euler_vu0(void *matrix, void *rotation);

/*
 * Throws the Plasma Storm's ball (class 0x9A9) from pos at velocity (1/3 u a frame along the aim),
 * for 100 frames (120 at 60 Hz); in the aiming camera modes the velocity is bent toward the aim
 * point. A light and a random spin go with it.
 */
struct Moby *storm_ball_spawn(struct Moby *gun, s32 level, vu0_q *pos, vu0_q *velocity)
{
    struct Moby *ball = moby_spawn(0x9A9, 0x80);
    struct StormBallVars *pvars;
    f32 one;
    f32 zero;

    if (ball != 0) {
        ball->update_dist = 0xFF;
        ball->draw_dist = 0x1FF;
        ball->mode_flags |= 0x100;
        pvars = ball->pvar;
        pvars->gun_class = gun->oclass;
        pvars->level = level;
        pvars->fly_ticks = 100;
        pvars->radius = 0.01f;
        *(vu0_q *)&ball->position = *pos;
        /* the hero's camera mode (hero + 0x16B0): not the follow camera */
        if (hero.look_cam_mode != 0) {
            /* within 35 u, turned at most 80 degrees */
            aim_bend_to_point(vec_length(velocity), 35.0f, 1.3962634f, velocity, &ball->position);
        }
        *(vu0_q *)&pvars->velocity = *velocity;
        one = 1.0f;
        zero = 0.0f;
        *(vu0_q *)&pvars->start_velocity = *velocity;
        pvars->curve = projectile_curve_acquire(ball, 0, one, one, one);
        pvars->arc_count = 0;
        pvars->bolt_count = 0;
        ball->state = 0;
        storm_ball_count++;
        /* a light in (0.25, 0.14, 1.0) */
        pvars->light = light_add_floats(&ball->position, zero, zero, 0.25f, 0.14f, one);
        ball->rotation.x = rand_angle();
        ball->rotation.y = rand_angle();
        ball->rotation.z = rand_angle();
        ball->rotation.w = zero;
        mat3_from_euler_vu0(ball->matrix, &ball->rotation);
    }
    return ball;
}
/* localdecomp:end func_L01_00309B80 */

/* localdecomp:start func_L01_00309D28 */
extern u8 *coll_hit_moby[];
extern StormCollisionContact coll_hit_point_l01_00309D28[1];
extern struct LightSlots light_slots[];
/*
 * A storm ball's update: spins, moves, bounces off what it hits with sparks (returning the moby it
 * hit, if any), keeps its light flickering and dies outside the level's bounds. Moves the ball of
 * the Plasma Storm: turns it to its target and bounces it off walls. Returns the moby that it hit.
 */
u8 *storm_ball_move(struct Moby *ball) {
    extern f32 angle_sub(f32, f32);
    extern void projectile_curve_update(s32, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void carry_vector_if_platform(void *, void *);
    extern void dir_turn_towards(void *, void *, void *, s32, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_reflect(void *, void *, void *);
    extern f32 vec3_dot(void *, void *);
    extern void coil_arc_sparks(void *, void *, s32, u32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void storm_bolt_add(struct Moby *, s32);
    vu0_v4 old_position, normal, component, tangent;
    struct StormVars *pvars = ball->pvar;
    u8 *hit_moby = 0;
    struct Moby *target;
    struct LightSlots *light;
    f32 flicker;
    ball->rotation.x = angle_add(ball->rotation.x, 0.06283185631036758f);
    ball->rotation.y = angle_sub(ball->rotation.y, 0.015707964077591896f);
    *(s32 *)&ball->rotation.w = 0;
    mat3_from_euler_vu0(ball->matrix, &ball->rotation);
    old_position = ball->position;
    projectile_curve_update(pvars->curve, pvars, 0);
    vec_add_ab(&ball->position, pvars, &ball->position);
    if (hero_ground_carry_check()) vec_copy_unless_flag(&ball->position, &ball->position);
    carry_vector_if_platform(pvars, pvars);
    if (level_custom_gravity == 0 && vec_length(pvars) != 0.0f && vec_length(&pvars->unk_20) != 0.0f) {
        dir_turn_towards(pvars, pvars, &pvars->unk_20, 0, 0.075f);
    }
    if (coll_sphere_push(&ball->position, 0, ball, pvars->radius)) {
        target = coll_hit_moby[0];
        if (target != 0 && target != hero_moby[0] && target->oclass != 0x5CA) {
            if (target->mode_flags & 0x1000) hit_moby = target;
        }
        *(vu0_q *)&ball->position = *(vu0_q *)&coll_hit_point_l01_00309D28[0].position;
        vec_scale((f32 *)&normal, (f32 *)&coll_hit_point_l01_00309D28[0].normal, 0.0009765625f);
        vec_set_length((void *)&normal, (void *)&normal, 1.0f);
        vec_reflect(pvars, pvars, &normal);
        { f32 dot = vec3_dot(pvars, &normal);
          vec_scale((f32 *)&component, (f32 *)&normal, dot); }
        vec_sub_ba(&tangent, pvars, &component);
        vec_scale((f32 *)pvars, (f32 *)&component, 0.85f);
        vec_add_ab(pvars, &tangent, pvars);
        vec_scale(&pvars->unk_20.x, &pvars->unk_20.x, 0.95f);
        coil_arc_sparks(&coll_hit_point_l01_00309D28[0].other, &normal, 6, 0x72FF);
        coil_arc_sparks(&coll_hit_point_l01_00309D28[0].other, &normal, 6, 0xFF0000);
        moby_play_sound(1, 0, ball);
    }
    if (pvars->light != -1) {
        light = light_slots + pvars->light;
        *(vu0_v4 *)&light->pos = ball->position;
        light->w = 4.0f;
        light->red = 0.25f;
        light->green = 0.14f;
        light->blue = 1.0f;
        light->x = 0;
        flicker = rand_range(-0.1f, 0.1f);
        light->red += flicker;
        light->green += flicker;
        light->blue += flicker;
    }
    if (ball->position.x < 2.0f || ball->position.x > 1021.0f ||
        ball->position.y < 2.0f || ball->position.y > 1021.0f ||
        ball->position.z < 2.0f || ball->position.z > 1021.0f) {
        ball->state = 3;
        ball->position = old_position;
    }
    if (pvars->bolt_count < 8) storm_bolt_add(ball, (rand_int(8, 20) * 5 + 2) / 6);
    return hit_moby;
}
/* localdecomp:end func_L01_00309D28 */

/* localdecomp:start func_L01_0030A130 */
__asm__(".extern D_L01_001DC630, 4");
/* True when two storm balls are out, which is the most allowed. */
s32 storm_balls_at_limit(void) {
    return storm_ball_count == 2;
}
/* localdecomp:end func_L01_0030A130 */

/* localdecomp:start func_L01_0030A140 */


extern struct StormArcs storm_arcs[30];
extern StormBoltOwnerView storm_bolts[16];

/* Frees all 30 storm arcs and 16 bolts and zeroes the storm ball count. */
void storm_effects_reset(void) {
    s32 i;
    for (i = 29; i >= 0; i--) {
        storm_arcs[i].unk_8C = 0;
    }
    for (i = 15; i >= 0; i--) {
        storm_bolts[i].a = 0;
    }
    storm_ball_count = 0;
}
/* localdecomp:end func_L01_0030A140 */

/* localdecomp:start func_L01_0030A198 */
extern int rand_int(int, int);
extern void storm_arcs_draw(void *);
extern void storm_bolts_draw(void *);

/* Draw callback of a storm ball: five layered glow billboards sized by pvars+0x4C, then the
   ball's arcs and bolts. */
void storm_ball_draw(struct Moby *ball) {
    struct StormBallVars *pvars = ball->pvar;

    packet_set_gs_register(71, 0x53001);
    ((void (*)(void *, int, int, int, f32, f32, f32))fx_billboard)(&ball->position, 44, (rand_int(128, 200) << 24) | 0x72FF, 1,
                  rand_range(0.38500002f, 0.415f) * pvars->radius, -0.01f, rand_angle());
    ((void (*)(void *, int, int, int, f32, f32, f32))fx_billboard)(&ball->position, 45, (rand_int(4, 40) << 24) | 0xDDB973, 1,
                  pvars->radius * 1.225f, 0.0f, rand_angle());
    ((void (*)(void *, int, int, int, f32, f32, f32))fx_billboard)(&ball->position, 41, (rand_int(4, 40) << 24) | 0xDDB973, 1,
                  pvars->radius * 0.6f, 0.0f, rand_angle());
    ((void (*)(void *, int, int, int, f32, f32, f32))fx_billboard)(&ball->position, 42, (rand_int(4, 45) << 24) | 0xDDB973, 1,
                  rand_range(0.975f, 1.025f) * pvars->radius, 0.0f, rand_angle());
    ((void (*)(void *, int, int, int, f32, f32, f32))fx_billboard)(&ball->position, 42, (rand_int(4, 45) << 24) | 0xDDB973, 1,
                  rand_range(0.975f, 1.025f) * pvars->radius, 0.0f, rand_angle());
    storm_arcs_draw(ball);
    storm_bolts_draw(ball);
    packet_set_gs_register(71, 0x5360B);
}
/* localdecomp:end func_L01_0030A198 */

/* localdecomp:start func_L01_0030A3E8 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 scale;
} LavaPoolsUpdateDamageRecord;

/* Takes a free slot among the 30 storm arcs and sends an arc from ball to target, reaching it in
   duration frames; the end point is raised along the target's up axis by the height in its
   damage record. */
void coil_arc_add(struct Moby *ball, struct Moby *target, s32 duration) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern u8 *moby_damage_record(void *);
    extern void moby_gravity_up(void *, f32 *, s32);
    extern void vec_scale(f32 *, f32 *, f32);
    struct StormVars *pvars=ball->pvar;
    struct CoilArcAddRecord *arc;
    u8 *arcs=(u8 *)storm_arcs;
    LavaPoolsUpdateDamageRecord *damage_record;
    f32 up[4];
    s32 i;
    for(i=0;i<30;i++) {
        arc=(struct CoilArcAddRecord *)(i*0xa0+(u32)arcs);
        if (arc->ball) continue;
        arc->ball=ball;
        ++pvars->timer2;
        arc->position=ball->position;
        arc->unk_40=rand_range(-3.1415927f,3.1415927f);
        arc->unk_44=rand_range(-3.1415927f,3.1415927f);
        arc->unk_48=rand_range(-3.1415927f,3.1415927f);
        arc->unk_64=rand_range(-3.1415927f,3.1415927f);
        arc->unk_68=rand_range(-3.1415927f,3.1415927f);
        arc->unk_6C=rand_range(-3.1415927f,3.1415927f);
        arc->unk_4C=rand_range_signed(0.001f,0.005f);
        arc->unk_50=rand_range_signed(0.001f,0.005f);
        arc->unk_54=rand_range_signed(0.001f,0.005f);
        arc->unk_70=rand_range_signed(0.001f,0.005f);
        arc->unk_74=rand_range_signed(0.001f,0.005f);
        arc->unk_78=rand_range_signed(0.001f,0.005f);
        arc->unk_58=rand_range(3.25f,4.75f);
        arc->unk_5C=rand_range(3.25f,4.75f);
        arc->unk_60=rand_range(3.25f,4.75f);
        arc->unk_7C=rand_range(3.25f,4.75f);
        arc->unk_80=rand_range(3.25f,4.75f);
        arc->unk_84=rand_range(3.25f,4.75f);
        arc->duration_94=duration;
        arc->duration_98=duration;
        qzero(arc);
        qzero(&arc->unk_10);
        arc->unk_88=17;
        arc->target=target;
        arc->unk_9C=0;
        damage_record=moby_damage_record(target);
        if (damage_record) {
            moby_gravity_up(target,up,1);
            vec_scale(up,up,damage_record->scale);
            vec_add_ba(&arc->position2,up,(u8 *)target+0x10);
        } else {
            arc->position2=target->position;
        }
        break;
    }
}
/* localdecomp:end func_L01_0030A3E8 */

/* localdecomp:start func_L01_0030A670 */
extern struct WeaponRow weapon_table_l01_0030A670[];
extern struct ItemWeaponRows item_weapon_rows_0030A670;
/* Updates a storm ball's arcs: wobbles their control offsets (100 times faster while still
   traveling), moves the far end towards the target, damages the target when the arc arrives and
   frees the arc after its linger time. */
void coil_arcs_update(struct Moby *ball) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern u8 *moby_damage_record_0030A670(void *);
    extern void moby_gravity_up(void *, f32 *, s32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 timer_tick(void *);
    extern void vec_set_length_0030A670(void *, void *, f32);
    extern void damage_info_fill_0030A670(void *, struct Moby *, s32, f32, void *);
    extern void damage_queue_0030A670(u8 *, void *);
    extern void weapon_acid_mod_0030A670(u8 *, s32, s32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void coil_arc_sparks_0030A670(void *, void *, s32, s32);
    vu0_v4 push;
    Query damage;
    struct StormVars *pvars = ball->pvar;
    s32 i;
    StormArc *arc;
    LavaPoolsUpdateDamageRecord *damage_record;
    for (i = 0; i < 30; i++) {
        arc = (StormArc *)(i * sizeof(StormArc) + (u32)storm_arcs);
        if (arc->owner != ball) continue;
        arc->start = ball->position;
        if (arc->timer) {
            arc->phase[0] = angle_add(arc->phase[0], arc->rate[0] * 100.0f);
            arc->phase[1] = angle_add(arc->phase[1], arc->rate[1] * 100.0f);
            arc->phase[2] = angle_add(arc->phase[2], arc->rate[2] * 100.0f);
            arc->phase2[0] = angle_add(arc->phase2[0], arc->rate2[0] * 100.0f);
            arc->phase2[1] = angle_add(arc->phase2[1], arc->rate2[1] * 100.0f);
            arc->phase2[2] = angle_add(arc->phase2[2], arc->rate2[2] * 100.0f);
        } else {
            arc->phase[0] = angle_add(arc->phase[0], arc->rate[0]);
            arc->phase[1] = angle_add(arc->phase[1], arc->rate[1]);
            arc->phase[2] = angle_add(arc->phase[2], arc->rate[2]);
            arc->phase2[0] = angle_add(arc->phase2[0], arc->rate2[0]);
            arc->phase2[1] = angle_add(arc->phase2[1], arc->rate2[1]);
            arc->phase2[2] = angle_add(arc->phase2[2], arc->rate2[2]);
        }
        arc->first.x = fast_cos(arc->phase[0]) * arc->scale[0];
        arc->first.y = fast_sin(arc->phase[1]) * arc->scale[1];
        arc->first.z = -fast_sin(arc->phase[2]) * arc->scale[2];
        arc->second.x = fast_cos(arc->phase2[0]) * arc->scale2[0];
        arc->second.y = fast_sin(arc->phase2[1]) * arc->scale2[1];
        arc->second.z = -fast_sin(arc->phase2[2]) * arc->scale2[2];
        if (arc->target) {
            damage_record = moby_damage_record_0030A670(arc->target);
            if (damage_record != 0) {
                moby_gravity_up(arc->target, (f32 *)&push, 1);
                vec_scale((f32 *)&push, (f32 *)&push, damage_record->scale);
                vec_add_ab(&arc->end, &push, arc->target + 0x10);
            } else {
                arc->end = ((struct Moby *)arc->target)->position;
            }
            vec3_lerp(&arc->end, &arc->start, &arc->end, 1.0f - (f32)arc->timer / (f32)arc->duration);
        }
        if (timer_tick(&arc->timer)) {
            if (((struct Moby *)arc->target)->collision && !arc->done) {
                vec_sub_ab(&push, &arc->end, &arc->start);
                vec_set_length_0030A670(&push, &push, 0.040000002831220627f);
                damage_info_fill_0030A670(&damage, ball, 0x410000, ((struct WeaponRow *)(item_weapon_rows_0030A670.weapon * sizeof(struct WeaponRow) + (u32)weapon_table_l01_0030A670))->damage_more[0], &push);
                damage.unk_18 = 1;
                damage.unk_19 = 3;
                damage.oclass = (u16)ball->oclass;
                damage_queue_0030A670(arc->target, &damage);
                weapon_acid_mod_0030A670(arc->target, 160, (s32)ball->parent);
                moby_play_sound(1, 0, ball);
                vec_set_length_0030A670(&push, &push, -1.0f);
                coil_arc_sparks_0030A670(&arc->end, &push, 9, 0xFF0000);
                arc->done = 1;
            }
            if (timer_tick(&arc->delay)) {
                arc->owner = 0;
                (pvars->timer2)--;
            }
        }
    }
}
/* localdecomp:end func_L01_0030A670 */

/* localdecomp:start func_L01_0030AA38 */

/* Draws every arc of a storm ball, adding two glows at the far end of those that have arrived. */
void storm_arcs_draw(void *ball) {
    extern void storm_arc_draw(void *, struct StormArcs *);
    struct StormArcs *arc;
    u32 orange = 0x103080;
    u32 white = 0xFFFFFF;
    s32 i;
    s32 orange_color, white_color;

    for (i = 0; i < 30; i++) {
        arc = &storm_arcs[i];
        if ((void *)arc->unk_8C == ball) {
            storm_arc_draw(ball, arc);
            if (arc->unk_94 == 0) {
                orange_color = (rand_int(80, 96) << 24) | orange;
                fx_billboard((s32)(arc->unk_30), 49, orange_color, 1, 0.5f, 0.15f, rand_angle());
                white_color = (rand_int(80, 96) << 24) | white;
                fx_billboard((s32)(arc->unk_30), 49, white_color, 1, 0.3f, 0.151f, rand_angle());
            }
        }
    }
}
/* localdecomp:end func_L01_0030AA38 */

/* localdecomp:start func_L01_0030AB70 */
/* Initializes a textured quad packet: a 4 by 4 square in the x = 0 plane with unit UVs and the
   default GS state. */
void storm_quad_init(struct StormQuadRecord *quad)
{
    quad->unk_80 = 0xFF9000000260;
    quad->unk_70 = 0;
    quad->unk_50 = 0.0f;
    quad->unk_54 = 0.0f;
    quad->unk_58 = 1.0f;
    quad->unk_5C = 0.0f;
    quad->unk_60 = 0.0f;
    quad->unk_64 = 1.0f;
    quad->unk_68 = 1.0f;
    quad->unk_6C = 1.0f;
    quad->unk_08 = -1.0f;
    quad->unk_18 = 1.0f;
    quad->unk_28 = -1.0f;
    quad->unk_38 = 1.0f;
    quad->unk_04 = -1.0f;
    quad->unk_24 = 1.0f;
    quad->unk_34 = 1.0f;
    quad->unk_00 = 0.0f;
    quad->unk_10 = 0.0f;
    quad->unk_20 = 0.0f;
    quad->unk_30 = 0.0f;
    quad->unk_0C = 1.0f;
    quad->unk_1C = 1.0f;
    quad->unk_14 = -1.0f;
    quad->unk_2C = 1.0f;
    quad->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_0030AB70 */

/* localdecomp:start func_L01_0030ABF8 */
/* Point at t (0 to 1) on the cubic running from start to end, where control0 and control1 are
   the neighboring points before start and after end. w is set to 0 except when an end is copied. */
void storm_arc_cubic(f32 *out, f32 *start, f32 *end, f32 *control0, f32 *control1, f32 t)
{
    f32 t2, t3, a, b, c;
    if (t == 0.0f) {
        *(vu0_q *)out = *(vu0_q *)start;
        return;
    }
    if (t == 1.0f) {
        *(vu0_q *)out = *(vu0_q *)end;
        return;
    }
    t2 = t * t;
    t3 = t2 * t;
    a = (control1[0] - end[0]) - (control0[0] - start[0]);
    b = (control0[0] - start[0]) - a;
    c = end[0] - control0[0];
    out[0] = a * t3 + b * t2 + c * t + start[0];
    a = (control1[1] - end[1]) - (control0[1] - start[1]);
    b = (control0[1] - start[1]) - a;
    c = end[1] - control0[1];
    out[1] = a * t3 + b * t2 + c * t + start[1];
    a = (control1[2] - end[2]) - (control0[2] - start[2]);
    b = (control0[2] - start[2]) - a;
    c = end[2] - control0[2];
    out[2] = a * t3 + b * t2 + c * t + start[2];
    out[3] = 0.0f;
}
/* localdecomp:end func_L01_0030ABF8 */

/* localdecomp:start func_L01_0030AD10 */
#include "vu0.h"
/* Builds 16 points along the cubic from arc+0x20 to arc+0x30 (control offsets at arc+0x00 and
   arc+0x10 from the two ends), moves each 0.075 units in a random direction and draws them as a
   17-point bolt, with alpha 64 to 128 when arc+0x88 is at least 8, else 0 to 64. */
void storm_arc_draw(u8 *ball, struct StormArcRecord *arc)
{
    extern void storm_arc_cubic(f32 *, f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern s32 rand_int(s32, s32);
    extern void storm_bolt_ribbon(u8 *, s32, vu0_v4 *, s32);
    vu0_v4 points[17];
    vu0_v4 control0, control1, jitter;
    s32 i;
    for (i = 0; i < 16; i++) {
        control0 = arc->control;
        control1 = arc->control2;
        vec_add_ba(&control0, &control0, &arc->unk_20);
        vec_add_ba(&control1, &control1, &arc->unk_30);
        storm_arc_cubic((f32 *)&points[i], &arc->unk_20.x, &arc->unk_30.x,
                          (f32 *)&control0, (f32 *)&control1, (f32)i / 15.0f);
        jitter.w = 0;
        jitter.x = rand_range(-0.5f, 0.5f);
        jitter.y = rand_range(-0.5f, 0.5f);
        jitter.z = rand_range(-0.5f, 0.5f);
        vec_set_length((f32 *)&jitter, (f32 *)&jitter, 0.075f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    if (arc->unk_88 >= 8)
        storm_bolt_ribbon(ball, rand_int(64, 128), points, 17);
    else
        storm_bolt_ribbon(ball, rand_int(0, 64), points, 17);
}
/* localdecomp:end func_L01_0030AD10 */

/* localdecomp:start func_L01_0030AED8 */
/* Sets points[count - 1] by stepping from points[count - 2] by the same amount as from
   points[count - 3], extending a strip of points by one. */
void storm_strip_extrapolate(vu0_v4 *points, s32 count) {
    vu0_v4 step;
    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L01_0030AED8 */

/* localdecomp:start func_L01_0030AF18 */
typedef struct {
    vu0_v4 v[4];
    u32 color[4];
    f32 uv[4][2];
    long tag70, texture, tag80, tag88;
} StormArcRibbonPacket;
/*
 * Draws a blue lightning bolt along points[0..count) as two ribbons (a thin core and a wider glow
 * at a third of the alpha), the colours shading toward the tip and the glow's u scrolling. Draws a
 * bolt of the Plasma Storm along its points, as a bright core in a wider glow.
 */
void storm_bolt_ribbon(u8 *owner, s32 alpha, vu0_v4 *points, s32 count) {
    extern long fx_tex0(s32);
    extern f32 rand_range(f32, f32);
    extern void storm_strip_extrapolate(vu0_v4 *, s32);
    extern void storm_quad_init(struct StormQuadRecord *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern u32 colour_lerp(u32, u32, f32);
    extern void fx_quad_draw(FxQuadPacket *, f32 *, s32);
    StormArcRibbonPacket core, glow;
    vu0_v4 basis[4];
    vu0_v4 core_width, glow_width;
    s32 i;
    u32 glow_color;
    f32 u0, u1, t;
    glow_color = 0x400072FF;
    core.texture = fx_tex0(43);
    core.tag80 = 0xFF9000000260L;
    core.tag88 = ((unsigned long)alpha << 32) | 0x68;
    core.tag70 = 0;
    core.color[1] = 0x7F0072FF;
    core.color[0] = 0x7F0072FF;
    i = 1;
    glow.texture = fx_tex0(43);
    glow.tag88 = ((unsigned long)(alpha / 3) << 32) | 0x68;
    glow.tag80 = 0xFF9000000260L;
    glow.color[1] = glow_color;
    glow.color[0] = glow_color;
    glow.tag70 = 0;
    *(vu0_q *)&core_width = 0;
    *(vu0_q *)&glow_width = 0;
    core_width.w = 1.0f;
    glow_width.w = 1.0f;
    core_width.z = rand_range(0.005f, 0.085f) * 2.0f;
    glow_width.z = rand_range(0.1f, 0.25f) * 2.0f;
    storm_strip_extrapolate(points, count);
    storm_quad_init((u8 *)&core);
    storm_quad_init((u8 *)&glow);
    core.uv[0][0] = 0.0f;
    core.uv[0][1] = 0.0f;
    core.uv[1][0] = 0.0f;
    core.uv[1][1] = 1.0f;
    core.uv[2][0] = 1.0f;
    core.uv[2][1] = 0.0f;
    core.uv[3][0] = 1.0f;
    core.uv[3][1] = 1.0f;
    glow.uv[0][0] = 0.0f;
    glow.uv[0][1] = 0.0f;
    glow.uv[1][0] = 0.0f;
    glow.uv[1][1] = 1.0f;
    glow.uv[2][0] = 0.33f;
    glow.uv[2][1] = 0.0f;
    glow.uv[3][0] = 0.33f;
    glow.uv[3][1] = 1.0f;
    vec_sub_ba(&basis[0], &points[1], &points[0]);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &camera_position, &points[0]);
    vec3_cross((f32 *)&basis[2], (f32 *)&basis[1], (f32 *)&basis[0]);
    vec_set_length(&basis[2], &basis[2], 1.0f);
    vec3_cross((f32 *)&basis[1], (f32 *)&basis[0], (f32 *)&basis[2]);
    basis[3] = points[0];
    core.v[0] = core_width;
    vec_scale((f32 *)&core.v[1], (f32 *)&core.v[0], -1.0f);
    vec4_transform(&core.v[0], &core.v[0], basis);
    vec4_transform(&core.v[1], &core.v[1], basis);
    glow.v[0] = glow_width;
    vec_scale((f32 *)&glow.v[1], (f32 *)&glow.v[0], -1.0f);
    vec4_transform(&glow.v[0], &glow.v[0], basis);
    vec4_transform(&glow.v[1], &glow.v[1], basis);
    for (; i < count - 1; i++) {
        core.v[2] = core_width;
        vec_scale((f32 *)&core.v[3], (f32 *)&core.v[2], -1.0f);
        glow.v[2] = glow_width;
        vec_scale((f32 *)&glow.v[3], (f32 *)&glow.v[2], -1.0f);
        vec_sub_ab(&basis[0], &points[i + 1], &points[i]);
        vec_set_length(&basis[0], &basis[0], 1.0f);
        vec_sub_ab(&basis[1], &camera_position, &points[i]);
        vec3_cross((f32 *)&basis[2], (f32 *)&basis[1], (f32 *)&basis[0]);
        vec_set_length(&basis[2], &basis[2], 1.0f);
        vec3_cross((f32 *)&basis[1], (f32 *)&basis[0], (f32 *)&basis[2]);
        basis[3] = *(&points[i]);
        vec4_transform(&core.v[2], &core.v[2], basis);
        vec4_transform(&core.v[3], &core.v[3], basis);
        vec4_transform(&glow.v[2], &glow.v[2], basis);
        vec4_transform(&glow.v[3], &glow.v[3], basis);
        t = (f32)i / ((f32)count - 2.0f);
        core.color[2] = core.color[3] = colour_lerp(0x7F0072FF, 0x7FDDB973, t);
        glow.color[2] = glow.color[3] = colour_lerp(0x7F0072FF, 0x40FF0000, t);
        fx_quad_draw((FxQuadPacket *)&core, 0, 0);
        fx_quad_draw((FxQuadPacket *)&glow, 0, 0);
        u0 = (f32)i * 0.33f;
        u1 = u0 + 0.33f;
        if (u0 >= 1.0f) { u0 -= 1.0f; u1 -= 1.0f; }
        core.color[0] = core.color[1] = core.color[2];
        glow.color[0] = glow.color[1] = glow.color[2];
        glow.uv[0][0] = u0;
        glow.uv[2][0] = u1;
        glow.uv[1][0] = u0;
        glow.uv[3][0] = u1;
        core.v[0] = core.v[2];
        core.v[1] = core.v[3];
        glow.v[0] = glow.v[2];
        glow.v[1] = glow.v[3];
    }
}
/* localdecomp:end func_L01_0030AF18 */

/* localdecomp:start func_L01_0030B400 */
#include "vu0.h"
typedef struct {
    vu0_v4 start;
    vu0_v4 end;
    u8 pad20[0x20];
    vu0_v4 direction;
    f32 angle[3];
    f32 rate[3];
    f32 size[3];
    f32 angle2[3];
    f32 rate2[3];
    f32 size2[3];
    s32 value98;
    s32 value9C;
    u8 *owner;
    u8 padA4[0xC];
} StormBoltSpawnView;

/* Takes a free slot among the 16 storm bolts and gives ball a new short arc that lasts life
   frames: random wobble settings and a random direction as long as the ball's radius
   (pvars+0x4C). */
void storm_bolt_add(struct Moby *ball, s32 life) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(vu0_v4 *, f32, f32, f32);
    struct StormVars *pvars = ball->pvar;
    StormBoltSpawnView *bolt;
    f32 yaw, pitch;
    vu0_v4 *direction;
    StormBoltSpawnView *bolts = (StormBoltSpawnView *)storm_bolts;
    s32 i;
    for (i = 0; i < 16; i++) {
        bolt = &bolts[i];
        if (bolt->owner == 0) {
            direction = &bolt->direction;
            bolt->owner = ball;
            (pvars->bolt_count)++;
            bolt->angle[0] = rand_range(-3.141592741f, 3.141592741f);
            bolt->angle[1] = rand_range(-3.141592741f, 3.141592741f);
            bolt->angle[2] = rand_range(-3.141592741f, 3.141592741f);
            bolt->angle2[0] = rand_range(-3.141592741f, 3.141592741f);
            bolt->angle2[1] = rand_range(-3.141592741f, 3.141592741f);
            bolt->angle2[2] = rand_range(-3.141592741f, 3.141592741f);
            bolt->rate[0] = rand_range_signed(0.1f, 0.5f);
            bolt->rate[1] = rand_range_signed(0.1f, 0.5f);
            bolt->rate[2] = rand_range_signed(0.1f, 0.5f);
            bolt->rate2[0] = rand_range_signed(0.1f, 0.5f);
            bolt->rate2[1] = rand_range_signed(0.1f, 0.5f);
            bolt->rate2[2] = rand_range_signed(0.1f, 0.5f);
            bolt->size[0] = rand_range(3.25f, 4.75f) * 0.25f;
            bolt->size[1] = rand_range(3.25f, 4.75f) * 0.25f;
            bolt->size[2] = rand_range(3.25f, 4.75f) * 0.25f;
            bolt->size2[0] = rand_range(3.25f, 4.75f) * 0.25f;
            bolt->size2[1] = rand_range(3.25f, 4.75f) * 0.25f;
            bolt->size2[2] = rand_range(3.25f, 4.75f) * 0.25f;
            qzero(&bolt->start);
            qzero(&bolt->end);
            bolt->value9C = life;
            bolt->value98 = life;
            yaw = rand_angle();
            pitch = rand_angle();
            dir_from_angles(direction, pvars->radius, yaw, pitch);
            break;
        }
    }
}
/* localdecomp:end func_L01_0030B400 */

/* localdecomp:start func_L01_0030B670 */
#include "vu0.h"
extern StormBolt storm_bolts_0030B670[16];
static __inline__ StormBolt *arc_at_0030B670(StormBolt *base, s32 i) {
    return &base[i];
}
/* Updates a storm ball's bolts: wobbles their control offsets, keeps the start on the ball and
   the end at the ball plus the bolt's turned direction, and frees each when its timer runs out. */
void storm_bolts_update(struct Moby *ball) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern s32 timer_tick(void *);
    vu0_v4 offset;
    struct StormVars *pvars = ball->pvar;
    s32 i;
    StormBolt *bolt;
    for (i = 0; i < 16; i++) {
        bolt = arc_at_0030B670(storm_bolts_0030B670, i);
        if (bolt->owner != ball) continue;
        bolt->phase0[0] = angle_add(bolt->phase0[0], bolt->step0[0]);
        bolt->phase0[1] = angle_add(bolt->phase0[1], bolt->step0[1]);
        bolt->phase0[2] = angle_add(bolt->phase0[2], bolt->step0[2]);
        bolt->phase1[0] = angle_add(bolt->phase1[0], bolt->step1[0]);
        bolt->phase1[1] = angle_add(bolt->phase1[1], bolt->step1[1]);
        bolt->phase1[2] = angle_add(bolt->phase1[2], bolt->step1[2]);
        bolt->a.x = fast_cos(bolt->phase0[0]) * bolt->size0[0];
        bolt->a.y = fast_sin(bolt->phase0[1]) * bolt->size0[1];
        bolt->a.z = -fast_sin(bolt->phase0[2]) * bolt->size0[2];
        bolt->b.x = fast_cos(bolt->phase1[0]) * bolt->size1[0];
        bolt->b.y = fast_sin(bolt->phase1[1]) * bolt->size1[1];
        bolt->b.z = -fast_sin(bolt->phase1[2]) * bolt->size1[2];
        vec_rotate_by_matrix(&offset, &bolt->rotation, ball->matrix);
        bolt->start = ball->position;
        vec_add_ab(&bolt->end, &offset, &ball->position);
        if (timer_tick(&bolt->timer)) {
            bolt->owner = 0;
            (pvars->bolt_count)--;
        }
    }
}
/* localdecomp:end func_L01_0030B670 */

/* localdecomp:start func_L01_0030B818 */
extern void storm_bolt_draw(s32, void *);

/* Draws every bolt that belongs to the storm ball. */
void storm_bolts_draw(void *ball) {
    s32 owner = (s32)ball;
    s32 i = 0;
    do {
        StormBoltOwnerView *bolt = &storm_bolts[i];
        if (bolt->a == owner) {
            storm_bolt_draw(owner, bolt);
        }
        i++;
    } while (i < 16);
}
/* localdecomp:end func_L01_0030B818 */

/* localdecomp:start func_L01_0030B880 */
#include "vu0.h"
static __inline__ void gp_add_lo2_0030B880(void *d, void *a, void *b) {
    vu0_q qr, qb;
    __asm__("lqc2 %1, %2\n\tlqc2 %0, %3\n\tvadd.xyz %1, %1, %0" : "=&j"(qb), "=&j"(qr) : "m"(*(vu0_v4 *)a), "m"(*(vu0_v4 *)b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
extern void storm_arc_cubic(f32 *out, f32 *start, f32 *end, f32 *control0, f32 *control1, f32 t);
extern void storm_bolt_ribbon_draw(s32, s32, vu0_v4 *, s32);

/* Builds 8 points along one bolt's cubic and draws them as a 9-point strip, with alpha 64 to 128
   during the first half of its life and 0 to 64 after. */
void storm_bolt_draw(s32 owner, void *record) {
    struct StormBoltRecord *bolt = record;
    vu0_v4 points[9];
    vu0_v4 control0, control1, end_point;
    s32 i;

    for (i = 0; i < 8; i++) {
        control0 = bolt->control;
        {
            vu0_q qc, q2, qa, qr, tb;
            tb = *(vu0_q *)&bolt->unk_10;
            __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(bolt->unk_30));
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(bolt->unk_20));
            __asm__("sqc2 %1, %0" : "=m"(end_point) : "j"(qc), "j"(q2));
            *(vu0_q *)&control1 = tb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(control0));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(q2));
            __asm__("sqc2 %1, %0" : "=m"(control0) : "j"(qr));
        }
        gp_add_lo2_0030B880(&control1, &control1, &end_point);
        storm_arc_cubic((f32 *)&points[i], &bolt->unk_20.x, &bolt->unk_30.x, (f32 *)&control0, (f32 *)&control1, i / 7.0f);
    }
    if (bolt->unk_98 >= bolt->unk_9C >> 1) {
        storm_bolt_ribbon_draw(owner, rand_int(0x40, 0x80), points, 9);
    } else {
        storm_bolt_ribbon_draw(owner, rand_int(0, 0x40), points, 9);
    }
}
/* localdecomp:end func_L01_0030B880 */

/* localdecomp:start func_L01_0030B9C8 */
/*
 * The same bolt at a quarter of the width, its last segment folded to its midpoint Draws a bolt of
 * the Plasma Storm along its points, as a bright core in a wider glow.
 */
void storm_bolt_ribbon_draw(s32 owner, s32 alpha, vu0_v4 *points, s32 count) {
    extern long fx_tex0(s32);
    extern f32 rand_range(f32, f32);
    extern void storm_strip_extrapolate(vu0_v4 *, s32);
    extern void storm_quad_init(struct StormQuadRecord *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern u32 colour_lerp(u32, u32, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void fx_quad_draw(FxQuadPacket *, f32 *, s32);
    StormArcRibbonPacket core, glow;
    vu0_v4 basis[4];
    vu0_v4 core_width, glow_width;
    s32 i;
    u32 glow_color;
    f32 u0, u1, t;
    glow_color = 0x400072FF;
    core.texture = fx_tex0(43);
    core.tag80 = 0xFF9000000260L;
    core.tag88 = ((unsigned long)alpha << 32) | 0x68;
    core.tag70 = 0;
    core.color[1] = 0x7F0072FF;
    core.color[0] = 0x7F0072FF;
    i = 1;
    glow.texture = fx_tex0(43);
    glow.tag88 = ((unsigned long)(alpha / 3) << 32) | 0x68;
    glow.tag80 = 0xFF9000000260L;
    glow.color[1] = glow_color;
    glow.color[0] = glow_color;
    glow.tag70 = 0;
    *(vu0_q *)&core_width = 0;
    *(vu0_q *)&glow_width = 0;
    core_width.w = 1.0f;
    glow_width.w = 1.0f;
    core_width.z = rand_range(0.005f, 0.085f) * 0.25f;
    glow_width.z = rand_range(0.1f, 0.25f) * 0.25f;
    storm_strip_extrapolate(points, count);
    storm_quad_init((u8 *)&core);
    storm_quad_init((u8 *)&glow);
    core.uv[0][0] = 0.0f;
    core.uv[0][1] = 0.0f;
    core.uv[1][0] = 0.0f;
    core.uv[1][1] = 1.0f;
    core.uv[2][0] = 1.0f;
    core.uv[2][1] = 0.0f;
    core.uv[3][0] = 1.0f;
    core.uv[3][1] = 1.0f;
    glow.uv[0][0] = 0.0f;
    glow.uv[0][1] = 0.0f;
    glow.uv[1][0] = 0.0f;
    glow.uv[1][1] = 1.0f;
    glow.uv[2][0] = 0.33f;
    glow.uv[2][1] = 0.0f;
    glow.uv[3][0] = 0.33f;
    glow.uv[3][1] = 1.0f;
    vec_sub_ba(&basis[0], &points[1], &points[0]);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &camera_position, &points[0]);
    vec3_cross((f32 *)&basis[2], (f32 *)&basis[1], (f32 *)&basis[0]);
    vec_set_length(&basis[2], &basis[2], 1.0f);
    vec3_cross((f32 *)&basis[1], (f32 *)&basis[0], (f32 *)&basis[2]);
    basis[3] = points[0];
    core.v[0] = core_width;
    vec_scale((f32 *)&core.v[1], (f32 *)&core.v[0], -1.0f);
    vec4_transform(&core.v[0], &core.v[0], basis);
    vec4_transform(&core.v[1], &core.v[1], basis);
    glow.v[0] = glow_width;
    vec_scale((f32 *)&glow.v[1], (f32 *)&glow.v[0], -1.0f);
    vec4_transform(&glow.v[0], &glow.v[0], basis);
    vec4_transform(&glow.v[1], &glow.v[1], basis);
    for (; i < count - 1; i++) {
        core.v[2] = core_width;
        vec_scale((f32 *)&core.v[3], (f32 *)&core.v[2], -1.0f);
        glow.v[2] = glow_width;
        vec_scale((f32 *)&glow.v[3], (f32 *)&glow.v[2], -1.0f);
        vec_sub_ab(&basis[0], &points[i + 1], &points[i]);
        vec_set_length(&basis[0], &basis[0], 1.0f);
        vec_sub_ab(&basis[1], &camera_position, &points[i]);
        vec3_cross((f32 *)&basis[2], (f32 *)&basis[1], (f32 *)&basis[0]);
        vec_set_length(&basis[2], &basis[2], 1.0f);
        vec3_cross((f32 *)&basis[1], (f32 *)&basis[0], (f32 *)&basis[2]);
        basis[3] = *(&points[i]);
        vec4_transform(&core.v[2], &core.v[2], basis);
        vec4_transform(&core.v[3], &core.v[3], basis);
        vec4_transform(&glow.v[2], &glow.v[2], basis);
        vec4_transform(&glow.v[3], &glow.v[3], basis);
        t = (f32)i / ((f32)count - 2.0f);
        core.color[2] = core.color[3] = colour_lerp(0x7F0072FF, 0x7FDDB973, t);
        glow.color[2] = glow.color[3] = colour_lerp(0x7F0072FF, 0x40FF0000, t);
        if (i == count - 2) {
            vec3_lerp(&core.v[2], &core.v[2], &core.v[3], 0.5f);
            vec3_lerp(&glow.v[2], &glow.v[2], &glow.v[3], 0.5f);
            core.v[3] = core.v[2];
            glow.v[3] = glow.v[2];
        }
        fx_quad_draw((FxQuadPacket *)&core, 0, 0);
        fx_quad_draw((FxQuadPacket *)&glow, 0, 0);
        u0 = (f32)i * 0.33f;
        u1 = u0 + 0.33f;
        if (u0 >= 1.0f) { u0 -= 1.0f; u1 -= 1.0f; }
        core.color[0] = core.color[1] = core.color[2];
        glow.color[0] = glow.color[1] = glow.color[2];
        glow.uv[0][0] = u0;
        glow.uv[2][0] = u1;
        glow.uv[1][0] = u0;
        glow.uv[3][0] = u1;
        core.v[0] = core.v[2];
        core.v[1] = core.v[3];
        glow.v[0] = glow.v[2];
        glow.v[1] = glow.v[3];
    }
}
/* localdecomp:end func_L01_0030B9C8 */

/* localdecomp:start func_L01_0030BF20 */
/*
 * The sparks where a Plasma Storm arc strikes its target, count pairs of a coloured spark and a
 * white one flying out of direction in a cone of +-90 degrees.
 */
void coil_arc_sparks(f32 *position, f32 *direction, s32 count, u32 colour) {
    extern f32 rand_range(f32,f32);
    extern s32 rand_below(s32);
    extern void mat3_from_euler_vu0(void *,void *);
    extern void vec_rotate_by_matrix(void *,void *,void *);
    extern void vec_set_length(f32 *,f32 *,f32);
    extern f32 rand_range_signed(f32,f32);
    extern s32 random_next(void);
    extern struct Particle *particle_spawn_sparkle(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    vu0_v4 velocity;
    vu0_v4 original;
    vu0_v4 angles;
    vu0_v4 matrix[3];
    f32 size;
    s32 sign;
    s32 i;
    struct Particle *particle;

    for (i = 0; i < count; i++) {
        size = rand_range(1.75f, 2.0f);
        sign = rand_below(2);
        if (!sign) sign--;
        angles.w = 0.0f;
        angles.y = rand_range(-1.5707964f, 1.5707964f);
        angles.x = rand_range(-1.5707964f, 1.5707964f);
        angles.z = rand_range(-1.5707964f, 1.5707964f);
        mat3_from_euler_vu0(matrix, &angles);
        vec_rotate_by_matrix(&velocity, direction, matrix);
        vec_set_length((f32 *)&velocity, (f32 *)&velocity, 0.05f);
        velocity.z += 0.060000002f;
        *(vu0_q *)&original = *(vu0_q *)position;
        position[0] += rand_range_signed(0.0f, 0.15f);
        position[1] += rand_range_signed(0.0f, 0.15f);
        position[2] += rand_range_signed(0.0f, 0.15f);
        /* both halves of this coin toss spawn the same pair (retail keeps only the andi) */
        if ((u32)random_next() % 2) {
            particle = particle_spawn_sparkle(position, 50, size * 0.1f, size, colour | 0x4F000000, 0, sign, &velocity, 0.0028800003f, 1);
            if (particle) particle->draw_range = 116;
            particle = particle_spawn_sparkle(position, 50, size * 0.07f, size * 0.7f, 0x7FFFFFFF, 1, -sign, &velocity, 0.0028800003f, 1);
            if (particle) particle->draw_range = 116;
        } else {
            particle = particle_spawn_sparkle(position, 50, size * 0.1f, size, colour | 0x4F000000, 0, sign, &velocity, 0.0028800003f, 1);
            if (particle) particle->draw_range = 116;
            particle = particle_spawn_sparkle(position, 50, size * 0.07f, size * 0.7f, 0x7FFFFFFF, 1, -sign, &velocity, 0.0028800003f, 1);
            if (particle) particle->draw_range = 116;
        }
    }
}
/* localdecomp:end func_L01_0030BF20 */

/* localdecomp:start func_L01_0030C1B8 */
extern u8 sound_slots_base[];
extern struct Hero hero_0030C1B8;
extern struct WeaponRow weapon_table_l01_0030C1B8[];
extern struct ItemWeaponRows item_weapon_rows_0030C1B8;
extern u8 *ball_touched_mobys[];
extern const CoilTargetFilter coil_ball_target_filter;
extern s32 coil_ball_burst_sound_played;
__asm__(".extern D_L01_001DC64C, 4");

/* Update of the Plasma Coil's ball: flies it until it sticks to the first damageable moby it
   meets (damaging it) or to a wall, 12 frames later sends five arcs to each of up to 3 targets
   within 10 units, and removes itself once the arcs are gone. Also runs its sound, rays and draw
   callback. */
void coil_ball_update(struct Moby *ball) {
    extern s32 hero_ground_carry_check(void);
    extern void projectile_curve_update(s32, void *, s32);
    extern void sound_slot_set_param_14(s32, s32);
    extern s32 ball_damage_0030C1B8(void *, s32, void *, void *, f32);
    extern u8 *moby_damage_record(void *);
    extern void moby_gravity_up(void *, void *, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void coil_ball_burst(void *, s32, s32);
    extern void weapon_acid_mod(void *, s32, s32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern s32 timer_tick(void *);
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, f32, void *, void *, s32, void *, f32, s32, void *, s32, s32, s32);
    extern void coil_ball_arcs_send(struct Moby *, struct Moby *, s32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void coil_ball_remove(struct Moby *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void sound_stop(s32);
    extern void coil_ball_arcs_update(struct Moby *);
    extern void coil_rays_update(struct Moby *);
    extern s32 entity_slot_is_held(s32, s32);
    extern void projectile_curve_release(s32);
    extern void moby_remove(void *);
    extern void draw_callback_add(void *, void *);
    extern void coil_ball_draw(u8 *);
    struct CoilBallVars *pvars = ball->pvar;
    vu0_v4 old_position;
    vu0_v4 delta;
    struct Moby *other;
    s32 i, candidate_count, sound_slot, hit_wall;

    if (hero_ground_carry_check() != 0) {
        vec_copy_unless_flag(&ball->position, &ball->position);
    }
    switch (ball->state) {
    case 0:
        ball->state = 1;
        pvars->sound_slot = -1;
        pvars->unk_24 = -1;
    case 1: {
        old_position = ball->position;
        projectile_curve_update(pvars->shadow, pvars, 0);
        vec_add_ab(&ball->position, &ball->position, pvars);
        if (pvars->sound_slot != -1) {
            struct SoundSlot *rec = (struct SoundSlot *)(sound_slots_base + (pvars->sound_slot << 7));
            if (rec->owner == ball && rec->state != 0) {
                sound_slot_set_param_14(pvars->sound_slot, pvars->unk_24 + rand_int(-200, 200));
            }
        }
        candidate_count = ball_damage_0030C1B8(&ball->position, 0, ball, 0, 0.45f);
        for (i = 0; i < candidate_count; i++) {
            struct DamageRecord *info;
            other = ball_touched_mobys[i];
            info = moby_damage_record(other);
            if (other->oclass == 0xC4A) continue;
            if (other == (u8 *)hero_0030C1B8.body_moby) continue;
            if (other->mode_flags & 0x1000) {
                Query hit;
                if (info != 0) {
                    ball->position = other->position;
                    moby_gravity_up(other, &delta, 1);
                    vec_scale((f32 *)&delta, (f32 *)&delta, info->aim_height);
                    vec_add_ab(&ball->position, &ball->position, &delta);
                }
                pvars->cand = other;
                pvars->life = 12;
                ball->state = 2;
                delta = pvars->velocity;
                qzero(pvars);
                vec_set_length(&delta, &delta, 0.040000002831220627f);
                damage_info_fill(&hit, ball, 0x410000, ((struct WeaponRow *)(item_weapon_rows_0030C1B8.weapon * sizeof(struct WeaponRow) + (u32)weapon_table_l01_0030C1B8))->damage,
                    &delta);
                hit.unk_18 = 1;
                hit.unk_19 = 3;
                hit.oclass = (u16)ball->oclass;
                damage_queue(other, &hit);
                coil_ball_burst(&ball->position, 10, 1);
                weapon_acid_mod(other, 0x10, (s32)ball->parent);
                break;
            }
        }
        if ((u8 *)&pvars->cand->bsphere == 0) {
            if (coll_line(&old_position, &ball->position, 2, ball, 0) != 0) {
                hit_wall = 1;
            } else {
                hit_wall = coll_sphere_push(&ball->position, 2, ball, 0.1f) != 0;
            }
            if (hit_wall == 1) {
                *(vu0_q *)&ball->position = coll_hit_point_l01[0];
                vec_scale((f32 *)&delta, (f32 *)&coll_hit_point_l01[2], 0.0009765625f);
                vec_set_length(&delta, &delta, 0.1f);
                vec_add_ba(&ball->position, &delta, &ball->position);
                pvars->life = 12;
                ball->state = 2;
                coil_ball_burst(&ball->position, 15, 0);
            }
        }
        if (timer_tick(&pvars->life) != 0) {
            ball->state = 4;
            pvars->life = 0x86;
        }
        break;
    }
    case 2:
        if ((u8 *)&pvars->cand->bsphere != 0) {
            struct DamageRecord *info = moby_damage_record(&pvars->cand->bsphere);
            if (info != 0) {
                moby_gravity_up(&pvars->cand->bsphere, &delta, 1);
                vec_scale((f32 *)&delta, (f32 *)&delta, info->aim_height);
                vec_add_ab(&ball->position, &delta, &pvars->cand->position);
            }
        }
        if (timer_tick(&pvars->life) != 0) {
            u8 *targets[4];
            ball->state = 4;
            *(CoilTargetFilter *)&delta = coil_ball_target_filter;
            {
                CoilExcludedTargets excluded = { (s32)pvars->cand, 0 };
                s32 count;
                s32 k;
                gun_aim_target(&ball->position, ball->matrix, 6.2831855f, 6.2831855f, 10.0f, 0.0f,
                                  &count, targets, 3, &excluded, 0.0f, 0, (CoilTargetFilter *)&delta, 1, -1, 0);
                for (i = 0; i < count; i++) {
                    for (k = 4; k >= 0; k--) {
                        coil_ball_arcs_send(ball, targets[i], 10);
                    }
                    moby_play_sound(1, 0, ball);
                }
            }
        }
        break;
    case 3:
        break;
    case 4:
        if ((u8 *)&pvars->cand->bsphere != 0) {
            struct DamageRecord *info;
            if (coil_ball_burst_sound_played == 0) {
                coil_ball_burst_sound_played = 1;
                moby_play_sound(3, 0, ball);
            }
            info = moby_damage_record(&pvars->cand->bsphere);
            if (info != 0) {
                moby_gravity_up(&pvars->cand->bsphere, &delta, 1);
                vec_scale((f32 *)&delta, (f32 *)&delta, info->aim_height);
                vec_add_ab(&ball->position, &delta, &pvars->cand->position);
            }
        }
        if (pvars->timer == 0) {
            coil_ball_remove(ball);
            if ((u8 *)&pvars->cand->bsphere == 0) {
                coil_ball_burst(&ball->position, 10, 1);
                moby_play_sound(2, 0, ball);
            }
        }
        break;
    }

    if (ball->state != 4) {
        if (sound_slot_active_for_moby(ball, pvars->sound_slot) == 0) {
            pvars->sound_slot = moby_play_sound(0, 4, ball);
        }
        if (pvars->unk_24 == -1) {
            pvars->unk_24 = ((CoilSoundSlotView *)((pvars->sound_slot << 7) + (u32)sound_slots_base))->unk_D4;
        }
    } else {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            struct SoundSlot *rec = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7));
            if (rec->owner == ball && rec->state != 0) {
                sound_stop(sound_slot);
            }
            pvars->sound_slot = -1;
        }
    }
    coil_ball_arcs_update(ball);
    coil_rays_update(ball);
    if (entity_slot_is_held(pvars->gun_class, pvars->level) == 0) {
        projectile_curve_release(pvars->shadow);
        moby_remove(ball);
    } else {
        draw_callback_add(coil_ball_draw, ball);
    }
}
/* localdecomp:end func_L01_0030C1B8 */

/* localdecomp:start func_L01_0030C860 */
/* Ends a Plasma Coil ball early by putting it in state 4, where it is removed once its arcs are
   gone. */
void coil_ball_end(struct Moby *ball) {
    ball->state = 4;
}
/* localdecomp:end func_L01_0030C860 */

LINKER_REMNANT("asm/levels", func_L01_0030C870);

/* localdecomp:start func_L01_0030C878 */
#include "vu0.h"
extern u8 *coil_arcs;
/* Takes a free slot among the 12 coil arcs and sends an arc from ball to target that arrives in
   duration frames, ending at the target's position raised by the height in its damage record. */
void coil_ball_arcs_send(struct Moby *ball, struct Moby *target, s32 duration) {
 extern f32 rand_range(f32,f32);
 extern f32 rand_range_signed(f32,f32);
 extern u8 *moby_damage_record(void *);
 extern void moby_gravity_up(void *,f32 *,s32);
 extern void vec_scale(f32 *,f32 *,f32);
 vu0_v4 offset;
 LavaPoolsUpdateCoilArc *arcs=(LavaPoolsUpdateCoilArc *)coil_arcs;
 struct CoilBallVars *pvars=ball->pvar;
 LavaPoolsUpdateCoilArc *arc;
 LavaPoolsUpdateDamageRecord *damage_record;
 s32 i;
 for(i=0;i<12;i++) {
  arc=&arcs[i];
  if(arc->owner) continue;
  arc->owner=ball;
  (pvars->timer)++;
  arc->position=ball->position;
  arc->angle[0]=rand_range(-3.141592741f,3.141592741f);
  arc->angle[1]=rand_range(-3.141592741f,3.141592741f);
  arc->angle[2]=rand_range(-3.141592741f,3.141592741f);
  arc->angle2[0]=rand_range(-3.141592741f,3.141592741f);
  arc->angle2[1]=rand_range(-3.141592741f,3.141592741f);
  arc->angle2[2]=rand_range(-3.141592741f,3.141592741f);
  arc->rate[0]=rand_range_signed(0.001f,0.05f);
  arc->rate[1]=rand_range_signed(0.001f,0.05f);
  arc->rate[2]=rand_range_signed(0.001f,0.05f);
  arc->rate2[0]=rand_range_signed(0.001f,0.05f);
  arc->rate2[1]=rand_range_signed(0.001f,0.05f);
  arc->rate2[2]=rand_range_signed(0.001f,0.05f);
  arc->size[0]=rand_range(3.25f,6.75f);
  arc->size[1]=rand_range(3.25f,6.75f);
  arc->size[2]=rand_range(3.25f,6.75f);
  arc->size2[0]=rand_range(1.25f,4.75f);
  arc->size2[1]=rand_range(1.25f,4.75f);
  arc->size2[2]=rand_range(1.25f,4.75f);
  qzero(&arc->a);
  qzero(&arc->b);
  arc->timer=duration;
  arc->duration=duration;
  arc->attachment=(u8 *)target;
  arc->finished=0;
  arc->kind=17;
  damage_record=moby_damage_record(target);
  if(damage_record) {
   moby_gravity_up(target,(f32 *)&offset,1);
   vec_scale((f32 *)&offset,(f32 *)&offset,damage_record->scale);
   vec_add_ba(&arc->attached,&offset,(u8 *)target+0x10);
  } else {
   arc->attached=target->position;
  }
  break;
 }
}
/* localdecomp:end func_L01_0030C878 */

/* localdecomp:start func_L01_0030CB20 */
#include "vu0.h"
extern u8 weapon_table_l01[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ f32 damage;
} LavaPoolsUpdateWeaponRow;

/* Updates a Plasma Coil ball's arcs: wobbles their control offsets, moves the far end towards
   the target, damages the target when the arc arrives and frees the arc after its linger time. */
void coil_ball_arcs_update(struct Moby *ball) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern u8 *moby_damage_record_0030CB20(void *);
    extern void moby_gravity_up_0030CB20(void *, void *, s32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 timer_tick(void *);
    extern void vec_set_length_0030CB20(struct CoilLightningRays *, struct CoilLightningRays *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void coil_ball_burst(void *, s32, s32);
    extern void weapon_acid_mod(void *, s32, void *);
    vu0_v4 push;
    Query damage;
    struct CoilBallVars *pvars=ball->pvar;
    CoilArcMotion *arc;
    s32 i;
    LavaPoolsUpdateWeaponRow *weapon_row;
    for (i=0;i<12;i++) {
        arc=(CoilArcMotion *)(i*160+(s32)coil_arcs);
        if (arc->owner != ball) continue;
        arc->start=ball->position;
        if (arc->remaining) {
            arc->phase0[0]=angle_add(arc->phase0[0],arc->step0[0]*100.0f);
            arc->phase0[1]=angle_add(arc->phase0[1],arc->step0[1]*100.0f);
            arc->phase0[2]=angle_add(arc->phase0[2],arc->step0[2]*100.0f);
            arc->phase1[0]=angle_add(arc->phase1[0],arc->step1[0]*100.0f);
            arc->phase1[1]=angle_add(arc->phase1[1],arc->step1[1]*100.0f);
            arc->phase1[2]=angle_add(arc->phase1[2],arc->step1[2]*100.0f);
        } else {
            arc->phase0[0]=angle_add(arc->phase0[0],arc->step0[0]);
            arc->phase0[1]=angle_add(arc->phase0[1],arc->step0[1]);
            arc->phase0[2]=angle_add(arc->phase0[2],arc->step0[2]);
            arc->phase1[0]=angle_add(arc->phase1[0],arc->step1[0]);
            arc->phase1[1]=angle_add(arc->phase1[1],arc->step1[1]);
            arc->phase1[2]=angle_add(arc->phase1[2],arc->step1[2]);
        }
        arc->a.x=fast_cos(arc->phase0[0])*arc->size0[0];
        arc->a.y=fast_sin(arc->phase0[1])*arc->size0[1];
        arc->a.z=-fast_sin(arc->phase0[2])*arc->size0[2];
        arc->b.x=fast_cos(arc->phase1[0])*arc->size1[0];
        arc->b.y=fast_sin(arc->phase1[1])*arc->size1[1];
        arc->b.z=-fast_sin(arc->phase1[2])*arc->size1[2];
        if (arc->target) {
            LavaPoolsUpdateDamageRecord *damage_record=moby_damage_record_0030CB20(arc->target);
            if (damage_record) {
                moby_gravity_up_0030CB20(arc->target,&push,1);
                vec_scale((f32 *)&push,(f32 *)&push,damage_record->scale);
                vec_add_ab(&arc->end,&push,arc->target+0x10);
            } else {
                arc->end=((struct Moby *)arc->target)->position;
            }
            vec3_lerp(&arc->end,&arc->start,&arc->end,1.0f-(f32)arc->remaining/(f32)arc->duration);
        }
        if (timer_tick(&arc->remaining)) {
            if (((struct Moby *)arc->target)->collision && !arc->done) {
                vec_sub_ab(&push,&arc->end,&arc->start);
                vec_set_length_0030CB20((struct CoilLightningRays *)&push,(struct CoilLightningRays *)&push,0.040000003f);
                weapon_row=weapon_table_l01+item_weapon_rows[0x10]*240;
                damage_info_fill(&damage,ball,0x410000,weapon_row->damage,&push);
                damage.unk_18=1;
                damage.unk_19=3;
                damage.oclass=(u16)ball->oclass;
                damage_queue(arc->target,&damage);
                arc->done=1;
                coil_ball_burst(&arc->end,10,1);
                weapon_acid_mod(arc->target,0x10,(void *)ball->parent);
            }
            if (timer_tick(&arc->timer)) {
                arc->owner=0;
                --pvars->timer;
            }
        }
    }
}
/* localdecomp:end func_L01_0030CB20 */

/* localdecomp:start func_L01_0030CEB8 */
extern void coil_arc_strip_draw(u8 *, struct CoilArc *);
extern void fx_facing_quad_draw(u8 *, s32, s32, s32, s32, f32, f32);

/* Draws every arc of a Plasma Coil ball, adding two glows at the far end of those that have
   arrived. */
void coil_ball_arcs_draw(u8 *ball) {
    s32 offset = 0;
    s32 i = 11;
    struct CoilArc *arc;
    s32 glow_alpha;

    do {
        arc = (struct CoilArc *)(offset + (s32)coil_arcs);
        i--;
        offset += 160;
        if ((u8 *)arc->unk_8C == ball) {
            coil_arc_strip_draw(ball, arc);
            if (arc->unk_94 == 0) {
                glow_alpha = rand_int(80, 96);
                fx_facing_quad_draw(&arc->position, 0x103080, glow_alpha, 49, 2, 0.5f, rand_angle());
                glow_alpha = rand_int(80, 96);
                fx_facing_quad_draw(&arc->position, 0xFFFFFF, glow_alpha, 49, 2, 0.3f, rand_angle());
            }
        }
    } while (i >= 0);
}
/* localdecomp:end func_L01_0030CEB8 */

/* localdecomp:start func_L01_0030CFC0 */
extern struct CoilLightningRays *coil_lightning_rays;
extern void vec_set_length(struct CoilLightningRays *, struct CoilLightningRays *, f32);
/* Starts a new lightning ray for a Plasma Coil ball in the first free of the 64 slots: a random
   direction, a life of 20 to 50 frames, a spin sign and a length of 0.7 to 0.9. */
void coil_ray_add(s32 owner) {
    struct CoilLightningRays *ray;
    s32 i;
    s32 frames;
    for (i = 0; i < 64; i++) {
        ray = &coil_lightning_rays[i];
        if (ray->owner == 0) {
            ray->unk_00 = rand_range(-1.0f, 1.0f);
            ray->unk_04 = rand_range(-1.0f, 1.0f);
            ray->unk_08 = rand_range(-1.0f, 1.0f);
            /* Uses the slot's old length; the new one is only set below. */
            vec_set_length(ray, ray, ray->length);
            frames = rand_int(20, 50);
            ray->frames_left = frames;
            ray->frames_total = frames;
            ray->f32_ = rand_range(-1.0f, 1.0f);
            ray->owner = owner;
            ray->unk_24 = 0;
            ray->unk_28 = (random_next() & 1) ? -1.0f : 1.0f;
            ray->unk_2C = 1.0f;
            ray->length = rand_range(0.7f, 0.9f);
            return;
        }
    }
}
/* localdecomp:end func_L01_0030CFC0 */
