#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "vu0.h"

/* declared by functions of L05_003AFC08.c, which this file was cut from */
extern void rand_direction(void *, f32, f32);

typedef struct { u8 pad[0x2A0]; s32 ids[3]; } OrbitBossChildIds;

/* localdecomp:start func_L05_003AFF38 */
extern s32 sphere_frustum_classify(void *, f32);
extern void explosion_l05_burst_spawn(f32, u8 *, s32, u8 *, s32);
extern void rand_direction(void *, f32, f32);

/* When the spot is in view, sets off two fire bursts around a random point near the moby. */
void fire_bursts_near_moby(u8 *moby, f32 lift, f32 spread, f32 jitter, f32 scale, s32 count, s32 flame_size, s32 blast_odds) {
    vu0_v4 sphere;
    vu0_v4 center;
    vu0_v4 point;
    f32 view_range;
    s32 i;

    flame_size = (flame_size == 0x1FF) ? 0xFF : flame_size;
    *(vu0_q *)&sphere = *(vu0_q *)(moby + 0x10);
    sphere.w = scale + scale;
    view_range = 128.0f;
    if (flame_size > 128) {
        view_range = flame_size;
    }
    if (sphere_frustum_classify(&sphere, view_range) < 0) {
        return;
    }
    rand_direction(&center, spread * 0.8f, spread * 1.2f);
    center.z += lift;
    vec_add_ba(&center, &center, moby + 0x10);
    for (i = 0; i < 2; i++) {
        rand_direction(&point, jitter * 0.75f, jitter * 1.25f);
        vec_add_ab(&point, &center, &point);
        explosion_l05_burst_spawn(scale * 0.75f, (u8 *)&point, count, (u8 *)flame_size, blast_odds);
    }
}
/* localdecomp:end func_L05_003AFF38 */

/* localdecomp:start func_L05_003B00A8 */
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern s32 level_current;
extern u8 progress_flags[];
extern s16 music_primary_track[];
extern u8 *moby_array;
extern u8 *cuboids;
extern u8 hero_position[];
extern u8 hero[];
extern u8 player_bolts[];
extern s32 hero_health[];
extern s32 hero_max_health[];
extern u8 world_up_vector[8];
extern u8 orbit_boss_fight_active;
extern u8 zero_vector_phoenix_attack;
extern u8 camera_position[];
extern u8 *daxx_particle_textures[];
extern vu0_v4 orbit_boss_arena_center __attribute__((section(".sdata")));
__asm__(".extern D_L05_001DE7B0, 4");

