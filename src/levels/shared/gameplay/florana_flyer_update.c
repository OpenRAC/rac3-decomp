#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/florana_flyer_update.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x30]; u16 f44; } FlyingEnemyClassView;
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[0x10];
    u8 f44;
    u8 pad45[0x1A];
    u8 f5F;
    u8 pad60[0x100];
    u8 b160[0xC0];
    vu0_v4 v220;
    s32 f230;
    s16 f234;
    u8 pad236[0x9A];
    s32 f2D0;
    u8 pad2D4[2];
    s16 f2D6;
    s32 f2D8;
    s32 f2DC;
    vu0_v4 v2E0;
    vu0_v4 v2F0;
    s32 f300;
    u8 b304[0xC];
    f32 f310;
    s32 f314;
    u8 pad318[8];
    u8 b320[0x10];
} FlyingEnemyVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    FlyingEnemyClassView *owner;
    u8 pad28[0xC];
    union { u16 w; u8 b0; } fl;
    u8 pad36[0xC];
    u8 f42;
    u8 f43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x14];
    u8 f60;
    u8 pad61[7];
    FlyingEnemyVars *d;
    u8 pad6C[0x29];
    u8 mode;
    u16 f96;
    s32 f98;
    u8 pad9C[0x20];
    u8 fBC;
    u8 padBD[0x37];
    f32 fF4;
    f32 fF8;
} Obj_003A3988;
typedef struct {
    u8 pad0[0xD8];
    f32 fD8;
    u8 padDC[0x284];
    s32 f360;
    u8 pad364[0x225C];
    s32 f25C0;
} FlyingEnemyHeroView;

/* localdecomp:start func_L02_003A3988 */
#include "vu0.h"


