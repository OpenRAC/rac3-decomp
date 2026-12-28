#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/daxx_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/particle.h"
#include "structs/stream.h"

#include "vu0.h"

/* localdecomp:start func_L05_003AE190 */
extern StreamState sound_stream_state_us;

extern s32 level_current_us;
extern u8 progress_flags_us[];
extern s16 music_primary_track[];
extern struct Moby *moby_array_base_daxx_us;
extern u8 *cuboids_us;
extern struct Hero hero_us;
extern u8 player_bolts_us[];
extern s32 hero_health_us[];
extern s32 hero_max_health_us[];
extern u8 D_L05_001D9B20[8];
extern u8 orbit_boss_fight_active_us;
extern u8 D_L05_001D66B0_003AE190;
extern u8 camera_position_l05_us[];
extern u8 *teleporting_shooter_glow_texture_us[];
extern vu0_v4 orbit_boss_arena_center_us __attribute__((section(".sdata")));
__asm__(".extern D_L05_001DE7F0, 4");

extern void orbit_boss_init(struct Moby *);
extern void orbit_boss_frame_update_us(struct Moby *);
extern void orbit_boss_move_us(struct Moby *);
extern void orbit_boss_snap_to_goal(struct Moby *);
extern void orbit_boss_pick_goal(struct Moby *);
extern u8 *moby_group_find_near_point(struct Moby *, void *);
extern void orbit_boss_beams_trace(struct Moby *);
extern s32 orbit_boss_joint_index(s32, s32);
extern void orbit_boss_pick_attack(struct Moby *);
extern u8 *lobbed_shot_spawn(struct Moby *, vu0_v4 *, vu0_v4 *, s32, s32, u8, f32);
extern void fire_bursts_near_moby(struct Moby *, f32, f32, f32, f32, s32, s32, s32);
extern void orbit_boss_warp_draw_us(u8 *);
extern void orbit_boss_beams_draw(u8 *);
extern void orbit_boss_death_glow_draw(u8 *);
extern void orbit_boss_death_flash_draw(u8 *);
extern s32 func_L01_0032FE90_003AE190(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void draw_callback_add(void *, void *);
extern s32 timer_tick_short_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 dist2_xy(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void moby_remove_us(void *);
extern void progress_flag_set(s32);
extern void moby_pose_chain_us();
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void moby_killed_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_jitter_us(void *, f32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 moby_state_entered(void *);
extern void music_restart_track_us(s32, s32, s32);
extern void music_request_track(s32, s32);
extern void stream_stop_all_us(void);
extern struct Particle *particle_spawn_on_moby(void *, void *, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern void checkpoint_save(u8 *, u8 *);
extern void class_sounds_stop(s32, void *);
extern void moby_sounds_stop(void *, s32);
extern s32 class_sound_play(s32, s32, void *, s32);


/* Update of a flying boss (class 0x1A13, probably Daxx's) that circles the arena: it starts the
   fight when the hero enters its cuboid, cycles between beam sweeps and volleys of lobbed shots,
   gains phases as its health drops, and on death explodes, sets its progress flag and saves a
   checkpoint. */
void orbit_boss_update_us(struct Moby *m)
{
    vu0_v4 v90;
    vu0_v4 mtx[4];
    vu0_v4 vE0;
    vu0_v4 vF0;
    s32 t;
    struct OrbitBossVars *v;
    struct Moby *o;
    s32 *p;
    s32 *q0;
    s32 *ids;
    s32 i;
    s32 j;
    f32 f;

    v = m->pvar;
    orbit_boss_init(m);
    orbit_boss_frame_update_us(m);
    if (progress_flags_us[m->mission + (level_current_us << 4)] & 0x80) {
        s32 *pp = (s32 *)v->unk_2A0;
        struct Moby *o2;
        if (music_primary_track[0] == v->track) {
            stream_stop_all_us();
            music_restart_track_us(0, 1, 0x400);
        }
        for (i = 0; i < 2; i++) {
            struct Moby *q = (u8 *)moby_array_base_daxx_us + (*pp++ << 8);
            q->collision = 0;
            q->mode_flags = (q->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(q, 1);
        }
        o2 = (u8 *)moby_array_base_daxx_us + (v->moby_index << 8);
        o2->mode_flags &= ~0x41;
        o2->mode_flags |= o2->pclass->mode_flags & 0x1000;
        o2->collision = o2->pclass->collision;
        moby_remove_us(m);
        return;
    }
    switch (m->state) {
    case 1:
        moby_set_state(m, 2, -1);
        break;
    case 2:
        ids = v->unk_2A0;
        p = ids;
        ids += v->unk_2C0;
        o = ((u8 *)moby_array_base_daxx_us + (*ids << 8));
        if (point_in_cuboid_us(&hero_us.pos, v->cuboid_index, 0) == 0) {
            break;
        }
        {
            struct Hero *g1 = &hero_us;
            if (g1->state_type == 0xE && o == g1->swing_target_moby) {
                return;
            }
        }
        m->rotation.z = fast_atan2_us(v->unk_260 - m->position.x, v->unk_264 - m->position.y);
        orbit_boss_fight_active_us = 1;
        orbit_boss_pick_goal(m);
        orbit_boss_snap_to_goal(m);
        orbit_boss_move_us(m);
        v->unk_2B9 = 2;
        q0 = p;
        for (j = 0; j < 2; j++) {
            o = moby_array_base_daxx_us;
            o = (struct Moby *)((u8 *)o + (*q0++ << 8));
            blast_pieces_spawn_us(o, D_L05_001D9B20, 0, 0.5f, 1.0f, 5.0f, 2.5f, 9.0f, 1.5f, 15.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x1010001);
            o->collision = 0;
            o->mode_flags = (o->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(o, 1);
        }
        stream_stop_all_us();
        music_restart_track_us(v->track, 1, 0x400);
        {
            struct PlayerBolt *h = player_bolts_us;
            struct Hero *g2 = &hero_us;
            g2->health = h->unk_08;
        }
        moby_set_state(m, 3, -1);
        break;
    case 3:
        if (moby_state_entered(m)) {
            class_sound_play(3, 4, m, 0x1A13);
            v->timer = 120;
        }
        if (timer_tick_short_us(&v->timer)) {
            hero_health_us[0] = hero_max_health_us[0];
            moby_set_state(m, 6, -1);
            m->mode_flags |= 0x4000;
            break;
        }
        draw_callback_add(orbit_boss_warp_draw_us, m);
        break;
    case 6:
        if (moby_state_entered(m)) {
            if (v->phase >= 2) {
                class_sound_play(3, 0, m, 0x1A13);
            }
            v->unk_2B9 = 1;
            v->timer = 120;
        }
        orbit_boss_move_us(m);
        if (v->phase < 2) {
            orbit_boss_pick_attack(m);
            break;
        }
        if (timer_tick_short_us(&v->timer)) {
            moby_set_state(m, 7, -1);
            break;
        }
        draw_callback_add(orbit_boss_warp_draw_us, m);
        break;
    case 7:
        if (moby_state_entered(m)) {
            v->timer = 0x14;
        }
        if (timer_tick_short_us(&v->timer)) {
            orbit_boss_pick_goal(m);
            orbit_boss_snap_to_goal(m);
            orbit_boss_move_us(m);
            v->unk_2B9 = 2;
            moby_set_state(m, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(m)) {
            class_sound_play(3, 0, m, 0x1A13);
            v->timer = 120;
        }
        orbit_boss_move_us(m);
        if (timer_tick_short_us(&v->timer)) {
            orbit_boss_pick_attack(m);
            break;
        }
        draw_callback_add(orbit_boss_warp_draw_us, m);
        break;
    case 9:
        if (moby_state_entered(m)) {
            v->target = 4.6f;
            v->radius2 = 22.0f;
            v->unk_2BB = 3;
            v->unk_2BE = 1;
            v->timer = 0x96;
            v->goal = 0;
        }
        orbit_boss_move_us(m);
        v->unk_248 = -DEG_TO_RAD(10.0f);
        v->unk_1C8 = DEG_TO_RAD(10.0f);
        if (timer_tick_short_us(&v->timer)) {
            moby_set_state(m, 10, -1);
        }
        break;
    case 10:
        if (moby_state_entered(m)) {
            v->timer = 0x8C;
            class_sound_play(2, 4, m, 0x1A13);
        }
        orbit_boss_move_us(m);
        v->unk_248 = DEG_TO_RAD(40.0f);
        v->unk_1C8 = -DEG_TO_RAD(40.0f);
        orbit_boss_beams_trace(m);
        draw_callback2_add(orbit_boss_beams_draw, m);
        if (timer_tick_short_us(&v->timer)) {
            if (v->phase >= 4) {
                moby_set_state(m, 11, -1);
            } else {
                v->unk_2BE = 0;
                orbit_boss_pick_goal(m);
                class_sounds_stop(2, m);
                moby_set_state(m, 6, -1);
            }
        }
        break;
    case 11:
        if (moby_state_entered(m)) {
            v->timer = 0x8C;
        }
        orbit_boss_move_us(m);
        v->unk_248 = -DEG_TO_RAD(10.0f);
        v->unk_1C8 = DEG_TO_RAD(10.0f);
        orbit_boss_beams_trace(m);
        draw_callback2_add(orbit_boss_beams_draw, m);
        if (timer_tick_short_us(&v->timer)) {
            v->unk_2BE = 0;
            orbit_boss_pick_goal(m);
            class_sounds_stop(2, m);
            moby_set_state(m, 6, -1);
        }
        break;
    case 12:
        if (moby_state_entered(m)) {
            v->state = rand_int_us(0, 1);
            switch (v->state) {
            case 0:
                v->goal_angle_27C = angle_sub_us(v->goal_angle_278, DEG_TO_RAD(50.0f));
                v->unk_2BB = 2;
                break;
            case 1:
                v->goal_angle_27C = angle_add_us(v->goal_angle_278, DEG_TO_RAD(50.0f));
                v->unk_2BB = 1;
                break;
            }
            v->target = 4.6f;
            v->radius2 = 22.0f;
            v->unk_2BE = 1;
            v->unk_2BF = 1;
            v->timer = 0xB4;
        }
        orbit_boss_move_us(m);
        if (timer_tick_short_us(&v->timer)) {
            switch (v->state) {
            case 0:
                v->goal_angle_27C = angle_add_us(v->goal_angle_278, DEG_TO_RAD(62.0f));
                break;
            case 1:
                v->goal_angle_27C = angle_sub_us(v->goal_angle_278, DEG_TO_RAD(62.0f));
                break;
            }
            moby_set_state(m, 0xD, -1);
        }
        break;
    case 13:
        if (moby_state_entered(m)) {
            v->timer = 0xF0;
            class_sound_play(2, 4, m, 0x1A13);
        }
        orbit_boss_move_us(m);
        orbit_boss_beams_trace(m);
        draw_callback2_add(orbit_boss_beams_draw, m);
        if (timer_tick_short_us(&v->timer)) {
            v->unk_2BE = 0;
            v->unk_2BF = 0;
            orbit_boss_pick_goal(m);
            class_sounds_stop(2, m);
            moby_set_state(m, 0xE, -1);
        }
        break;
    case 14:
        if (moby_state_entered(m)) {
            v->timer = 0x4B;
        }
        orbit_boss_move_us(m);
        if (timer_tick_short_us(&v->timer)) {
            moby_set_state(m, 6, -1);
        }
        break;
    case 15:
        if (moby_state_entered(m)) {
            v->unk_2BD = rand_int_us(4, 6);
            v->timer = 120;
            v->counter = 0;
        }
        t = orbit_boss_joint_index(v->state, 0);
        f = m->scale;
        f = f * 0.0009765625f;
        moby_pose_chain_us(m, 1, &t, mtx);
        vec_scale_us(&v90, &mtx[3], f);
        if (v->timer < 6) {
            struct Particle *r;
            vE0 = v90;
            f = 3 - v->timer / 2;
            f = f * 0.8f;
            f = f + 1.5f;
            f *= rand_range_us(0.9f, 1.1f);
            vec_jitter_us(&vE0, 0.3f);
            r = particle_spawn_on_moby(&vE0, m, 0x30204080, -1, 0, 10, f * 210000.0f, 0.0f, 0, -1, 0.92f, rand_below_us(2) ? 0xD0 : 0x30, 0);
            if (r != 0) {
                r->texture = *teleporting_shooter_glow_texture_us[0];
            }
        }
        orbit_boss_move_us(m);
        if (timer_tick_short_us(&v->timer)) {
            struct Moby *r;
            vec_rotate_by_matrix_us(&v90, &v90, m->matrix);
            vec_add_ab(&v90, &v90, &m->position);
            vE0 = v->target_point;
            if (dist2_xy(&vE0, &orbit_boss_arena_center_us) > 118.80999f) {
                vec_sub_ab(&vF0, &vE0, &orbit_boss_arena_center_us);
                vF0.z = 0.0f;
                vec_set_length_us(&vF0, &vF0, 10.9f);
                vec_add_ab(&vE0, &orbit_boss_arena_center_us, &vF0);
            }
            r = (struct Moby *)moby_group_find_near_point(m, &vE0);
            if (r != 0) {
                vE0.z = r->position.z + 0.2f;
            } else {
                vE0.z = 32.35f;
            }
            lobbed_shot_spawn(m, &v90, &vE0, (s32)r, 0x3C, 1, v->damage.damage);
            class_sound_play(1, 0, m, 0x1A13);
            if (v->counter >= v->unk_2BD) {
                moby_set_state(m, 0x10, -1);
            } else {
                (v->counter)++;
                v->timer = 0x1E;
                v->state ^= 1;
            }
        }
        break;
    case 16:
        if (moby_state_entered(m)) {
            v->timer = 0x3C;
        }
        orbit_boss_move_us(m);
        if (timer_tick_short_us(&v->timer)) {
            moby_set_state(m, 6, -1);
        }
        break;
    case 17:
        if (moby_state_entered(m)) {
            v->goal_angle_27C = 0.0f;
            v->timer = 0x87;
            class_sound_play(5, 0, m, 0x1A13);
        }
        if (v->timer % 6 == 0) {
            fire_bursts_near_moby(m, 2.0f, 3.0f, 1.5f, m->scale / m->pclass->scale, 5, 0xFF, 2);
            if (v->timer % 42 == 0) {
                struct CameraPositionBossRecord *e = camera_position_l05_us;
                e->unk_11A0 = 1.0f;
                e->unk_11A8 = 0x1E;
                e->unk_11AC = 0;
                class_sound_play(5, 0, m, 0x1A13);
            }
        }
        orbit_boss_move_us(m);
        m->position.z -= 0.5f;
        if (timer_tick_short_us(&v->timer)) {
            moby_set_state(m, 0x12, -1);
        }
        break;
    case 18:
        if (moby_state_entered(m)) {
            v->unk_29C = 0;
            v->timer = 0x1E;
            class_sound_play(5, 0, m, 0x1A13);
        }
        if (v->timer % 6 == 0) {
            fire_bursts_near_moby(m, 0.0f, 3.0f, 1.7f, m->scale / m->pclass->scale, 5, 0xFF, 2);
        }
        orbit_boss_move_us(m);
        m->position.z -= 0.25f;
        if (timer_tick_short_us(&v->timer)) {
            moby_set_state(m, 0x13, -1);
            break;
        }
        draw_callback2_add(orbit_boss_death_glow_draw, m);
        break;
    case 19:
        if (moby_state_entered(m)) {
            v->unk_29C = 0;
            v->timer = 0x50;
            v->angle = rand_angle_us();
            v->unk_2C1 = 1;
            class_sound_play(5, 0, m, 0x1A13);
        }
        if (v->timer % 6 == 0) {
            fire_bursts_near_moby(m, 0.0f, 5.0f, 2.0f, m->scale / m->pclass->scale, 5, 0xFF, 2);
        }
        if (timer_tick_short_us(&v->timer)) {
            moby_set_state(m, 0x15, -1);
            break;
        }
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(m, 1);
        draw_callback2_add(orbit_boss_death_flash_draw, m);
        if (v->unk_2C1 != 0) {
            crate_debris_spawn_us(m, 0x3FFF, &D_L05_001D66B0_003AE190, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            {
                struct CameraPositionBossRecord *e = camera_position_l05_us;
                e->unk_40 = 0.15f;
                e->unk_48 = 0x1E;
                e->unk_2C = 0;
            }
            vec_set_length_us(&mtx[0], &m->matrix[2], 1.0f);
            vec_add_ab(&v90, &m->position, &mtx[0]);
            func_L01_0032FE90_003AE190(&v90, 0, 0x19, 0, 0x28, 0x19, 0x23, 1, 1.5f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            v->unk_2C1 = 0;
        }
        break;
    case 21:
        music_request_track(0, v->argument);
        moby_killed_us(m, 0, 3);
        progress_flag_set(m->mission);
        {
#ifdef VERSION_ASIA
            /* The checkpoint is saved without a music track. */
            s16 track = sound_stream_state_us.channels[0].track;
            u8 *a;

            sound_stream_state_us.channels[0].track = 0;
            a = cuboids_us + (v->cuboid_index << 7);
            checkpoint_save(a + 0x30, a + 0x70);
            sound_stream_state_us.channels[0].track = track;
#else
            u8 *a = cuboids_us + (v->cuboid_index << 7);
            checkpoint_save(a + 0x30, a + 0x70);
#endif
        }
        orbit_boss_fight_active_us = 0;
        {
            struct Moby *b;
            ids = v->unk_2A0;
            b = (u8 *)moby_array_base_daxx_us + (ids[2] << 8);
            b->mode_flags &= ~0x41;
            b->mode_flags |= b->pclass->mode_flags & 0x1000;
            b->collision = b->pclass->collision;
        }
        class_sound_play(5, 0, m, 0x1A13);
        moby_remove_us(m);
        break;
    }
}
/* localdecomp:end func_L05_003AE190 */
