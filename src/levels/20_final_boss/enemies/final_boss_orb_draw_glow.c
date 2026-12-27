#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/enemies/final_boss_orb_draw_glow.h"
#include "pvars/final_boss.h"
#include "structs/final_boss_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"
#include "structs/globals_enemies.h"
#include "structs/stream.h"
#include "structs/globals_camera.h"
#include "structs/particle.h"

/* types of `final_boss_orb_draw_glow`, from upstream's L20_003CE2D0.c */

/* localdecomp:start func_L20_003CFBF0 */
extern f32 final_boss_game_camera[];
__asm__(".extern D_L20_001E2E80, 16");
extern f32 red_orb_warp_size;
__asm__(".extern D_L20_001DF168, 4");
extern f32 orb_glow_pulse_angle;
__asm__(".extern D_L20_001DEB90, 4");
extern s32 orb_glow_color_a;
__asm__(".extern D_L20_001DEB88, 4");
extern s32 orb_glow_color_b;
__asm__(".extern D_L20_001DEB8C, 4");
extern f32 orb_glow_pulse_rate_min;
__asm__(".extern D_L20_001DEB94, 4");
extern f32 orb_glow_pulse_rate_max;
__asm__(".extern D_L20_001DEB98, 4");
extern f32 orb_short_beam_width;
__asm__(".extern D_L20_001DEB9C, 4");
extern u32 orb_short_beam_color_a;
__asm__(".extern D_L20_001DEBA0, 4");
extern u32 orb_short_beam_color_b;
__asm__(".extern D_L20_001DEBA4, 4");
extern f32 green_orb_glow_pulse_angle;
__asm__(".extern D_L20_001DF220, 4");
extern s32 green_orb_glow_color_a;
__asm__(".extern D_L20_001DF218, 4");
extern s32 green_orb_glow_color_b;
__asm__(".extern D_L20_001DF21C, 4");
extern f32 green_orb_glow_pulse_rate_min;
__asm__(".extern D_L20_001DF224, 4");
extern f32 green_orb_glow_pulse_rate_max;
__asm__(".extern D_L20_001DF228, 4");
extern f32 green_orb_beam_width;
__asm__(".extern D_L20_001DF22C, 4");
extern u32 green_orb_beam_color_a;
__asm__(".extern D_L20_001DF230, 4");
extern u32 green_orb_beam_color_b;
__asm__(".extern D_L20_001DF234, 4");
extern u8 final_boss_camera_position[];
extern s32 colour_lerp(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern void fx_billboard(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void fx_beam(vu0_q *a, vu0_q *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3, f32 e, f32 f, f32 g);
extern f32 green_orb_blast_max_radius;
__asm__(".extern D_L20_001DF23C, 4");
extern f32 green_orb_blast_grow_speed;
__asm__(".extern D_L20_001DF240, 4");
extern s32 final_boss_zero_vector;
__asm__(".extern D_L20_001D66B0, 16");
extern void draw_callback2_add(void (*)(void *), void *);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);

/* Draw callback for the energy orb: draws three pulsing, spinning glows at the moby and twelve
   short beams that swing round toward the camera, then scrolls the beam texture offset kept in
   the pvars. */
void final_boss_orb_draw_glow(struct Moby *moby) {
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 beam_tip[4] __attribute__((aligned(16)));
    f32 beam_base[4] __attribute__((aligned(16)));
    struct FinalBossOrbDrawGlowVars *pvars;
    s32 color;
    s32 i;
    f32 pulse_angle;
    f32 spin;
    pvars = moby->pvar;
    color = colour_lerp(orb_glow_color_a, orb_glow_color_b, fast_sin(orb_glow_pulse_angle) * 0.5f + 0.5f);
    pulse_angle = angle_add(orb_glow_pulse_angle, rand_range(orb_glow_pulse_rate_min, orb_glow_pulse_rate_max) * 0.017453292f * 0.020000001f);
    spin = pvars->spin;
    orb_glow_pulse_angle = pulse_angle;
    fx_billboard(&moby->position, 0x43, color, 1, 2.25f, -0.1f, spin);
    fx_billboard(&moby->position, 0x31, 0x7FFFFFFF, 1, 1.0f, 0.0f, -pvars->unk_04);
    fx_billboard(&moby->position, 0x4B, 0x7FFFFFFF, 3, 2.0f, 0.025f, -pvars->spin);
    for (i = 0; i < 12; i++) {
        vec_sub_ab(to_camera, final_boss_camera_position, &moby->position);
        vec_rotate_axis((u8 *)&pvars->unk_30[3104] + i * 0x10, (u8 *)&pvars->unk_30[3104] + i * 0x10, to_camera, ((f32 *)&pvars->unk_30[3296])[i]);
        pvars->unk_2C = pvars->unk_2C + 0.03f;
        if (pvars->unk_2C > 2.5f) {
            pvars->unk_2C = 2.5f;
        }
        vec_set_length((u8 *)&pvars->unk_30[3104] + i * 0x10, (u8 *)&pvars->unk_30[3104] + i * 0x10, pvars->unk_2C);
        vec_add_ab(beam_tip, (u8 *)&pvars->unk_30[3104] + i * 0x10, &moby->position);
        *(vu0_q *)beam_base = *(vu0_q *)&moby->position;
        fx_beam((vu0_q *)beam_tip, (vu0_q *)beam_base, 0x12, 1, orb_short_beam_color_a, orb_short_beam_color_a, orb_short_beam_color_b, orb_short_beam_color_b, orb_short_beam_width, 3.0f, pvars->unk_D40);
    }
    pvars->unk_D40 = pvars->unk_D40 - rand_range(0.025f, 0.035f);
    if (pvars->unk_D40 <= -8.0f) {
        pvars->unk_D40 = pvars->unk_D40 + 8.0f;
    }
}
/* localdecomp:end func_L20_003CFBF0 */

/* localdecomp:start func_L20_003CFE80 */
#include "vu0.h"

extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern vu0_v4 hero_beam_target_block;
extern s32 frame_counter;
extern s32 orb_beam_last_draw_frame; __asm__(".extern D_L20_001DEBA8, 4");
extern u8 *final_boss_coll_hit_moby[];
extern vu0_v4 final_boss_coll_hit_point;


/* Draw callback for the orb's attack beam. The beam end turns toward the hero and stops at the
   first collision; a moby of class 0x186D that it hits is put into state 4 unless it is in state
   2 or 5. Draws two beam layers and stores the end point in the pvars. */
void final_boss_orb_draw_beam(struct Moby *moby) {
    struct FinalBossOrbDrawBeamVars *pvars;
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 aim;
    vu0_v4 to_hero;
    vu0_q qc;
    vu0_q qp;
    s32 hit;
    struct Moby *hit_moby;

    pvars = moby->pvar;
    __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(hero_beam_target_block));
    start = moby->position;
    vec_sub_ba(&aim, &pvars->unk_D50, &start);
    __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(start));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qp) : "j"(qc), "j"(qp));
    __asm__("sqc2 %1, %0" : "=m"(to_hero) : "j"(qp));
    if (frame_counter != orb_beam_last_draw_frame) {
        dir_turn_towards(&aim, &aim, &to_hero, 0, 0.06f);
    }
    orb_beam_last_draw_frame = frame_counter;
    vec_set_length(&aim, &aim, pvars->unk_D48 * 60.0f);
    __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(aim));
    __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(start));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qp) : "j"(qp), "j"(qc));
    __asm__("sqc2 %1, %0" : "=m"(aim) : "j"(qp));
    moby_list_coll_on();
    hit = coll_line(&start, &aim, 2, moby, 0);
    if (hit != 0) {
        hit_moby = final_boss_coll_hit_moby[0];
        if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
            hit_moby->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        end = final_boss_coll_hit_point;
        pvars->unk_D50 = end;
    } else {
        end = aim;
        pvars->unk_D50 = end;
    }
    fx_beam((vu0_q *)&start, (vu0_q *)&end, 0xE, 0, 0x4F802060, 0x4F802060, 0x4F802060, 0x4F802060, pvars->f_d4_c, 1.0f, pvars->unk_D40);
    fx_beam((vu0_q *)&start, (vu0_q *)&end, 0xE, 3, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, pvars->f_d4_c * 0.5f, 1.0f, -pvars->unk_D40);
    pvars->unk_D60 = end;
}
/* localdecomp:end func_L20_003CFE80 */

/* localdecomp:start func_L20_003D0090 */
#include "vu0.h"