extern s32 flying_enemy_damage_step(void *);
extern void flying_enemy_report_killed(s32);
extern void flying_enemy_end_frame(void *);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(f32, s32, s32);
extern void func_L01_004739D8(void *, void *, f32, s32, s32, s16, s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 timer_tick_short(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 approach_float(f32 *, f32, f32);
extern s32 enemy_knockback_update(void *, void *);
extern f32 angle_add(f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_step(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern void angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern f32 vec_distance_xy(void *, void *);
extern void nav_goal_set_moby(void *, s32, void *);
extern void nav_goal_update(void *, void *, s32, s32);
extern void walker_step_weaving(void *, void *, f32);
extern void walker_step_facing_point(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void walker_turn_towards(void *, f32);
extern void ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);

__asm__(".extern D_L02_001D6694, 4");
__asm__(".extern D_L02_001DDCF0, 4");
__asm__(".extern D_L02_001DDD00, 4");
__asm__(".extern D_L02_001DDD04, 4");
__asm__(".extern D_L02_001DDD14, 4");
__asm__(".extern D_L02_001DDCF4, 4");
__asm__(".extern D_L02_001DDD10, 4");
__asm__(".extern D_L02_001DDD08, 4");
__asm__(".extern D_L02_001DDD0C, 4");
__asm__(".extern D_L02_001DDCF8, 4");
__asm__(".extern D_L02_001DDCFC, 4");
__asm__(".extern D_L02_001DDCA4, 4");
__asm__(".extern D_L02_001DDCAC, 4");
__asm__(".extern D_L02_001DDCB8, 4");
__asm__(".extern D_L02_001DDCBC, 4");
__asm__(".extern D_L02_001DDCC0, 4");
__asm__(".extern D_L02_001DDCC4, 4");
__asm__(".extern D_L02_001DDCE8, 4");
__asm__(".extern D_L02_001DDCC8, 4");
__asm__(".extern D_L02_001DDCA8, 4");
__asm__(".extern D_L02_001DDCCC, 4");
__asm__(".extern D_L02_001DDCD0, 4");
__asm__(".extern D_L02_001DDCB0, 4");
__asm__(".extern D_L02_001DDCB4, 4");
__asm__(".extern D_L02_001DDCD4, 4");
__asm__(".extern D_L02_001DDCDC, 4");
__asm__(".extern D_L02_001DDCE0, 4");
__asm__(".extern D_L02_001DDCD8, 4");
__asm__(".extern D_L02_001DDCEC, 4");
__asm__(".extern D_L02_001DDCE4, 4");
extern FlyingEnemyHeroView hero;
extern s32 game_mode_current;
extern s32 flying_enemy_death_splash_count;
extern f32 flying_enemy_death_splash_speed_min;
extern f32 flying_enemy_death_splash_speed_max;
extern f32 flying_enemy_death_splash_velocity_jitter;
extern f32 flying_enemy_death_splash_height_offset;
extern f32 flying_enemy_death_splash_position_jitter;
extern f32 flying_enemy_death_splash_size_min;
extern f32 flying_enemy_death_splash_size_max;
extern s32 D_L02_001DDCF8;
extern s32 D_L02_001DDCFC;
extern s32 flying_enemy_death_chunk_count;
extern f32 flying_enemy_death_chunk_position_jitter;
extern f32 flying_enemy_death_chunk_spread_speed_min;
extern f32 flying_enemy_death_chunk_spread_speed_max;
extern f32 flying_enemy_death_chunk_rise_speed_min;
extern f32 flying_enemy_death_chunk_rise_speed_max;
extern s32 flying_enemy_death_chunk_blend_frames;
extern f32 flying_enemy_death_chunk_fall_accel;
extern s32 flying_enemy_death_chunk_particle_count;
extern f32 flying_enemy_death_chunk_start_size;
extern f32 flying_enemy_death_chunk_end_size;
extern f32 flying_enemy_death_chunk_particle_position_jitter;
extern f32 flying_enemy_death_chunk_end_velocity_jitter;
extern s32 flying_enemy_death_chunk_start_color_a;
extern s32 flying_enemy_death_chunk_start_color_b;
extern s32 flying_enemy_death_chunk_end_color_b;
extern s32 flying_enemy_death_chunk_end_color_a;
extern s32 flying_enemy_death_chunk_fade_out_frames;
extern s32 flying_enemy_death_chunk_fade_in_frames;

/* Per-frame update of a flying enemy: removes it when its setup or hit check says so, bursts it
   into particles when its health runs out, then runs its behavior sub-state (+0x95) and movement
   state (+0x20): wandering, approaching a point, circling back and attacking. */
void florana_flyer_update(Obj_003A3988 *self) {
    FlyingEnemyVars *vars;
    vu0_v4 axis, a, b, c;
    s32 i, k, j, knockback_result, s16v, s17v;
    f32 f20, f21;
    f32 *yaw;
    f32 target_yaw;

    vars = self->d;
    if (flying_enemy_damage_step(self) != 0) {
        moby_remove(self);
        return;
    }
    if (game_mode_current == 2) {
        if ((self->fl.b0 ^ 1) & 1) {
            self->f98 = 0;
            self->fl.w = (self->fl.w | 0x41) & 0xEFFF;
            moby_sounds_stop(self, 1);
            vars->f314 = 1;
        }
        return;
    }
    if (vars->f314 != 0) {
        self->fl.w &= 0xFFBE;
        self->fl.w |= self->owner->f44 & 0x1000;
        self->f98 = self->owner->f10;
        vars->f314 = 0;
    }
    /* Out of health: throw the two particle bursts and remove the moby. Sub-state 3 (knocked
       back) waits for the flight to end first. */
    if (vars->f30 <= 0.0f && self->mode != 3) {
        flying_enemy_report_killed((s32)self);
        moby_play_sound(3, 0, self);
        {
            s32 i, k, j;
            *(u128_t *)&axis = 0;
            axis.z = 1.0f;
            for (i = 0; i < flying_enemy_death_splash_count; i++) {
                vec_set_length(&a, &axis, rand_range(flying_enemy_death_splash_speed_min, flying_enemy_death_splash_speed_max) * 0.020000001f);
                vec_jitter(&a, flying_enemy_death_splash_velocity_jitter * 0.020000001f);
                vec_set_length(&b, &axis, flying_enemy_death_splash_height_offset);
                vec_add_ab(&b, &b, &self->pos);
                vec_jitter(&b, flying_enemy_death_splash_position_jitter);
                f20 = rand_range(flying_enemy_death_splash_size_min, flying_enemy_death_splash_size_max) * 210000.0f;
                func_L01_004739D8(&b, &a, f20, D_L02_001DDCF8, D_L02_001DDCFC, (rand_int(120, 240) * 5 + 2) / 6, 0);
            }
            for (k = 0; k < flying_enemy_death_chunk_count; k++) { f32 ang2, hgt, rad;
                a = self->pos;
                vec_jitter(&a, flying_enemy_death_chunk_position_jitter);
                ang2 = rand_angle();
                rad = rand_range(flying_enemy_death_chunk_spread_speed_min, flying_enemy_death_chunk_spread_speed_max);
                hgt = rand_range(flying_enemy_death_chunk_rise_speed_min, flying_enemy_death_chunk_rise_speed_max);
                rad = rad * 0.020000001f;
                qzero(&b);
                b.x += fast_cos(ang2) * rad;
                b.y += fast_sin(ang2) * rad;
                b.z += hgt * 0.020000001f;
                c = b;
                c.z -= flying_enemy_death_chunk_fall_accel * 0.00040000002f * (f32)((flying_enemy_death_chunk_blend_frames * 5 + 2) / 6);
                for (j = 0; j < flying_enemy_death_chunk_particle_count; j++) {
                    f32 r1, r2;
                    r1 = rand_range(0.5f, 1.5f);
                    b.w = r1 * flying_enemy_death_chunk_start_size;
                    c.w = r1 * flying_enemy_death_chunk_end_size;
                    vec_jitter(&a, flying_enemy_death_chunk_particle_position_jitter);
                    vec_jitter(&c, flying_enemy_death_chunk_end_velocity_jitter * 0.020000001f);
                    s16v = colour_lerp(rand_range(0.0f, 1.0f), flying_enemy_death_chunk_start_color_a, flying_enemy_death_chunk_start_color_b);
                    s17v = colour_lerp(rand_range(0.0f, 1.0f), flying_enemy_death_chunk_end_color_a, flying_enemy_death_chunk_end_color_b);
                    r2 = rand_range((f32)flying_enemy_death_chunk_fade_out_frames * 0.5f, (f32)flying_enemy_death_chunk_fade_out_frames * 2.5f);
                    particle_spawn_three_phase(&a, &b, &c, s16v, s17v, (flying_enemy_death_chunk_fade_in_frames * 5 + 2) / 6,
                                      (flying_enemy_death_chunk_blend_frames * 5 + 2) / 6, (s32)((r2 * 5.0f + 2.0f) / 6.0f), -1);
                }
            }
        }
        moby_remove(self);
        return;
    }
    switch (self->mode) {
    case 0:
        if (moby_substate_entered(self) != 0) {
            vars->f2D6 = (rand_int(0, 30) * 5 + 2) / 6;
        }
        if (vars->f234 == 1) {
            if (timer_tick_short(&vars->f2D6) != 0) {
                moby_set_state(self, 3, 2);
                break;
            }
        }
        if (vars->f2D8 != 0) {
            if (timer_tick_short(&vars->f2D6) != 0) {
                moby_set_state(self, 2, 1);
                vars->f2D8 = 0;
                if (vars->f2D0 < 250) {
                    vars->f2D0 = (rand_int(480, 600) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 1:
        if (vars->f234 == 1) {
            moby_set_state(self, 3, 2);
            break;
        }
        if (vars->f2D0 == 0) {
            moby_set_state(self, 1, 0);
        }
        break;
    case 2:
        if (vars->f230 == hero.f25C0) {
            if (hero.f360 != 0) {
                approach_float(&self->pos.z, hero.fD8, 0.060000002f);
            }
        } else {
            approach_float(&self->pos.z, vars->v220.z, 0.020000001f);
        }
        if (vars->f234 != 1) {
            if (moby_substate_entered(self) == 0) {
                moby_set_state(self, 1, 0);
                if (self->f43 != 1) {
                    moby_anim_blend(self, 1, 0, 0);
                }
                vars->f2D0 = (rand_int(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        knockback_result = enemy_knockback_update(self, vars->b160);
        if (vars->f30 <= 0.0f) {
            self->fF4 = angle_add(self->fF4, 0.6981317f);
            if (self->fBC == 0) {
                moby_play_sound(3, 0, self);
                self->fBC = 1;
            }
        }
        if (knockback_result & 1) {
            flying_enemy_report_killed((s32)self);
            {
                s32 i, k, j;
                *(u128_t *)&axis = 0;
                axis.z = 1.0f;
                for (i = 0; i < flying_enemy_death_splash_count; i++) {
                    vec_set_length(&a, &axis, rand_range(flying_enemy_death_splash_speed_min, flying_enemy_death_splash_speed_max) * 0.020000001f);
                    vec_jitter(&a, flying_enemy_death_splash_velocity_jitter * 0.020000001f);
                    vec_set_length(&b, &axis, flying_enemy_death_splash_height_offset);
                    vec_add_ab(&b, &b, &self->pos);
                    vec_jitter(&b, flying_enemy_death_splash_position_jitter);
                    f20 = rand_range(flying_enemy_death_splash_size_min, flying_enemy_death_splash_size_max) * 210000.0f;
                    func_L01_004739D8(&b, &a, f20, D_L02_001DDCF8, D_L02_001DDCFC, (rand_int(120, 240) * 5 + 2) / 6, 0);
                }
                for (k = 0; k < flying_enemy_death_chunk_count; k++) { f32 ang2, hgt, rad;
                    a = self->pos;
                    vec_jitter(&a, flying_enemy_death_chunk_position_jitter);
                    ang2 = rand_angle();
                    rad = rand_range(flying_enemy_death_chunk_spread_speed_min, flying_enemy_death_chunk_spread_speed_max);
                    hgt = rand_range(flying_enemy_death_chunk_rise_speed_min, flying_enemy_death_chunk_rise_speed_max);
                    rad = rad * 0.020000001f;
                    qzero(&b);
                    b.x += fast_cos(ang2) * rad;
                    b.y += fast_sin(ang2) * rad;
                    b.z += hgt * 0.020000001f;
                    c = b;
                    c.z -= flying_enemy_death_chunk_fall_accel * 0.00040000002f * (f32)((flying_enemy_death_chunk_blend_frames * 5 + 2) / 6);
                    for (j = 0; j < flying_enemy_death_chunk_particle_count; j++) {
                        f32 r1, r2;
                        r1 = rand_range(0.5f, 1.5f);
                        b.w = r1 * flying_enemy_death_chunk_start_size;
                        c.w = r1 * flying_enemy_death_chunk_end_size;
                        vec_jitter(&a, flying_enemy_death_chunk_particle_position_jitter);
                        vec_jitter(&c, flying_enemy_death_chunk_end_velocity_jitter * 0.020000001f);
                        s16v = colour_lerp(rand_range(0.0f, 1.0f), flying_enemy_death_chunk_start_color_a, flying_enemy_death_chunk_start_color_b);
                        s17v = colour_lerp(rand_range(0.0f, 1.0f), flying_enemy_death_chunk_end_color_a, flying_enemy_death_chunk_end_color_b);
                        r2 = rand_range((f32)flying_enemy_death_chunk_fade_out_frames * 0.5f, (f32)flying_enemy_death_chunk_fade_out_frames * 2.5f);
                        particle_spawn_three_phase(&a, &b, &c, s16v, s17v, (flying_enemy_death_chunk_fade_in_frames * 5 + 2) / 6,
                                          (flying_enemy_death_chunk_blend_frames * 5 + 2) / 6, (s32)((r2 * 5.0f + 2.0f) / 6.0f), -1);
                    }
                }
            }
            moby_remove(self);
            return;
        } else if (knockback_result & 2) {
            if (vars->f234 == 1) {
                moby_set_state(self, 3, 2);
            } else {
                moby_set_state(self, 2, 1);
                vars->f2D0 = (rand_int(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    }
    /* Movement, by state. */
    switch (self->state) {
    case 2:
        break;
    case 1:
        if (moby_state_entered(self) != 0) {
            f20 = rand_angle();
            f21 = rand_range(1.0f, 3.0f);
            qzero(&vars->v2F0);
            vars->v2F0.x = fast_cos(f20) * f21;
            vars->v2F0.y = fast_sin(f20) * f21;
            vec_add_ab(&vars->v2F0, &vars->v2F0, &vars->v2E0);
            if (vars->f300 != -1 && point_in_shape_group(&vars->v2F0, vars->f300) == 0) {
                vars->v2F0 = vars->v2E0;
            }
            vars->f2DC = rand_int(300, 530);
            walker_set_params(self, 0.0064000003f, 0.120000005f, 0.005585054f, 0.34906587f);
        }
        walker_step(self, &vars->v2F0, self->fF8);
        yaw = &self->fF8;
        target_yaw = fast_atan2(vars->v2F0.x - self->pos.x, vars->v2F0.y - self->pos.y);
        angle_approach(yaw, vars->b304, target_yaw, 0.005585054f, 0.005585054f, 0.34906587f, 0);
        if (vec_distance_xy(&self->pos, &vars->v2F0) < 0.75f) {
            f20 = rand_angle();
            f21 = rand_range(1.0f, 3.0f);
            qzero(&vars->v2F0);
            vars->v2F0.x = fast_cos(f20) * f21;
            vars->v2F0.y = fast_sin(f20) * f21;
            vec_add_ab(&vars->v2F0, &vars->v2F0, &vars->v2E0);
            if (vars->f300 != -1 && point_in_shape_group(&vars->v2F0, vars->f300) == 0) {
                vars->v2F0 = vars->v2E0;
            }
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            nav_goal_set_moby(self, vars->f230, vars->b320);
            walker_set_params(self, 0.0068000006f, 0.14000002f, 0.010053097f, 0.25132743f);
        }
        nav_goal_update(self, vars->b320, 0, 0);
        walker_step_weaving(self, vars->b320, vars->f310);
        if (vec_distance_xy(&self->pos, &vars->v220) < 1.3f) {
            if (self->f43 != 3) {
                moby_anim_blend(self, 3, 0, 5);
            }
            moby_set_state(self, 4, -1);
        }
        break;
    case 5:
        if (moby_state_entered(self) != 0) {
            vec_sub_ba(&axis, &self->pos, &vars->v220);
            vec_set_length(&axis, &axis, rand_range(4.0f, 5.0f));
            vec_add_ab(&vars->v2F0, &self->pos, &axis);
        }
        walker_step_facing_point(self, &vars->v2F0);
        if (vec_distance_xy(&self->pos, &vars->v2F0) < 0.5f || self->f96 >= 0x79) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 4:
        walker_set_params(self, 0.0192f, 0.36f, 0.010053097f, 0.25132743f);
        if (vec_distance_xy(&self->pos, &vars->v220) > 1.2f && self->f42 == 3 && moby_anim_frame_number(self) > 8.0f) {
            self->f48 = 1.0f;
        } else if (self->f42 == 3) {
            moby_anim_frame_number(self);
        }
        walker_turn_towards(self, fast_atan2(vars->v220.x - self->pos.x, vars->v220.y - self->pos.y));
        self->f48 = 1.0f;
        if (vars->f5F != 0) {
            ball_damage_pushed_at_joint(self, 0, 0.5f, 0x10001, (f32)vars->f44, 1.0f, 0, 1, 0);
        } else {
            ball_damage_pushed_at_joint(self, 0, 0.5f, 1, (f32)vars->f44, 1.0f, 0, 1, 0);
        }
        if (self->f60 & 2) {
            if (self->f43 != 1) {
                moby_anim_blend(self, 1, 0, 5);
            }
            moby_set_state(self, 5, -1);
            walker_set_params(self, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
            if (vars->f230 != hero.f25C0) {
                moby_set_state(self, 3, -1);
            }
        }
        break;
    }
    flying_enemy_end_frame(self);
}
/* localdecomp:end func_L02_003A3988 */

/* localdecomp:start func_L02_003A49F0 */
extern s32 florana_flyer_init(void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void moby_group_flag_same_class(void *);
extern void skill_point_award(s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 level_current;
extern s32 level_current_003A49F0;
__asm__(".extern D_001D545C_003A49F0, 16");
extern s32 skill_point_7_kill_count;
extern s32 skill_point_7_kill_count_003A49F0;
__asm__(".extern D_001D67B0_003A49F0, 16");
extern s32 level_frame_count;

/* Damage and upkeep step for the flying enemy: returns 1 when it should be removed. Handles hits
   (counting kills by three weapon moby classes on level 5 toward skill point 7) and, every
   eighth frame, joins the enemy roster and looks for a target. */
s32 flying_enemy_damage_step(void *arg)
{
    u8 *a0 = arg;
    u8 *vars = *(u8 **)(a0 + 0x68);
    u8 *attacker;

    if (a0[0x20] == 0 && florana_flyer_init(a0) != 0) {
        return 1;
    }
    if (vars[0x3E] == 2) {
        goto die;
    }
    attacker = 0;
    if (level_current == 5) {
        u8 *hit = damage_queue_get(a0, 0x10000, 1);
        if (hit != 0) {
            attacker = *(u8 **)(hit + 0x20);
        }
    }
    if (func_L01_00452FB0(a0, vars + 0x160, 0, 0, 0) != 0) {
        moby_group_flag_same_class(a0);
        if (level_current_003A49F0 == 5 && *(f32 *)(vars + 0x30) <= 0.0f && attacker != 0) {
            s16 attacker_class = *(s16 *)(attacker + 0xAA);
            if (attacker_class == 0x189B || attacker_class == 0x1BC3 || attacker_class == 0x1D3E) {
                s32 kill_count = skill_point_7_kill_count_003A49F0 + 1;
                skill_point_7_kill_count = kill_count;
                if (kill_count >= 15) {
                    skill_point_award(7);
                }
            }
        }
    }
    enemy_infection_update(a0, vars + 0x30, 0);
    if (vars[0x5E] != 0) {
die:
        flying_enemy_report_killed((s32)a0);
        return 1;
    }
    if ((*(s16 *)(a0 + 0xB2) + 8) % 8 != level_frame_count % 8) {
        return 0;
    }
    if (vars[0x5F] != 0) {
        enemy_roster_add(a0, 3);
        if (a0[0x95] == 0) {
            enemy_find_target(a0, *(s32 *)(vars + 0x2C0), *(f32 *)(vars + 0x2C4), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(a0, *(s32 *)(vars + 0x2C8), *(f32 *)(vars + 0x2CC), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        if (*(f32 *)(vars + 0x2CC) > 0.0f) {
            enemy_roster_add(a0, 3);
        }
        if (a0[0x95] == 0) {
            enemy_find_target(a0, *(s32 *)(vars + 0x2C0), *(f32 *)(vars + 0x2C4), vars + 0x2E0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(a0, *(s32 *)(vars + 0x2C8), *(f32 *)(vars + 0x2CC), vars + 0x2E0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L02_003A49F0 */

/* localdecomp:start func_L02_003A4CC0 */
/* from the NTSC-U draft nonmatching/levels/`florana_flyer_init`.c (func_L02_003A2DA8), with PAL names and constants */
typedef struct {
    u8 pad000[0x30];
    f32 f030;
    s16 h034;
    u8 pad036[0x3];
    u8 b039;
    u8 pad03A[0x4];
    u8 b03E;
    u8 pad03F[0x1];
    f32 f040;
    u8 pad044[0x14];
    u8 b058;
    u8 pad059[0x1];
    u8 b05A;
    u8 pad05B[0x15];
    f32 f070;
    f32 f074;
    f32 f078;
    f32 f07C;
    f32 f080;
    u8 pad084[0x18];
    f32 f09C;
    f32 f0A0;
    u8 pad0A4[0x4];
    s32 i0A8;
    u8 pad0AC[0xC4];
    u8 b170;
    u8 pad171[0x5];
    u8 b176;
    u8 pad177[0x5];
    f32 f17C;
    f32 f180;
    f32 f184;
    f32 f188;
    f32 f18C;
    f32 f190;
    f32 f194;
    u8 pad198[0x4];
    f32 f19C;
    f32 f1A0;
    u8 pad1A4[0x4];
    u8 b1A8;
    u8 pad1A9[0x29];
    u8 b1D2;
    u8 b1D3;
    u8 pad1D4[0x2];
    u8 b1D6;
    u8 b1D7;
    u8 b1D8;
    u8 b1D9;
    u8 b1DA;
    u8 b1DB;
    u8 pad1DC[0xE8];
    f32 f2C4;
    u8 pad2C8[0x18];
    vu0_v4 home;
    u8 pad2F0[0x18];
    f32 f308;
    u8 pad30C[0x4];
    f32 f310;
} FlyingEnemyInitVars;
typedef struct {
    u8 pad000[0x24];
    f32 scale;
} FlyingEnemyScaleClass;
typedef struct {
    u8 pad000[0x10];
    vu0_v4 pos;
    u8 pad020[0x4];
    FlyingEnemyScaleClass *cls;
    u8 pad028[0x4];
    f32 scale;
    u8 pad030[0x13];
    u8 anim;
    u8 pad044[0x24];
    FlyingEnemyInitVars *vars;
} FlyingEnemyInitMoby;
extern s32 skill_point_7_kill_count_florana;
__asm__(".extern D_L02_001D67B0, 4");
extern s32 level_current;
extern s32 level_current_003A4CC0;
__asm__(".extern D_001D545C_003A4CC0, 16");
extern f32 rand_angle(void);
extern f32 raycast_down_height_front(void *, s32, f32, void *);
extern f32 rand_range_signed(f32, f32);

/* Sets up the flying enemy's pvars on its first frame: home position, hover height, walker
   speeds, size (four times the class scale) and first state. Returns 1 when the enemy should be
   removed instead (level 2, with +0x2C4 below 1). */
s32 florana_flyer_init(void *arg) {
    FlyingEnemyInitMoby *moby = arg;
    FlyingEnemyInitVars *vars = moby->vars;
    vu0_v4 *pos = &moby->pos;

    vars->home = moby->pos;
    skill_point_7_kill_count_florana = 0;
    vars->f308 = rand_angle();
    moby->pos.z = raycast_down_height_front(pos, 0, 0.5f, 0) + 0.5f;
    if (moby->pos.z < 2.0f) {
        moby->pos.z = vars->home.z;
    }
    if (vars->f2C4 < 1.0f && level_current == 2) {
        return 1;
    }
    vars->f310 = rand_range_signed(15.0f, 35.0f) * 0.017453292f;
    vars->b170 = 6;
    vars->b176 = 0;
    vars->b1D6 = 1;
    vars->f184 = 0.010000001f;
    vars->f190 = 0.5f;
    vars->b1A8 = 3;
    vars->b1D3 = 15;
    vars->b1D2 = 6;
    vars->f17C = 0.3f;
    vars->f180 = 0.020000001f;
    vars->f188 = 0.010000001f;
    vars->f18C = 0.00040000002f;
    vars->f194 = 0.5f;
    vars->f19C = 0.15f;
    vars->b1D7 = 1;
    vars->b1DB = 255;
    vars->b1D8 = 0;
    vars->b1D9 = 0;
    vars->b1DA = 0;
    if (vars->home.z > 310.0f) {
        if (level_current_003A4CC0 == 2) {
            vars->f1A0 = 310.0f;
        }
    } else {
        if (level_current_003A4CC0 == 2) {
            vars->f1A0 = 25.0f;
        }
    }
    if (level_current_003A4CC0 == 5) {
        vars->f1A0 = moby->pos.z - 25.0f;
    }
    moby->scale = moby->cls->scale * 4.0f;
    vars->f07C = 1.0f;
    vars->i0A8 |= 4;
    vars->f070 = 0.45f;
    vars->f074 = 0.05f;
    vars->f078 = 0.5f;
    vars->f080 = 0.7853982f;
    vars->f0A0 = 0.34906584f;
    vars->f09C = 0.00392f;
    walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    vars->b058 = 20;
    vars->b05A = 14;
    if (vars->h034 == 0) {
        vars->f030 = 1.0f;
        vars->h034 = 1;
    }
    vars->b039 = 1;
    vars->b03E = 1;
    vars->f040 = 0.3f;
    moby_set_state(moby, 1, 0);
    if (moby->anim != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L02_003A4CC0 */

/* localdecomp:start func_L02_003A5010 */
void moby_killed(s32, s32, s32);
/* Reports the moby as killed (moby_killed with 0 and 3). */
void flying_enemy_report_killed(s32 moby) {
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L02_003A5010 */
