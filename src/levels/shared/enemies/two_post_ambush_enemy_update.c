#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x30];
    u8 v30[0x0E];
    u8 b3E;
    u8 p3F[0x5E - 0x3F];
    u8 b5E;
    u8 b5F;
    u8 p60[0x160 - 0x60];
    u8 v160[0x304 - 0x160];
    s32 i304;
    f32 f308;
} S_Vars3A1638;
typedef struct {
    u8 p0[0x20]; u8 state;
    u8 p21[0x68 - 0x21]; S_Vars3A1638 *vars;
} S_Moby3A1638;
typedef struct {
    u8 pad0[16];
    u8 pos[33];
    u8 b49;
    u8 pad32[61];
    u8 b111;
    u8 pad70[38];
    u16 h150;
} Moby_3A1DD8;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A1FA0;
typedef struct { s32 n; s32 pad[3]; V4_003A1FA0 pt[1]; } TwoPostEnemyPath;

/* localdecomp:start func_L08_003A1BE8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A1BE8;
extern V4_003A1BE8 hero_position;
extern u8 spark_zero_velocity[8];
extern f32 two_post_enemy_shot_gravity;
__asm__(".extern D_L08_001DE240, 4");
extern s32 ambush_burst_splash_start_color_a;
__asm__(".extern D_L08_001DE260, 4");
extern s32 ambush_burst_splash_end_color_a;
__asm__(".extern D_L08_001DE264, 4");
extern s32 ambush_burst_splash_start_color_b;
__asm__(".extern D_L08_001DE268, 4");
extern s32 ambush_burst_splash_end_color_b;
__asm__(".extern D_L08_001DE26C, 4");
extern s32 ambush_burst_splash_fade_in_frames;
__asm__(".extern D_L08_001DE270, 4");
extern s32 ambush_burst_splash_blend_frames;
__asm__(".extern D_L08_001DE274, 4");
extern s32 ambush_burst_splash_fade_out_frames;
__asm__(".extern D_L08_001DE278, 4");
extern s32 ambush_burst_cold_splash_color_a;
__asm__(".extern D_L08_001DE27C, 4");
extern s32 ambush_burst_cold_splash_color_b;
__asm__(".extern D_L08_001DE280, 4");
extern f32 ambush_burst_cold_splash_size_min;
__asm__(".extern D_L08_001DE284, 4");
extern f32 ambush_burst_cold_splash_size_max;
__asm__(".extern D_L08_001DE288, 4");
extern f32 ambush_burst_thrown_speed;
__asm__(".extern D_L08_001DE28C, 4");
extern f32 ambush_burst_splash_speed;
__asm__(".extern D_L08_001DE290, 4");

extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_range_signed(f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern void func_L01_004739D8(void *, void *, s32, s32, s16, u8, f32);
extern void *thrown_explosive_spawn(void *, void *, void *, f32, f32);
extern void particle_spray_along_axis(void *, void *, void *);

/* Burst effect at origin: particles and splashes thrown towards the hero from the moby, one
   thrown object from `thrown_explosive_spawn` and a spray from `particle_spray_along_axis`. */
