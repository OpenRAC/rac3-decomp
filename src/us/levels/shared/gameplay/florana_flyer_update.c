#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_003A1BA8 */
#include "vu0.h"


extern s32 flying_enemy_damage_step(void *);
extern void flying_enemy_report_killed(s32);
extern void flying_enemy_end_frame_us(void *);
extern void moby_remove_us(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(f32, s32, s32);
extern void particle_spawn_cold_splash(void *, void *, f32, s32, s32, s16, s32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 timer_tick_short_us(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 enemy_knockback_update(void *, void *);
extern f32 angle_add_us(f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_step(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern void angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern void nav_goal_set_moby(void *, s32, void *);
extern void nav_goal_update_us(void *, void *, s32, s32);
extern void walker_step_weaving(void *, void *, f32);
extern void walker_step_facing_point(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void walker_turn_towards(void *, f32);
extern void ball_damage_pushed_at_joint(void *, f32, f32, f32, s32, s32, s32, s32, s32);

__asm__(".extern D_L02_001D6694_003A1BA8, 4");
__asm__(".extern D_L02_001DDD30, 4");
__asm__(".extern D_L02_001DDD40, 4");
__asm__(".extern D_L02_001DDD44, 4");
__asm__(".extern D_L02_001DDD54, 4");
__asm__(".extern D_L02_001DDD34, 4");
__asm__(".extern D_L02_001DDD50, 4");
__asm__(".extern D_L02_001DDD48, 4");
__asm__(".extern D_L02_001DDD4C, 4");
__asm__(".extern D_L02_001DDD38, 4");
__asm__(".extern D_L02_001DDD3C, 4");
__asm__(".extern D_L02_001DDCE4_003A1BA8, 4");
__asm__(".extern D_L02_001DDCEC_003A1BA8, 4");
__asm__(".extern D_L02_001DDCF8_003A1BA8, 4");
__asm__(".extern D_L02_001DDCFC_003A1BA8, 4");
__asm__(".extern D_L02_001DDD00_003A1BA8, 4");
__asm__(".extern D_L02_001DDD04_003A1BA8, 4");
__asm__(".extern D_L02_001DDD28_003A1BA8, 4");
__asm__(".extern D_L02_001DDD08_003A1BA8, 4");
__asm__(".extern D_L02_001DDCE8_003A1BA8, 4");
__asm__(".extern D_L02_001DDD0C_003A1BA8, 4");
__asm__(".extern D_L02_001DDD10_003A1BA8, 4");
__asm__(".extern D_L02_001DDCF0_003A1BA8, 4");
__asm__(".extern D_L02_001DDCF4_003A1BA8, 4");
__asm__(".extern D_L02_001DDD14_003A1BA8, 4");
__asm__(".extern D_L02_001DDD1C_003A1BA8, 4");
__asm__(".extern D_L02_001DDD20_003A1BA8, 4");
__asm__(".extern D_L02_001DDD18_003A1BA8, 4");
__asm__(".extern D_L02_001DDD2C, 4");
__asm__(".extern D_L02_001DDD24_003A1BA8, 4");
extern struct Hero hero_us;
extern s32 D_L02_001D6694_003A1BA8;
extern s32 flying_enemy_death_splash_count_us;
extern f32 flying_enemy_death_splash_speed_min_us;
extern f32 flying_enemy_death_splash_speed_max_us;
extern f32 flying_enemy_death_splash_velocity_jitter_us;
extern f32 flying_enemy_death_splash_height_offset_us;
extern f32 flying_enemy_death_splash_position_jitter_us;
extern f32 flying_enemy_death_splash_size_min_us;
extern f32 flying_enemy_death_splash_size_max_us;
extern s32 D_L02_001DDD38;
extern s32 D_L02_001DDD3C;
extern s32 D_L02_001DDCE4_003A1BA8;
extern f32 D_L02_001DDCEC_003A1BA8;
extern f32 D_L02_001DDCF8_003A1BA8;
extern f32 D_L02_001DDCFC_003A1BA8;
extern f32 D_L02_001DDD00_003A1BA8;
extern f32 D_L02_001DDD04_003A1BA8;
extern s32 D_L02_001DDD28_003A1BA8;
extern f32 D_L02_001DDD08_003A1BA8;
extern s32 D_L02_001DDCE8_003A1BA8;
extern f32 D_L02_001DDD0C_003A1BA8;
extern f32 D_L02_001DDD10_003A1BA8;
extern f32 D_L02_001DDCF0_003A1BA8;
extern f32 D_L02_001DDCF4_003A1BA8;
extern s32 D_L02_001DDD14_003A1BA8;
extern s32 D_L02_001DDD1C_003A1BA8;
extern s32 D_L02_001DDD20_003A1BA8;
extern s32 D_L02_001DDD18_003A1BA8;
extern s32 flying_enemy_death_chunk_fade_out_frames_us;
extern s32 D_L02_001DDD24_003A1BA8;

/*
 * Per-frame update of a flying enemy: removes it when its setup or hit check says so, bursts it
 * into particles when its health runs out, then runs its behavior sub-state and movement state:
 * wandering, approaching a point, circling back and attacking.
 */
void florana_flyer_update_us(FloranaFlyerUpdateView *self) {
    FloranaFlyerUpdateFlyingEnemyVars *d;
    vu0_v4 axis, a, b, c;
    s32 i, k, j, r, s16v, s17v;
    f32 f20, f21;
    f32 *rot;
    f32 ang;

    d = self->d;
    if (flying_enemy_damage_step(self) != 0) {
        moby_remove_us(self);
        return;
    }
    if (D_L02_001D6694_003A1BA8 == 2) {
        if ((self->fl.b0 ^ 1) & 1) {
            self->unk_98 = 0;
            self->fl.w = (self->fl.w | 0x41) & 0xEFFF;
            moby_sounds_stop(self, 1);
            d->unk_314 = 1;
        }
        return;
    }
    if (d->unk_314 != 0) {
        self->fl.w &= 0xFFBE;
        self->fl.w |= self->owner->unk_44 & 0x1000;
        self->unk_98 = self->owner->unk_10;
        d->unk_314 = 0;
    }
    if (d->unk_30 <= 0.0f && self->mode != 3) {
        flying_enemy_report_killed((s32)self);
        moby_play_sound_us(3, 0, self);
        {
            s32 i, k, j;
            *(vu0_q *)&axis = 0;
            axis.z = 1.0f;
            for (i = 0; i < flying_enemy_death_splash_count_us; i++) {
                vec_set_length_us(&a, &axis, rand_range_us(flying_enemy_death_splash_speed_min_us, flying_enemy_death_splash_speed_max_us) * NTSC_FRAME_TIME);
                vec_jitter_us(&a, flying_enemy_death_splash_velocity_jitter_us * NTSC_FRAME_TIME);
                vec_set_length_us(&b, &axis, flying_enemy_death_splash_height_offset_us);
                vec_add_ab(&b, &b, &self->pos);
                vec_jitter_us(&b, flying_enemy_death_splash_position_jitter_us);
                f20 = rand_range_us(flying_enemy_death_splash_size_min_us, flying_enemy_death_splash_size_max_us) * 210000.0f;
                particle_spawn_cold_splash(&b, &a, f20, D_L02_001DDD38, D_L02_001DDD3C, rand_int_us(120, 240), 0);
            }
            for (k = 0; k < D_L02_001DDCE4_003A1BA8; k++) { f32 ang2, hgt, rad;
#ifdef VERSION_KR
            f32 way_x;
            f32 way_y;
#endif
                a = self->pos;
                vec_jitter_us(&a, D_L02_001DDCEC_003A1BA8);
                ang2 = rand_angle_us();
                rad = rand_range_us(D_L02_001DDCF8_003A1BA8, D_L02_001DDCFC_003A1BA8);
                hgt = rand_range_us(D_L02_001DDD00_003A1BA8, D_L02_001DDD04_003A1BA8);
#ifdef VERSION_KR
                qzero(&b);
                way_x = fast_cos_us(ang2) * NTSC_FRAME_TIME;
                b.x += way_x * rad;
                way_y = fast_sin_us(ang2) * NTSC_FRAME_TIME;
                b.y += way_y * rad;
                b.z += hgt * NTSC_FRAME_TIME;
#else
                rad = rad * NTSC_FRAME_TIME;
                qzero(&b);
                b.x += fast_cos_us(ang2) * rad;
                b.y += fast_sin_us(ang2) * rad;
                b.z += hgt * NTSC_FRAME_TIME;
#endif
                c = b;
                c.z -= D_L02_001DDD08_003A1BA8 * 0.00027777778450399637f * (f32)(D_L02_001DDD28_003A1BA8);
                for (j = 0; j < D_L02_001DDCE8_003A1BA8; j++) {
                    f32 r1, r2;
                    r1 = rand_range_us(0.5f, 1.5f);
                    b.w = r1 * D_L02_001DDD0C_003A1BA8;
                    c.w = r1 * D_L02_001DDD10_003A1BA8;
                    vec_jitter_us(&a, D_L02_001DDCF0_003A1BA8);
                    vec_jitter_us(&c, D_L02_001DDCF4_003A1BA8 * NTSC_FRAME_TIME);
                    s16v = colour_lerp_us(rand_range_us(0.0f, 1.0f), D_L02_001DDD14_003A1BA8, D_L02_001DDD1C_003A1BA8);
                    s17v = colour_lerp_us(rand_range_us(0.0f, 1.0f), D_L02_001DDD18_003A1BA8, D_L02_001DDD20_003A1BA8);
                    r2 = rand_range_us((f32)flying_enemy_death_chunk_fade_out_frames_us * 0.5f, (f32)flying_enemy_death_chunk_fade_out_frames_us * 2.5f);
                    particle_spawn_three_phase_us(&a, &b, &c, s16v, s17v, D_L02_001DDD24_003A1BA8,
                                      D_L02_001DDD28_003A1BA8, (s32)r2, -1);
                }
            }
        }
        moby_remove_us(self);
        return;
    }
    switch (self->mode) {
    case 0:
        if (moby_substate_entered(self) != 0) {
            d->react_delay = rand_int_us(0, 30);
        }
        if (d->unk_234 == 1) {
            if (timer_tick_short_us(&d->react_delay) != 0) {
                moby_set_state(self, 3, 2);
                break;
            }
        }
        if (d->alerted != 0) {
            if (timer_tick_short_us(&d->react_delay) != 0) {
                moby_set_state(self, 2, 1);
                d->alerted = 0;
                if (d->give_up_timer < 300) {
                    d->give_up_timer = rand_int_us(480, 600);
                }
            }
        }
        break;
    case 1:
        if (d->unk_234 == 1) {
            moby_set_state(self, 3, 2);
            break;
        }
        if (d->give_up_timer == 0) {
            moby_set_state(self, 1, 0);
        }
        break;
    case 2:
        if (d->target == (s32)hero_us.body_moby) {
            if (hero_us.ground_frames != 0) {
                approach_float_us(&self->pos.z, hero_us.body_center.z, 0.05000000447034836f);
            }
        } else {
            approach_float_us(&self->pos.z, d->unk_220.z, NTSC_FRAME_TIME);
        }
        if (d->unk_234 != 1) {
            if (moby_substate_entered(self) == 0) {
                moby_set_state(self, 1, 0);
                if (self->unk_43 != 1) {
                    moby_anim_blend_us(self, 1, 0, 0);
                }
                d->give_up_timer = rand_int_us(580, 600);
            }
        }
        break;
    case 3:
        r = enemy_knockback_update(self, d->hit_block);
        if (d->unk_30 <= 0.0f) {
            self->angle = angle_add_us(self->angle, DEG_TO_RAD(40.0f));
            if (self->unk_BC == 0) {
                moby_play_sound_us(3, 0, self);
                self->unk_BC = 1;
            }
        }
        if (r & 1) {
            flying_enemy_report_killed((s32)self);
            {
                s32 i, k, j;
                *(vu0_q *)&axis = 0;
                axis.z = 1.0f;
                for (i = 0; i < flying_enemy_death_splash_count_us; i++) {
                    vec_set_length_us(&a, &axis, rand_range_us(flying_enemy_death_splash_speed_min_us, flying_enemy_death_splash_speed_max_us) * NTSC_FRAME_TIME);
                    vec_jitter_us(&a, flying_enemy_death_splash_velocity_jitter_us * NTSC_FRAME_TIME);
                    vec_set_length_us(&b, &axis, flying_enemy_death_splash_height_offset_us);
                    vec_add_ab(&b, &b, &self->pos);
                    vec_jitter_us(&b, flying_enemy_death_splash_position_jitter_us);
                    f20 = rand_range_us(flying_enemy_death_splash_size_min_us, flying_enemy_death_splash_size_max_us) * 210000.0f;
                    particle_spawn_cold_splash(&b, &a, f20, D_L02_001DDD38, D_L02_001DDD3C, rand_int_us(120, 240), 0);
                }
                for (k = 0; k < D_L02_001DDCE4_003A1BA8; k++) { f32 ang2, hgt, rad;
#ifdef VERSION_KR
            f32 way_x;
            f32 way_y;
#endif
                    a = self->pos;
                    vec_jitter_us(&a, D_L02_001DDCEC_003A1BA8);
                    ang2 = rand_angle_us();
                    rad = rand_range_us(D_L02_001DDCF8_003A1BA8, D_L02_001DDCFC_003A1BA8);
                    hgt = rand_range_us(D_L02_001DDD00_003A1BA8, D_L02_001DDD04_003A1BA8);
#ifdef VERSION_KR
                    qzero(&b);
                    way_x = fast_cos_us(ang2) * NTSC_FRAME_TIME;
                    b.x += way_x * rad;
                    way_y = fast_sin_us(ang2) * NTSC_FRAME_TIME;
                    b.y += way_y * rad;
                    b.z += hgt * NTSC_FRAME_TIME;
#else
                    rad = rad * NTSC_FRAME_TIME;
                    qzero(&b);
                    b.x += fast_cos_us(ang2) * rad;
                    b.y += fast_sin_us(ang2) * rad;
                    b.z += hgt * NTSC_FRAME_TIME;
#endif
                    c = b;
                    c.z -= D_L02_001DDD08_003A1BA8 * 0.00027777778450399637f * (f32)(D_L02_001DDD28_003A1BA8);
                    for (j = 0; j < D_L02_001DDCE8_003A1BA8; j++) {
                        f32 r1, r2;
                        r1 = rand_range_us(0.5f, 1.5f);
                        b.w = r1 * D_L02_001DDD0C_003A1BA8;
                        c.w = r1 * D_L02_001DDD10_003A1BA8;
                        vec_jitter_us(&a, D_L02_001DDCF0_003A1BA8);
                        vec_jitter_us(&c, D_L02_001DDCF4_003A1BA8 * NTSC_FRAME_TIME);
                        s16v = colour_lerp_us(rand_range_us(0.0f, 1.0f), D_L02_001DDD14_003A1BA8, D_L02_001DDD1C_003A1BA8);
                        s17v = colour_lerp_us(rand_range_us(0.0f, 1.0f), D_L02_001DDD18_003A1BA8, D_L02_001DDD20_003A1BA8);
                        r2 = rand_range_us((f32)flying_enemy_death_chunk_fade_out_frames_us * 0.5f, (f32)flying_enemy_death_chunk_fade_out_frames_us * 2.5f);
                        particle_spawn_three_phase_us(&a, &b, &c, s16v, s17v, D_L02_001DDD24_003A1BA8,
                                          D_L02_001DDD28_003A1BA8, (s32)r2, -1);
                    }
                }
            }
            moby_remove_us(self);
            return;
        } else if (r & 2) {
            if (d->unk_234 == 1) {
                moby_set_state(self, 3, 2);
            } else {
                moby_set_state(self, 2, 1);
                d->give_up_timer = rand_int_us(580, 600);
            }
        }
        break;
    }
    switch (self->state) {
    case 2:
        break;
    case 1:
        if (moby_state_entered(self) != 0) {
            f20 = rand_angle_us();
            f21 = rand_range_us(1.0f, 3.0f);
            qzero(&d->point);
            d->point.x = fast_cos_us(f20) * f21;
            d->point.y = fast_sin_us(f20) * f21;
            vec_add_ab(&d->point, &d->point, &d->point2);
            if (d->zone != -1 && point_in_shape_group(&d->point, d->zone) == 0) {
                d->point = d->point2;
            }
            d->unk_2DC = rand_int_us(300, 530);
            walker_set_params(self, 0.004444444552063942f, 0.10000000894069672f, (DEG_TO_RAD(800.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME);
        }
        walker_step(self, &d->point, self->yaw);
        rot = &self->yaw;
        ang = fast_atan2_us(d->point.x - self->pos.x, d->point.y - self->pos.y);
        angle_approach(rot, d->rate, ang, (DEG_TO_RAD(800.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(800.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME, 0);
        if (vec_distance_xy_us(&self->pos, &d->point) < 0.75f) {
            f20 = rand_angle_us();
            f21 = rand_range_us(1.0f, 3.0f);
            qzero(&d->point);
            d->point.x = fast_cos_us(f20) * f21;
            d->point.y = fast_sin_us(f20) * f21;
            vec_add_ab(&d->point, &d->point, &d->point2);
            if (d->zone != -1 && point_in_shape_group(&d->point, d->zone) == 0) {
                d->point = d->point2;
            }
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            nav_goal_set_moby(self, d->target, &d->nav_goal.waypoint.x);
            walker_set_params(self, 0.0047222222201526165f, 0.11666667461395264f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        nav_goal_update_us(self, &d->nav_goal.waypoint.x, 0, 0);
        walker_step_weaving(self, &d->nav_goal.waypoint.x, d->yaw);
        if (vec_distance_xy_us(&self->pos, &d->unk_220) < 1.3f) {
            if (self->unk_43 != 3) {
                moby_anim_blend_us(self, 3, 0, 6);
            }
            moby_set_state(self, 4, -1);
        }
        break;
    case 5:
        if (moby_state_entered(self) != 0) {
            vec_sub_ba(&axis, &self->pos, &d->unk_220);
            vec_set_length_us(&axis, &axis, rand_range_us(4.0f, 5.0f));
            vec_add_ab(&d->point, &self->pos, &axis);
        }
        walker_step_facing_point(self, &d->point);
        if (vec_distance_xy_us(&self->pos, &d->point) < 0.5f || self->unk_96 >= 0x79) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 4:
        walker_set_params(self, 0.013333333656191826f, 0.30000001192092896f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        if (vec_distance_xy_us(&self->pos, &d->unk_220) > 1.2f && self->unk_42 == 3 && moby_anim_frame_number(self) > 8.0f) {
            self->unk_48 = 1.0f;
        } else if (self->unk_42 == 3) {
            moby_anim_frame_number(self);
        }
        walker_turn_towards(self, fast_atan2_us(d->unk_220.x - self->pos.x, d->unk_220.y - self->pos.y));
        self->unk_48 = 1.0f;
        if (d->unk_5F != 0) {
            ball_damage_pushed_at_joint(self, 0.5f, (f32)d->unk_44, 1.0f, 0, 0x10001, 0, 1, 0);
        } else {
            ball_damage_pushed_at_joint(self, 0.5f, (f32)d->unk_44, 1.0f, 0, 1, 0, 1, 0);
        }
        if (self->unk_60 & 2) {
            if (self->unk_43 != 1) {
                moby_anim_blend_us(self, 1, 0, 6);
            }
            moby_set_state(self, 5, -1);
            walker_set_params(self, 0.004444444552063942f, 0.10000000894069672f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            if (d->target != (s32)hero_us.body_moby) {
                moby_set_state(self, 3, -1);
            }
        }
        break;
    }
    flying_enemy_end_frame_us(self);
}
/* localdecomp:end func_L02_003A1BA8 */