extern u8 sound_slots_base[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 particle_texture_lists[];
extern s32 orb_lightning_draw_threshold;
__asm__(".extern D_L20_001DEB7C, 4");

extern s32 class_sound_play(s32, s32, struct Moby *, s32);
extern void sound_stop(s32);
extern void moby_remove(void *);
extern struct Moby *moby_spawn(s32, s32);
extern f32 fast_cos(f32);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_angle(void);
extern s32 timer_tick_short(void *);
extern void rand_direction(void *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern struct Particle *particle_spawn_ray(void *, void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void twin_lightning_bolt_spawn(struct Moby *);
extern void twin_lightning_bolt_step(struct Moby *);
extern void final_boss_orb_draw_beam(struct Moby *);
extern void final_boss_orb_draw_glow(struct Moby *a0);
extern void twin_lightning_bolt_draw(u8 *);
extern void distortion_quad_draw_by_distance(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xD4];
    /* 0xD4 */ u8 *unk_D4;
} FinalBossOrbDrawGlowData;


/* Update for the energy orb (probably the charged shot the final boss releases). Keeps its
   looping sound playing and removes it after 300 frames, sets up twelve beam directions, runs a
   timer-driven state machine for the lightning bolts, fires the beam at the hero and emits
   sparks and particles. */
void final_boss_orb_update(struct Moby *moby)
{
    struct TwinLightningBoltVars *pvars;
    s32 sound_slot;
    struct SoundSlot *sound;
    s32 i;
    s32 i2;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;

    (moby->state_time)++;
    pvars = moby->pvar;
    {
        s32 t = pvars->sound_slot;
        if (t == -1 || (sound = sound_slots_base + (t << 7), sound->owner != moby) || sound->state == 0) {
            pvars->sound_slot = class_sound_play(0xB, 4, moby, 0x1AFD);
        }
    }
    if (moby->state_time > 300 && level_current != 0x45) {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            sound = sound_slots_base + (sound_slot << 7);
            if (sound->owner == moby && sound->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        if ((u8 *)&pvars->unk_D74->bsphere != 0) {
            moby_remove(&pvars->unk_D74->bsphere);
        }
        moby_remove(moby);
        return;
    }

    pvars->angle = angle_add(pvars->angle, 0.0349065885f);
    pvars->angle2 = angle_add(pvars->angle2, 0.104719758f);

    switch (moby->state) {
    case 0: {
        struct Moby *p;
        vu0_v4 *beam_dir;
        s32 j;

        p = moby_spawn(0x1DA0, 0x40);
        pvars->unk_D74 = p;
        if (p != 0) {
            *(vu0_q *)&p->rotation = *(vu0_q *)&moby->rotation;
            *(vu0_q *)&pvars->unk_D74->position = *(vu0_q *)&moby->position;
            pvars->unk_D74->update_dist = 0xFF;
            pvars->unk_D74->parent = moby;
        }
        pvars->unk_D50 = hero_beam_target_block;
        vec_sub_ba(&a, &moby->position, &hero_beam_target_block);
        vec_set_length(&a, &a, -25.0f);
        vec_add_ab(&pvars->unk_D50, &a, &pvars->unk_D50);
        for (j = 0; j < 12; j++) {
            ((f32 *)&pvars->unk_C4C[196])[j] = rand_range(0.0174532942f, 0.052359879f);
            pvars->unk_2C = 2.0f;
            b.x = fast_cos(moby->rotation.z);
            b.y = fast_sin(moby->rotation.z);
            b.z = 0.0f;
            vec_sub_ba(&c, &final_boss_camera_position, &moby->position);
            vec_set_length(&c, &c, 1.0f);
            beam_dir = (vu0_v4 *)&pvars->unk_C4C[4] + j;
            vec3_cross(beam_dir, &b, &c);
            vec_set_length(beam_dir, beam_dir, pvars->unk_2C);
            vec_rotate_axis(beam_dir, beam_dir, &c, rand_angle());
        }
        twin_lightning_bolt_spawn(moby);
        pvars->timer_20 = (pvars->unk_1C * 5 + 2) / 6;
        moby->state = 2;
        pvars->unk_0C = 2.5f;
        pvars->unk_18 = 1;
        pvars->unk_1A = 1;
        break;
    }
    case 2:
        if (timer_tick_short(&pvars->timer_20)) {
            moby->state = 3;
            pvars->timer_20 = (pvars->unk_14 * 5 + 2) / 6;
            twin_lightning_bolt_spawn(moby);
        }
        break;
    case 3:
        if (timer_tick_short(&pvars->timer_20)) {
            if (pvars->unk_16 != 0) {
                moby->state = 2;
                pvars->timer_20 = 4;
            } else {
                pvars->timer_20 = 4;
            }
        } else if (pvars->timer_22 == 0) {
            twin_lightning_bolt_spawn(moby);
        }
        break;
    }

    switch (moby->behavior) {
    case 0:
        if (moby->state_time > 2) {
            moby->behavior = 2;
            *(vu0_q *)&pvars->start_pos = *(vu0_q *)&moby->position;
            pvars->unk_D50 = hero_beam_target_block;
            vec_sub_ba(&a, &moby->position, &hero_beam_target_block);
            a.z = 0.0f;
            vec_set_length(&a, &a, 25.0f);
            vec_add_ab(&pvars->unk_D50, &a, &pvars->unk_D50);
        }
        break;
    case 2: {
        s32 k;
        s32 n;
        struct Particle *p;

        draw_callback2_add(final_boss_orb_draw_beam, moby);
        pvars->unk_D4C += 0.200000018f;
        pvars->unk_D44 = 1.0f;
        if (pvars->unk_D4C > 1.0f) {
            pvars->unk_D4C = 1.0f;
        }
        pvars->unk_D48 += 0.0400000028f;
        if (pvars->unk_D48 > 1.0f) {
            pvars->unk_D48 = 1.0f;
        }
        for (k = 0; k < 3; k++) {
            FinalBossOrbDrawGlowData *g = particle_texture_lists;

            rand_direction(&a, 0.0600000024f, 0.0800000057f);
            if (a.z < 0.0f) {
                a.z = -a.z;
            }
            n = rand_range_signed(2.0f, 3.0f);
            p = particle_spawn_sprite(&pvars->start_pos, &a, 0x11, 0, n, 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f, 2100.0f, 0.0f, 6);
            if (p != 0) {
                p->blend = 0x44;
                p->texture = *g->unk_D4;
            }
            n = rand_range_signed(2.0f, 3.0f);
            p = particle_spawn_sprite(&pvars->start_pos, &a, 0x11, 0x7C0030, n, 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 1.25f, 4200.0f, 0.0f, 0);
            if (p != 0) {
                p->blend = 0x44;
                p->texture = *g->unk_D4;
            }
        }
        coll_line_damage(moby, &moby->position, &pvars->start_pos, 1, 0, 1, 0, 45.0f, 1.0f);
        break;
    }
    }

    for (i = 0; i < 1; i++) {
        struct Particle *p;

        rand_direction(&a, 0.025f, 0.15f);
        vec_add_ba(&a, &a, &moby->position);
        vec_sub_ba(&b, &moby->position, &a);
        vec_set_length(&b, &b, 0.0150000006f);
        p = particle_spawn_ray(&a, &b, 0xC, 3.0f);
        if (p != 0) {
            p->color = 0xFFFF2020;
        }
    }
    for (i2 = 0; i2 < 1; i2++) {
        struct Particle *p;

        rand_direction(&a, 0.025f, 0.15f);
        vec_add_ba(&a, &a, &moby->position);
        vec_sub_ba(&b, &moby->position, &a);
        vec_set_length(&b, &b, 0.0150000006f);
        p = particle_spawn_ray(&a, &b, 0xC, 1.5f);
        if (p != 0) {
            p->color = 0x7FFFFFFF;
        }
    }

    draw_callback_add(distortion_quad_draw_by_distance, moby);
    draw_callback_add(final_boss_orb_draw_glow, moby);
    if (pvars->timer_22 != 0) {
        twin_lightning_bolt_step(moby);
        if (orb_lightning_draw_threshold < pvars->timer_22) {
            draw_callback_add(twin_lightning_bolt_draw, moby);
        }
    }
    if ((u8 *)&pvars->unk_D74->bsphere != 0) {
        vec_sub_ba(&c, &pvars->unk_D50, &moby->position);
        pvars->unk_D74->rotation.y = -fast_atan2(vec_length_xy(&c), c.z);
        pvars->unk_D74->rotation.z = fast_atan2(c.x, c.y);
    }
}
/* localdecomp:end func_L20_003D0090 */

/* localdecomp:start func_L20_003D0910 */


extern s32 final_l20_boss_upkeep(struct Moby *);
extern s32 final_boss_first_arm_shot_frame(struct Moby *);
extern s32 final_boss_second_arm_shot_frame(struct Moby *);
extern void final_boss_finish(struct Moby *);
extern void final_boss_tick_common(struct Moby *);
extern u8 *boss_beam_spawn(struct Moby *, vu0_q *, vu0_q *, s32, s32);
extern u8 *shockwave_ring_spawn(struct Moby *, u8 *, vu0_q *);
extern u8 *energy_ball_spawn(struct Moby *, vu0_q *, vu0_q *, f32);
extern void final_boss_draw_charge_flare(void);
extern void final_boss_draw_shield(void);
extern void final_boss_draw_orbit_trails(void);
extern void final_boss_draw_rings(void);
extern f32 *camera_volume_add(s32, s32);
extern void draw_callback2_add_003D0910(void *, struct Moby *);
extern void draw_callback_add_003D0910(void *, struct Moby *);
extern s32 timer_tick(u8 *);
extern s32 timer_tick_short_003D0910(u8 *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length_xy_003D0910(vu0_q *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length_003D0910(vu0_q *, void *, f32);
extern f32 fast_cos_front(f32);
extern f32 fast_sin_front(f32);
extern f32 fast_atan2_front(f32, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void vec_rotate_axis_front(void *, void *, void *, f32);
extern f32 angle_add_front(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 popup_queue_push(u8 *, s32);
extern s32 popup_queue_show_next(u8 *);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void light_remove(s32);
extern struct Moby *moby_spawn_003D0910(s32, s32);
extern void moby_remove_003D0910(struct Moby *);
extern f32 moby_anim_frame_number(struct Moby *);
extern void moby_joint_matrix(struct Moby *, s32, vu0_q *);
extern void moby_point_position(struct Moby *, s32, vu0_q *);
extern void moby_update_bounds(struct Moby *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range_front(f32, f32);
extern f32 rand_angle_front(void);
extern void rand_direction_front(void *, f32, f32);
extern void moby_anim_cut(struct Moby *, s32, s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern f32 raycast_down_height_front(u8 *, s32, s32, f32);
extern s32 ball_damage_pushed_at_joint(f32, f32, f32, struct Moby *, s32, s32, s32, s32, s32);
extern f32 ballistic_launch_vz(void *, void *, void *, f32, f32);
extern f32 approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern s32 anim_frame_reached(struct Moby *, f32);
extern s32 enemy_knockback_update(struct Moby *, u8 *);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_substate_entered(struct Moby *);
extern void moby_set_triggered(struct Moby *, s32);
extern s32 walker_step_facing_point(struct Moby *, void *);
extern s32 walker_step_with_params(struct Moby *, void *, f32, f32, f32, f32, s32);
extern s32 walker_move_by(struct Moby *, vu0_q *);
extern s32 walker_turn_towards(struct Moby *, f32);
extern void walker_set_params(struct Moby *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
extern struct Particle *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern struct Particle *particle_spawn_sprite_003D0910(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_sounds_stop(struct Moby *, s32);
extern void sound_stop_front(s32);
extern s32 moby_play_sound(s32, s32, struct Moby *);
extern s32 class_sound_play_003D0910(s32, s32, struct Moby *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);

extern u8 final_boss_zero_vector_003D0910[8];
extern s32 game_mode_current;
extern s32 final_boss_hero_death_count;
extern s32 final_boss_hero_death_count_d;
extern s32 final_boss_phase_two_started;
extern s32 final_boss_defeated;
extern s32 final_boss_emitters_stopped;
extern f32 final_boss_walk_speed_state7;
extern f32 final_boss_walk_accel_state7;
extern f32 final_boss_walk_speed_state4;
extern f32 final_boss_walk_accel_state4;
extern f32 final_boss_walk_speed_state17;
extern f32 final_boss_walk_accel_state17;
extern f32 D_L20_001DEBD4;
extern f32 D_L20_001DEBD8;
extern f32 D_L20_001DEBDC;
extern f32 D_L20_001DEBE0;
extern f32 D_L20_001DEBE4;
extern f32 D_L20_001DEBE8;
extern s32 frame_counter_d;
extern struct Moby *moby_array;
extern struct CuboidTable *cuboid_table;
extern struct CuboidTable *cuboid_table_d;
extern s32 final_boss_death_count_snapshot;
extern s32 final_boss_death_count_snapshot_d;
extern struct FinalBossGameCamera final_boss_game_camera_003D0910;
extern u8 popup_queue[];
extern Light final_boss_point_lights[];
extern void *map_path_table[];
extern u8 *final_boss_particle_texture_lists[];
extern struct Hero hero;
extern s32 D_00142C58[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ s16 unk_0A;
} FinalBossOrbDrawGlowDataView;

typedef struct {
    /* 0x000 */ u8 pad_00[0x710];
    /* 0x710 */ s32 unk_710;
} FinalBossOrbDrawGlowPvars;


__asm__(".extern D_L20_001D6694, 4");
__asm__(".extern D_L20_001D67A8, 4");
__asm__(".extern D_L20_001DEBEC, 4");
__asm__(".extern D_L20_001DEBF0, 4");
__asm__(".extern D_L20_001DEBF4, 4");
__asm__(".extern D_L20_001DEBBC, 4");
__asm__(".extern D_L20_001DEBC0, 4");
__asm__(".extern D_L20_001DEBC4, 4");
__asm__(".extern D_L20_001DEBC8, 4");
__asm__(".extern D_L20_001DEBCC, 4");
__asm__(".extern D_L20_001DEBD0, 4");
__asm__(".extern D_L20_001DEBD4, 4");
__asm__(".extern D_L20_001DEBD8, 4");
__asm__(".extern D_L20_001DEBDC, 4");
__asm__(".extern D_L20_001DEBE0, 4");
__asm__(".extern D_L20_001DEBE4, 4");
__asm__(".extern D_L20_001DEBE8, 4");
__asm__(".extern D_L20_001E2698, 4");
__asm__(".extern D_L20_001DFD40, 4");
__asm__(".extern D_L20_001E0380, 4");

static __inline__ f32 fe_speed(f32 x) { return x / 20.0f; }

/* Update of the final boss: picks its attacks, runs its phases and takes its hits. */
void final_boss_update(struct Moby *moby) {
    FinalBossOrbDrawGlowRecord *pvars;
    f32 position[4] __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 sp30[4] __attribute__((aligned(16)));
    f32 sp40[4] __attribute__((aligned(16)));
    f32 sp50[4] __attribute__((aligned(16)));
    f32 sp60[4] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 sp80[4] __attribute__((aligned(16)));
    f32 sp90[4] __attribute__((aligned(16)));
    f32 spA0[4] __attribute__((aligned(16)));

    pvars = moby->pvar;
    if ((((struct FinalBossVars *)pvars)->unk_618 != 0) && (moby->state != 0x1B)) {
        ((struct FinalBossVars *)pvars)->unk_618->collision = ((struct FinalBossVars *)pvars)->unk_618->pclass->collision;
        moby_update_bounds(((struct FinalBossVars *)pvars)->unk_618);
    }
    if ((((struct FinalBossVars *)pvars)->unk_67C != 0) && (moby->state != 0x1B)) {
        ((struct FinalBossVars *)pvars)->unk_67C->collision = ((struct FinalBossVars *)pvars)->unk_67C->pclass->collision;
        moby_update_bounds(((struct FinalBossVars *)pvars)->unk_67C);
    }
    if (final_l20_boss_upkeep(moby) != 0) {
        moby_remove_003D0910(moby);
        return;
    }
    /* Game mode 2 is a cutscene: the boss and its two attachments are hidden. */
    if (game_mode_current == 2) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (((struct FinalBossVars *)pvars)->right_arm != 0) {
            ((struct FinalBossVars *)pvars)->right_arm->mode_flags |= 0x41;
            ((struct FinalBossVars *)pvars)->right_arm->mode_flags &= 0xEFFF;
            ((struct FinalBossVars *)pvars)->right_arm->collision = 0;
            moby_sounds_stop(((struct FinalBossVars *)pvars)->right_arm, 1);
        }
        if (((struct FinalBossVars *)pvars)->left_arm != 0) {
            ((struct FinalBossVars *)pvars)->left_arm->mode_flags |= 0x41;
            ((struct FinalBossVars *)pvars)->left_arm->mode_flags &= 0xEFFF;
            ((struct FinalBossVars *)pvars)->left_arm->collision = 0;
            moby_sounds_stop(((struct FinalBossVars *)pvars)->left_arm, 1);
        }
    } else {
        struct MobyClass *c = moby->pclass;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= c->mode_flags & 0x1000;
        moby->collision = c->collision;
    }
    switch (moby->behavior) {
    case 5:
        if (game_mode_in_cutscene() == 0) {
            f32 *v = (f32 *)&position;
            v[2] = 203.97f;
            v[1] = 152.22f;
            v[0] = 267.92f;
            hero_teleport(&position, &hero.rot, 0, 1);
            {
            struct MobyClass *c = moby->pclass;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= c->mode_flags & 0x1000;
            moby->collision = c->collision;
            }
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 7, 2);
        }
        break;
    case 7:
        if ((pvars->unk_638 != 0) && (game_mode_in_cutscene() == 0)) {
            struct CuboidTable *s;
            void **t;
            {
            struct MobyClass *c = moby->pclass;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= c->mode_flags & 0x1000;
            moby->collision = c->collision;
            }
            s = &cuboid_table_d[pvars->unk_65C];
            hero_teleport(&s->pos, &*(vu0_q *)&s->angles_x, 0, 1);
            final_boss_emitters_stopped = 1;
            moby_set_state(moby, 0x1B, 2);
            if (moby->cur_seq != 0xB) {
                moby_anim_blend(moby, 0xB, 0, 2);
            }
            t = &map_path_table[pvars->path_index];
            *(vu0_q *)&moby->position = *(vu0_q *)&((struct Moby *)*t)->position;
            moby_anim_cut(moby, 0xB, 0);
        }
        break;
    case 6:
        if (game_mode_in_cutscene() == 0) {
            final_boss_finish(moby);
            moby_remove_003D0910(moby);
            return;
        }
        break;
    case 0:
        if (moby_substate_entered(moby) != 0) {
            pvars->timer = 0;
        }
        if ((pvars->target_valid == 1) && (timer_tick_short_003D0910(&pvars->timer) != 0)) {
            if (final_boss_game_camera_003D0910.unk_144 == 0) {
                final_boss_game_camera_003D0910.unk_144 = moby;
                final_boss_game_camera_003D0910.unk_148 = 0;
            }
            moby_set_state(moby, 7, 2);
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            if (!(D_00142C58[0] & 0x2000000)) {
                moby_set_state(moby, 4, 2);
                if (moby->cur_seq != 8) {
                    moby_anim_blend(moby, 8, 0, 8);
                }
            }
        }
        if (point_in_cuboid(&hero.pos, pvars->cuboid_index, 0) != 0) {
            final_boss_phase_two_started = 1;
            final_boss_defeated = 1;
            final_boss_emitters_stopped = 1;
            final_boss_finish(moby);
            moby_remove_003D0910(moby);
            return;
        }
        break;
    case 1:
        if (pvars->target_valid == 1) {
            moby_set_state(moby, 7, 2);
        } else if (pvars->give_up_timer == 0) {
            moby_set_state(moby, 2, 0);
        }
        break;
    case 2:
        {
        s32 n;
        if (moby_substate_entered(moby) != 0) {
            final_boss_death_count_snapshot_d = final_boss_hero_death_count;
        }
        n = final_boss_death_count_snapshot;
        if (pvars->unk_648 == 0) {
            f32 *p = camera_volume_add(0, 5);
            pvars->unk_644 = p;
            pvars->unk_648 = 1;
            p[0] = 7.0f;
            pvars->unk_644[1] = 3.0f;
            n = final_boss_death_count_snapshot_d;
        }
        if ((n == final_boss_hero_death_count_d) && (hero.health <= 0)) {
            final_boss_hero_death_count_d = n + 1;
        }
        if ((pvars->target_valid != 1) && (moby_substate_entered(moby) == 0)) {
            pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        }
        break;
    case 3:
        {
        s32 r = enemy_knockback_update(moby, pvars->unk_160);
        if (r & 1) {
            if (final_boss_game_camera_003D0910.unk_144 == moby) {
                final_boss_game_camera_003D0910.unk_144 = 0;
            }
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            moby_set_state(moby, 2, 6);
            if (popup_queue_push(popup_queue, 0xBB) != 0) {
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
                moby_set_state(moby, 2, 6);
                popup_queue_show_next(popup_queue);
            }
            return;
        }
        if (r & 2) {
            if (pvars->target_valid == 1) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 8);
                }
                moby_set_state(moby, 7, 2);
                if (vec_distance_xy((u8 *)&moby->position, &hero.pos) <= 18.0f) {
                    if (moby->cur_seq != 0xE) {
                        moby_anim_blend(moby, 0xE, 0, 5);
                    }
                    moby_set_state(moby, 8, -1);
                }
            } else {
                moby_set_state(moby, 3, 1);
                pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        }
        break;
    case 4:
        break;
    }
    /* The attack state machine. Animation-frame checks time the shots and effects. */
    switch (moby->state) {
    case 2:
    case 3:
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, final_boss_walk_accel_state4 * 0.00040000002f, final_boss_walk_speed_state4 * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        walker_step_facing_point(moby, &hero.pos);
        if ((moby->state_time >= 0x1A) && (popup_queue_push(popup_queue, 0xB9) != 0)) {
            moby_set_state(moby, 2, 5);
            popup_queue_show_next(popup_queue);
        }
        break;
    case 5:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if (moby_state_entered(moby) != 0) {
            pvars->unk_5D0 = *(vu0_q *)&moby->position;
        }
        if (moby->prev_seq != 5) {
            break;
        }
        if (pvars->unk_5C8 != 0) {
            if (final_boss_first_arm_shot_frame(moby) != 0) {
                moby_point_position(((struct FinalBossVars *)pvars)->right_arm, 0, position);
                vec_sub_ba(dir, &hero.body_center, position);
                boss_beam_spawn(moby, position, dir, pvars->damage_record.damage2, 1);
            }
            if (final_boss_second_arm_shot_frame(moby) != 0) {
                moby_point_position(((struct FinalBossVars *)pvars)->left_arm, 0, position);
                vec_sub_ab(dir, &hero.body_center, position);
                boss_beam_spawn(moby, position, dir, pvars->damage_record.damage2, 1);
            }
        }
        f = moby_anim_frame_number(moby);
        *(vu0_q *)position = *(vu0_q *)&moby->position;
        if ((f > 115.0f) && (f < 124.0f)) {
            approach_eased(position + 2, &pvars->z_speed, ((vu0_v4 *) pvars)[93].z + 10.0f, 0.032f, 0.036000002f, 0.20000002f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = raycast_down_height_front((u8 *)&moby->position, 0, 0, 0.5f);
            approach_eased(position + 2, &pvars->z_speed, t5, 0.060000002f, 0.060000002f, 0.40000004f);
        } else {
            pvars->z_speed = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            vec_set_length_003D0910(dir, (u8 *)&moby->matrix[1], -(3.5f / den));
            vec_add_ba(position, position, dir);
            vec_sub_ba(dir, position, (u8 *)&moby->position);
            walker_move_by(moby, dir);
        } else {
            f32 g = raycast_down_height_front((u8 *)&moby->position, 0, 0, 0.5f);
            if (g < moby->position.z) {
                moby->position.z = moby->position.z - 0.080000006f;
                if (moby->position.z < g) {
                    moby->position.z = g;
                }
            }
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 0x15, -1);
            if (moby->cur_seq != 0x23) {
                moby_anim_blend(moby, 0x23, 0, 0xC);
            }
        }
        }
        break;
    case 32:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if (moby_state_entered(moby) != 0) {
            pvars->unk_5D0 = *(vu0_q *)&moby->position;
        }
        if (moby->prev_seq != 5) {
            break;
        }
        if (pvars->unk_5C8 != 0) {
            if (final_boss_first_arm_shot_frame(moby) != 0) {
                moby_point_position(((struct FinalBossVars *)pvars)->right_arm, 0, position);
                vec_sub_ba(dir, &hero.body_center, position);
                boss_beam_spawn(moby, position, dir, pvars->damage_record.damage2, 1);
            }
            if (final_boss_second_arm_shot_frame(moby) != 0) {
                moby_point_position(((struct FinalBossVars *)pvars)->left_arm, 0, position);
                vec_sub_ab(dir, &hero.body_center, position);
                boss_beam_spawn(moby, position, dir, pvars->damage_record.damage2, 1);
            }
        }
        f = moby_anim_frame_number(moby);
        *(vu0_q *)position = *(vu0_q *)&moby->position;
        if ((f > 115.0f) && (f < 124.0f)) {
            approach_eased(position + 2, &pvars->z_speed, ((vu0_v4 *) pvars)[93].z + 10.0f, 0.032f, 0.036000002f, 0.20000002f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = raycast_down_height_front((u8 *)&moby->position, 0, 0, 0.5f);
            approach_eased(position + 2, &pvars->z_speed, t5, 0.040000003f, 0.060000002f, 0.3f);
        } else {
            pvars->z_speed = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            vec_set_length_003D0910(dir, (u8 *)&moby->matrix[1], -(7.0f / den));
            vec_add_ba(position, position, dir);
            vec_sub_ba(dir, position, (u8 *)&moby->position);
            walker_move_by(moby, dir);
        } else {
            f32 g = raycast_down_height_front((u8 *)&moby->position, 0, 0, 0.5f);
            if (g < moby->position.z) {
                moby->position.z = moby->position.z - 0.080000006f;
                if (moby->position.z < g) {
                    moby->position.z = g;
                }
            }
        }
        if (moby->anim_flags & 2) {
            if (pvars->unk_670 == 0xA) {
                if (moby->cur_seq != 0xE) {
                    moby_anim_blend(moby, 0xE, 0, 7);
                }
                moby_set_state(moby, 8, -1);
            } else {
                moby_set_state(moby, 0x15, -1);
                if (moby->cur_seq != 0x23) {
                    moby_anim_blend(moby, 0x23, 0, 0xF);
                }
            }
        }
        }
        break;
    case 6:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if (moby_state_entered(moby) != 0) {
            pvars->unk_5D0 = *(vu0_q *)&moby->position;
        }
        if (moby->prev_seq != 7) {
            break;
        }
        if (pvars->unk_5C8 != 0) {
            if (final_boss_first_arm_shot_frame(moby) != 0) {
                moby_point_position(((struct FinalBossVars *)pvars)->right_arm, 0, position);
                vec_sub_ba(dir, &hero.body_center, position);
                boss_beam_spawn(moby, position, dir, pvars->damage_record.damage2, 1);
            }
            if (final_boss_second_arm_shot_frame(moby) != 0) {
                moby_point_position(((struct FinalBossVars *)pvars)->left_arm, 0, position);
                vec_sub_ab(dir, &hero.body_center, position);
                boss_beam_spawn(moby, position, dir, pvars->damage_record.damage2, 1);
            }
        }
        f = moby_anim_frame_number(moby);
        *(vu0_q *)position = *(vu0_q *)&moby->position;
        if ((f > 115.0f) && (f < 124.0f)) {
            approach_eased(position + 2, &pvars->z_speed, ((vu0_v4 *) pvars)[93].z + 10.0f, 0.032f, 0.036000002f, 0.20000002f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = raycast_down_height_front((u8 *)&moby->position, 0, 0, 0.5f);
            approach_eased(position + 2, &pvars->z_speed, t5, 0.040000003f, 0.060000002f, 0.3f);
        } else {
            pvars->z_speed = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            vec_set_length_003D0910(dir, (u8 *)&moby->matrix[1], 3.5f / den);
            vec_add_ba(position, position, dir);
            vec_sub_ba(dir, position, (u8 *)&moby->position);
            walker_move_by(moby, dir);
        } else {
            f32 g = raycast_down_height_front((u8 *)&moby->position, 0, 0, 0.5f);
            if (g < moby->position.z) {
                moby->position.z = moby->position.z - 0.080000006f;
                if (moby->position.z < g) {
                    moby->position.z = g;
                }
            }
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 0x15, -1);
            if (moby->cur_seq != 0x23) {
                moby_anim_blend(moby, 0x23, 0, 0xC);
            }
        }
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, final_boss_walk_accel_state7 * 0.00040000002f, final_boss_walk_speed_state7 * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        walker_step_facing_point(moby, &hero.pos);
        if (vec_distance_xy((u8 *)&moby->position, &hero.pos) <= 16.0f) {
            if (angle_between(moby->rotation.z, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y)) < 0.2617994f) {
                if (moby->cur_seq != 0xE) {
                    moby_anim_blend(moby, 0xE, 0, 8);
                }
                moby_set_state(moby, 8, -1);
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_300 = 0;
            pvars->unk_304 = 0;
            pvars->unk_308 = 0;
        }
        walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0xF) {
                moby_anim_blend(moby, 0xF, 0, 1);
            }
            moby_set_state(moby, 9, -1);
        }
        if ((anim_frame_reached(moby, 120.0f) != 0) && (moby->prev_seq == 0xE) && (pvars->unk_5CC >= 2)) {
            moby_play_sound(0xE, 0, moby);
            vec_set_length_003D0910(position, (u8 *)&moby->matrix[1], 2.0f);
            vec_add_ab(position, position, (u8 *)&moby->position);
            ((struct FinalBossVars *)pvars)->unk_300 = moby_spawn_003D0910(0x1CAF, 0x130);
            moby_follow_parent(((struct FinalBossVars *)pvars)->unk_300, moby);
            *(vu0_q *)&((struct FinalBossVars *)pvars)->unk_300->position = *(vu0_q *)position;
            moby_anim_cut(((struct FinalBossVars *)pvars)->unk_300, 0, moby->prev_key);
        }
        if ((anim_frame_reached(moby, 125.0f) != 0) && (moby->prev_seq == 0xE) && (pvars->unk_5CC >= 2)) {
            moby_play_sound(0xE, 0, moby);
            vec_set_length_003D0910(position, (u8 *)&moby->matrix[1], -2.0f);
            vec_add_ab(position, position, (u8 *)&moby->position);
            ((struct FinalBossVars *)pvars)->unk_304 = moby_spawn_003D0910(0x1CAF, 0x130);
            moby_follow_parent(((struct FinalBossVars *)pvars)->unk_304, moby);
            *(vu0_q *)&((struct FinalBossVars *)pvars)->unk_304->position = *(vu0_q *)position;
            moby_anim_cut(((struct FinalBossVars *)pvars)->unk_304, 0, moby->prev_key);
        }
        if ((anim_frame_reached(moby, 115.0f) != 0) && (moby->prev_seq == 0xE) && (pvars->unk_5CC != 2)) {
            moby_play_sound(0xE, 0, moby);
            vec_set_length_003D0910(position, (u8 *)&moby->matrix, 2.0f);
            vec_add_ab(position, position, (u8 *)&moby->position);
            ((struct FinalBossVars *)pvars)->unk_308 = moby_spawn_003D0910(0x1CAF, 0x130);
            moby_follow_parent(((struct FinalBossVars *)pvars)->unk_308, moby);
            *(vu0_q *)&((struct FinalBossVars *)pvars)->unk_308->position = *(vu0_q *)position;
            moby_anim_cut(((struct FinalBossVars *)pvars)->unk_308, 0, moby->prev_key);
        }
        break;
    case 9:
        walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if (moby->state_time >= 5) {
            if (((struct FinalBossVars *)pvars)->unk_300 != 0) {
                ((struct FinalBossVars *)pvars)->unk_300->class_byte = 1;
            }
            if (((struct FinalBossVars *)pvars)->unk_304 != 0) {
                ((struct FinalBossVars *)pvars)->unk_304->class_byte = 1;
            }
            if (((struct FinalBossVars *)pvars)->unk_308 != 0) {
                ((struct FinalBossVars *)pvars)->unk_308->class_byte = 1;
            }
            if ((pvars->unk_61C == 1) || (pvars->unk_61C == 3)) {
                if (moby->cur_seq != 0x11) {
                    moby_anim_blend(moby, 0x11, 1, 4);
                }
            } else {
                if (moby->cur_seq != 0x10) {
                    moby_anim_blend(moby, 0x10, 1, 4);
                }
            }
            moby_set_state(moby, 0xA, -1);
        }
        break;
    case 10:
        {
        f32 f;
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.36f, 2.0000002f, 0.010053097f, 0.25132743f);
        }
        if ((anim_frame_reached(moby, 127.0f) != 0) && ((u32)(moby->prev_seq - 0x10) < 2)) {
            if (pvars->unk_5CC == 1) {
                pvars->unk_61C++;
                if (pvars->unk_61C >= 4) {
                    pvars->unk_61C = 0;
                    if (moby->cur_seq != 0x1C) {
                        moby_anim_blend(moby, 0x1C, 2, 0xC);
                    }
                    moby_set_state(moby, 0xB, -1);
                } else {
                    if (moby->cur_seq != 0xE) {
                        moby_anim_blend(moby, 0xE, 0, 7);
                    }
                    moby_set_state(moby, 8, -1);
                }
            } else if (pvars->unk_5CC == 2) {
                pvars->unk_61C++;
                if (pvars->unk_61C >= 2) {
                    pvars->unk_61C = 0;
                    if (moby->cur_seq != 0x1C) {
                        moby_anim_blend(moby, 0x1C, 2, 0xC);
                    }
                    moby_set_state(moby, 0xB, -1);
                } else {
                    if (moby->cur_seq != 0xE) {
                        moby_anim_blend(moby, 0xE, 0, 7);
                    }
                    moby_set_state(moby, 8, -1);
                }
            } else {
                pvars->unk_61C = 0;
                if (moby->cur_seq != 0x1C) {
                    moby_anim_blend(moby, 0x1C, 2, 0xC);
                }
                moby_set_state(moby, 0xB, -1);
            }
            if (vec_distance_xy((u8 *)&moby->position, &hero.pos) < 5.0f) {
                pvars->unk_670 = 0xA;
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x20, -1);
            }
            if ((pvars->unk_638 != 0) && (popup_queue_push(popup_queue, 0xBA) != 0)) {
                moby_set_state(moby, 2, 7);
                popup_queue_show_next(popup_queue);
            }
        }
        f = moby_anim_frame_number(moby);
        if ((f > 112.0f) && (f < 118.0f) && ((u32)(moby->prev_seq - 0x10) < 2)) {
            if (moby->prev_seq == 0x10) {
                ball_damage_pushed_at_joint(0.5f, pvars->damage_record.damage, 3.0f, moby, 0, 1, 0, 1, 0);
            } else {
                ball_damage_pushed_at_joint(0.5f, pvars->damage_record.damage, 3.0f, moby, 1, 1, 0, 1, 0);
            }
        }
        }
        break;
    case 11:
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0x12) {
                moby_anim_blend(moby, 0x12, 0, 7);
            }
            moby_set_state(moby, 0x13, -1);
        }
        break;
    case 13:
        {
        f32 f;
        if (moby->anim_flags & 2) {
            moby->anim_speed = 1.0f;
            if (moby->cur_seq != 0xC) {
                moby_anim_blend(moby, 0xC, 0, 2);
            }
            moby_set_state(moby, 0x10, -1);
            if (pvars->unk_638 != 0) {
                final_boss_emitters_stopped = 1;
                moby_set_state(moby, 0x1B, -1);
                if (moby->cur_seq != 0xB) {
                    moby_anim_blend(moby, 0xB, 0, 2);
                }
            }
        }
        f = moby_anim_frame_number(moby);
        if ((f > 112.0f) && (f < 117.0f) && (moby->prev_seq == 0xA)) {
            moby->anim_speed = 0.77f;
            walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
            moby->position.z = moby->position.z + 0.50000006f;
        } else {
            moby->anim_speed = 1.0f;
        }
        }
        break;
    case 14:
        walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if (moby->state_time >= 0x33) {
            if (moby->cur_seq != 0xC) {
                moby_anim_blend(moby, 0xC, 0, 5);
            }
            moby_set_state(moby, 0x10, -1);
        }
        break;
    case 18:
        {
        f32 f;
        if (moby->anim_flags & 2) {
            pvars->unk_5EC = 0;
            moby->position.z = raycast_down_height_front((u8 *)&moby->position, 0, 0, 0.5f);
            if ((u32)(moby->prev_state - 0x10) < 2) {
                moby_set_state(moby, 0x22, -1);
                if (moby->cur_seq != 0x1C) {
                    moby_anim_blend(moby, 0x1C, 0, 0xC);
                }
            } else {
                if (moby->cur_seq != 0x11) {
                    moby_anim_blend(moby, 0x11, 0, 8);
                }
                moby_set_state(moby, 0x17, -1);
            }
            if ((pvars->damage_record.health < 400.0f) && (pvars->unk_610 == 0)) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 7);
                }
                moby_set_state(moby, 0x19, -1);
            }
        }
        f = moby_anim_frame_number(moby);
        if ((f > 119.0f) && (f < 123.0f) && (moby->prev_seq == 0xD)) {
            f32 g;
            f32 t;
            walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
            g = raycast_down_height_front((u8 *)&moby->position, 0, 0, 0.5f);
            t = moby->position.z - 0.64000005f;
            moby->position.z = t;
            if (t < g) {
                moby->position.z = g;
            }
        }
        }
        break;
    case 34:
        if (moby_state_entered(moby) != 0) {
            moby->anim_speed = 0.8f;
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0x11) {
                moby_anim_blend(moby, 0x11, 0, 8);
            }
            moby_set_state(moby, 0x17, -1);
        }
        break;
    case 16:
        {
        f32 f;
        walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if (moby_state_entered(moby) != 0) {
            pvars->glow = 0.0f;
            pvars->timer2 = 0;
            pvars->unk_5E0 = rand_below(2);
            if (pvars->unk_5CC == 2) {
                pvars->unk_5E0 = 1;
            }
            pvars->glow_light = -1;
        }
        if (pvars->glow_light == -1) {
            if (moby_anim_frame_number(moby) < 163.0f) {
                pvars->glow_light = light_add_floats((u8 *)&moby->position, pvars->glow * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
            }
        } else {
            Light *l;
            moby_point_position(moby, 3, position);
            l = &final_boss_point_lights[pvars->glow_light];
            l->u.pos = *(vu0_q *)position;
            l->u.v.w = pvars->glow * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
            if (pvars->unk_5E0 == 1) {
                l->r = 0.8f;
                l->g = 0.0f;
                l->b = 0.0f;
                l->on = 0;
            }
        }
        if ((pvars->damage_record.health < 400.0f) && (pvars->unk_610 == 0)) {
            if (moby->cur_seq != 0xD) {
                moby_anim_blend(moby, 0xD, 0, 8);
            }
            moby_set_state(moby, 0x12, -1);
        }
        if (timer_tick(&pvars->timer2) == 0) {
            f32 ang;
            s32 k;
            timer_tick(&pvars->timer3);
            draw_callback_add_003D0910(final_boss_draw_charge_flare, moby);
            moby_point_position(moby, 3, position);
            *(vu0_q *)sp30 = 0;
            *(vu0_q *)sp40 = *(vu0_q *)position;
            sp30[0] = 0.3f;
            sp30[1] = -1.0f;
            sp30[3] = 1.0f;
            *(vu0_q *)axis = *(vu0_q *)&moby->matrix[0];
            *(vu0_q *)sp80 = *(vu0_q *)&moby->matrix[1];
            vec_rotate_axis_front(sp30, axis, sp80, 0.34906584f);
            qzero(sp90);
            *(vu0_q *)velocity = *(vu0_q *)sp30;
            vec_scale(spA0, axis, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = angle_add_front(ang, rand_range_front(0.0f, 0.62831855f));
                vec_scale(sp50, velocity, rand_range_front(0.24000001f, 0.32000002f));
                vec_add_ab(sp50, sp50, sp90);
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.3f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.3f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.3f);
                n = rand_range_signed(1.0f, 2.0f);
                p = particle_spawn_smoke(sp60, 0.0f, 1.0f, 1.01f, rand_range_front(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector_003D0910, 0x7F000000, 0);
                if (p != 0) {
                    struct FinalBossRecord *q;
                    p[3] = 0x44;
                    ((FinalBossOrbDrawGlowDataView *)p)->unk_0A = 0x32;
                    p[9] = 0x44;
                    q = (struct FinalBossRecord *)(p + 0x20);
                    q->unk_1C = 4.0f;
                    q->unk_04 = 3;
                    q->unk_08[2] = 0x30;
                    q->unk_08[3] = p[0xA];
                }
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.6f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.6f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pvars->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pvars->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pvars->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                r = rand_range_front(0.2f, 1.75f);
                vec_sub_ab(sp60, sp60, sp50);
                p = particle_spawn_ember(sp60, sp50, 5, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    quaternion_from_axis_angle(dir, axis, ang);
                    quat_rotate_vec(velocity, sp30, dir);
                }
            }
        }
        if (moby->anim_flags & 2) {
            if (pvars->unk_5EC < 3) {
                if (moby->cur_seq != 0xB) {
                    moby_anim_blend(moby, 0xB, 0, 2);
                }
                moby_set_state(moby, 0x11, -1);
                pvars->unk_5EC++;
            } else {
                if (moby->cur_seq != 0xD) {
                    moby_anim_blend(moby, 0xD, 0, 7);
                }
                moby_set_state(moby, 0x12, -1);
            }
            if ((pvars->unk_5CC == 2) && (pvars->unk_5EC >= 2)) {
                if (moby->cur_seq != 0xD) {
                    moby_anim_blend(moby, 0xD, 0, 7);
                }
                moby_set_state(moby, 0x12, -1);
            }
        }
        f = moby_anim_frame_number(moby);
        if ((moby->prev_seq != 0xC) || (f < 156.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            t = pvars->glow + 0.016f;
            e = t * 262500.0f;
            pvars->glow = t;
            moby_point_position(moby, 3, position);
            if (rand_below(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pvars->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pvars->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pvars->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(position, final_boss_zero_vector_003D0910, 0xC, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists[0x170/4][1];
                }
            }
            dir[0] = position[0] + rand_range_signed(0.0f, 0.04f);
            dir[1] = position[1] + rand_range_signed(0.0f, 0.04f);
            dir[2] = position[2] + rand_range_signed(0.0f, 0.04f);
            if (rand_below(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pvars->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pvars->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pvars->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                q = dir;
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(q, final_boss_zero_vector_003D0910, 0xC, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (rand_below(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                rand_direction_front(velocity, pvars->glow * 0.10000001f, pvars->glow * 0.14000002f);
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(position, velocity, 0xC, 0, n, 0x7F, 0x7F, rand_range_front(0.8f, 1.25f) * 210000.0f * pvars->glow, pvars->glow * 2100.0f, 0.00584f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(position, velocity, 0xC, 0, n, 0x30, 0x30, rand_range_front(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->glow, pvars->glow * 4200.0f, 0.00584f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 153.0f) || (moby->prev_seq != 0xC)) {
            moby->anim_speed = 0.2f;
        }
        if ((f > 153.0f) && (f < 156.0f) && (moby->prev_seq == 0xC)) {
            moby->anim_speed = 0.06f;
        }
        if ((f > 156.0f) && (f < 165.0f) && (moby->prev_seq == 0xC)) {
            moby->anim_speed = 3.0f;
        }
        if ((f > 165.0f) && (moby->prev_seq == 0xC)) {
            moby->anim_speed = 0.8f;
        }
        if (anim_frame_reached(moby, 165.0f) != 0) {
            struct Moby *o;
            s32 i;
            if (pvars->glow_light != -1) {
                light_remove(pvars->glow_light);
            }
            pvars->glow_light = -1;
            if (pvars->unk_5E0 == 0) {
                o = moby_spawn_003D0910(0x1AF1, 0xD90);
            } else if (pvars->unk_5E0 == 1) {
                o = moby_spawn_003D0910(0x1CDA, 0xD50);
            } else if (pvars->unk_5E0 == 2) {
                o = moby_spawn_003D0910(0x1CDB, 0xD50);
            } else {
                o = moby_spawn_003D0910(0x1AF1, 0xD90);
            }
            *(vu0_q *)position = *(vu0_q *)&moby->position;
            position[2] += 1.0f;
            shockwave_ring_spawn(moby, final_boss_zero_vector_003D0910, position);
            o->update_dist = 0xFF;
            *(u16 *)&o->draw_dist = 0xFF;
            o->in_view = 1;
            o->parent = moby;
            *(vu0_q *)&o->position = *(vu0_q *)&moby->position;
            *(vu0_q *)&o->rotation = *(vu0_q *)&moby->rotation;
            o->light = moby->light;
            o->position.z += 1.5f;
            vec_set_length_003D0910(dir, (u8 *)&moby->matrix, 2.0f);
            vec_add_ba((u8 *)&o->position, dir, (u8 *)&o->position);
            pvars->timer2 = 0x15;
            pvars->timer3 = 5;
            final_boss_game_camera_003D0910.unk_40 = 0.1f;
            final_boss_game_camera_003D0910.unk_48 = 0x4B;
            final_boss_game_camera_003D0910.unk_20 = 0.2f;
            final_boss_game_camera_003D0910.unk_28 = 0x32;
            final_boss_game_camera_003D0910.unk_2C = 0;
            for (i = 0; i < 300; i++) {
                s32 n;
                s32 n2;
                s32 c;
                u8 *p;
                moby_point_position(moby, 3, velocity);
                rand_direction_front(sp30, 0.6f, 0.70000005f);
                n = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite_003D0910(velocity, sp30, 0x32, 0, n, 0x7F, 0x7F, rand_range_front(0.8f, 1.25f) * 210000.0f * pvars->glow, pvars->glow * 2100.0f, 0.0f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            c = 0xFFFFFF;
                if (pvars->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pvars->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pvars->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                n2 = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite_003D0910(velocity, sp30, 0x32, c, n2, 0x30, 0x30, rand_range_front(0.8f, 1.25f) * 210000.0f * 1.25f * pvars->glow, pvars->glow * 4200.0f, 0.0f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            }
        }
        }
        break;
    case 19:
        if (anim_frame_reached(moby, 125.0f) != 0) {
            pvars->unk_5E4 = 0;
            moby_set_state(moby, 0x15, -1);
            if (moby->cur_seq != 0x23) {
                moby_anim_blend(moby, 0x23, 0, 0xF);
            }
            if (angle_between(moby->rotation.z, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y)) > 0.7853982f) {
                moby_set_state(moby, 5, -1);
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 7);
                }
            }
            if (vec_distance_xy((u8 *)&moby->position, &hero.pos) < 5.0f) {
                pvars->unk_670 = 0x13;
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x20, -1);
            }
        }
        if ((anim_frame_reached(moby, 120.0f) != 0) && (moby->prev_seq == 0x12)) {
            ((struct FinalBossVars *)pvars)->right_arm->mode_flags &= 0xFFBE;
            ((struct FinalBossVars *)pvars)->right_arm->mode_flags |= ((struct FinalBossVars *)pvars)->right_arm->pclass->mode_flags & 0x1000;
            ((struct FinalBossVars *)pvars)->right_arm->collision = ((struct FinalBossVars *)pvars)->right_arm->pclass->collision;
            ((struct FinalBossVars *)pvars)->left_arm->mode_flags &= 0xFFBE;
            ((struct FinalBossVars *)pvars)->left_arm->mode_flags |= ((struct FinalBossVars *)pvars)->left_arm->pclass->mode_flags & 0x1000;
            ((struct FinalBossVars *)pvars)->left_arm->collision = ((struct FinalBossVars *)pvars)->left_arm->pclass->collision;
        }
        break;
    case 20:
        if (moby->state_time >= 2) {
            moby_set_state(moby, 0x15, -1);
            if (moby->cur_seq != 0x23) {
                moby_anim_blend(moby, 0x23, 0, 0xC);
            }
        }
        pvars->unk_418 = D_L20_001DEBD4 * 0.017453292f;
        pvars->unk_498 = D_L20_001DEBD8 * 0.017453292f;
        pvars->unk_514 = D_L20_001DEBDC * 0.017453292f;
        pvars->unk_510 = D_L20_001DEBE0 * 0.017453292f;
        pvars->unk_518 = D_L20_001DEBE8 * 0.017453292f;
        pvars->unk_590 = D_L20_001DEBE4 * 0.017453292f;
        break;
    case 21:
        {
        f32 g;
        if (moby_state_entered(moby) != 0) {
            moby->anim_speed = 1.5f;
            pvars->unk_630 = 0.0f;
        }
        g = raycast_down_height_front((u8 *)&moby->position, 0, 0, 0.5f);
        if (g < moby->position.z) {
            moby->position.z = moby->position.z - 0.080000006f;
            if (moby->position.z < g) {
                moby->position.z = g;
            }
        }
        if (moby->prev_seq == 0x23) {
            s32 h;
            struct SoundSlot *s;
            s32 fr;
            s32 bit;
            angle_sub(fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y), moby->rotation.z);
            angle_between(moby->rotation.z, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
            h = pvars->sound_slot;
            if ((h == -1) || (s = (struct SoundSlot *)(sound_slots_base + (h << 7)), s->owner != moby) || (s->state == 0)) {
                pvars->sound_slot = class_sound_play_003D0910(0, 4, moby, 0x1CB4);
            }
            if (moby->state_time >= 0x97) {
                s32 h = pvars->sound_slot;
                if (h != -1) {
                    s = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if ((s->owner == moby) && (s->state != 0)) {
                        sound_stop_front(h);
                    }
                }
                pvars->sound_slot = -1;
                pvars->unk_5C8 = 0;
                if (pvars->unk_5C4 == 0) {
                    moby_set_state(moby, 5, -1);
                    if (moby->cur_seq != 5) {
                        moby_anim_blend(moby, 5, 0, 7);
                    }
                    if (vec_distance_xy((u8 *)&moby->position, &hero.pos) < 5.0f) {
                        pvars->unk_670 = 0x15;
                        if (moby->cur_seq != 5) {
                            moby_anim_blend(moby, 5, 0, 8);
                        }
                        moby_set_state(moby, 0x20, -1);
                    }
                    pvars->unk_5C4++;
                } else if (pvars->unk_5C4 == 1) {
                    if (moby->cur_seq != 7) {
                        moby_anim_blend(moby, 7, 0, 7);
                    }
                    moby_set_state(moby, 6, -1);
                    if (vec_distance_xy((u8 *)&moby->position, &hero.pos) < 5.0f) {
                        pvars->unk_670 = 0x13;
                        if (moby->cur_seq != 5) {
                            moby_anim_blend(moby, 5, 0, 8);
                        }
                        moby_set_state(moby, 0x20, -1);
                    }
                    pvars->unk_5C4++;
                } else {
                    moby_set_state(moby, 0x16, -1);
                    if (moby->cur_seq != 0x16) {
                        moby_anim_blend(moby, 0x16, 0, 5);
                    }
                }
                if ((pvars->unk_638 != 0) && (popup_queue_push(popup_queue, 0xBA) != 0)) {
                    moby->collision = 0;
                    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                    moby_sounds_stop(moby, 1);
                    moby_set_state(moby, 2, 7);
                    popup_queue_show_next(popup_queue);
                }
            }
            if ((pvars->damage_record.health < 400.0f) && (pvars->unk_610 == 0)) {
                moby_set_state(moby, 0x16, -1);
                if (moby->cur_seq != 0x16) {
                    moby_anim_blend(moby, 0x16, 0, 5);
                }
            }
            bit = frame_counter_d & 1;
            if (bit == (((s32)moby >> 8) & 1)) {
                f32 d;
                f32 z;
                f32 f;
                f32 a;
                moby_joint_matrix(((struct FinalBossVars *)pvars)->right_arm, 0, position);
                *(vu0_q *)sp40 = *(vu0_q *)sp30;
                vec_sub_ab(sp60, &hero.body_center, sp40);
                z = sp60[2];
                d = vec_length_xy_003D0910(sp60);
                a = moby->rotation.z;
                a = angle_add_front(a, fast_cos_front(pvars->unk_630));
                sp60[0] = fast_cos_front(a) * d;
                sp60[1] = fast_sin_front(a) * d;
                sp60[2] = z;
                *(vu0_q *)sp50 = *(vu0_q *)sp60;
                boss_beam_spawn(moby, sp40, sp50, pvars->damage_record.damage2, 1);
                if ((frame_counter_d & 1) == bit) {
                    f32 d;
                    f32 z;
                    f32 a;
                    moby_joint_matrix(((struct FinalBossVars *)pvars)->left_arm, 0, position);
                    *(vu0_q *)sp40 = *(vu0_q *)sp30;
                    vec_sub_ab(sp60, &hero.body_center, sp40);
                    z = sp60[2];
                    d = vec_length_xy_003D0910(sp60);
                    a = moby->rotation.z;
                    a = angle_sub(a, fast_cos_front(pvars->unk_630));
                    sp60[0] = fast_cos_front(a) * d;
                    sp60[1] = fast_sin_front(a) * d;
                    sp60[2] = z;
                    *(vu0_q *)sp50 = *(vu0_q *)sp60;
                    boss_beam_spawn(moby, sp40, sp50, pvars->damage_record.damage2, 1);
                }
            }
            pvars->unk_630 = pvars->unk_630 + 0.035f;
            if (pvars->unk_630 >= 6.0f) {
                pvars->unk_630 = 0.0f;
            }
        }
        }
        break;
    case 22:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_5C4 = 0;
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0x11) {
                moby_anim_blend(moby, 0x11, 0, 8);
            }
            moby_set_state(moby, 0x17, -1);
            if (pvars->unk_5CC != 1) {
                if (moby->cur_seq != 0xA) {
                    moby_anim_blend(moby, 0xA, 0, 6);
                }
                moby_set_state(moby, 0xD, -1);
            }
            if ((pvars->damage_record.health < 400.0f) && (pvars->unk_610 == 0)) {
                if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 7);
                }
                moby_set_state(moby, 0x19, -1);
            }
        }
        if ((anim_frame_reached(moby, 125.0f) != 0) && (moby->prev_seq == 0x16)) {
            ((struct FinalBossVars *)pvars)->right_arm->mode_flags |= 0x41;
            ((struct FinalBossVars *)pvars)->right_arm->mode_flags &= 0xEFFF;
            ((struct FinalBossVars *)pvars)->right_arm->collision = 0;
            moby_sounds_stop(((struct FinalBossVars *)pvars)->right_arm, 1);
            ((struct FinalBossVars *)pvars)->left_arm->mode_flags |= 0x41;
            ((struct FinalBossVars *)pvars)->left_arm->mode_flags &= 0xEFFF;
            ((struct FinalBossVars *)pvars)->left_arm->collision = 0;
            moby_sounds_stop(((struct FinalBossVars *)pvars)->left_arm, 1);
        }
        break;
    case 23:
        {
        f32 f;
        if (moby_state_entered(moby) != 0) {
            pvars->glow = 0.0f;
            pvars->glow_light = -1;
            pvars->timer2 = 0;
            pvars->unk_5E0 = 0;
        }
        walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if (pvars->glow_light == -1) {
            pvars->glow_light = light_add_floats((u8 *)&moby->position, pvars->glow * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            Light *l;
            moby_point_position(moby, 9, position);
            l = &final_boss_point_lights[pvars->glow_light];
            l->u.pos = *(vu0_q *)position;
            l->u.v.w = pvars->glow * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
        }
        if (timer_tick(&pvars->timer2) == 0) {
            f32 ang;
            s32 k;
            timer_tick(&pvars->timer3);
            draw_callback_add_003D0910(final_boss_draw_charge_flare, moby);
            moby_point_position(moby, 9, position);
            *(vu0_q *)sp30 = 0;
            *(vu0_q *)sp40 = *(vu0_q *)position;
            sp30[0] = 0.3f;
            sp30[1] = -1.0f;
            sp30[3] = 1.0f;
            *(vu0_q *)axis = *(vu0_q *)&moby->matrix[0];
            *(vu0_q *)sp80 = *(vu0_q *)&moby->matrix[1];
            vec_rotate_axis_front(sp30, axis, sp80, 0.34906584f);
            qzero(sp90);
            *(vu0_q *)velocity = *(vu0_q *)sp30;
            vec_scale(spA0, axis, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = angle_add_front(ang, rand_range_front(0.0f, 0.62831855f));
                vec_scale(sp50, velocity, rand_range_front(0.24000001f, 0.32000002f));
                vec_add_ab(sp50, sp50, sp90);
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.3f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.3f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.3f);
                n = rand_range_signed(1.0f, 2.0f);
                p = particle_spawn_smoke(sp60, 0.0f, 1.0f, 1.01f, rand_range_front(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector_003D0910, 0x7F000000, 0);
                if (p != 0) {
                    struct FinalBossRecord *q;
                    p[3] = 0x44;
                    ((FinalBossOrbDrawGlowDataView *)p)->unk_0A = 0x32;
                    p[9] = 0x44;
                    q = (struct FinalBossRecord *)(p + 0x20);
                    q->unk_1C = 4.0f;
                    q->unk_04 = 3;
                    q->unk_08[2] = 0x30;
                    q->unk_08[3] = p[0xA];
                }
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.6f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.6f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pvars->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pvars->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pvars->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                r = rand_range_front(0.2f, 1.75f);
                vec_sub_ab(sp60, sp60, sp50);
                p = particle_spawn_ember(sp60, sp50, 5, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    quaternion_from_axis_angle(dir, axis, ang);
                    quat_rotate_vec(velocity, sp30, dir);
                }
            }
        }
        if (anim_frame_reached(moby, 127.0f) != 0) {
            if (pvars->glow_light != -1) {
                light_remove(pvars->glow_light);
            }
            pvars->glow_light = -1;
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 0x15);
            }
            moby_set_state(moby, 0x18, -1);
        }
        f = moby_anim_frame_number(moby);
        if ((moby->prev_seq != 0x11) || (f < 114.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            t = pvars->glow + 0.030000001f;
            e = t * 262500.0f;
            pvars->glow = t;
            moby_point_position(moby, 1, position);
            if (rand_below(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pvars->unk_5E0 == 0) {
                    c = 0x7C0030;
                }
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(position, final_boss_zero_vector_003D0910, 0xC, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists[0x170/4][1];
                }
            }
            dir[0] = position[0] + rand_range_signed(0.0f, 0.04f);
            dir[1] = position[1] + rand_range_signed(0.0f, 0.04f);
            dir[2] = position[2] + rand_range_signed(0.0f, 0.04f);
            if (rand_below(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pvars->unk_5E0 == 0) {
                    c = 0x7C0030;
                }
                q = dir;
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(q, final_boss_zero_vector_003D0910, 0xC, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (rand_below(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                rand_direction_front(velocity, pvars->glow * 0.10000001f, pvars->glow * 0.14000002f);
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(position, velocity, 0xC, 0, n, 0x7F, 0x7F, rand_range_front(0.8f, 1.25f) * 210000.0f * pvars->glow, pvars->glow * 2100.0f, 0.00584f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(position, velocity, 0xC, 0, n, 0x30, 0x30, rand_range_front(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->glow, pvars->glow * 4200.0f, 0.00584f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 112.0f) || (moby->prev_seq != 0x11)) {
            moby->anim_speed = 0.5f;
        } else {
            moby->anim_speed = 1.0f;
        }
        if (anim_frame_reached(moby, 114.0f) != 0) {
            s32 i; f32 rate = 0.20000002f;
            moby_point_position(moby, 1, position);
            for (i = 0; i < 1; i++) {
                f32 w;
                *(vu0_q *)dir = *(vu0_q *)&hero.body_center;
                if (vec_distance_xy((u8 *)&moby->position, &hero.pos) > 6.0f) {
                    vec_sub_ab(velocity, (u8 *)&moby->position, &hero.pos);
                    vec_set_length_003D0910(velocity, velocity, 5.0f);
                    vec_add_ab(dir, velocity, dir);
                }
                w = vec_distance_xy((u8 *)&moby->position, &hero.pos) * 3.0f * 0.00040000002f;
                if (w < 0.014f) {
                    w = 0.014f;
                }
                vec_sub_ab(velocity, dir, position);
                velocity[2] = 0.0f;
                vec_set_length_003D0910(velocity, velocity, rate);
                velocity[2] = ballistic_launch_vz(position, dir, 0, rate, -w);
                moby_play_sound(0x13, 0, moby);
                energy_ball_spawn(moby, velocity, position, w);
            }
        }
        }
        break;
    case 24:
        if (moby->state_time >= 9) {
            if (pvars->unk_634 < 5) {
                pvars->unk_634 = pvars->unk_634 + 1;
                moby_set_state(moby, 0x17, -1);
                if (moby->cur_seq != 0x11) {
                    moby_anim_blend(moby, 0x11, 0, 8);
                }
            } else {
                moby_set_state(moby, 0x21, -1);
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
            }
        }
        break;
    case 33:
        if (moby->anim_flags & 2) {
            pvars->unk_634 = 0;
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0x19, -1);
            if (pvars->unk_5CC != 4) {
                moby_set_state(moby, 7, -1);
            }
            if ((pvars->unk_638 != 0) && (popup_queue_push(popup_queue, 0xBA) != 0)) {
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
                moby_set_state(moby, 2, 7);
                popup_queue_show_next(popup_queue);
            }
        }
        break;
    case 17:
        {
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, final_boss_walk_accel_state17 * 0.00040000002f, final_boss_walk_speed_state17 * 0.020000001f, 0.010053097f, 0.25132743f);
            do {
                f32 a = rand_angle_front();
                f32 r = rand_range_front(13.0f, 15.0f);
                qzero(position);
                position[0] = fast_cos_front(a) * r;
                position[1] = fast_sin_front(a) * r;
                vec_add_ab(&pvars->move_target, (u8 *)&moby->position, position);
                if (pvars->target_cuboid_index != -1) {
                    vec_add_ba(&pvars->move_target, &((struct CuboidTable *)((u8 *)cuboid_table + (pvars->target_cuboid_index << 7)))->pos, position);
                }
            } while (!(vec_distance_xy((u8 *)&moby->position, &pvars->move_target) > 8.0f));
        }
        walker_step_with_params(moby, &pvars->move_target, fast_atan2_front(pvars->move_target - moby->position.x, pvars->unk_5F4 - moby->position.y), -1.0f, -1.0f, -1.0f, 0x14);
        walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if (vec_distance_xy((u8 *)&moby->position, &pvars->move_target) < 0.75f) {
            if (moby->cur_seq != 0xC) {
                moby_anim_blend(moby, 0xC, 0, 5);
            }
            moby_set_state(moby, 0x10, -1);
        }
        if ((pvars->damage_record.health < 400.0f) && (pvars->unk_610 == 0)) {
            if (moby->cur_seq != 0xD) {
                moby_anim_blend(moby, 0xD, 0, 8);
            }
            moby_set_state(moby, 0x12, -1);
        }
        }
        break;
    case 27:
        if (moby_state_entered(moby) != 0) {
            if (final_boss_game_camera_003D0910.unk_144 == moby) {
                final_boss_game_camera_003D0910.unk_144 = 0;
            }
            pvars->unk_638 = 0;
            pvars->walker.flags |= 5;
            walker_set_params(moby, final_boss_walk_accel_state17 * 0.00040000002f, final_boss_walk_speed_state17 * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        pvars->damage_record.hit_delay = 8;
        draw_callback2_add_003D0910(final_boss_draw_shield, moby);
        draw_callback2_add_003D0910(final_boss_draw_orbit_trails, moby);
        draw_callback2_add_003D0910(final_boss_draw_rings, moby);
        if (walker_follow_path_by_index(moby, pvars->path_index) != 0) {
            pvars->unk_5B0 = *(vu0_q *)&moby->position;
            moby_set_state(moby, 0x1C, -1);
        }
        break;
    case 28:
        {
        pvars->damage_record.hit_delay = 8;
        draw_callback2_add_003D0910(final_boss_draw_shield, moby);
        draw_callback2_add_003D0910(final_boss_draw_orbit_trails, moby);
        draw_callback2_add_003D0910(final_boss_draw_rings, moby);
        walker_turn_towards(moby, fast_atan2_front(hero.body_center.x - moby->position.x, hero.body_center.y - moby->position.y));
        if ((vec_distance_xy((u8 *)&moby->position, &hero.pos) < 20.0f) || ((pvars->arena_area_index != -1) && (point_in_cuboid(&hero.pos, pvars->cuboid_index2, 0) != 0))) {
            if (pvars->arena_area_index != -1) {
                pvars->path_index = pvars->arena_area_index;
                pvars->arena_area_index = -1;
                moby_set_state(moby, 0x1B, -1);
            } else {
                moby_set_triggered(&moby_array[pvars->moby_index], 1);
                if (final_boss_game_camera_003D0910.unk_144 == 0) {
                    final_boss_game_camera_003D0910.unk_144 = moby;
                    final_boss_game_camera_003D0910.unk_148 = 0;
                }
                if (moby->cur_seq != 0xD) {
                    moby_anim_blend(moby, 0xD, 0, 5);
                }
                moby_set_state(moby, 0x12, -1);
            }
        } else if ((moby->state_time >= 0xE2) && (vec_distance_xy((u8 *)&moby->position, &hero.pos) < 60.0f)) {
            moby_set_state(moby, 0x1D, -1);
            if (moby->cur_seq != 0xC) {
                moby_anim_blend(moby, 0xC, 0, 5);
            }
        }
        }
        break;
    case 29:
        {
        f32 f;
        pvars->damage_record.hit_delay = 8;
        draw_callback2_add_003D0910(final_boss_draw_shield, moby);
        draw_callback2_add_003D0910(final_boss_draw_orbit_trails, moby);
        draw_callback2_add_003D0910(final_boss_draw_rings, moby);
        walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if (moby_state_entered(moby) != 0) {
            pvars->glow = 0.0f;
            pvars->timer2 = 0;
            rand_below(2);
            pvars->unk_5E0 = 0;
            if (pvars->arena_area_index == -1) {
                pvars->unk_5E0 = 1;
            }
            pvars->glow_light = -1;
        }
        if (pvars->glow_light == -1) {
            if (moby_anim_frame_number(moby) < 163.0f) {
                pvars->glow_light = light_add_floats((u8 *)&moby->position, pvars->glow * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
            }
        } else {
            Light *l;
            moby_point_position(moby, 3, position);
            l = &final_boss_point_lights[pvars->glow_light];
            l->u.pos = *(vu0_q *)position;
            l->u.v.w = pvars->glow * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
            if (pvars->unk_5E0 == 1) {
                l->r = 0.8f;
                l->g = 0.0f;
                l->b = 0.0f;
                l->on = 0;
            }
        }
        if ((pvars->damage_record.health < 400.0f) && (pvars->unk_610 == 0)) {
            if (moby->cur_seq != 0xD) {
                moby_anim_blend(moby, 0xD, 0, 8);
            }
            moby_set_state(moby, 0x12, -1);
        }
        if (timer_tick(&pvars->timer2) == 0) {
            f32 ang;
            s32 k;
            timer_tick(&pvars->timer3);
            draw_callback_add_003D0910(final_boss_draw_charge_flare, moby);
            moby_point_position(moby, 3, position);
            *(vu0_q *)sp30 = 0;
            *(vu0_q *)sp40 = *(vu0_q *)position;
            sp30[0] = 0.3f;
            sp30[1] = -1.0f;
            sp30[3] = 1.0f;
            *(vu0_q *)axis = *(vu0_q *)&moby->matrix[0];
            *(vu0_q *)sp80 = *(vu0_q *)&moby->matrix[1];
            vec_rotate_axis_front(sp30, axis, sp80, 0.34906584f);
            qzero(sp90);
            *(vu0_q *)velocity = *(vu0_q *)sp30;
            vec_scale(spA0, axis, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = angle_add_front(ang, rand_range_front(0.0f, 0.62831855f));
                vec_scale(sp50, velocity, rand_range_front(0.24000001f, 0.32000002f));
                vec_add_ab(sp50, sp50, sp90);
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.3f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.3f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.3f);
                n = rand_range_signed(1.0f, 2.0f);
                p = particle_spawn_smoke(sp60, 0.0f, 1.0f, 1.01f, rand_range_front(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector_003D0910, 0x7F000000, 0);
                if (p != 0) {
                    struct FinalBossRecord *q;
                    p[3] = 0x44;
                    ((FinalBossOrbDrawGlowDataView *)p)->unk_0A = 0x32;
                    p[9] = 0x44;
                    q = (struct FinalBossRecord *)(p + 0x20);
                    q->unk_1C = 4.0f;
                    q->unk_04 = 3;
                    q->unk_08[2] = 0x30;
                    q->unk_08[3] = p[0xA];
                }
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.6f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.6f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pvars->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pvars->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pvars->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                r = rand_range_front(0.2f, 1.75f);
                vec_sub_ab(sp60, sp60, sp50);
                p = particle_spawn_ember(sp60, sp50, 5, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    quaternion_from_axis_angle(dir, axis, ang);
                    quat_rotate_vec(velocity, sp30, dir);
                }
            }
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0xB) {
                moby_anim_blend(moby, 0xB, 0, 2);
            }
            moby_set_state(moby, 0x1C, -1);
        }
        f = moby_anim_frame_number(moby);
        if ((moby->prev_seq != 0xC) || (f < 156.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            t = pvars->glow + 0.030000001f;
            e = t * 262500.0f;
            pvars->glow = t;
            moby_point_position(moby, 3, position);
            if (rand_below(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pvars->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pvars->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pvars->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(position, final_boss_zero_vector_003D0910, 0xC, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists[0x170/4][1];
                }
            }
            dir[0] = position[0] + rand_range_signed(0.0f, 0.04f);
            dir[1] = position[1] + rand_range_signed(0.0f, 0.04f);
            dir[2] = position[2] + rand_range_signed(0.0f, 0.04f);
            if (rand_below(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pvars->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pvars->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pvars->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                q = dir;
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(q, final_boss_zero_vector_003D0910, 0xC, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (rand_below(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                rand_direction_front(velocity, pvars->glow * 0.10000001f, pvars->glow * 0.14000002f);
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(position, velocity, 0xC, 0, n, 0x7F, 0x7F, rand_range_front(0.8f, 1.25f) * 210000.0f * pvars->glow, pvars->glow * 2100.0f, 0.00584f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(position, velocity, 0xC, 0, n, 0x30, 0x30, rand_range_front(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->glow, pvars->glow * 4200.0f, 0.00584f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 153.0f) || (moby->prev_seq != 0xC)) {
            moby->anim_speed = 0.5f;
        }
        if ((f > 153.0f) && (f < 156.0f) && (moby->prev_seq == 0xC)) {
            moby->anim_speed = 0.15f;
        }
        if ((f > 156.0f) && (f < 165.0f) && (moby->prev_seq == 0xC)) {
            moby->anim_speed = 3.0f;
        }
        if ((f > 165.0f) && (moby->prev_seq == 0xC)) {
            moby->anim_speed = 1.0f;
        }
        if (anim_frame_reached(moby, 165.0f) != 0) {
            struct Moby *o;
            s32 i;
            if (pvars->glow_light != -1) {
                light_remove(pvars->glow_light);
            }
            pvars->glow_light = -1;
            if (pvars->unk_5E0 == 0) {
                o = moby_spawn_003D0910(0x1AF1, 0xD90);
            } else if (pvars->unk_5E0 == 1) {
                o = moby_spawn_003D0910(0x1CDA, 0xD50);
            } else if (pvars->unk_5E0 == 2) {
                o = moby_spawn_003D0910(0x1CDB, 0xD50);
            } else {
                o = moby_spawn_003D0910(0x1AF1, 0xD90);
            }
            *(vu0_q *)position = *(vu0_q *)&moby->position;
            position[2] += 1.0f;
            shockwave_ring_spawn(moby, final_boss_zero_vector_003D0910, position);
            o->update_dist = 0xFF;
            *(u16 *)&o->draw_dist = 0xFF;
            o->in_view = 1;
            o->parent = moby;
            *(vu0_q *)&o->position = *(vu0_q *)&moby->position;
            *(vu0_q *)&o->rotation = *(vu0_q *)&moby->rotation;
            o->light = moby->light;
            o->position.z += 1.5f;
            vec_set_length_003D0910(dir, (u8 *)&moby->matrix, 2.0f);
            vec_add_ba((u8 *)&o->position, dir, (u8 *)&o->position);
            pvars->timer2 = 0x15;
            pvars->timer3 = 5;
            final_boss_game_camera_003D0910.unk_40 = 0.1f;
            final_boss_game_camera_003D0910.unk_48 = 0x4B;
            final_boss_game_camera_003D0910.unk_20 = 0.2f;
            final_boss_game_camera_003D0910.unk_28 = 0x32;
            final_boss_game_camera_003D0910.unk_2C = 0;
            for (i = 0; i < 300; i++) {
                s32 n;
                s32 n2;
                s32 c;
                u8 *p;
                moby_point_position(moby, 3, velocity);
                rand_direction_front(sp30, 0.6f, 0.70000005f);
                n = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite_003D0910(velocity, sp30, 0x32, 0, n, 0x7F, 0x7F, rand_range_front(0.8f, 1.25f) * 210000.0f * pvars->glow, pvars->glow * 2100.0f, 0.0f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            c = 0xFFFFFF;
                if (pvars->unk_5E0 == 0) {
                    c = 0x7C0030;
                } else if (pvars->unk_5E0 == 1) {
                    c = 0x6065C;
                } else if (pvars->unk_5E0 == 2) {
                    c = 0x7C30;
                }
                n2 = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite_003D0910(velocity, sp30, 0x32, c, n2, 0x30, 0x30, rand_range_front(0.8f, 1.25f) * 210000.0f * 1.25f * pvars->glow, pvars->glow * 4200.0f, 0.0f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            }
        }
        }
        break;
    case 30:
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 7);
            }
            moby_set_state(moby, 7, -1);
        }
        break;
    case 31:
        if (moby->anim_flags & 2) {
            if (moby->prev_seq == 3) {
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 7);
                }
            } else if (moby->prev_seq == 4) {
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 7);
                }
            }
        }
        break;
    case 25:
        {
        u8 *dst;
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, final_boss_walk_accel_state7 * 0.00040000002f, final_boss_walk_speed_state7 * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        dst = &pvars->unk_5B0;
        walker_step_facing_point(moby, dst);
        if (vec_distance_xy((u8 *)&moby->position, dst) <= 0.75f) {
            if (moby->cur_seq != 0xE) {
                moby_anim_blend(moby, 0xE, 0, 8);
            }
            moby_set_state(moby, 0x1A, -1);
        }
        }
        break;
    case 26:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_610 = 1;
        }
        walker_turn_towards(moby, fast_atan2_front(hero.pos.x - moby->position.x, hero.pos.y - moby->position.y));
        if ((moby->anim_flags & 2) && (moby->cur_seq != 0xF)) {
            moby_anim_blend(moby, 0xF, 0, 1);
        }
        if ((anim_frame_reached(moby, 125.0f) != 0) && (moby->prev_seq == 0xE)) {
            struct CuboidTable *s;
            moby_play_sound(0xE, 0, moby);
            s = &cuboid_table_d[pvars->unk_71C];
            ((struct FinalBossVars *)pvars)->unk_304 = moby_spawn_003D0910(0x1CAF, 0x130);
            moby_follow_parent(((struct FinalBossVars *)pvars)->unk_304, moby);
            *(vu0_q *)&((struct FinalBossVars *)pvars)->unk_304->position = s->pos;
            moby_anim_cut(((struct FinalBossVars *)pvars)->unk_304, 0, moby->prev_key);
        }
        if ((anim_frame_reached(moby, 115.0f) != 0) && (moby->prev_seq == 0xE)) {
            struct CuboidTable *s;
            moby_play_sound(0xE, 0, moby);
            s = &cuboid_table_d[pvars->unk_720];
            ((struct FinalBossVars *)pvars)->unk_308 = moby_spawn_003D0910(0x1CAF, 0x130);
            moby_follow_parent(((struct FinalBossVars *)pvars)->unk_308, moby);
            *(vu0_q *)&((struct FinalBossVars *)pvars)->unk_308->position = s->pos;
            moby_anim_cut(((struct FinalBossVars *)pvars)->unk_308, 0, moby->prev_key);
        }
        if ((moby->prev_seq == 0xF) && ((frame_counter_d & 0xF) == (((s32)moby >> 8) & 0xF))) {
            struct CuboidTable *s; s32 r;
            moby_play_sound(0xE, 0, moby);
            r = rand_below(0x10);
            s = &cuboid_table_d[((FinalBossOrbDrawGlowPvars *)((u8 *)pvars + (r << 2)))->unk_710];
            *(struct Moby **)&pvars->unk_308 = moby_spawn_003D0910(0x1CAF, 0x130);
            moby_follow_parent(*(struct Moby **)&pvars->unk_308, moby);
            *(vu0_q *)&((struct FinalBossVars *)pvars)->unk_308->position = s->pos;
            moby_anim_cut(*(struct Moby **)&pvars->unk_308, 0, moby->prev_key);
        }
        if (moby->state_time >= 0x1F5) {
            if (rand_below(2) != 0) {
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 6);
                }
            } else {
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 6);
                }
            }
            moby_set_state(moby, 0x1E, -1);
        }
        break;
    }
    final_boss_tick_common(moby);
    if (*(struct Moby **)&pvars->unk_618 != 0) {
        ((struct FinalBossVars *)pvars)->unk_618->collision = 0;
        moby_update_bounds(*(struct Moby **)&pvars->unk_618);
    }
    if (*(struct Moby **)&pvars->unk_67C != 0) {
        ((struct FinalBossVars *)pvars)->unk_67C->collision = 0;
        moby_update_bounds(*(struct Moby **)&pvars->unk_67C);
    }
}
/* localdecomp:end func_L20_003D0910 */