extern void orbit_boss_init(u8 *);
extern void orbit_boss_frame_update(u8 *);
extern void orbit_boss_move(u8 *);
extern void orbit_boss_snap_to_goal(u8 *);
extern void orbit_boss_pick_goal(u8 *);
extern u8 *moby_group_find_near_point(u8 *, void *);
extern void orbit_boss_beams_trace(u8 *);
extern s32 orbit_boss_joint_index(s32, s32);
extern void orbit_boss_pick_attack(u8 *);
extern u8 *lobbed_shot_spawn(u8 *, vu0_v4 *, vu0_v4 *, s32, s32, u8, f32);
extern void fire_bursts_near_moby(u8 *, f32, f32, f32, f32, s32, s32, s32);
extern void orbit_boss_warp_draw(u8 *);
extern void orbit_boss_beams_draw(u8 *);
extern void orbit_boss_death_glow_draw(u8 *);
extern void orbit_boss_death_flash_draw(u8 *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void draw_callback_add(void *, void *);
extern s32 timer_tick_short(void *);
extern void vec_scale(void *, void *, f32);
extern f32 dist2_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void moby_remove(void *);
extern void progress_flag_set(s32);
extern void moby_pose_chain();
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void moby_killed(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_jitter(void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 moby_state_entered(void *);
extern void music_restart_track(s32, s32, s32);
extern void music_request_track(s32, s32);
extern void stream_stop_all(void);
extern u8 *particle_spawn_on_moby(void *, void *, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern void checkpoint_save(u8 *, u8 *);
extern void class_sounds_stop(s32, void *);
extern void moby_sounds_stop(void *, s32);
extern s32 class_sound_play(s32, s32, void *, s32);


/* Update of a flying boss (class 0x1A13, probably Daxx's) that circles the arena: it starts the
   fight when the hero enters its cuboid, cycles between beam sweeps and volleys of lobbed shots,
   gains phases as its health drops, and on death explodes, sets its progress flag and saves a
   checkpoint. */
void orbit_boss_update(u8 *moby)
{
    vu0_v4 point;
    vu0_v4 joint_matrices[4];
    vu0_v4 target_point;
    vu0_v4 offset;
    s32 joint;
    u8 *pvars;
    u8 *child;
    s32 *child_ids_start;
    s32 *child_id_ptr;
    s32 *child_ids;
    s32 i;
    s32 j;
    f32 scale;

    pvars = PTR(moby, 0x68);
    orbit_boss_init(moby);
    orbit_boss_frame_update(moby);
    if (progress_flags[U8(moby, 0xB0) + (level_current << 4)] & 0x80) {
        s32 *first_id_ptr = (s32 *)(pvars + 0x2A0);
        u8 *last_child;
        if (music_primary_track[0] == S32(pvars, 0x2C8)) {
            stream_stop_all();
            music_restart_track(0, 1, 0x400);
        }
        for (i = 0; i < 2; i++) {
            u8 *q = moby_array + (*first_id_ptr++ << 8);
            S32(q, 0x98) = 0;
            U16(q, 0x34) = (U16(q, 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(q, 1);
        }
        last_child = moby_array + (S32(pvars, 0x2A8) << 8);
        U16(last_child, 0x34) &= ~0x41;
        U16(last_child, 0x34) |= U16(PTR(last_child, 0x24), 0x44) & 0x1000;
        S32(last_child, 0x98) = S32(PTR(last_child, 0x24), 0x10);
        moby_remove(moby);
        return;
    }
    switch (U8(moby, 0x20)) {
    case 1:
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        child_ids = ((OrbitBossChildIds *)pvars)->ids;
        child_ids_start = child_ids;
        child_ids += U8(pvars, 0x2C0);
        child = moby_array + (*child_ids << 8);
        if (point_in_cuboid(hero + 0x80, S32(pvars, 0x2C4), 0) == 0) {
            break;
        }
        {
            u8 *g1 = hero;
            if (S32(g1, 0x25CC) == 0xE && child == PTR(g1, 0xA54)) {
                return;
            }
        }
        F32(moby, 0xF8) = fast_atan2(F32(pvars, 0x260) - F32(moby, 0x10), F32(pvars, 0x264) - F32(moby, 0x14));
        orbit_boss_fight_active = 1;
        orbit_boss_pick_goal(moby);
        orbit_boss_snap_to_goal(moby);
        orbit_boss_move(moby);
        U8(pvars, 0x2B9) = 2;
        child_id_ptr = child_ids_start;
        for (j = 0; j < 2; j++) {
            child = moby_array;
            child += *child_id_ptr++ << 8;
            blast_pieces_spawn(child, world_up_vector, 0, 0.5f, 1.0f, 5.0f, 2.5f, 9.0f, 1.5f, 15.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x1010001);
            S32(child, 0x98) = 0;
            U16(child, 0x34) = (U16(child, 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(child, 1);
        }
        stream_stop_all();
        music_restart_track(S32(pvars, 0x2C8), 1, 0x400);
        {
            u8 *h = player_bolts;
            u8 *g2 = hero;
            S32(g2, 0x2850) = S32(h, 8);
        }
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (moby_state_entered(moby)) {
            class_sound_play(3, 4, moby, 0x1A13);
            S16(pvars, 0x2B4) = 100;
        }
        if (timer_tick_short(pvars + 0x2B4)) {
            hero_health[0] = hero_max_health[0];
            moby_set_state(moby, 6, -1);
            U16(moby, 0x34) |= 0x4000;
            break;
        }
        draw_callback_add(orbit_boss_warp_draw, moby);
        break;
    /* States 6 to 8 are the pauses between attacks. */
    case 6:
        if (moby_state_entered(moby)) {
            if (U8(pvars, 0x2B8) >= 2) {
                class_sound_play(3, 0, moby, 0x1A13);
            }
            U8(pvars, 0x2B9) = 1;
            S16(pvars, 0x2B4) = 100;
        }
        orbit_boss_move(moby);
        if (U8(pvars, 0x2B8) < 2) {
            orbit_boss_pick_attack(moby);
            break;
        }
        if (timer_tick_short(pvars + 0x2B4)) {
            moby_set_state(moby, 7, -1);
            break;
        }
        draw_callback_add(orbit_boss_warp_draw, moby);
        break;
    case 7:
        if (moby_state_entered(moby)) {
            S16(pvars, 0x2B4) = 0x11;
        }
        if (timer_tick_short(pvars + 0x2B4)) {
            orbit_boss_pick_goal(moby);
            orbit_boss_snap_to_goal(moby);
            orbit_boss_move(moby);
            U8(pvars, 0x2B9) = 2;
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            class_sound_play(3, 0, moby, 0x1A13);
            S16(pvars, 0x2B4) = 100;
        }
        orbit_boss_move(moby);
        if (timer_tick_short(pvars + 0x2B4)) {
            orbit_boss_pick_attack(moby);
            break;
        }
        draw_callback_add(orbit_boss_warp_draw, moby);
        break;
    /* States 9 to 14 are the beam attacks, 15 and 16 the lobbed shots. */
    case 9:
        if (moby_state_entered(moby)) {
            F32(pvars, 0x284) = 4.6f;
            F32(pvars, 0x290) = 22.0f;
            U8(pvars, 0x2BB) = 3;
            U8(pvars, 0x2BE) = 1;
            S16(pvars, 0x2B4) = 0x7D;
            S32(pvars, 0x270) = 0;
        }
        orbit_boss_move(moby);
        F32(pvars, 0x248) = -0.17453292f;
        F32(pvars, 0x1C8) = 0.17453292f;
        if (timer_tick_short(pvars + 0x2B4)) {
            moby_set_state(moby, 10, -1);
        }
        break;
    case 10:
        if (moby_state_entered(moby)) {
            S16(pvars, 0x2B4) = 0x75;
            class_sound_play(2, 4, moby, 0x1A13);
        }
        orbit_boss_move(moby);
        F32(pvars, 0x248) = 0.69813168f;
        F32(pvars, 0x1C8) = -0.69813168f;
        orbit_boss_beams_trace(moby);
        draw_callback2_add(orbit_boss_beams_draw, moby);
        if (timer_tick_short(pvars + 0x2B4)) {
            if (U8(pvars, 0x2B8) >= 4) {
                moby_set_state(moby, 11, -1);
            } else {
                U8(pvars, 0x2BE) = 0;
                orbit_boss_pick_goal(moby);
                class_sounds_stop(2, moby);
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    case 11:
        if (moby_state_entered(moby)) {
            S16(pvars, 0x2B4) = 0x75;
        }
        orbit_boss_move(moby);
        F32(pvars, 0x248) = -0.17453292f;
        F32(pvars, 0x1C8) = 0.17453292f;
        orbit_boss_beams_trace(moby);
        draw_callback2_add(orbit_boss_beams_draw, moby);
        if (timer_tick_short(pvars + 0x2B4)) {
            U8(pvars, 0x2BE) = 0;
            orbit_boss_pick_goal(moby);
            class_sounds_stop(2, moby);
            moby_set_state(moby, 6, -1);
        }
        break;
    case 12:
        if (moby_state_entered(moby)) {
            U8(pvars, 0x2BA) = rand_int(0, 1);
            switch (U8(pvars, 0x2BA)) {
            case 0:
                F32(pvars, 0x27C) = angle_sub(F32(pvars, 0x278), 0.87266463f);
                U8(pvars, 0x2BB) = 2;
                break;
            case 1:
                F32(pvars, 0x27C) = angle_add(F32(pvars, 0x278), 0.87266463f);
                U8(pvars, 0x2BB) = 1;
                break;
            }
            F32(pvars, 0x284) = 4.6f;
            F32(pvars, 0x290) = 22.0f;
            U8(pvars, 0x2BE) = 1;
            U8(pvars, 0x2BF) = 1;
            S16(pvars, 0x2B4) = 0x96;
        }
        orbit_boss_move(moby);
        if (timer_tick_short(pvars + 0x2B4)) {
            switch (U8(pvars, 0x2BA)) {
            case 0:
                F32(pvars, 0x27C) = angle_add(F32(pvars, 0x278), 1.0821041f);
                break;
            case 1:
                F32(pvars, 0x27C) = angle_sub(F32(pvars, 0x278), 1.0821041f);
                break;
            }
            moby_set_state(moby, 0xD, -1);
        }
        break;
    case 13:
        if (moby_state_entered(moby)) {
            S16(pvars, 0x2B4) = 200;
            class_sound_play(2, 4, moby, 0x1A13);
        }
        orbit_boss_move(moby);
        orbit_boss_beams_trace(moby);
        draw_callback2_add(orbit_boss_beams_draw, moby);
        if (timer_tick_short(pvars + 0x2B4)) {
            U8(pvars, 0x2BE) = 0;
            U8(pvars, 0x2BF) = 0;
            orbit_boss_pick_goal(moby);
            class_sounds_stop(2, moby);
            moby_set_state(moby, 0xE, -1);
        }
        break;
    case 14:
        if (moby_state_entered(moby)) {
            S16(pvars, 0x2B4) = 0x3E;
        }
        orbit_boss_move(moby);
        if (timer_tick_short(pvars + 0x2B4)) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 15:
        if (moby_state_entered(moby)) {
            U8(pvars, 0x2BD) = rand_int(4, 6);
            S16(pvars, 0x2B4) = 100;
            U8(pvars, 0x2BC) = 0;
        }
        joint = orbit_boss_joint_index(U8(pvars, 0x2BA), 0);
        scale = F32(moby, 0x2C);
        scale = scale * 0.0009765625f;
        moby_pose_chain(moby, 1, &joint, joint_matrices);
        vec_scale(&point, &joint_matrices[3], scale);
        if (S16(pvars, 0x2B4) < 6) {
            u8 *r;
            *(vu0_q *)&target_point = *(vu0_q *)&point;
            scale = 3 - S16(pvars, 0x2B4) / 2;
            scale = scale * 0.8f;
            scale = scale + 1.5f;
            scale *= rand_range(0.9f, 1.1f);
            vec_jitter(&target_point, 0.3f);
            r = particle_spawn_on_moby(&target_point, moby, 0x30204080, -1, 0, 10, scale * 210000.0f, 0.0f, 0, -1, 0.92f, rand_below(2) ? 0xD0 : 0x30, 0);
            if (r != 0) {
                r[2] = *daxx_particle_textures[0];
            }
        }
        orbit_boss_move(moby);
        if (timer_tick_short(pvars + 0x2B4)) {
            u8 *r;
            vec_rotate_by_matrix(&point, &point, moby + 0xC0);
            vec_add_ab(&point, &point, moby + 0x10);
            *(vu0_q *)&target_point = *(vu0_q *)(pvars + 0x140);
            if (dist2_xy(&target_point, &orbit_boss_arena_center) > 118.80999f) {
                vec_sub_ab(&offset, &target_point, &orbit_boss_arena_center);
                offset.z = 0.0f;
                vec_set_length(&offset, &offset, 10.9f);
                vec_add_ab(&target_point, &orbit_boss_arena_center, &offset);
            }
            r = moby_group_find_near_point(moby, &target_point);
            if (r != 0) {
                target_point.z = F32(r, 0x18) + 0.2f;
            } else {
                target_point.z = 32.35f;
            }
            lobbed_shot_spawn(moby, &point, &target_point, (s32)r, 0x3C, 1, U8(pvars, 0x44));
            class_sound_play(1, 0, moby, 0x1A13);
            if (U8(pvars, 0x2BC) >= U8(pvars, 0x2BD)) {
                moby_set_state(moby, 0x10, -1);
            } else {
                U8(pvars, 0x2BC)++;
                S16(pvars, 0x2B4) = 0x19;
                U8(pvars, 0x2BA) ^= 1;
            }
        }
        break;
    case 16:
        if (moby_state_entered(moby)) {
            S16(pvars, 0x2B4) = 0x32;
        }
        orbit_boss_move(moby);
        if (timer_tick_short(pvars + 0x2B4)) {
            moby_set_state(moby, 6, -1);
        }
        break;
    /* States 17 to 19 are the death sequence; 21 finishes the fight. */
    case 17:
        if (moby_state_entered(moby)) {
            F32(pvars, 0x27C) = 0.0f;
            S16(pvars, 0x2B4) = 0x70;
            class_sound_play(5, 0, moby, 0x1A13);
        }
        if (S16(pvars, 0x2B4) % 6 == 0) {
            fire_bursts_near_moby(moby, 2.0f, 3.0f, 1.5f, F32(moby, 0x2C) / F32(PTR(moby, 0x24), 0x24), 5, 0xFF, 2);
            if (S16(pvars, 0x2B4) % 42 == 0) {
                u8 *e = camera_position;
                F32(e, 0x11A0) = 1.0f;
                S32(e, 0x11A8) = 0x19;
                S32(e, 0x11AC) = 0;
                class_sound_play(5, 0, moby, 0x1A13);
            }
        }
        orbit_boss_move(moby);
        F32(moby, 0x18) -= 0.6f;
        if (timer_tick_short(pvars + 0x2B4)) {
            moby_set_state(moby, 0x12, -1);
        }
        break;
    case 18:
        if (moby_state_entered(moby)) {
            S32(pvars, 0x29C) = 0;
            S16(pvars, 0x2B4) = 0x19;
            class_sound_play(5, 0, moby, 0x1A13);
        }
        if (S16(pvars, 0x2B4) % 6 == 0) {
            fire_bursts_near_moby(moby, 0.0f, 3.0f, 1.7f, F32(moby, 0x2C) / F32(PTR(moby, 0x24), 0x24), 5, 0xFF, 2);
        }
        orbit_boss_move(moby);
        F32(moby, 0x18) -= 0.3f;
        if (timer_tick_short(pvars + 0x2B4)) {
            moby_set_state(moby, 0x13, -1);
            break;
        }
        draw_callback2_add(orbit_boss_death_glow_draw, moby);
        break;
    case 19:
        if (moby_state_entered(moby)) {
            S32(pvars, 0x29C) = 0;
            S16(pvars, 0x2B4) = 0x43;
            F32(pvars, 0x298) = rand_angle();
            U8(pvars, 0x2C1) = 1;
            class_sound_play(5, 0, moby, 0x1A13);
        }
        if (S16(pvars, 0x2B4) % 6 == 0) {
            fire_bursts_near_moby(moby, 0.0f, 5.0f, 2.0f, F32(moby, 0x2C) / F32(PTR(moby, 0x24), 0x24), 5, 0xFF, 2);
        }
        if (timer_tick_short(pvars + 0x2B4)) {
            moby_set_state(moby, 0x15, -1);
            break;
        }
        S32(moby, 0x98) = 0;
        U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
        draw_callback2_add(orbit_boss_death_flash_draw, moby);
        if (U8(pvars, 0x2C1) != 0) {
            func_L01_00451FE0(moby, 0x3FFF, &zero_vector_phoenix_attack, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            {
                u8 *e = camera_position;
                F32(e, 0x40) = 0.15f;
                S32(e, 0x48) = 0x19;
                S32(e, 0x2C) = 0;
            }
            vec_set_length(&joint_matrices[0], moby + 0xE0, 1.0f);
            vec_add_ab(&point, moby + 0x10, &joint_matrices[0]);
            explosion_spawn(&point, 0, 0x19, 0, 0x28, 0x19, 0x23, 1, 1.5f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            U8(pvars, 0x2C1) = 0;
        }
        break;
    case 21:
        music_request_track(0, S32(pvars, 0x2CC));
        moby_killed(moby, 0, 3);
        progress_flag_set(U8(moby, 0xB0));
        {
            u8 *a = cuboids + (S32(pvars, 0x2C4) << 7);
            checkpoint_save(a + 0x30, a + 0x70);
        }
        orbit_boss_fight_active = 0;
        {
            u8 *b;
            child_ids = ((OrbitBossChildIds *)pvars)->ids;
            b = moby_array + (child_ids[2] << 8);
            U16(b, 0x34) &= ~0x41;
            U16(b, 0x34) |= U16(PTR(b, 0x24), 0x44) & 0x1000;
            S32(b, 0x98) = S32(PTR(b, 0x24), 0x10);
        }
        class_sound_play(5, 0, moby, 0x1A13);
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L05_003B00A8 */