void ambush_enemy_burst_effect(u8 *moby, u8 *origin) {
    V4_003A1BE8 to_hero;
    V4_003A1BE8 side;
    V4_003A1BE8 up;
    V4_003A1BE8 unused; /* never used: retail's frame has a dead 16-byte slot at 0x40 */
    V4_003A1BE8 velocity;
    V4_003A1BE8 tmp;
    s32 i;
    s32 c1, c2;
    f32 g, f;

    vec_sub_ab(&to_hero, &hero_position, moby + 0x10);
    vec_set_length(&to_hero, &to_hero, 1.0f);
    up = *(V4_003A1BE8 *)(moby + 0xE0);
    vec3_cross(&side, &up, &to_hero);
    for (i = 0; i < 10; i++) {
        vec_scale(&tmp, &up, rand_range_signed(0.0f, 0.5f));
        vec_add_ab(&velocity, &tmp, &to_hero);
        vec_scale(&tmp, &side, rand_range_signed(0.0f, 0.5f));
        vec_add_ab(&velocity, &tmp, &velocity);
        vec_scale(&velocity, &velocity, rand_range(ambush_burst_splash_speed * 0.4f, ambush_burst_splash_speed) * 0.020000001f);
        c1 = colour_lerp(ambush_burst_splash_start_color_a, ambush_burst_splash_start_color_b, rand_range(0.0f, 1.0f));
        c2 = colour_lerp(ambush_burst_splash_end_color_a, ambush_burst_splash_end_color_b, rand_range(0.0f, 1.0f));
        g = rand_range((f32)ambush_burst_splash_fade_out_frames * 0.5f, (f32)ambush_burst_splash_fade_out_frames * 2.5f);
        particle_spawn_three_phase(origin, &velocity, spark_zero_velocity, c1, c2, (ambush_burst_splash_fade_in_frames * 5 + 2) / 6, (ambush_burst_splash_blend_frames * 5 + 2) / 6,
            (s32)((g * 5.0f + 2.0f) / 6.0f), -1);
        vec_scale(&velocity, &velocity, rand_range(1.5f, 2.5f));
        f = rand_range(ambush_burst_cold_splash_size_min, ambush_burst_cold_splash_size_max) * 210000.0f;
        func_L01_004739D8(origin, &velocity, ambush_burst_cold_splash_color_a, ambush_burst_cold_splash_color_b, (rand_int(0x78, 0xF0) * 5 + 2) / 6, 0, f);
    }
    vec_scale(&tmp, &up, rand_range_signed(0.0f, 0.75f));
    vec_add_ab(&velocity, &tmp, &to_hero);
    vec_scale(&tmp, &side, rand_range_signed(0.0f, 0.5f));
    vec_add_ab(&velocity, &tmp, &velocity);
    vec_scale(&velocity, &velocity, rand_range(ambush_burst_thrown_speed * 0.7f, ambush_burst_thrown_speed) * 0.020000001f);
    thrown_explosive_spawn(origin, &velocity, moby, 0.0f, two_post_enemy_shot_gravity);
    particle_spray_along_axis(moby, origin, &to_hero);
}
/* localdecomp:end func_L08_003A1BE8 */

/* localdecomp:start func_L08_003A1FA0 */
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)
#define P8(p, o) (((struct { u8 _p[o]; u8 *v; } *)(p))->v)


extern u8 *moby_array;
extern TwoPostEnemyPath *map_path_table_two_post_enemy_l08[];
extern s32 level_current;
extern s32 two_post_enemy_volley_shot_count;
__asm__(".extern D_L08_001DE230, 4");
extern f32 two_post_enemy_aim_jitter_per_unit;
__asm__(".extern D_L08_001DE234, 4");
extern f32 two_post_enemy_shoot_anim_frame;
__asm__(".extern D_L08_001DE238, 4");
extern f32 two_post_enemy_shot_speed_per_unit;
__asm__(".extern D_L08_001DE23C, 4");
extern f32 two_post_enemy_strike_range;
__asm__(".extern D_L08_001DE244, 4");
extern s32 two_post_enemy_strike_second_start_frame;
__asm__(".extern D_L08_001DE248, 4");
extern s32 two_post_enemy_strike_second_end_frame;
__asm__(".extern D_L08_001DE24C, 4");
extern s32 two_post_enemy_strike_first_start_frame;
__asm__(".extern D_L08_001DE250, 4");
extern s32 two_post_enemy_strike_first_end_frame;
__asm__(".extern D_L08_001DE254, 4");
__asm__(".extern D_L08_001DE240, 4");
extern f32 D_L08_001DE258;
__asm__(".extern D_L08_001DE258, 4");

