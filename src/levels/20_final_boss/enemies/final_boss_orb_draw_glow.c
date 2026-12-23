#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/enemies/final_boss_orb_draw_glow.h"
#include "vu0.h"

/* types of `final_boss_orb_draw_glow`, from upstream's L20_003CE2D0.c */
typedef int u128_t __attribute__((mode(TI)));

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
extern void fx_beam(u128_t *a, u128_t *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3, f32 e, f32 f, f32 g);
extern f32 green_orb_blast_max_radius;
__asm__(".extern D_L20_001DF23C, 4");
extern f32 green_orb_blast_grow_speed;
__asm__(".extern D_L20_001DF240, 4");
extern s32 final_boss_zero_vector;
__asm__(".extern D_L20_001D66B0, 16");
extern void draw_callback2_add(void (*)(void *), void *);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);

/* Draw callback for the energy orb: draws three pulsing, spinning glows at the moby and twelve
   short beams that swing round toward the camera, then scrolls the beam texture offset kept in
   the pvars. */
void final_boss_orb_draw_glow(u8 *moby) {
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 beam_tip[4] __attribute__((aligned(16)));
    f32 beam_base[4] __attribute__((aligned(16)));
    u8 *pvars;
    s32 color;
    s32 i;
    f32 pulse_angle;
    f32 spin;
    pvars = *(u8 **)(moby + 0x68);
    color = colour_lerp(orb_glow_color_a, orb_glow_color_b, fast_sin(orb_glow_pulse_angle) * 0.5f + 0.5f);
    pulse_angle = angle_add(orb_glow_pulse_angle, rand_range(orb_glow_pulse_rate_min, orb_glow_pulse_rate_max) * 0.017453292f * 0.020000001f);
    spin = *(f32 *)pvars;
    orb_glow_pulse_angle = pulse_angle;
    fx_billboard(moby + 0x10, 0x43, color, 1, 2.25f, -0.1f, spin);
    fx_billboard(moby + 0x10, 0x31, 0x7FFFFFFF, 1, 1.0f, 0.0f, -*(f32 *)(pvars + 4));
    fx_billboard(moby + 0x10, 0x4B, 0x7FFFFFFF, 3, 2.0f, 0.025f, -*(f32 *)pvars);
    for (i = 0; i < 12; i++) {
        vec_sub_ab(to_camera, final_boss_camera_position, moby + 0x10);
        vec_rotate_axis(pvars + 0xC50 + i * 0x10, pvars + 0xC50 + i * 0x10, to_camera, *(f32 *)(pvars + 0xD10 + i * 4));
        *(f32 *)(pvars + 0x2C) = *(f32 *)(pvars + 0x2C) + 0.03f;
        if (*(f32 *)(pvars + 0x2C) > 2.5f) {
            *(f32 *)(pvars + 0x2C) = 2.5f;
        }
        vec_set_length(pvars + 0xC50 + i * 0x10, pvars + 0xC50 + i * 0x10, *(f32 *)(pvars + 0x2C));
        vec_add_ab(beam_tip, pvars + 0xC50 + i * 0x10, moby + 0x10);
        *(u128_t *)beam_base = *(u128_t *)(moby + 0x10);
        fx_beam((u128_t *)beam_tip, (u128_t *)beam_base, 0x12, 1, orb_short_beam_color_a, orb_short_beam_color_a, orb_short_beam_color_b, orb_short_beam_color_b, orb_short_beam_width, 3.0f, *(f32 *)(pvars + 0xD40));
    }
    *(f32 *)(pvars + 0xD40) = *(f32 *)(pvars + 0xD40) - rand_range(0.025f, 0.035f);
    if (*(f32 *)(pvars + 0xD40) <= -8.0f) {
        *(f32 *)(pvars + 0xD40) = *(f32 *)(pvars + 0xD40) + 8.0f;
    }
}
/* localdecomp:end func_L20_003CFBF0 */

/* localdecomp:start func_L20_003CFE80 */
#include "vu0.h"

extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void vec_set_length(void *, void *, f32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern vu0_v4 hero_beam_target_block;
extern s32 frame_counter;
extern s32 orb_beam_last_draw_frame; __asm__(".extern D_L20_001DEBA8, 4");
extern u8 *final_boss_coll_hit_moby[];
extern vu0_v4 final_boss_coll_hit_point;

typedef struct {
    u8 pad0[0xD40];
    f32 fD40;
    u8 padD44[4];
    f32 fD48;
    f32 fD4C;
    vu0_v4 vD50;
    vu0_v4 vD60;
} OrbBeamVars;

/* Draw callback for the orb's attack beam. The beam end turns toward the hero and stops at the
   first collision; a moby of class 0x186D that it hits is put into state 4 unless it is in state
   2 or 5. Draws two beam layers and stores the end point in the pvars. */
void final_boss_orb_draw_beam(u8 *moby) {
    OrbBeamVars *pvars;
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 aim;
    vu0_v4 to_hero;
    vu0_q qc;
    vu0_q qp;
    s32 hit;
    u8 *hit_moby;

    pvars = *(OrbBeamVars **)(moby + 0x68);
    __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(hero_beam_target_block));
    start = *(vu0_v4 *)(moby + 0x10);
    vec_sub_ba(&aim, &pvars->vD50, &start);
    __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(start));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qp) : "j"(qc), "j"(qp));
    __asm__("sqc2 %1, %0" : "=m"(to_hero) : "j"(qp));
    if (frame_counter != orb_beam_last_draw_frame) {
        dir_turn_towards(&aim, &aim, &to_hero, 0, 0.06f);
    }
    orb_beam_last_draw_frame = frame_counter;
    vec_set_length(&aim, &aim, pvars->fD48 * 60.0f);
    __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(aim));
    __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(start));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qp) : "j"(qp), "j"(qc));
    __asm__("sqc2 %1, %0" : "=m"(aim) : "j"(qp));
    moby_list_coll_on();
    hit = coll_line(&start, &aim, 2, moby, 0);
    if (hit != 0) {
        hit_moby = final_boss_coll_hit_moby[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        end = final_boss_coll_hit_point;
        pvars->vD50 = end;
    } else {
        end = aim;
        pvars->vD50 = end;
    }
    fx_beam((u128_t *)&start, (u128_t *)&end, 0xE, 0, 0x4F802060, 0x4F802060, 0x4F802060, 0x4F802060, pvars->fD4C, 1.0f, pvars->fD40);
    fx_beam((u128_t *)&start, (u128_t *)&end, 0xE, 3, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, pvars->fD4C * 0.5f, 1.0f, -pvars->fD40);
    pvars->vD60 = end;
}
/* localdecomp:end func_L20_003CFE80 */

/* localdecomp:start func_L20_003D0090 */
#include "vu0.h"