extern s32 two_post_enemy_common_update(void *);
extern void func_L08_003A3B20(void *);
extern s32 trigger_set_conditions_met(u8 *, s32);
extern s32 trigger_set_second_group_entered(u8 *, s32);
extern void enemy_death_8c4(void *);
extern void help_show_throttled(s32, u32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void moby_remove(void *);
extern void moby_killed(void *, s32, s32);
extern void func_L01_00451FE0(u8 *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern void ball_damage_pushed_at_joint(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 walker_follow_path_by_index(void *, s32);
extern s32 sphere_in_view(void *, s32, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 anim_frame_reached(void *, f32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void death_list_add(void *, s32, s32);
extern void vec_jitter(void *, f32);
extern void moby_point_position(void *, s32, void *);

#define kill_3A1FA0(obj) { \
    u8 *o_ = (obj); \
    f32 a_ = 3.0f; \
    f32 b_ = 6.0f; \
    f32 c_ = -1.0f; \
    f32 d_ = 1.0f; \
    func_L01_00451FE0(o_, 0x4FFF, D_L08_001D66B0, a_, b_, a_, b_, 0xFF, c_, c_, 0xB4, 0, 0, 0x23, d_, d_, 0, 3); \
    func_L01_00451FE0(o_, 0x4FFF, D_L08_001D66B0, a_, b_, a_, b_, 0xFF, c_, c_, 0xB4, 0, 0, 0x23, d_, d_, 0, 3); \
    func_L01_004443E8(o_, 0, 3); \
    func_003C2880(o_); \
}

#define kill_cur_3A1FA0(st) { \
    s32 idx_ = S32(st, 0x318) ? S32(st, 0x2F8) : S32(st, 0x2E0); \
    if (idx_ != -1) { \
        kill_3A1FA0(D_L08_001DF21C + (idx_ << 8)) \
        if (S32(st, 0x318) == 0) { \
            S32(st, 0x2E0) = -1; \
        } else { \
            S32(st, 0x2F8) = -1; \
        } \
    } \
}

/* Update of a level 8 enemy that works from two posts, each with its own path, area and linked
   object: it moves to a free post, walks toward its target, lobs shots, strikes up close,
   returns home, and breaks the linked objects when it uses them or dies. */
void two_post_ambush_enemy_update(u8 *moby) {
    u8 *vars = P8(moby, 0x68);
    V4_003A1FA0 v10;
    V4_003A1FA0 v20;
    V4_003A1FA0 v30;
    s32 i;
    s32 hit_flags;
    s32 post_free;
    s32 path_index;
    s32 r;
    TwoPostEnemyPath *path;
    f32 d0;
    f32 height_diff;
    f32 f;

    if (two_post_enemy_common_update(moby) != 0) {
        moby_remove(moby);
        return;
    }
    switch (U8(moby, 0x95)) {
    case 3:
        post_free = 0;
        if (trigger_set_conditions_met(moby, 0)) {
            post_free = 1;
            S32(vars, 0x318) = 0;
        } else if (trigger_set_conditions_met(moby, 1)) {
            S32(vars, 0x318) = 1;
            post_free = 1;
        }
        if (S32(vars, 0x320) != 0) {
            if (point_in_shape_group(vars + 0x220, S32(vars, 0x2D8))) {
                moby_set_state(moby, 1, 0);
            }
        }
        if (S32(vars, 0x324) != 0) {
            if (point_in_shape_group(vars + 0x220, S32(vars, 0x2F0))) {
                moby_set_state(moby, 1, 0);
            }
        }
        if (post_free) {
            s32 cur;
            ((struct { u8 _p[0x320]; s32 v[2]; } *)vars)->v[S32(vars, 0x318)] = 1;
            U16(moby, 0x34) &= 0xFFBE;
            U16(moby, 0x34) |= U16(P8(moby, 0x24), 0x44) & 0x1000;
            S32(moby, 0x98) = S32(P8(moby, 0x24), 0x10);
            moby_set_state(moby, 4, 1);
            if (U8(moby, 0x43) != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
            cur = S32(vars, 0x318) ? S32(vars, 0x2F8) : S32(vars, 0x2E0);
            if (cur != -1) {
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    case 0:
        if (S16(vars, 0x234) == 1) {
            if (trigger_set_second_group_entered(moby, 0)) {
                S32(vars, 0x318) = 0;
                if (S32(vars, 0x320) == 0) {
                    moby_set_state(moby, 0xB, 3);
                } else {
                    moby_set_state(moby, 4, 1);
                    if (U8(moby, 0x43) != 2) {
                        moby_anim_blend(moby, 2, 0, 8);
                    }
                }
            } else if (trigger_set_second_group_entered(moby, 1)) {
                S32(vars, 0x318) = 1;
                if (S32(vars, 0x324) == 0) {
                    moby_set_state(moby, 0xB, 3);
                } else {
                    moby_set_state(moby, 4, 1);
                    if (U8(moby, 0x43) != 2) {
                        moby_anim_blend(moby, 2, 0, 8);
                    }
                }
            }
        }
        break;
    case 1:
        if (S16(vars, 0x234) != 1 && moby_substate_entered(moby) == 0) {
            moby_set_state(moby, 6, 0);
            if (U8(moby, 0x43) != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
            S32(vars, 0x30C) = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        ball_damage_pushed(moby, moby + 0x10, 0x10000, 0, 1, 0, D_L08_001DE258, 8.0f, 1.0f);
        break;
    case 2:
        hit_flags = enemy_knockback_update(moby, vars + 0x160);
        if (moby_state_entered(moby) && U8(moby, 0x94) == 2) {
            kill_cur_3A1FA0(vars)
        }
        if (hit_flags & 1) {
            enemy_death_8c4(moby);
            death_list_add(moby, 7, 0);
            { V4_003A1FA0 *p20 = &v20;
            V4_003A1FA0 *p10 = &v10;
            for (i = 4; i < 8; i++) {
                moby_point_position(moby, i, p20);
                v10 = v20;
                v10.w = 5.0f;
                if (sphere_in_view(p10, 0, 255.0f) >= 0) {
                    ambush_enemy_burst_effect(moby, (u8 *)p20);
                }
            } }
            if (S32(vars, 0x2E0) != -1) {
                kill_3A1FA0(moby_array + (S32(vars, 0x2E0) << 8))
            }
            if (S32(vars, 0x2F8) != -1) {
                kill_3A1FA0(moby_array + (S32(vars, 0x2F8) << 8))
            }
            return;
        }
        if (hit_flags & 2) {
            if (S16(vars, 0x234) == 1) {
                moby_set_state(moby, 4, 1);
                if (U8(moby, 0x43) != 2) {
                    moby_anim_blend(moby, 2, 0, 8);
                }
            } else {
                moby_set_state(moby, 1, 0);
                S32(vars, 0x30C) = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }

    switch (U8(moby, 0x20)) {
    case 1:
        if (moby_state_entered(moby) && U8(moby, 0x43) != 1) {
            moby_anim_blend(moby, 1, 0, 8);
        }
        break;
    case 2:
        if (S32(vars, 0x318) != 0 && S32(vars, 0x2E8) == -1) {
            S32(vars, 0x318) = 0;
        }
        { s32 n2 = S32(vars, 0x318) ? S32(vars, 0x2E8) : S32(vars, 0x2D0);
        path = map_path_table_two_post_enemy_l08[n2]; }
        if (moby_state_entered(moby)) {
            if (level_current == 8) {
                help_show_throttled(0xB76, 0x3A98);
            }
            if (U8(moby, 0x43) != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            d0 = dist2_xy(&path->pt[0], vars + 0x2C0);
            if (dist2_xy((u8 *)path + (path->n << 4), vars + 0x2C0) < d0) {
                F32(moby, 0x10) = path->pt[path->n - 1].x;
                F32(moby, 0x14) = path->pt[path->n - 1].y;
            } else {
                F32(moby, 0x10) = path->pt[0].x;
                F32(moby, 0x14) = path->pt[0].y;
            }
            F32(moby, 0xF8) = fast_atan2(F32(vars, 0x220) - F32(moby, 0x10), F32(vars, 0x224) - F32(moby, 0x14));
        }
        if (anim_frame_reached(moby, 20.0f) && U8(moby, 0x42) == 0) {
            u8 *o;
            if (S32(vars, 0x318) != 0) {
                o = moby_array + (S32(vars, 0x2F8) << 8);
            } else {
                o = moby_array + (S32(vars, 0x2E0) << 8);
            }
            if (S32(vars, 0x2E0) == -1 && S32(vars, 0x318) == 0 && S32(vars, 0x2F8) != -1) {
                o = moby_array + (S32(vars, 0x2F8) << 8);
            }
            kill_3A1FA0(o)
            if (S32(vars, 0x318) == 0) {
                S32(vars, 0x2E0) = -1;
            } else {
                S32(vars, 0x2F8) = -1;
            }
        }
        if (U8(moby, 0x60) & 2) {
            moby_set_state(moby, 4, -1);
            if (U8(moby, 0x43) != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        break;
    case 4:
        if (S32(vars, 0x318) != 0 && S32(vars, 0x2E8) == -1) {
            S32(vars, 0x318) = 0;
        }
        if (S32(vars, 0x318) == 0 && S32(vars, 0x2E0) != -1) {
            kill_3A1FA0(moby_array + (S32(vars, 0x2E0) << 8))
            if (S32(vars, 0x318) == 0) {
                S32(vars, 0x2E0) = -1;
            }
        } else if (S32(vars, 0x318) != 0 && S32(vars, 0x2F8) != -1) {
            kill_3A1FA0(moby_array + (S32(vars, 0x2F8) << 8))
            if (S32(vars, 0x318) != 0) {
                S32(vars, 0x2F8) = -1;
            }
        }
        path_index = S32(vars, 0x318) ? S32(vars, 0x2E8) : S32(vars, 0x2D0);
        if (moby_state_entered(moby)) {
            S32(vars, 0xA8) &= ~4;
            S32(vars, 0xA8) &= ~0x10;
            F32(vars, 0x78) = 0.7f;
            F32(vars, 0x7C) = 0.7f;
            U16(moby, 0x34) &= 0xFEFF;
            F32(vars, 0x80) = 12.566371f;
            S32(vars, 0xA8) |= 3;
            if (path_index != -1) {
                path = map_path_table_two_post_enemy_l08[path_index];
                d0 = dist2_xy(&path->pt[0], vars + 0x2C0);
                if (dist2_xy((u8 *)path + (path->n << 4), vars + 0x2C0) < d0) {
                    walker_set_path(moby, path, 0, 0);
                } else {
                    walker_set_path(moby, path, path->n - 1, path->n - 1);
                }
            }
            if (U8(moby, 0x43) != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        if (path_index == -1) {
            walker_step_facing_point(moby, vars + 0x220);
            if (vec_distance_xy(moby + 0x10, vars + 0x220) < two_post_enemy_strike_range) {
                moby_set_state(moby, 9, -1);
                if (U8(moby, 0x43) != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            }
        } else {
            height_diff = fabs_asm(F32(moby, 0x18) - F32(vars, 0x228));
            r = walker_follow_path_by_index(moby, path_index);
            if (vec_distance_xy(moby + 0x10, vars + 0x220) < two_post_enemy_strike_range) {
                moby_set_state(moby, 9, -1);
                if (U8(moby, 0x43) != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            } else if (r != 0 || U16(moby, 0x96) >= 0x33 || height_diff > 3.0f) {
                moby_set_state(moby, 7, -1);
                if (U8(moby, 0x43) != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
            }
            if (vec_distance_xy(moby + 0x10, vars + 0x220) < 6.0f) {
                moby_set_state(moby, 7, -1);
                if (U8(moby, 0x43) != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
            }
        }
        if (!point_in_shape_group(vars + 0x220, S32(vars, 0x318) ? S32(vars, 0x2F0) : S32(vars, 0x2D8))) {
            moby_set_state(moby, 6, -1);
            if (U8(moby, 0x43) != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        ball_damage_pushed(moby, moby + 0x10, 0x10000, 0, 1, 0, D_L08_001DE258, 8.0f, 1.0f);
        break;
    case 6:
        if (moby_state_entered(moby) && U8(moby, 0x43) != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        walker_step_facing_point(moby, vars + 0x2C0);
        if (vec_distance_xy(moby + 0x10, vars + 0x2C0) < F32(vars, 0xA4)) {
            moby_set_state(moby, 1, 0);
            if (U8(moby, 0x43) != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        }
        break;
    case 7:
        walker_turn_towards(moby, fast_atan2(F32(vars, 0x220) - F32(moby, 0x10), F32(vars, 0x224) - F32(moby, 0x14)));
        if (moby_state_entered(moby) && U8(moby, 0x43) != 4) {
            moby_anim_blend(moby, 4, 0, 8);
        }
        if (U8(moby, 0x60) & 2) {
            moby_set_state(moby, 8, -1);
            if (U8(moby, 0x43) != 5) {
                moby_anim_blend(moby, 5, 0, 2);
            }
        }
        break;
    case 8:
        walker_turn_towards(moby, fast_atan2(F32(vars, 0x220) - F32(moby, 0x10), F32(vars, 0x224) - F32(moby, 0x14)));
        if (moby_state_entered(moby)) {
            S32(vars, 0x328) = 0;
        }
        if (U8(moby, 0x60) & 2) {
            moby_set_state(moby, 4, -1);
            if (U8(moby, 0x43) != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        if (two_post_enemy_shoot_anim_frame < moby_anim_frame_number(moby) && S32(vars, 0x328) < two_post_enemy_volley_shot_count) {
            f32 dist = vec_distance_xy(moby + 0x10, vars + 0x220);
            f32 sp;
            V4_003A1FA0 *pv = &v10;
            v10 = *(V4_003A1FA0 *)(vars + 0x220);
            if (S32(vars, 0x328) != 0) {
                vec_jitter(pv, two_post_enemy_aim_jitter_per_unit * dist);
            }
            sp = two_post_enemy_shot_speed_per_unit * dist;
            moby_point_position(moby, 2, &v20);
            sp = sp * 0.020000001f;
            vec_sub_ab(&v30, &v10, &v20);
            vec_set_length(&v30, &v30, sp);
            v30.z = ballistic_launch_vz(&v20, pv, 0, sp, -(two_post_enemy_shot_gravity * 0.00040000002f));
            thrown_explosive_spawn(&v20, &v30, moby, (f32)U8(vars, 0x44), two_post_enemy_shot_gravity);
            S32(vars, 0x328)++;
        }
        break;
    case 9:
        if (moby_state_entered(moby) && U8(moby, 0x43) != 6) {
            moby_anim_blend(moby, 6, 0, 8);
        }
        walker_turn_towards(moby, fast_atan2(F32(vars, 0x220) - F32(moby, 0x10), F32(vars, 0x224) - F32(moby, 0x14)));
        f = moby_anim_frame_number(moby);
        if (f < (f32)two_post_enemy_strike_first_end_frame && (f32)two_post_enemy_strike_first_start_frame < f) {
            ball_damage_pushed_at_joint(moby, 0, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (f < (f32)two_post_enemy_strike_second_end_frame && (f32)two_post_enemy_strike_second_start_frame < f) {
            ball_damage_pushed_at_joint(moby, 1, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (U8(moby, 0x60) & 2) {
            moby_set_state(moby, 4, -1);
            if (U8(moby, 0x43) != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        break;
    }
    func_L08_003A3B20(moby);
}
/* localdecomp:end func_L08_003A1FA0 */