extern u8 sound_slots_base[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern vu0_v4 hero_beam_target_block;
extern u8 particle_texture_lists[];
extern s32 orb_lightning_draw_threshold;
__asm__(".extern D_L20_001DEB7C, 4");

extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void sound_stop(s32);
extern void moby_remove(void *);
extern f32 angle_add(f32, f32);
extern u8 *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_angle(void);
extern s32 timer_tick_short(void *);
extern void draw_callback2_add(void (*)(void *), void *);
extern void rand_direction(void *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern u8 *particle_spawn_ray(void *, void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void twin_lightning_bolt_spawn(u8 *);
extern void twin_lightning_bolt_step(u8 *);
extern void final_boss_orb_draw_beam(u8 *);
extern void final_boss_orb_draw_glow(u8 *a0);
extern void twin_lightning_bolt_draw(u8 *);
extern void distortion_quad_draw_by_distance(u8 *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);

/* Update for the energy orb (probably the charged shot the final boss releases). Keeps its
   looping sound playing and removes it after 300 frames, sets up twelve beam directions, runs a
   timer-driven state machine for the lightning bolts, fires the beam at the hero and emits
   sparks and particles. */
void final_boss_orb_update(u8 *moby)
{
    u8 *pvars;
    s32 sound_slot;
    u8 *sound;
    s32 i;
    s32 i2;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;

    (*(u16 *)(moby + 0x96))++;
    pvars = *(u8 **)(moby + 0x68);
    {
        s32 t = *(s32 *)(pvars + 0xD70);
        if (t == -1 || (sound = sound_slots_base + (t << 7), *(u8 **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
            *(s32 *)(pvars + 0xD70) = class_sound_play(0xB, 4, moby, 0x1AFD);
        }
    }
    if (*(u16 *)(moby + 0x96) > 300 && level_current != 0x45) {
        sound_slot = *(s32 *)(pvars + 0xD70);
        if (sound_slot != -1) {
            sound = sound_slots_base + (sound_slot << 7);
            if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                sound_stop(sound_slot);
            }
        }
        *(s32 *)(pvars + 0xD70) = -1;
        if (*(u8 **)(pvars + 0xD74) != 0) {
            moby_remove(*(u8 **)(pvars + 0xD74));
        }
        moby_remove(moby);
        return;
    }

    *(f32 *)(pvars + 0x0) = angle_add(*(f32 *)(pvars + 0x0), 0.0349065885f);
    *(f32 *)(pvars + 0x4) = angle_add(*(f32 *)(pvars + 0x4), 0.104719758f);

    switch (moby[0x20]) {
    case 0: {
        u8 *p;
        vu0_v4 *beam_dir;
        s32 j;

        p = moby_spawn(0x1DA0, 0x40);
        *(u8 **)(pvars + 0xD74) = p;
        if (p != 0) {
            *(vu0_q *)(p + 0xF0) = *(vu0_q *)(moby + 0xF0);
            *(vu0_q *)(*(u8 **)(pvars + 0xD74) + 0x10) = *(vu0_q *)(moby + 0x10);
            (*(u8 **)(pvars + 0xD74))[0x30] = 0xFF;
            *(u8 **)(*(u8 **)(pvars + 0xD74) + 0xB8) = moby;
        }
        *(vu0_v4 *)(pvars + 0xD50) = hero_beam_target_block;
        vec_sub_ba(&a, moby + 0x10, &hero_beam_target_block);
        vec_set_length(&a, &a, -25.0f);
        vec_add_ab(pvars + 0xD50, &a, pvars + 0xD50);
        for (j = 0; j < 12; j++) {
            ((f32 *)(pvars + 0xD10))[j] = rand_range(0.0174532942f, 0.052359879f);
            *(f32 *)(pvars + 0x2C) = 2.0f;
            b.x = fast_cos(*(f32 *)(moby + 0xF8));
            b.y = fast_sin(*(f32 *)(moby + 0xF8));
            b.z = 0.0f;
            vec_sub_ba(&c, &final_boss_camera_position, moby + 0x10);
            vec_set_length(&c, &c, 1.0f);
            beam_dir = (vu0_v4 *)(pvars + 0xC50) + j;
            vec3_cross(beam_dir, &b, &c);
            vec_set_length(beam_dir, beam_dir, *(f32 *)(pvars + 0x2C));
            vec_rotate_axis(beam_dir, beam_dir, &c, rand_angle());
        }
        twin_lightning_bolt_spawn(moby);
        *(s16 *)(pvars + 0x20) = (*(s32 *)(pvars + 0x1C) * 5 + 2) / 6;
        moby[0x20] = 2;
        *(f32 *)(pvars + 0xC) = 2.5f;
        *(s16 *)(pvars + 0x18) = 1;
        *(s16 *)(pvars + 0x1A) = 1;
        break;
    }
    case 2:
        if (timer_tick_short(pvars + 0x20)) {
            moby[0x20] = 3;
            *(s16 *)(pvars + 0x20) = (*(s16 *)(pvars + 0x14) * 5 + 2) / 6;
            twin_lightning_bolt_spawn(moby);
        }
        break;
    case 3:
        if (timer_tick_short(pvars + 0x20)) {
            if (*(s16 *)(pvars + 0x16) != 0) {
                moby[0x20] = 2;
                *(s16 *)(pvars + 0x20) = 4;
            } else {
                *(s16 *)(pvars + 0x20) = 4;
            }
        } else if (*(s16 *)(pvars + 0x22) == 0) {
            twin_lightning_bolt_spawn(moby);
        }
        break;
    }

    switch (moby[0x95]) {
    case 0:
        if (*(u16 *)(moby + 0x96) > 2) {
            moby[0x95] = 2;
            *(vu0_q *)(pvars + 0xD60) = *(vu0_q *)(moby + 0x10);
            *(vu0_v4 *)(pvars + 0xD50) = hero_beam_target_block;
            vec_sub_ba(&a, moby + 0x10, &hero_beam_target_block);
            a.z = 0.0f;
            vec_set_length(&a, &a, 25.0f);
            vec_add_ab(pvars + 0xD50, &a, pvars + 0xD50);
        }
        break;
    case 2: {
        s32 k;
        s32 n;
        u8 *p;

        draw_callback2_add(final_boss_orb_draw_beam, moby);
        *(f32 *)(pvars + 0xD4C) += 0.200000018f;
        *(f32 *)(pvars + 0xD44) = 1.0f;
        if (*(f32 *)(pvars + 0xD4C) > 1.0f) {
            *(f32 *)(pvars + 0xD4C) = 1.0f;
        }
        *(f32 *)(pvars + 0xD48) += 0.0400000028f;
        if (*(f32 *)(pvars + 0xD48) > 1.0f) {
            *(f32 *)(pvars + 0xD48) = 1.0f;
        }
        for (k = 0; k < 3; k++) {
            u8 *g = particle_texture_lists;

            rand_direction(&a, 0.0600000024f, 0.0800000057f);
            if (a.z < 0.0f) {
                a.z = -a.z;
            }
            n = rand_range_signed(2.0f, 3.0f);
            p = particle_spawn_sprite(pvars + 0xD60, &a, 0x11, 0, n, 0x7F, 0x7F, rand_range(0.8f, 1.25f) * 210000.0f, 2100.0f, 0.0f, 6);
            if (p != 0) {
                p[3] = 0x44;
                p[2] = **(u8 **)(g + 0xD4);
            }
            n = rand_range_signed(2.0f, 3.0f);
            p = particle_spawn_sprite(pvars + 0xD60, &a, 0x11, 0x7C0030, n, 0x30, 0x30, rand_range(0.8f, 1.25f) * 210000.0f * 1.25f, 4200.0f, 0.0f, 0);
            if (p != 0) {
                p[3] = 0x44;
                p[2] = **(u8 **)(g + 0xD4);
            }
        }
        coll_line_damage(moby, moby + 0x10, pvars + 0xD60, 1, 0, 1, 0, 45.0f, 1.0f);
        break;
    }
    }

    for (i = 0; i < 1; i++) {
        u8 *p;

        rand_direction(&a, 0.025f, 0.15f);
        vec_add_ba(&a, &a, moby + 0x10);
        vec_sub_ba(&b, moby + 0x10, &a);
        vec_set_length(&b, &b, 0.0150000006f);
        p = particle_spawn_ray(&a, &b, 0xC, 3.0f);
        if (p != 0) {
            *(u32 *)(p + 4) = 0xFFFF2020;
        }
    }
    for (i2 = 0; i2 < 1; i2++) {
        u8 *p;

        rand_direction(&a, 0.025f, 0.15f);
        vec_add_ba(&a, &a, moby + 0x10);
        vec_sub_ba(&b, moby + 0x10, &a);
        vec_set_length(&b, &b, 0.0150000006f);
        p = particle_spawn_ray(&a, &b, 0xC, 1.5f);
        if (p != 0) {
            *(u32 *)(p + 4) = 0x7FFFFFFF;
        }
    }

    draw_callback_add(distortion_quad_draw_by_distance, moby);
    draw_callback_add(final_boss_orb_draw_glow, moby);
    if (*(s16 *)(pvars + 0x22) != 0) {
        twin_lightning_bolt_step(moby);
        if (orb_lightning_draw_threshold < *(s16 *)(pvars + 0x22)) {
            draw_callback_add(twin_lightning_bolt_draw, moby);
        }
    }
    if (*(u8 **)(pvars + 0xD74) != 0) {
        vec_sub_ba(&c, pvars + 0xD50, moby + 0x10);
        *(f32 *)(*(u8 **)(pvars + 0xD74) + 0xF4) = -fast_atan2(vec_length_xy(&c), c.z);
        *(f32 *)(*(u8 **)(pvars + 0xD74) + 0xF8) = fast_atan2(c.x, c.y);
    }
}
/* localdecomp:end func_L20_003D0090 */

/* localdecomp:start func_L20_003D0910 */
/* `final_boss_update`: the final boss's per-frame update on level 20 (Dr. Nefarious' arena; the moby
   with pvars at m+0x68): a switch on its mode (m+0x95) then one on its state (m+0x20: 2-34), then
   the 0x618/0x67C child updates. States 16, 23 and 29 are three copies of one charge/burst routine
   (light, 20-particle ring, sparks, 300-particle blast) with their own bones and constants. */
typedef union Mo_ { long d[0x20]; u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; union Pv_ *pv[0x40]; union Mo_ *mp[0x40]; u128_t q[0x10]; } Mo;
typedef union Pv_ { u8 b[0x800]; s8 c[0x800]; s16 h[0x400]; u16 uh[0x400]; s32 i[0x200]; u32 u[0x200]; f32 f[0x200]; void *p[0x200]; Mo *mp[0x200]; f32 *fp[0x200]; u128_t q[0x80]; } Pv;
typedef union { u8 b[0x2900]; s32 i[0xA40]; f32 f[0xA40]; u128_t q[0x290]; } Hero;
typedef struct { u8 x0[0x30]; u128_t pos; u8 x40[0x30]; u128_t x70; } Spot;

typedef struct { f32 r, g, b; s32 on; union { u128_t pos; struct { f32 x, y, z, w; } v; } u; } Light;
typedef struct { u8 x0[0x20]; f32 x20; u8 x24[4]; s32 x28; s32 x2C; u8 x30[0x10]; f32 x40; u8 x44[4]; s32 x48; u8 x4C[0xF8]; Mo *x144; s32 x148; } Boss;
typedef struct { u8 x0[0x20]; u8 *x20[0x80]; } Pal;

extern s32 final_l20_boss_upkeep(Mo *);
extern s32 final_boss_first_arm_shot_frame(Mo *);
extern s32 final_boss_second_arm_shot_frame(Mo *);
extern void final_boss_finish(Mo *);
extern void final_boss_tick_common(Mo *);
extern u8 *boss_beam_spawn(Mo *, u128_t *, u128_t *, s32, s32);
extern u8 *shockwave_ring_spawn(Mo *, u8 *, u128_t *);
extern u8 *energy_ball_spawn(Mo *, u128_t *, u128_t *, f32);
extern void final_boss_draw_charge_flare(void);
extern void final_boss_draw_shield(void);
extern void final_boss_draw_orbit_trails(void);
extern void final_boss_draw_rings(void);
extern f32 *camera_volume_add(s32, s32);
extern void draw_callback2_add_003D0910(void *, Mo *);
extern void draw_callback_add_003D0910(void *, Mo *);
extern s32 fe_func_0038CAD0(u8 *);
extern s32 fe_func_0038CB00_003D0910(u8 *);
extern void fe_func_0038CE20(void *, void *, f32);
extern f32 fe_func_0038CED8_003D0910(u128_t *);
extern f32 fe_func_0038CF38(void *, void *);
extern void fe_func_0038CF68_003D0910(u128_t *, void *, f32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D160(f32, f32);
extern void fe_func_0038D850(void *, void *, void *);
extern void fe_func_0038D890(void *, void *, void *, f32);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038DB00(f32, f32);
extern f32 fe_func_0038DBA0(f32, f32);
extern s32 fe_func_00392B20(u8 *, s32);
extern s32 fe_func_00392C78(u8 *);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void light_remove(s32);
extern Mo *fe_func_003C24B0_003D0910(s32, s32);
extern void fe_func_003C2880_003D0910(Mo *);
extern f32 moby_anim_frame_number(Mo *);
extern void fe_func_003C2EC0(Mo *, s32, u128_t *);
extern void fe_func_003C2F58(Mo *, s32, u128_t *);
extern void fe_func_003C7C38(Mo *);
extern s32 fe_func_00382380(void *, s32, s32);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_003824E0(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 fe_func_00382538(void);
extern void fe_func_00382580(void *, f32, f32);
extern void fe_func_003C3938(Mo *, s32, s32);
extern void fe_func_003C3A10(Mo *, s32, s32, s32);
extern void moby_set_state(Mo *, s32, s32);
extern f32 fe_func_003C3D30(u8 *, s32, s32, f32);
extern s32 ball_damage_pushed_at_joint(f32, f32, f32, Mo *, s32, s32, s32, s32, s32);
extern f32 ballistic_launch_vz(void *, void *, void *, f32, f32);
extern f32 fe_func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void fe_func_003C4840(void *, void *, f32);
extern s32 anim_frame_reached(Mo *, f32);
extern s32 enemy_knockback_update(Mo *, u8 *);
extern void moby_follow_parent(Mo *, Mo *);
extern s32 moby_state_entered(Mo *);
extern s32 moby_substate_entered(Mo *);
extern void moby_set_triggered(Mo *, s32);
extern s32 walker_step_facing_point(Mo *, void *);
extern s32 walker_step_with_params(Mo *, void *, f32, f32, f32, f32, s32);
extern s32 walker_move_by(Mo *, u128_t *);
extern s32 walker_turn_towards(Mo *, f32);
extern void walker_set_params(Mo *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(Mo *, s32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_sprite_003D0910(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_sounds_stop(Mo *, s32);
extern void fe_func_003A4F28(s32);
extern s32 fe_func_003A52A0(s32, s32, Mo *);
extern s32 class_sound_play_003D0910(s32, s32, Mo *, s32);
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
extern s32 frame_counter;
extern s32 frame_counter_d;
extern Mo *moby_array;
extern Spot *cuboid_table;
extern Spot *cuboid_table_d;
extern s32 final_boss_death_count_snapshot;
extern s32 final_boss_death_count_snapshot_d;
extern Boss final_boss_game_camera_003D0910;
extern u8 popup_queue[];
extern Light final_boss_point_lights[];
extern void *map_path_table[];
extern u8 *final_boss_particle_texture_lists[];
extern u8 sound_slots_base[];
extern char hero[];
extern s32 D_00142C58[];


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

void final_boss_update(Mo *moby) {
    Pv *pvars;
    f32 sp0[4] __attribute__((aligned(16)));
    f32 sp10[4] __attribute__((aligned(16)));
    f32 sp20[4] __attribute__((aligned(16)));
    f32 sp30[4] __attribute__((aligned(16)));
    f32 sp40[4] __attribute__((aligned(16)));
    f32 sp50[4] __attribute__((aligned(16)));
    f32 sp60[4] __attribute__((aligned(16)));
    f32 sp70[4] __attribute__((aligned(16)));
    f32 sp80[4] __attribute__((aligned(16)));
    f32 sp90[4] __attribute__((aligned(16)));
    f32 spA0[4] __attribute__((aligned(16)));

    pvars = moby->pv[0x68/4];
    if ((pvars->mp[0x618/4] != 0) && (moby->b[0x20] != 0x1B)) {
        pvars->mp[0x618/4]->i[0x98/4] = pvars->mp[0x618/4]->mp[0x24/4]->i[0x10/4];
        fe_func_003C7C38(pvars->mp[0x618/4]);
    }
    if ((pvars->mp[0x67C/4] != 0) && (moby->b[0x20] != 0x1B)) {
        pvars->mp[0x67C/4]->i[0x98/4] = pvars->mp[0x67C/4]->mp[0x24/4]->i[0x10/4];
        fe_func_003C7C38(pvars->mp[0x67C/4]);
    }
    if (final_l20_boss_upkeep(moby) != 0) {
        fe_func_003C2880_003D0910(moby);
        return;
    }
    /* Game mode 2 is a cutscene: the boss and its two attachments are hidden. */
    if (game_mode_current == 2) {
        moby->i[0x98/4] = 0;
        moby->uh[0x34/2] = (moby->uh[0x34/2] | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (pvars->mp[0x2F8/4] != 0) {
            pvars->mp[0x2F8/4]->uh[0x34/2] |= 0x41;
            pvars->mp[0x2F8/4]->uh[0x34/2] &= 0xEFFF;
            pvars->mp[0x2F8/4]->i[0x98/4] = 0;
            moby_sounds_stop(pvars->mp[0x2F8/4], 1);
        }
        if (pvars->mp[0x2FC/4] != 0) {
            pvars->mp[0x2FC/4]->uh[0x34/2] |= 0x41;
            pvars->mp[0x2FC/4]->uh[0x34/2] &= 0xEFFF;
            pvars->mp[0x2FC/4]->i[0x98/4] = 0;
            moby_sounds_stop(pvars->mp[0x2FC/4], 1);
        }
    } else {
        Mo *c = moby->mp[0x24/4];
        moby->uh[0x34/2] &= 0xFFBE;
        moby->uh[0x34/2] |= c->uh[0x44/2] & 0x1000;
        moby->i[0x98/4] = c->i[0x10/4];
    }
    switch (moby->b[0x95]) {
    case 5:
        if (game_mode_in_cutscene() == 0) {
            f32 *v = (f32 *)&sp0;
            v[2] = 203.97f;
            v[1] = 152.22f;
            v[0] = 267.92f;
            hero_teleport(&sp0, hero + 0x90, 0, 1);
            {
            Mo *c = moby->mp[0x24/4];
            moby->uh[0x34/2] &= 0xFFBE;
            moby->uh[0x34/2] |= c->uh[0x44/2] & 0x1000;
            moby->i[0x98/4] = c->i[0x10/4];
            }
            if (moby->b[0x43] != 9) {
                fe_func_003C3A10(moby, 9, 0, 8);
            }
            moby_set_state(moby, 7, 2);
        }
        break;
    case 7:
        if ((pvars->i[0x638/4] != 0) && (game_mode_in_cutscene() == 0)) {
            Spot *s;
            void **t;
            {
            Mo *c = moby->mp[0x24/4];
            moby->uh[0x34/2] &= 0xFFBE;
            moby->uh[0x34/2] |= c->uh[0x44/2] & 0x1000;
            moby->i[0x98/4] = c->i[0x10/4];
            }
            s = &cuboid_table_d[pvars->i[0x65C/4]];
            hero_teleport(&s->pos, &s->x70, 0, 1);
            final_boss_emitters_stopped = 1;
            moby_set_state(moby, 0x1B, 2);
            if (moby->b[0x43] != 0xB) {
                fe_func_003C3A10(moby, 0xB, 0, 2);
            }
            t = &map_path_table[pvars->i[0x63C/4]];
            moby->q[0x10/16] = ((Mo *)*t)->q[0x10/16];
            fe_func_003C3938(moby, 0xB, 0);
        }
        break;
    case 6:
        if (game_mode_in_cutscene() == 0) {
            final_boss_finish(moby);
            fe_func_003C2880_003D0910(moby);
            return;
        }
        break;
    case 0:
        if (moby_substate_entered(moby) != 0) {
            pvars->h[0x2D6/2] = 0;
        }
        if ((pvars->h[0x234/2] == 1) && (fe_func_0038CB00_003D0910(pvars->b + 0x2D6) != 0)) {
            if (final_boss_game_camera_003D0910.x144 == 0) {
                final_boss_game_camera_003D0910.x144 = moby;
                final_boss_game_camera_003D0910.x148 = 0;
            }
            moby_set_state(moby, 7, 2);
            if (moby->b[0x43] != 9) {
                fe_func_003C3A10(moby, 9, 0, 8);
            }
            if (!(D_00142C58[0] & 0x2000000)) {
                moby_set_state(moby, 4, 2);
                if (moby->b[0x43] != 8) {
                    fe_func_003C3A10(moby, 8, 0, 8);
                }
            }
        }
        if (fe_func_00382380(hero + 0x80, pvars->i[0x654/4], 0) != 0) {
            final_boss_phase_two_started = 1;
            final_boss_defeated = 1;
            final_boss_emitters_stopped = 1;
            final_boss_finish(moby);
            fe_func_003C2880_003D0910(moby);
            return;
        }
        break;
    case 1:
        if (pvars->h[0x234/2] == 1) {
            moby_set_state(moby, 7, 2);
        } else if (pvars->i[0x2D0/4] == 0) {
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
        if (pvars->i[0x648/4] == 0) {
            f32 *p = camera_volume_add(0, 5);
            pvars->fp[0x644/4] = p;
            pvars->i[0x648/4] = 1;
            p[0] = 7.0f;
            pvars->fp[0x644/4][1] = 3.0f;
            n = final_boss_death_count_snapshot_d;
        }
        if ((n == final_boss_hero_death_count_d) && (((Hero *)hero)->i[0x2850/4] <= 0)) {
            final_boss_hero_death_count_d = n + 1;
        }
        if ((pvars->h[0x234/2] != 1) && (moby_substate_entered(moby) == 0)) {
            pvars->i[0x2D0/4] = (fe_func_00382498(0x244, 0x258) * 5 + 2) / 6;
        }
        }
        break;
    case 3:
        {
        s32 r = enemy_knockback_update(moby, pvars->b + 0x160);
        if (r & 1) {
            if (final_boss_game_camera_003D0910.x144 == moby) {
                final_boss_game_camera_003D0910.x144 = 0;
            }
            moby->i[0x98/4] = 0;
            moby->uh[0x34/2] = (moby->uh[0x34/2] | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            moby_set_state(moby, 2, 6);
            if (fe_func_00392B20(popup_queue, 0xBB) != 0) {
                moby->i[0x98/4] = 0;
                moby->uh[0x34/2] = (moby->uh[0x34/2] | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
                moby_set_state(moby, 2, 6);
                fe_func_00392C78(popup_queue);
            }
            return;
        }
        if (r & 2) {
            if (pvars->h[0x234/2] == 1) {
                if (moby->b[0x43] != 9) {
                    fe_func_003C3A10(moby, 9, 0, 8);
                }
                moby_set_state(moby, 7, 2);
                if (fe_func_0038CF38(moby->b + 0x10, hero + 0x80) <= 18.0f) {
                    if (moby->b[0x43] != 0xE) {
                        fe_func_003C3A10(moby, 0xE, 0, 5);
                    }
                    moby_set_state(moby, 8, -1);
                }
            } else {
                moby_set_state(moby, 3, 1);
                pvars->i[0x2D0/4] = (fe_func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        }
        break;
    case 4:
        break;
    }
    /* The attack state machine. Animation-frame checks time the shots and effects. */
    switch (moby->b[0x20]) {
    case 2:
    case 3:
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, final_boss_walk_accel_state4 * 0.00040000002f, final_boss_walk_speed_state4 * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        walker_step_facing_point(moby, hero + 0x80);
        if ((moby->uh[0x96/2] >= 0x1A) && (fe_func_00392B20(popup_queue, 0xB9) != 0)) {
            moby_set_state(moby, 2, 5);
            fe_func_00392C78(popup_queue);
        }
        break;
    case 5:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
        if (moby_state_entered(moby) != 0) {
            pvars->q[0x5D0/16] = moby->q[0x10/16];
        }
        if (moby->b[0x42] != 5) {
            break;
        }
        if (pvars->i[0x5C8/4] != 0) {
            if (final_boss_first_arm_shot_frame(moby) != 0) {
                fe_func_003C2F58(pvars->mp[0x2F8/4], 0, sp0);
                vec_sub_ba(sp10, hero + 0xD0, sp0);
                boss_beam_spawn(moby, sp0, sp10, pvars->b[0x45], 1);
            }
            if (final_boss_second_arm_shot_frame(moby) != 0) {
                fe_func_003C2F58(pvars->mp[0x2FC/4], 0, sp0);
                vec_sub_ab(sp10, hero + 0xD0, sp0);
                boss_beam_spawn(moby, sp0, sp10, pvars->b[0x45], 1);
            }
        }
        f = moby_anim_frame_number(moby);
        *(u128_t *)sp0 = moby->q[0x10/16];
        if ((f > 115.0f) && (f < 124.0f)) {
            fe_func_003C41A0(sp0 + 2, pvars->b + 0x5C0, pvars->f[0x5D8/4] + 10.0f, 0.032f, 0.036000002f, 0.20000002f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = fe_func_003C3D30(moby->b + 0x10, 0, 0, 0.5f);
            fe_func_003C41A0(sp0 + 2, pvars->b + 0x5C0, t5, 0.060000002f, 0.060000002f, 0.40000004f);
        } else {
            pvars->i[0x5C0/4] = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            fe_func_0038CF68_003D0910(sp10, moby->b + 0xD0, -(3.5f / den));
            vec_add_ba(sp0, sp0, sp10);
            vec_sub_ba(sp10, sp0, moby->b + 0x10);
            walker_move_by(moby, sp10);
        } else {
            f32 g = fe_func_003C3D30(moby->b + 0x10, 0, 0, 0.5f);
            if (g < moby->f[0x18/4]) {
                moby->f[0x18/4] = moby->f[0x18/4] - 0.080000006f;
                if (moby->f[0x18/4] < g) {
                    moby->f[0x18/4] = g;
                }
            }
        }
        if (moby->b[0x60] & 2) {
            moby_set_state(moby, 0x15, -1);
            if (moby->b[0x43] != 0x23) {
                fe_func_003C3A10(moby, 0x23, 0, 0xC);
            }
        }
        }
        break;
    case 32:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
        if (moby_state_entered(moby) != 0) {
            pvars->q[0x5D0/16] = moby->q[0x10/16];
        }
        if (moby->b[0x42] != 5) {
            break;
        }
        if (pvars->i[0x5C8/4] != 0) {
            if (final_boss_first_arm_shot_frame(moby) != 0) {
                fe_func_003C2F58(pvars->mp[0x2F8/4], 0, sp0);
                vec_sub_ba(sp10, hero + 0xD0, sp0);
                boss_beam_spawn(moby, sp0, sp10, pvars->b[0x45], 1);
            }
            if (final_boss_second_arm_shot_frame(moby) != 0) {
                fe_func_003C2F58(pvars->mp[0x2FC/4], 0, sp0);
                vec_sub_ab(sp10, hero + 0xD0, sp0);
                boss_beam_spawn(moby, sp0, sp10, pvars->b[0x45], 1);
            }
        }
        f = moby_anim_frame_number(moby);
        *(u128_t *)sp0 = moby->q[0x10/16];
        if ((f > 115.0f) && (f < 124.0f)) {
            fe_func_003C41A0(sp0 + 2, pvars->b + 0x5C0, pvars->f[0x5D8/4] + 10.0f, 0.032f, 0.036000002f, 0.20000002f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = fe_func_003C3D30(moby->b + 0x10, 0, 0, 0.5f);
            fe_func_003C41A0(sp0 + 2, pvars->b + 0x5C0, t5, 0.040000003f, 0.060000002f, 0.3f);
        } else {
            pvars->i[0x5C0/4] = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            fe_func_0038CF68_003D0910(sp10, moby->b + 0xD0, -(7.0f / den));
            vec_add_ba(sp0, sp0, sp10);
            vec_sub_ba(sp10, sp0, moby->b + 0x10);
            walker_move_by(moby, sp10);
        } else {
            f32 g = fe_func_003C3D30(moby->b + 0x10, 0, 0, 0.5f);
            if (g < moby->f[0x18/4]) {
                moby->f[0x18/4] = moby->f[0x18/4] - 0.080000006f;
                if (moby->f[0x18/4] < g) {
                    moby->f[0x18/4] = g;
                }
            }
        }
        if (moby->b[0x60] & 2) {
            if (pvars->i[0x670/4] == 0xA) {
                if (moby->b[0x43] != 0xE) {
                    fe_func_003C3A10(moby, 0xE, 0, 7);
                }
                moby_set_state(moby, 8, -1);
            } else {
                moby_set_state(moby, 0x15, -1);
                if (moby->b[0x43] != 0x23) {
                    fe_func_003C3A10(moby, 0x23, 0, 0xF);
                }
            }
        }
        }
        break;
    case 6:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
        if (moby_state_entered(moby) != 0) {
            pvars->q[0x5D0/16] = moby->q[0x10/16];
        }
        if (moby->b[0x42] != 7) {
            break;
        }
        if (pvars->i[0x5C8/4] != 0) {
            if (final_boss_first_arm_shot_frame(moby) != 0) {
                fe_func_003C2F58(pvars->mp[0x2F8/4], 0, sp0);
                vec_sub_ba(sp10, hero + 0xD0, sp0);
                boss_beam_spawn(moby, sp0, sp10, pvars->b[0x45], 1);
            }
            if (final_boss_second_arm_shot_frame(moby) != 0) {
                fe_func_003C2F58(pvars->mp[0x2FC/4], 0, sp0);
                vec_sub_ab(sp10, hero + 0xD0, sp0);
                boss_beam_spawn(moby, sp0, sp10, pvars->b[0x45], 1);
            }
        }
        f = moby_anim_frame_number(moby);
        *(u128_t *)sp0 = moby->q[0x10/16];
        if ((f > 115.0f) && (f < 124.0f)) {
            fe_func_003C41A0(sp0 + 2, pvars->b + 0x5C0, pvars->f[0x5D8/4] + 10.0f, 0.032f, 0.036000002f, 0.20000002f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = fe_func_003C3D30(moby->b + 0x10, 0, 0, 0.5f);
            fe_func_003C41A0(sp0 + 2, pvars->b + 0x5C0, t5, 0.040000003f, 0.060000002f, 0.3f);
        } else {
            pvars->i[0x5C0/4] = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            fe_func_0038CF68_003D0910(sp10, moby->b + 0xD0, 3.5f / den);
            vec_add_ba(sp0, sp0, sp10);
            vec_sub_ba(sp10, sp0, moby->b + 0x10);
            walker_move_by(moby, sp10);
        } else {
            f32 g = fe_func_003C3D30(moby->b + 0x10, 0, 0, 0.5f);
            if (g < moby->f[0x18/4]) {
                moby->f[0x18/4] = moby->f[0x18/4] - 0.080000006f;
                if (moby->f[0x18/4] < g) {
                    moby->f[0x18/4] = g;
                }
            }
        }
        if (moby->b[0x60] & 2) {
            moby_set_state(moby, 0x15, -1);
            if (moby->b[0x43] != 0x23) {
                fe_func_003C3A10(moby, 0x23, 0, 0xC);
            }
        }
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, final_boss_walk_accel_state7 * 0.00040000002f, final_boss_walk_speed_state7 * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        walker_step_facing_point(moby, hero + 0x80);
        if (fe_func_0038CF38(moby->b + 0x10, hero + 0x80) <= 16.0f) {
            if (fe_func_0038DBA0(moby->f[0xF8/4], fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4])) < 0.2617994f) {
                if (moby->b[0x43] != 0xE) {
                    fe_func_003C3A10(moby, 0xE, 0, 8);
                }
                moby_set_state(moby, 8, -1);
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            pvars->p[0x300/4] = 0;
            pvars->p[0x304/4] = 0;
            pvars->p[0x308/4] = 0;
        }
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 0xF) {
                fe_func_003C3A10(moby, 0xF, 0, 1);
            }
            moby_set_state(moby, 9, -1);
        }
        if ((anim_frame_reached(moby, 120.0f) != 0) && (moby->b[0x42] == 0xE) && (pvars->i[0x5CC/4] >= 2)) {
            fe_func_003A52A0(0xE, 0, moby);
            fe_func_0038CF68_003D0910(sp0, moby->b + 0xD0, 2.0f);
            vec_add_ab(sp0, sp0, moby->b + 0x10);
            pvars->mp[0x300/4] = fe_func_003C24B0_003D0910(0x1CAF, 0x130);
            moby_follow_parent(pvars->mp[0x300/4], moby);
            pvars->mp[0x300/4]->q[0x10/16] = *(u128_t *)sp0;
            fe_func_003C3938(pvars->mp[0x300/4], 0, moby->b[0x40]);
        }
        if ((anim_frame_reached(moby, 125.0f) != 0) && (moby->b[0x42] == 0xE) && (pvars->i[0x5CC/4] >= 2)) {
            fe_func_003A52A0(0xE, 0, moby);
            fe_func_0038CF68_003D0910(sp0, moby->b + 0xD0, -2.0f);
            vec_add_ab(sp0, sp0, moby->b + 0x10);
            pvars->mp[0x304/4] = fe_func_003C24B0_003D0910(0x1CAF, 0x130);
            moby_follow_parent(pvars->mp[0x304/4], moby);
            pvars->mp[0x304/4]->q[0x10/16] = *(u128_t *)sp0;
            fe_func_003C3938(pvars->mp[0x304/4], 0, moby->b[0x40]);
        }
        if ((anim_frame_reached(moby, 115.0f) != 0) && (moby->b[0x42] == 0xE) && (pvars->i[0x5CC/4] != 2)) {
            fe_func_003A52A0(0xE, 0, moby);
            fe_func_0038CF68_003D0910(sp0, moby->b + 0xC0, 2.0f);
            vec_add_ab(sp0, sp0, moby->b + 0x10);
            pvars->mp[0x308/4] = fe_func_003C24B0_003D0910(0x1CAF, 0x130);
            moby_follow_parent(pvars->mp[0x308/4], moby);
            pvars->mp[0x308/4]->q[0x10/16] = *(u128_t *)sp0;
            fe_func_003C3938(pvars->mp[0x308/4], 0, moby->b[0x40]);
        }
        break;
    case 9:
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
        if (moby->uh[0x96/2] >= 5) {
            if (pvars->mp[0x300/4] != 0) {
                pvars->mp[0x300/4]->b[0xBC] = 1;
            }
            if (pvars->mp[0x304/4] != 0) {
                pvars->mp[0x304/4]->b[0xBC] = 1;
            }
            if (pvars->mp[0x308/4] != 0) {
                pvars->mp[0x308/4]->b[0xBC] = 1;
            }
            if ((pvars->i[0x61C/4] == 1) || (pvars->i[0x61C/4] == 3)) {
                if (moby->b[0x43] != 0x11) {
                    fe_func_003C3A10(moby, 0x11, 1, 4);
                }
            } else {
                if (moby->b[0x43] != 0x10) {
                    fe_func_003C3A10(moby, 0x10, 1, 4);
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
        if ((anim_frame_reached(moby, 127.0f) != 0) && ((u32)(moby->b[0x42] - 0x10) < 2)) {
            if (pvars->i[0x5CC/4] == 1) {
                pvars->i[0x61C/4]++;
                if (pvars->i[0x61C/4] >= 4) {
                    pvars->i[0x61C/4] = 0;
                    if (moby->b[0x43] != 0x1C) {
                        fe_func_003C3A10(moby, 0x1C, 2, 0xC);
                    }
                    moby_set_state(moby, 0xB, -1);
                } else {
                    if (moby->b[0x43] != 0xE) {
                        fe_func_003C3A10(moby, 0xE, 0, 7);
                    }
                    moby_set_state(moby, 8, -1);
                }
            } else if (pvars->i[0x5CC/4] == 2) {
                pvars->i[0x61C/4]++;
                if (pvars->i[0x61C/4] >= 2) {
                    pvars->i[0x61C/4] = 0;
                    if (moby->b[0x43] != 0x1C) {
                        fe_func_003C3A10(moby, 0x1C, 2, 0xC);
                    }
                    moby_set_state(moby, 0xB, -1);
                } else {
                    if (moby->b[0x43] != 0xE) {
                        fe_func_003C3A10(moby, 0xE, 0, 7);
                    }
                    moby_set_state(moby, 8, -1);
                }
            } else {
                pvars->i[0x61C/4] = 0;
                if (moby->b[0x43] != 0x1C) {
                    fe_func_003C3A10(moby, 0x1C, 2, 0xC);
                }
                moby_set_state(moby, 0xB, -1);
            }
            if (fe_func_0038CF38(moby->b + 0x10, hero + 0x80) < 5.0f) {
                pvars->i[0x670/4] = 0xA;
                if (moby->b[0x43] != 5) {
                    fe_func_003C3A10(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x20, -1);
            }
            if ((pvars->i[0x638/4] != 0) && (fe_func_00392B20(popup_queue, 0xBA) != 0)) {
                moby_set_state(moby, 2, 7);
                fe_func_00392C78(popup_queue);
            }
        }
        f = moby_anim_frame_number(moby);
        if ((f > 112.0f) && (f < 118.0f) && ((u32)(moby->b[0x42] - 0x10) < 2)) {
            if (moby->b[0x42] == 0x10) {
                ball_damage_pushed_at_joint(0.5f, pvars->b[0x44], 3.0f, moby, 0, 1, 0, 1, 0);
            } else {
                ball_damage_pushed_at_joint(0.5f, pvars->b[0x44], 3.0f, moby, 1, 1, 0, 1, 0);
            }
        }
        }
        break;
    case 11:
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 0x12) {
                fe_func_003C3A10(moby, 0x12, 0, 7);
            }
            moby_set_state(moby, 0x13, -1);
        }
        break;
    case 13:
        {
        f32 f;
        if (moby->b[0x60] & 2) {
            moby->f[0x48/4] = 1.0f;
            if (moby->b[0x43] != 0xC) {
                fe_func_003C3A10(moby, 0xC, 0, 2);
            }
            moby_set_state(moby, 0x10, -1);
            if (pvars->i[0x638/4] != 0) {
                final_boss_emitters_stopped = 1;
                moby_set_state(moby, 0x1B, -1);
                if (moby->b[0x43] != 0xB) {
                    fe_func_003C3A10(moby, 0xB, 0, 2);
                }
            }
        }
        f = moby_anim_frame_number(moby);
        if ((f > 112.0f) && (f < 117.0f) && (moby->b[0x42] == 0xA)) {
            moby->f[0x48/4] = 0.77f;
            walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
            moby->f[0x18/4] = moby->f[0x18/4] + 0.50000006f;
        } else {
            moby->f[0x48/4] = 1.0f;
        }
        }
        break;
    case 14:
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
        if (moby->uh[0x96/2] >= 0x33) {
            if (moby->b[0x43] != 0xC) {
                fe_func_003C3A10(moby, 0xC, 0, 5);
            }
            moby_set_state(moby, 0x10, -1);
        }
        break;
    case 18:
        {
        f32 f;
        if (moby->b[0x60] & 2) {
            pvars->i[0x5EC/4] = 0;
            moby->f[0x18/4] = fe_func_003C3D30(moby->b + 0x10, 0, 0, 0.5f);
            if ((u32)(moby->b[0x94] - 0x10) < 2) {
                moby_set_state(moby, 0x22, -1);
                if (moby->b[0x43] != 0x1C) {
                    fe_func_003C3A10(moby, 0x1C, 0, 0xC);
                }
            } else {
                if (moby->b[0x43] != 0x11) {
                    fe_func_003C3A10(moby, 0x11, 0, 8);
                }
                moby_set_state(moby, 0x17, -1);
            }
            if ((pvars->f[0x30/4] < 400.0f) && (pvars->i[0x610/4] == 0)) {
                if (moby->b[0x43] != 9) {
                    fe_func_003C3A10(moby, 9, 0, 7);
                }
                moby_set_state(moby, 0x19, -1);
            }
        }
        f = moby_anim_frame_number(moby);
        if ((f > 119.0f) && (f < 123.0f) && (moby->b[0x42] == 0xD)) {
            f32 g;
            f32 t;
            walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
            g = fe_func_003C3D30(moby->b + 0x10, 0, 0, 0.5f);
            t = moby->f[0x18/4] - 0.64000005f;
            moby->f[0x18/4] = t;
            if (t < g) {
                moby->f[0x18/4] = g;
            }
        }
        }
        break;
    case 34:
        if (moby_state_entered(moby) != 0) {
            moby->f[0x48/4] = 0.8f;
        }
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 0x11) {
                fe_func_003C3A10(moby, 0x11, 0, 8);
            }
            moby_set_state(moby, 0x17, -1);
        }
        break;
    case 16:
        {
        f32 f;
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
        if (moby_state_entered(moby) != 0) {
            pvars->f[0x2E8/4] = 0.0f;
            pvars->i[0x2EC/4] = 0;
            pvars->i[0x5E0/4] = fe_func_00382468(2);
            if (pvars->i[0x5CC/4] == 2) {
                pvars->i[0x5E0/4] = 1;
            }
            pvars->i[0x62C/4] = -1;
        }
        if (pvars->i[0x62C/4] == -1) {
            if (moby_anim_frame_number(moby) < 163.0f) {
                pvars->i[0x62C/4] = light_add_floats(moby->b + 0x10, pvars->f[0x2E8/4] * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
            }
        } else {
            Light *l;
            fe_func_003C2F58(moby, 3, sp0);
            l = &final_boss_point_lights[pvars->i[0x62C/4]];
            l->u.pos = *(u128_t *)sp0;
            l->u.v.w = pvars->f[0x2E8/4] * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
            if (pvars->i[0x5E0/4] == 1) {
                l->r = 0.8f;
                l->g = 0.0f;
                l->b = 0.0f;
                l->on = 0;
            }
        }
        if ((pvars->f[0x30/4] < 400.0f) && (pvars->i[0x610/4] == 0)) {
            if (moby->b[0x43] != 0xD) {
                fe_func_003C3A10(moby, 0xD, 0, 8);
            }
            moby_set_state(moby, 0x12, -1);
        }
        if (fe_func_0038CAD0(pvars->b + 0x2EC) == 0) {
            f32 ang;
            s32 k;
            fe_func_0038CAD0(pvars->b + 0x2F0);
            draw_callback_add_003D0910(final_boss_draw_charge_flare, moby);
            fe_func_003C2F58(moby, 3, sp0);
            *(u128_t *)sp30 = 0;
            *(u128_t *)sp40 = *(u128_t *)sp0;
            sp30[0] = 0.3f;
            sp30[1] = -1.0f;
            sp30[3] = 1.0f;
            *(u128_t *)sp70 = moby->q[0xC0/16];
            *(u128_t *)sp80 = moby->q[0xD0/16];
            fe_func_0038D890(sp30, sp70, sp80, 0.34906584f);
            qzero(sp90);
            *(u128_t *)sp20 = *(u128_t *)sp30;
            fe_func_0038CE20(spA0, sp70, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = fe_func_0038DAB8(ang, fe_func_003824E0(0.0f, 0.62831855f));
                fe_func_0038CE20(sp50, sp20, fe_func_003824E0(0.24000001f, 0.32000002f));
                vec_add_ab(sp50, sp50, sp90);
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.3f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.3f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.3f);
                n = rand_range_signed(1.0f, 2.0f);
                p = particle_spawn_smoke(sp60, 0.0f, 1.0f, 1.01f, fe_func_003824E0(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector_003D0910, 0x7F000000, 0);
                if (p != 0) {
                    u8 *q;
                    p[3] = 0x44;
                    *(s16 *)(p + 0xA) = 0x32;
                    p[9] = 0x44;
                    q = p + 0x20;
                    *(f32 *)(q + 0x1C) = 4.0f;
                    *(s32 *)(q + 4) = 3;
                    q[0xA] = 0x30;
                    q[0xB] = p[0xA];
                }
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.6f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.6f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pvars->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pvars->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pvars->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                r = fe_func_003824E0(0.2f, 1.75f);
                vec_sub_ab(sp60, sp60, sp50);
                p = particle_spawn_ember(sp60, sp50, 5, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    fe_func_003C4840(sp10, sp70, ang);
                    fe_func_0038D850(sp20, sp30, sp10);
                }
            }
        }
        if (moby->b[0x60] & 2) {
            if (pvars->i[0x5EC/4] < 3) {
                if (moby->b[0x43] != 0xB) {
                    fe_func_003C3A10(moby, 0xB, 0, 2);
                }
                moby_set_state(moby, 0x11, -1);
                pvars->i[0x5EC/4]++;
            } else {
                if (moby->b[0x43] != 0xD) {
                    fe_func_003C3A10(moby, 0xD, 0, 7);
                }
                moby_set_state(moby, 0x12, -1);
            }
            if ((pvars->i[0x5CC/4] == 2) && (pvars->i[0x5EC/4] >= 2)) {
                if (moby->b[0x43] != 0xD) {
                    fe_func_003C3A10(moby, 0xD, 0, 7);
                }
                moby_set_state(moby, 0x12, -1);
            }
        }
        f = moby_anim_frame_number(moby);
        if ((moby->b[0x42] != 0xC) || (f < 156.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            t = pvars->f[0x2E8/4] + 0.016f;
            e = t * 262500.0f;
            pvars->f[0x2E8/4] = t;
            fe_func_003C2F58(moby, 3, sp0);
            if (fe_func_00382468(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pvars->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pvars->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pvars->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(sp0, final_boss_zero_vector_003D0910, 0xC, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists[0x170/4][1];
                }
            }
            sp10[0] = sp0[0] + rand_range_signed(0.0f, 0.04f);
            sp10[1] = sp0[1] + rand_range_signed(0.0f, 0.04f);
            sp10[2] = sp0[2] + rand_range_signed(0.0f, 0.04f);
            if (fe_func_00382468(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pvars->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pvars->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pvars->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                q = sp10;
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(q, final_boss_zero_vector_003D0910, 0xC, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (fe_func_00382468(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                fe_func_00382580(sp20, pvars->f[0x2E8/4] * 0.10000001f, pvars->f[0x2E8/4] * 0.14000002f);
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(sp0, sp20, 0xC, 0, n, 0x7F, 0x7F, fe_func_003824E0(0.8f, 1.25f) * 210000.0f * pvars->f[0x2E8/4], pvars->f[0x2E8/4] * 2100.0f, 0.00584f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(sp0, sp20, 0xC, 0, n, 0x30, 0x30, fe_func_003824E0(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->f[0x2E8/4], pvars->f[0x2E8/4] * 4200.0f, 0.00584f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 153.0f) || (moby->b[0x42] != 0xC)) {
            moby->f[0x48/4] = 0.2f;
        }
        if ((f > 153.0f) && (f < 156.0f) && (moby->b[0x42] == 0xC)) {
            moby->f[0x48/4] = 0.06f;
        }
        if ((f > 156.0f) && (f < 165.0f) && (moby->b[0x42] == 0xC)) {
            moby->f[0x48/4] = 3.0f;
        }
        if ((f > 165.0f) && (moby->b[0x42] == 0xC)) {
            moby->f[0x48/4] = 0.8f;
        }
        if (anim_frame_reached(moby, 165.0f) != 0) {
            Mo *o;
            s32 i;
            if (pvars->i[0x62C/4] != -1) {
                light_remove(pvars->i[0x62C/4]);
            }
            pvars->i[0x62C/4] = -1;
            if (pvars->i[0x5E0/4] == 0) {
                o = fe_func_003C24B0_003D0910(0x1AF1, 0xD90);
            } else if (pvars->i[0x5E0/4] == 1) {
                o = fe_func_003C24B0_003D0910(0x1CDA, 0xD50);
            } else if (pvars->i[0x5E0/4] == 2) {
                o = fe_func_003C24B0_003D0910(0x1CDB, 0xD50);
            } else {
                o = fe_func_003C24B0_003D0910(0x1AF1, 0xD90);
            }
            *(u128_t *)sp0 = moby->q[0x10/16];
            sp0[2] += 1.0f;
            shockwave_ring_spawn(moby, final_boss_zero_vector_003D0910, sp0);
            o->b[0x30] = 0xFF;
            o->uh[0x32/2] = 0xFF;
            o->b[0x31] = 1;
            o->mp[0xB8/4] = moby;
            o->q[0x10/16] = moby->q[0x10/16];
            o->q[0xF0/16] = moby->q[0xF0/16];
            o->d[0x38/8] = moby->d[0x38/8];
            o->f[0x18/4] += 1.5f;
            fe_func_0038CF68_003D0910(sp10, moby->b + 0xC0, 2.0f);
            vec_add_ba(o->b + 0x10, sp10, o->b + 0x10);
            pvars->i[0x2EC/4] = 0x15;
            pvars->i[0x2F0/4] = 5;
            final_boss_game_camera_003D0910.x40 = 0.1f;
            final_boss_game_camera_003D0910.x48 = 0x4B;
            final_boss_game_camera_003D0910.x20 = 0.2f;
            final_boss_game_camera_003D0910.x28 = 0x32;
            final_boss_game_camera_003D0910.x2C = 0;
            for (i = 0; i < 300; i++) {
                s32 n;
                s32 n2;
                s32 c;
                u8 *p;
                fe_func_003C2F58(moby, 3, sp20);
                fe_func_00382580(sp30, 0.6f, 0.70000005f);
                n = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite_003D0910(sp20, sp30, 0x32, 0, n, 0x7F, 0x7F, fe_func_003824E0(0.8f, 1.25f) * 210000.0f * pvars->f[0x2E8/4], pvars->f[0x2E8/4] * 2100.0f, 0.0f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            c = 0xFFFFFF;
                if (pvars->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pvars->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pvars->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                n2 = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite_003D0910(sp20, sp30, 0x32, c, n2, 0x30, 0x30, fe_func_003824E0(0.8f, 1.25f) * 210000.0f * 1.25f * pvars->f[0x2E8/4], pvars->f[0x2E8/4] * 4200.0f, 0.0f, 0);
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
            pvars->i[0x5E4/4] = 0;
            moby_set_state(moby, 0x15, -1);
            if (moby->b[0x43] != 0x23) {
                fe_func_003C3A10(moby, 0x23, 0, 0xF);
            }
            if (fe_func_0038DBA0(moby->f[0xF8/4], fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4])) > 0.7853982f) {
                moby_set_state(moby, 5, -1);
                if (moby->b[0x43] != 5) {
                    fe_func_003C3A10(moby, 5, 0, 7);
                }
            }
            if (fe_func_0038CF38(moby->b + 0x10, hero + 0x80) < 5.0f) {
                pvars->i[0x670/4] = 0x13;
                if (moby->b[0x43] != 5) {
                    fe_func_003C3A10(moby, 5, 0, 8);
                }
                moby_set_state(moby, 0x20, -1);
            }
        }
        if ((anim_frame_reached(moby, 120.0f) != 0) && (moby->b[0x42] == 0x12)) {
            pvars->mp[0x2F8/4]->uh[0x34/2] &= 0xFFBE;
            pvars->mp[0x2F8/4]->uh[0x34/2] |= pvars->mp[0x2F8/4]->mp[0x24/4]->uh[0x44/2] & 0x1000;
            pvars->mp[0x2F8/4]->i[0x98/4] = pvars->mp[0x2F8/4]->mp[0x24/4]->i[0x10/4];
            pvars->mp[0x2FC/4]->uh[0x34/2] &= 0xFFBE;
            pvars->mp[0x2FC/4]->uh[0x34/2] |= pvars->mp[0x2FC/4]->mp[0x24/4]->uh[0x44/2] & 0x1000;
            pvars->mp[0x2FC/4]->i[0x98/4] = pvars->mp[0x2FC/4]->mp[0x24/4]->i[0x10/4];
        }
        break;
    case 20:
        if (moby->uh[0x96/2] >= 2) {
            moby_set_state(moby, 0x15, -1);
            if (moby->b[0x43] != 0x23) {
                fe_func_003C3A10(moby, 0x23, 0, 0xC);
            }
        }
        pvars->f[0x418/4] = D_L20_001DEBD4 * 0.017453292f;
        pvars->f[0x498/4] = D_L20_001DEBD8 * 0.017453292f;
        pvars->f[0x514/4] = D_L20_001DEBDC * 0.017453292f;
        pvars->f[0x510/4] = D_L20_001DEBE0 * 0.017453292f;
        pvars->f[0x518/4] = D_L20_001DEBE8 * 0.017453292f;
        pvars->f[0x590/4] = D_L20_001DEBE4 * 0.017453292f;
        break;
    case 21:
        {
        f32 g;
        if (moby_state_entered(moby) != 0) {
            moby->f[0x48/4] = 1.5f;
            pvars->f[0x630/4] = 0.0f;
        }
        g = fe_func_003C3D30(moby->b + 0x10, 0, 0, 0.5f);
        if (g < moby->f[0x18/4]) {
            moby->f[0x18/4] = moby->f[0x18/4] - 0.080000006f;
            if (moby->f[0x18/4] < g) {
                moby->f[0x18/4] = g;
            }
        }
        if (moby->b[0x42] == 0x23) {
            s32 h;
            u8 *s;
            s32 fr;
            s32 bit;
            fe_func_0038DB00(fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]), moby->f[0xF8/4]);
            fe_func_0038DBA0(moby->f[0xF8/4], fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
            h = pvars->i[0x658/4];
            if ((h == -1) || (s = sound_slots_base + (h << 7), *(Mo **)(s + 0xDC) != moby) || (s[0xD0] == 0)) {
                pvars->i[0x658/4] = class_sound_play_003D0910(0, 4, moby, 0x1CB4);
            }
            if (moby->uh[0x96/2] >= 0x97) {
                s32 h = pvars->i[0x658/4];
                if (h != -1) {
                    s = sound_slots_base + (h << 7);
                    if ((*(Mo **)(s + 0xDC) == moby) && (s[0xD0] != 0)) {
                        fe_func_003A4F28(h);
                    }
                }
                pvars->i[0x658/4] = -1;
                pvars->i[0x5C8/4] = 0;
                if (pvars->i[0x5C4/4] == 0) {
                    moby_set_state(moby, 5, -1);
                    if (moby->b[0x43] != 5) {
                        fe_func_003C3A10(moby, 5, 0, 7);
                    }
                    if (fe_func_0038CF38(moby->b + 0x10, hero + 0x80) < 5.0f) {
                        pvars->i[0x670/4] = 0x15;
                        if (moby->b[0x43] != 5) {
                            fe_func_003C3A10(moby, 5, 0, 8);
                        }
                        moby_set_state(moby, 0x20, -1);
                    }
                    pvars->i[0x5C4/4]++;
                } else if (pvars->i[0x5C4/4] == 1) {
                    if (moby->b[0x43] != 7) {
                        fe_func_003C3A10(moby, 7, 0, 7);
                    }
                    moby_set_state(moby, 6, -1);
                    if (fe_func_0038CF38(moby->b + 0x10, hero + 0x80) < 5.0f) {
                        pvars->i[0x670/4] = 0x13;
                        if (moby->b[0x43] != 5) {
                            fe_func_003C3A10(moby, 5, 0, 8);
                        }
                        moby_set_state(moby, 0x20, -1);
                    }
                    pvars->i[0x5C4/4]++;
                } else {
                    moby_set_state(moby, 0x16, -1);
                    if (moby->b[0x43] != 0x16) {
                        fe_func_003C3A10(moby, 0x16, 0, 5);
                    }
                }
                if ((pvars->i[0x638/4] != 0) && (fe_func_00392B20(popup_queue, 0xBA) != 0)) {
                    moby->i[0x98/4] = 0;
                    moby->uh[0x34/2] = (moby->uh[0x34/2] | 0x41) & 0xEFFF;
                    moby_sounds_stop(moby, 1);
                    moby_set_state(moby, 2, 7);
                    fe_func_00392C78(popup_queue);
                }
            }
            if ((pvars->f[0x30/4] < 400.0f) && (pvars->i[0x610/4] == 0)) {
                moby_set_state(moby, 0x16, -1);
                if (moby->b[0x43] != 0x16) {
                    fe_func_003C3A10(moby, 0x16, 0, 5);
                }
            }
            bit = frame_counter_d & 1;
            if (bit == (((s32)moby >> 8) & 1)) {
                f32 d;
                f32 z;
                f32 f;
                f32 a;
                fe_func_003C2EC0(pvars->mp[0x2F8/4], 0, sp0);
                *(u128_t *)sp40 = *(u128_t *)sp30;
                vec_sub_ab(sp60, hero + 0xD0, sp40);
                z = sp60[2];
                d = fe_func_0038CED8_003D0910(sp60);
                a = moby->f[0xF8/4];
                a = fe_func_0038DAB8(a, fe_func_0038D098(pvars->f[0x630/4]));
                sp60[0] = fe_func_0038D098(a) * d;
                sp60[1] = fe_func_0038D0B0(a) * d;
                sp60[2] = z;
                *(u128_t *)sp50 = *(u128_t *)sp60;
                boss_beam_spawn(moby, sp40, sp50, pvars->b[0x45], 1);
                if ((frame_counter_d & 1) == bit) {
                    f32 d;
                    f32 z;
                    f32 a;
                    fe_func_003C2EC0(pvars->mp[0x2FC/4], 0, sp0);
                    *(u128_t *)sp40 = *(u128_t *)sp30;
                    vec_sub_ab(sp60, hero + 0xD0, sp40);
                    z = sp60[2];
                    d = fe_func_0038CED8_003D0910(sp60);
                    a = moby->f[0xF8/4];
                    a = fe_func_0038DB00(a, fe_func_0038D098(pvars->f[0x630/4]));
                    sp60[0] = fe_func_0038D098(a) * d;
                    sp60[1] = fe_func_0038D0B0(a) * d;
                    sp60[2] = z;
                    *(u128_t *)sp50 = *(u128_t *)sp60;
                    boss_beam_spawn(moby, sp40, sp50, pvars->b[0x45], 1);
                }
            }
            pvars->f[0x630/4] = pvars->f[0x630/4] + 0.035f;
            if (pvars->f[0x630/4] >= 6.0f) {
                pvars->f[0x630/4] = 0.0f;
            }
        }
        }
        break;
    case 22:
        if (moby_state_entered(moby) != 0) {
            pvars->i[0x5C4/4] = 0;
        }
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 0x11) {
                fe_func_003C3A10(moby, 0x11, 0, 8);
            }
            moby_set_state(moby, 0x17, -1);
            if (pvars->i[0x5CC/4] != 1) {
                if (moby->b[0x43] != 0xA) {
                    fe_func_003C3A10(moby, 0xA, 0, 6);
                }
                moby_set_state(moby, 0xD, -1);
            }
            if ((pvars->f[0x30/4] < 400.0f) && (pvars->i[0x610/4] == 0)) {
                if (moby->b[0x43] != 9) {
                    fe_func_003C3A10(moby, 9, 0, 7);
                }
                moby_set_state(moby, 0x19, -1);
            }
        }
        if ((anim_frame_reached(moby, 125.0f) != 0) && (moby->b[0x42] == 0x16)) {
            pvars->mp[0x2F8/4]->uh[0x34/2] |= 0x41;
            pvars->mp[0x2F8/4]->uh[0x34/2] &= 0xEFFF;
            pvars->mp[0x2F8/4]->i[0x98/4] = 0;
            moby_sounds_stop(pvars->mp[0x2F8/4], 1);
            pvars->mp[0x2FC/4]->uh[0x34/2] |= 0x41;
            pvars->mp[0x2FC/4]->uh[0x34/2] &= 0xEFFF;
            pvars->mp[0x2FC/4]->i[0x98/4] = 0;
            moby_sounds_stop(pvars->mp[0x2FC/4], 1);
        }
        break;
    case 23:
        {
        f32 f;
        if (moby_state_entered(moby) != 0) {
            pvars->f[0x2E8/4] = 0.0f;
            pvars->i[0x62C/4] = -1;
            pvars->i[0x2EC/4] = 0;
            pvars->i[0x5E0/4] = 0;
        }
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
        if (pvars->i[0x62C/4] == -1) {
            pvars->i[0x62C/4] = light_add_floats(moby->b + 0x10, pvars->f[0x2E8/4] * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            Light *l;
            fe_func_003C2F58(moby, 9, sp0);
            l = &final_boss_point_lights[pvars->i[0x62C/4]];
            l->u.pos = *(u128_t *)sp0;
            l->u.v.w = pvars->f[0x2E8/4] * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
        }
        if (fe_func_0038CAD0(pvars->b + 0x2EC) == 0) {
            f32 ang;
            s32 k;
            fe_func_0038CAD0(pvars->b + 0x2F0);
            draw_callback_add_003D0910(final_boss_draw_charge_flare, moby);
            fe_func_003C2F58(moby, 9, sp0);
            *(u128_t *)sp30 = 0;
            *(u128_t *)sp40 = *(u128_t *)sp0;
            sp30[0] = 0.3f;
            sp30[1] = -1.0f;
            sp30[3] = 1.0f;
            *(u128_t *)sp70 = moby->q[0xC0/16];
            *(u128_t *)sp80 = moby->q[0xD0/16];
            fe_func_0038D890(sp30, sp70, sp80, 0.34906584f);
            qzero(sp90);
            *(u128_t *)sp20 = *(u128_t *)sp30;
            fe_func_0038CE20(spA0, sp70, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = fe_func_0038DAB8(ang, fe_func_003824E0(0.0f, 0.62831855f));
                fe_func_0038CE20(sp50, sp20, fe_func_003824E0(0.24000001f, 0.32000002f));
                vec_add_ab(sp50, sp50, sp90);
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.3f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.3f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.3f);
                n = rand_range_signed(1.0f, 2.0f);
                p = particle_spawn_smoke(sp60, 0.0f, 1.0f, 1.01f, fe_func_003824E0(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector_003D0910, 0x7F000000, 0);
                if (p != 0) {
                    u8 *q;
                    p[3] = 0x44;
                    *(s16 *)(p + 0xA) = 0x32;
                    p[9] = 0x44;
                    q = p + 0x20;
                    *(f32 *)(q + 0x1C) = 4.0f;
                    *(s32 *)(q + 4) = 3;
                    q[0xA] = 0x30;
                    q[0xB] = p[0xA];
                }
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.6f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.6f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pvars->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pvars->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pvars->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                r = fe_func_003824E0(0.2f, 1.75f);
                vec_sub_ab(sp60, sp60, sp50);
                p = particle_spawn_ember(sp60, sp50, 5, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    fe_func_003C4840(sp10, sp70, ang);
                    fe_func_0038D850(sp20, sp30, sp10);
                }
            }
        }
        if (anim_frame_reached(moby, 127.0f) != 0) {
            if (pvars->i[0x62C/4] != -1) {
                light_remove(pvars->i[0x62C/4]);
            }
            pvars->i[0x62C/4] = -1;
            if (moby->b[0x43] != 2) {
                fe_func_003C3A10(moby, 2, 0, 0x15);
            }
            moby_set_state(moby, 0x18, -1);
        }
        f = moby_anim_frame_number(moby);
        if ((moby->b[0x42] != 0x11) || (f < 114.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            t = pvars->f[0x2E8/4] + 0.030000001f;
            e = t * 262500.0f;
            pvars->f[0x2E8/4] = t;
            fe_func_003C2F58(moby, 1, sp0);
            if (fe_func_00382468(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pvars->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                }
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(sp0, final_boss_zero_vector_003D0910, 0xC, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists[0x170/4][1];
                }
            }
            sp10[0] = sp0[0] + rand_range_signed(0.0f, 0.04f);
            sp10[1] = sp0[1] + rand_range_signed(0.0f, 0.04f);
            sp10[2] = sp0[2] + rand_range_signed(0.0f, 0.04f);
            if (fe_func_00382468(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pvars->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                }
                q = sp10;
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(q, final_boss_zero_vector_003D0910, 0xC, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (fe_func_00382468(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                fe_func_00382580(sp20, pvars->f[0x2E8/4] * 0.10000001f, pvars->f[0x2E8/4] * 0.14000002f);
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(sp0, sp20, 0xC, 0, n, 0x7F, 0x7F, fe_func_003824E0(0.8f, 1.25f) * 210000.0f * pvars->f[0x2E8/4], pvars->f[0x2E8/4] * 2100.0f, 0.00584f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(sp0, sp20, 0xC, 0, n, 0x30, 0x30, fe_func_003824E0(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->f[0x2E8/4], pvars->f[0x2E8/4] * 4200.0f, 0.00584f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 112.0f) || (moby->b[0x42] != 0x11)) {
            moby->f[0x48/4] = 0.5f;
        } else {
            moby->f[0x48/4] = 1.0f;
        }
        if (anim_frame_reached(moby, 114.0f) != 0) {
            s32 i; f32 rate = 0.20000002f;
            fe_func_003C2F58(moby, 1, sp0);
            for (i = 0; i < 1; i++) {
                f32 w;
                *(u128_t *)sp10 = *(u128_t *)(hero + 0xD0);
                if (fe_func_0038CF38(moby->b + 0x10, hero + 0x80) > 6.0f) {
                    vec_sub_ab(sp20, moby->b + 0x10, hero + 0x80);
                    fe_func_0038CF68_003D0910(sp20, sp20, 5.0f);
                    vec_add_ab(sp10, sp20, sp10);
                }
                w = fe_func_0038CF38(moby->b + 0x10, hero + 0x80) * 3.0f * 0.00040000002f;
                if (w < 0.014f) {
                    w = 0.014f;
                }
                vec_sub_ab(sp20, sp10, sp0);
                sp20[2] = 0.0f;
                fe_func_0038CF68_003D0910(sp20, sp20, rate);
                sp20[2] = ballistic_launch_vz(sp0, sp10, 0, rate, -w);
                fe_func_003A52A0(0x13, 0, moby);
                energy_ball_spawn(moby, sp20, sp0, w);
            }
        }
        }
        break;
    case 24:
        if (moby->uh[0x96/2] >= 9) {
            if (pvars->i[0x634/4] < 5) {
                pvars->i[0x634/4] = pvars->i[0x634/4] + 1;
                moby_set_state(moby, 0x17, -1);
                if (moby->b[0x43] != 0x11) {
                    fe_func_003C3A10(moby, 0x11, 0, 8);
                }
            } else {
                moby_set_state(moby, 0x21, -1);
                if (moby->b[0x43] != 3) {
                    fe_func_003C3A10(moby, 3, 0, 8);
                }
            }
        }
        break;
    case 33:
        if (moby->b[0x60] & 2) {
            pvars->i[0x634/4] = 0;
            if (moby->b[0x43] != 9) {
                fe_func_003C3A10(moby, 9, 0, 8);
            }
            moby_set_state(moby, 0x19, -1);
            if (pvars->i[0x5CC/4] != 4) {
                moby_set_state(moby, 7, -1);
            }
            if ((pvars->i[0x638/4] != 0) && (fe_func_00392B20(popup_queue, 0xBA) != 0)) {
                moby->i[0x98/4] = 0;
                moby->uh[0x34/2] = (moby->uh[0x34/2] | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
                moby_set_state(moby, 2, 7);
                fe_func_00392C78(popup_queue);
            }
        }
        break;
    case 17:
        {
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, final_boss_walk_accel_state17 * 0.00040000002f, final_boss_walk_speed_state17 * 0.020000001f, 0.010053097f, 0.25132743f);
            do {
                f32 a = fe_func_00382538();
                f32 r = fe_func_003824E0(13.0f, 15.0f);
                qzero(sp0);
                sp0[0] = fe_func_0038D098(a) * r;
                sp0[1] = fe_func_0038D0B0(a) * r;
                vec_add_ab(pvars->b + 0x5F0, moby->b + 0x10, sp0);
                if (pvars->i[0x5E8/4] != -1) {
                    vec_add_ba(pvars->b + 0x5F0, &((Spot *)((u8 *)cuboid_table + (pvars->i[0x5E8/4] << 7)))->pos, sp0);
                }
            } while (!(fe_func_0038CF38(moby->b + 0x10, pvars->b + 0x5F0) > 8.0f));
        }
        walker_step_with_params(moby, pvars->b + 0x5F0, fe_func_0038D160(pvars->f[0x5F0/4] - moby->f[0x10/4], pvars->f[0x5F4/4] - moby->f[0x14/4]), -1.0f, -1.0f, -1.0f, 0x14);
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
        if (fe_func_0038CF38(moby->b + 0x10, pvars->b + 0x5F0) < 0.75f) {
            if (moby->b[0x43] != 0xC) {
                fe_func_003C3A10(moby, 0xC, 0, 5);
            }
            moby_set_state(moby, 0x10, -1);
        }
        if ((pvars->f[0x30/4] < 400.0f) && (pvars->i[0x610/4] == 0)) {
            if (moby->b[0x43] != 0xD) {
                fe_func_003C3A10(moby, 0xD, 0, 8);
            }
            moby_set_state(moby, 0x12, -1);
        }
        }
        break;
    case 27:
        if (moby_state_entered(moby) != 0) {
            if (final_boss_game_camera_003D0910.x144 == moby) {
                final_boss_game_camera_003D0910.x144 = 0;
            }
            pvars->i[0x638/4] = 0;
            pvars->i[0xA8/4] |= 5;
            walker_set_params(moby, final_boss_walk_accel_state17 * 0.00040000002f, final_boss_walk_speed_state17 * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        pvars->h[0x36/2] = 8;
        draw_callback2_add_003D0910(final_boss_draw_shield, moby);
        draw_callback2_add_003D0910(final_boss_draw_orbit_trails, moby);
        draw_callback2_add_003D0910(final_boss_draw_rings, moby);
        if (walker_follow_path_by_index(moby, pvars->i[0x63C/4]) != 0) {
            pvars->q[0x5B0/16] = moby->q[0x10/16];
            moby_set_state(moby, 0x1C, -1);
        }
        break;
    case 28:
        {
        pvars->h[0x36/2] = 8;
        draw_callback2_add_003D0910(final_boss_draw_shield, moby);
        draw_callback2_add_003D0910(final_boss_draw_orbit_trails, moby);
        draw_callback2_add_003D0910(final_boss_draw_rings, moby);
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0xD0/4] - moby->f[0x10/4], ((Hero *)hero)->f[0xD4/4] - moby->f[0x14/4]));
        if ((fe_func_0038CF38(moby->b + 0x10, hero + 0x80) < 20.0f) || ((pvars->i[0x640/4] != -1) && (fe_func_00382380(hero + 0x80, pvars->i[0x674/4], 0) != 0))) {
            if (pvars->i[0x640/4] != -1) {
                pvars->i[0x63C/4] = pvars->i[0x640/4];
                pvars->i[0x640/4] = -1;
                moby_set_state(moby, 0x1B, -1);
            } else {
                moby_set_triggered(&moby_array[pvars->i[0x660/4]], 1);
                if (final_boss_game_camera_003D0910.x144 == 0) {
                    final_boss_game_camera_003D0910.x144 = moby;
                    final_boss_game_camera_003D0910.x148 = 0;
                }
                if (moby->b[0x43] != 0xD) {
                    fe_func_003C3A10(moby, 0xD, 0, 5);
                }
                moby_set_state(moby, 0x12, -1);
            }
        } else if ((moby->uh[0x96/2] >= 0xE2) && (fe_func_0038CF38(moby->b + 0x10, hero + 0x80) < 60.0f)) {
            moby_set_state(moby, 0x1D, -1);
            if (moby->b[0x43] != 0xC) {
                fe_func_003C3A10(moby, 0xC, 0, 5);
            }
        }
        }
        break;
    case 29:
        {
        f32 f;
        pvars->h[0x36/2] = 8;
        draw_callback2_add_003D0910(final_boss_draw_shield, moby);
        draw_callback2_add_003D0910(final_boss_draw_orbit_trails, moby);
        draw_callback2_add_003D0910(final_boss_draw_rings, moby);
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
        if (moby_state_entered(moby) != 0) {
            pvars->f[0x2E8/4] = 0.0f;
            pvars->i[0x2EC/4] = 0;
            fe_func_00382468(2);
            pvars->i[0x5E0/4] = 0;
            if (pvars->i[0x640/4] == -1) {
                pvars->i[0x5E0/4] = 1;
            }
            pvars->i[0x62C/4] = -1;
        }
        if (pvars->i[0x62C/4] == -1) {
            if (moby_anim_frame_number(moby) < 163.0f) {
                pvars->i[0x62C/4] = light_add_floats(moby->b + 0x10, pvars->f[0x2E8/4] * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
            }
        } else {
            Light *l;
            fe_func_003C2F58(moby, 3, sp0);
            l = &final_boss_point_lights[pvars->i[0x62C/4]];
            l->u.pos = *(u128_t *)sp0;
            l->u.v.w = pvars->f[0x2E8/4] * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
            if (pvars->i[0x5E0/4] == 1) {
                l->r = 0.8f;
                l->g = 0.0f;
                l->b = 0.0f;
                l->on = 0;
            }
        }
        if ((pvars->f[0x30/4] < 400.0f) && (pvars->i[0x610/4] == 0)) {
            if (moby->b[0x43] != 0xD) {
                fe_func_003C3A10(moby, 0xD, 0, 8);
            }
            moby_set_state(moby, 0x12, -1);
        }
        if (fe_func_0038CAD0(pvars->b + 0x2EC) == 0) {
            f32 ang;
            s32 k;
            fe_func_0038CAD0(pvars->b + 0x2F0);
            draw_callback_add_003D0910(final_boss_draw_charge_flare, moby);
            fe_func_003C2F58(moby, 3, sp0);
            *(u128_t *)sp30 = 0;
            *(u128_t *)sp40 = *(u128_t *)sp0;
            sp30[0] = 0.3f;
            sp30[1] = -1.0f;
            sp30[3] = 1.0f;
            *(u128_t *)sp70 = moby->q[0xC0/16];
            *(u128_t *)sp80 = moby->q[0xD0/16];
            fe_func_0038D890(sp30, sp70, sp80, 0.34906584f);
            qzero(sp90);
            *(u128_t *)sp20 = *(u128_t *)sp30;
            fe_func_0038CE20(spA0, sp70, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = fe_func_0038DAB8(ang, fe_func_003824E0(0.0f, 0.62831855f));
                fe_func_0038CE20(sp50, sp20, fe_func_003824E0(0.24000001f, 0.32000002f));
                vec_add_ab(sp50, sp50, sp90);
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.3f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.3f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.3f);
                n = rand_range_signed(1.0f, 2.0f);
                p = particle_spawn_smoke(sp60, 0.0f, 1.0f, 1.01f, fe_func_003824E0(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector_003D0910, 0x7F000000, 0);
                if (p != 0) {
                    u8 *q;
                    p[3] = 0x44;
                    *(s16 *)(p + 0xA) = 0x32;
                    p[9] = 0x44;
                    q = p + 0x20;
                    *(f32 *)(q + 0x1C) = 4.0f;
                    *(s32 *)(q + 4) = 3;
                    q[0xA] = 0x30;
                    q[0xB] = p[0xA];
                }
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.6f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.6f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pvars->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pvars->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pvars->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                r = fe_func_003824E0(0.2f, 1.75f);
                vec_sub_ab(sp60, sp60, sp50);
                p = particle_spawn_ember(sp60, sp50, 5, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    fe_func_003C4840(sp10, sp70, ang);
                    fe_func_0038D850(sp20, sp30, sp10);
                }
            }
        }
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 0xB) {
                fe_func_003C3A10(moby, 0xB, 0, 2);
            }
            moby_set_state(moby, 0x1C, -1);
        }
        f = moby_anim_frame_number(moby);
        if ((moby->b[0x42] != 0xC) || (f < 156.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            t = pvars->f[0x2E8/4] + 0.030000001f;
            e = t * 262500.0f;
            pvars->f[0x2E8/4] = t;
            fe_func_003C2F58(moby, 3, sp0);
            if (fe_func_00382468(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pvars->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pvars->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pvars->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(sp0, final_boss_zero_vector_003D0910, 0xC, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists[0x170/4][1];
                }
            }
            sp10[0] = sp0[0] + rand_range_signed(0.0f, 0.04f);
            sp10[1] = sp0[1] + rand_range_signed(0.0f, 0.04f);
            sp10[2] = sp0[2] + rand_range_signed(0.0f, 0.04f);
            if (fe_func_00382468(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pvars->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pvars->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pvars->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                q = sp10;
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember(q, final_boss_zero_vector_003D0910, 0xC, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (fe_func_00382468(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                fe_func_00382580(sp20, pvars->f[0x2E8/4] * 0.10000001f, pvars->f[0x2E8/4] * 0.14000002f);
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(sp0, sp20, 0xC, 0, n, 0x7F, 0x7F, fe_func_003824E0(0.8f, 1.25f) * 210000.0f * pvars->f[0x2E8/4], pvars->f[0x2E8/4] * 2100.0f, 0.00584f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite_003D0910(sp0, sp20, 0xC, 0, n, 0x30, 0x30, fe_func_003824E0(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->f[0x2E8/4], pvars->f[0x2E8/4] * 4200.0f, 0.00584f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 153.0f) || (moby->b[0x42] != 0xC)) {
            moby->f[0x48/4] = 0.5f;
        }
        if ((f > 153.0f) && (f < 156.0f) && (moby->b[0x42] == 0xC)) {
            moby->f[0x48/4] = 0.15f;
        }
        if ((f > 156.0f) && (f < 165.0f) && (moby->b[0x42] == 0xC)) {
            moby->f[0x48/4] = 3.0f;
        }
        if ((f > 165.0f) && (moby->b[0x42] == 0xC)) {
            moby->f[0x48/4] = 1.0f;
        }
        if (anim_frame_reached(moby, 165.0f) != 0) {
            Mo *o;
            s32 i;
            if (pvars->i[0x62C/4] != -1) {
                light_remove(pvars->i[0x62C/4]);
            }
            pvars->i[0x62C/4] = -1;
            if (pvars->i[0x5E0/4] == 0) {
                o = fe_func_003C24B0_003D0910(0x1AF1, 0xD90);
            } else if (pvars->i[0x5E0/4] == 1) {
                o = fe_func_003C24B0_003D0910(0x1CDA, 0xD50);
            } else if (pvars->i[0x5E0/4] == 2) {
                o = fe_func_003C24B0_003D0910(0x1CDB, 0xD50);
            } else {
                o = fe_func_003C24B0_003D0910(0x1AF1, 0xD90);
            }
            *(u128_t *)sp0 = moby->q[0x10/16];
            sp0[2] += 1.0f;
            shockwave_ring_spawn(moby, final_boss_zero_vector_003D0910, sp0);
            o->b[0x30] = 0xFF;
            o->uh[0x32/2] = 0xFF;
            o->b[0x31] = 1;
            o->mp[0xB8/4] = moby;
            o->q[0x10/16] = moby->q[0x10/16];
            o->q[0xF0/16] = moby->q[0xF0/16];
            o->d[0x38/8] = moby->d[0x38/8];
            o->f[0x18/4] += 1.5f;
            fe_func_0038CF68_003D0910(sp10, moby->b + 0xC0, 2.0f);
            vec_add_ba(o->b + 0x10, sp10, o->b + 0x10);
            pvars->i[0x2EC/4] = 0x15;
            pvars->i[0x2F0/4] = 5;
            final_boss_game_camera_003D0910.x40 = 0.1f;
            final_boss_game_camera_003D0910.x48 = 0x4B;
            final_boss_game_camera_003D0910.x20 = 0.2f;
            final_boss_game_camera_003D0910.x28 = 0x32;
            final_boss_game_camera_003D0910.x2C = 0;
            for (i = 0; i < 300; i++) {
                s32 n;
                s32 n2;
                s32 c;
                u8 *p;
                fe_func_003C2F58(moby, 3, sp20);
                fe_func_00382580(sp30, 0.6f, 0.70000005f);
                n = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite_003D0910(sp20, sp30, 0x32, 0, n, 0x7F, 0x7F, fe_func_003824E0(0.8f, 1.25f) * 210000.0f * pvars->f[0x2E8/4], pvars->f[0x2E8/4] * 2100.0f, 0.0f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            c = 0xFFFFFF;
                if (pvars->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pvars->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pvars->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                n2 = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite_003D0910(sp20, sp30, 0x32, c, n2, 0x30, 0x30, fe_func_003824E0(0.8f, 1.25f) * 210000.0f * 1.25f * pvars->f[0x2E8/4], pvars->f[0x2E8/4] * 4200.0f, 0.0f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists[0xD4/4][0];
                }
            }
        }
        }
        break;
    case 30:
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 9) {
                fe_func_003C3A10(moby, 9, 0, 7);
            }
            moby_set_state(moby, 7, -1);
        }
        break;
    case 31:
        if (moby->b[0x60] & 2) {
            if (moby->b[0x42] == 3) {
                if (moby->b[0x43] != 4) {
                    fe_func_003C3A10(moby, 4, 0, 7);
                }
            } else if (moby->b[0x42] == 4) {
                if (moby->b[0x43] != 3) {
                    fe_func_003C3A10(moby, 3, 0, 7);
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
        dst = pvars->b + 0x5B0;
        walker_step_facing_point(moby, dst);
        if (fe_func_0038CF38(moby->b + 0x10, dst) <= 0.75f) {
            if (moby->b[0x43] != 0xE) {
                fe_func_003C3A10(moby, 0xE, 0, 8);
            }
            moby_set_state(moby, 0x1A, -1);
        }
        }
        break;
    case 26:
        if (moby_state_entered(moby) != 0) {
            pvars->i[0x610/4] = 1;
        }
        walker_turn_towards(moby, fe_func_0038D160(((Hero *)hero)->f[0x80/4] - moby->f[0x10/4], ((Hero *)hero)->f[0x84/4] - moby->f[0x14/4]));
        if ((moby->b[0x60] & 2) && (moby->b[0x43] != 0xF)) {
            fe_func_003C3A10(moby, 0xF, 0, 1);
        }
        if ((anim_frame_reached(moby, 125.0f) != 0) && (moby->b[0x42] == 0xE)) {
            Spot *s;
            fe_func_003A52A0(0xE, 0, moby);
            s = &cuboid_table_d[pvars->i[0x71C/4]];
            pvars->mp[0x304/4] = fe_func_003C24B0_003D0910(0x1CAF, 0x130);
            moby_follow_parent(pvars->mp[0x304/4], moby);
            pvars->mp[0x304/4]->q[0x10/16] = s->pos;
            fe_func_003C3938(pvars->mp[0x304/4], 0, moby->b[0x40]);
        }
        if ((anim_frame_reached(moby, 115.0f) != 0) && (moby->b[0x42] == 0xE)) {
            Spot *s;
            fe_func_003A52A0(0xE, 0, moby);
            s = &cuboid_table_d[pvars->i[0x720/4]];
            pvars->mp[0x308/4] = fe_func_003C24B0_003D0910(0x1CAF, 0x130);
            moby_follow_parent(pvars->mp[0x308/4], moby);
            pvars->mp[0x308/4]->q[0x10/16] = s->pos;
            fe_func_003C3938(pvars->mp[0x308/4], 0, moby->b[0x40]);
        }
        if ((moby->b[0x42] == 0xF) && ((frame_counter_d & 0xF) == (((s32)moby >> 8) & 0xF))) {
            Spot *s; s32 r;
            fe_func_003A52A0(0xE, 0, moby);
            r = fe_func_00382468(0x10);
            s = &cuboid_table_d[*(s32 *)((u8 *)pvars + (r << 2) + 0x710)];
            pvars->mp[0x308/4] = fe_func_003C24B0_003D0910(0x1CAF, 0x130);
            moby_follow_parent(pvars->mp[0x308/4], moby);
            pvars->mp[0x308/4]->q[0x10/16] = s->pos;
            fe_func_003C3938(pvars->mp[0x308/4], 0, moby->b[0x40]);
        }
        if (moby->uh[0x96/2] >= 0x1F5) {
            if (fe_func_00382468(2) != 0) {
                if (moby->b[0x43] != 3) {
                    fe_func_003C3A10(moby, 3, 0, 6);
                }
            } else {
                if (moby->b[0x43] != 4) {
                    fe_func_003C3A10(moby, 4, 0, 6);
                }
            }
            moby_set_state(moby, 0x1E, -1);
        }
        break;
    }
    final_boss_tick_common(moby);
    if (pvars->mp[0x618/4] != 0) {
        pvars->mp[0x618/4]->i[0x98/4] = 0;
        fe_func_003C7C38(pvars->mp[0x618/4]);
    }
    if (pvars->mp[0x67C/4] != 0) {
        pvars->mp[0x67C/4]->i[0x98/4] = 0;
        fe_func_003C7C38(pvars->mp[0x67C/4]);
    }
}
/* localdecomp:end func_L20_003D0910 */
