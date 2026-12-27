#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "pvars/daxx.h"
#include "structs/daxx_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_audio_records.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/particle.h"

/* declared by functions of L05_003AFC08.c, which this file was cut from */
extern void rand_direction(void *, f32, f32);


/* localdecomp:start func_L05_003AFF38 */
extern s32 sphere_frustum_classify(void *, f32);
extern void explosion_l05_burst_spawn(f32, u8 *, s32, u8 *, s32);

/* When the spot is in view, sets off two fire bursts around a random point near the moby. */
void fire_bursts_near_moby(struct Moby *moby, f32 lift, f32 spread, f32 jitter, f32 scale, s32 count, s32 flame_size, s32 blast_odds) {
    vu0_v4 sphere;
    vu0_v4 center;
    vu0_v4 point;
    f32 view_range;
    s32 i;

    flame_size = (flame_size == 0x1FF) ? 0xFF : flame_size;
    sphere = moby->position;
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
    vec_add_ba(&center, &center, &moby->position);
    for (i = 0; i < 2; i++) {
        rand_direction(&point, jitter * 0.75f, jitter * 1.25f);
        vec_add_ab(&point, &center, &point);
        explosion_l05_burst_spawn(scale * 0.75f, (u8 *)&point, count, (u8 *)flame_size, blast_odds);
    }
}
/* localdecomp:end func_L05_003AFF38 */

/* localdecomp:start func_L05_003B00A8 */

extern s32 level_current;
extern u8 progress_flags[];
extern s16 music_primary_track[];
extern struct Moby *moby_array;
extern u8 *cuboids;
extern struct Hero hero;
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

extern void orbit_boss_init(struct Moby *);
extern void orbit_boss_frame_update(struct Moby *);
extern void orbit_boss_move(struct Moby *);
extern void orbit_boss_snap_to_goal(struct Moby *);
extern void orbit_boss_pick_goal(struct Moby *);
extern u8 *moby_group_find_near_point(struct Moby *, void *);
extern void orbit_boss_beams_trace(struct Moby *);
extern s32 orbit_boss_joint_index(s32, s32);
extern void orbit_boss_pick_attack(struct Moby *);
extern u8 *lobbed_shot_spawn(struct Moby *, vu0_v4 *, vu0_v4 *, s32, s32, u8, f32);
extern void fire_bursts_near_moby(struct Moby *, f32, f32, f32, f32, s32, s32, s32);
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
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 moby_state_entered(void *);
extern void music_restart_track(s32, s32, s32);
extern void music_request_track(s32, s32);
extern void stream_stop_all(void);
extern struct Particle *particle_spawn_on_moby(void *, void *, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern void checkpoint_save(u8 *, u8 *);
extern void class_sounds_stop(s32, void *);
extern void moby_sounds_stop(void *, s32);
extern s32 class_sound_play(s32, s32, void *, s32);


/* Update of a flying boss (class 0x1A13, probably Daxx's) that circles the arena: it starts the
   fight when the hero enters its cuboid, cycles between beam sweeps and volleys of lobbed shots,
   gains phases as its health drops, and on death explodes, sets its progress flag and saves a
   checkpoint. */
void orbit_boss_update(struct Moby *moby)
{
    vu0_v4 point;
    vu0_v4 joint_matrices[4];
    vu0_v4 target_point;
    vu0_v4 offset;
    s32 joint;
    struct OrbitBossVars *pvars;
    struct Moby *child;
    s32 *child_ids_start;
    s32 *child_id_ptr;
    s32 *child_ids;
    s32 i;
    s32 j;
    f32 scale;

    pvars = moby->pvar;
    orbit_boss_init(moby);
    orbit_boss_frame_update(moby);
    if (progress_flags[moby->mission + (level_current << 4)] & 0x80) {
        s32 *first_id_ptr = (s32 *)pvars->unk_2A0;
        struct Moby *last_child;
        if (music_primary_track[0] == pvars->track) {
            stream_stop_all();
            music_restart_track(0, 1, 0x400);
        }
        for (i = 0; i < 2; i++) {
            struct OrbitBossRecord *q = (u8 *)moby_array + (*first_id_ptr++ << 8);
            q->collision = 0;
            q->mode_flags = (q->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(q, 1);
        }
        last_child = (u8 *)moby_array + (pvars->moby_index << 8);
        last_child->mode_flags &= ~0x41;
        last_child->mode_flags |= last_child->pclass->mode_flags & 0x1000;
        last_child->collision = last_child->pclass->collision;
        moby_remove(moby);
        return;
    }
    switch (moby->state) {
    case 1:
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        child_ids = pvars->unk_2A0;
        child_ids_start = child_ids;
        child_ids += pvars->unk_2C0;
        child = ((u8 *)moby_array + (*child_ids << 8));
        if (point_in_cuboid(&hero.pos, pvars->cuboid_index, 0) == 0) {
            break;
        }
        {
            struct Hero *g1 = &hero;
            if (g1->state_type == 0xE && child == g1->swing_target_moby) {
                return;
            }
        }
        moby->rotation.z = fast_atan2(pvars->unk_260 - moby->position.x, pvars->unk_264 - moby->position.y);
        orbit_boss_fight_active = 1;
        orbit_boss_pick_goal(moby);
        orbit_boss_snap_to_goal(moby);
        orbit_boss_move(moby);
        pvars->unk_2B9 = 2;
        child_id_ptr = child_ids_start;
        for (j = 0; j < 2; j++) {
            child = moby_array;
            child = (struct Moby *)((u8 *)child + (*child_id_ptr++ << 8));
            blast_pieces_spawn(child, world_up_vector, 0, 0.5f, 1.0f, 5.0f, 2.5f, 9.0f, 1.5f, 15.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x1010001);
            child->collision = 0;
            child->mode_flags = (child->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(child, 1);
        }
        stream_stop_all();
        music_restart_track(pvars->track, 1, 0x400);
        {
            struct PlayerBolt *h = player_bolts;
            struct Hero *g2 = &hero;
            g2->health = h->unk_08;
        }
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (moby_state_entered(moby)) {
            class_sound_play(3, 4, moby, 0x1A13);
            pvars->timer = 100;
        }
        if (timer_tick_short(&pvars->timer)) {
            hero_health[0] = hero_max_health[0];
            moby_set_state(moby, 6, -1);
            moby->mode_flags |= 0x4000;
            break;
        }
        draw_callback_add(orbit_boss_warp_draw, moby);
        break;
    /* States 6 to 8 are the pauses between attacks. */
    case 6:
        if (moby_state_entered(moby)) {
            if (pvars->phase >= 2) {
                class_sound_play(3, 0, moby, 0x1A13);
            }
            pvars->unk_2B9 = 1;
            pvars->timer = 100;
        }
        orbit_boss_move(moby);
        if (pvars->phase < 2) {
            orbit_boss_pick_attack(moby);
            break;
        }
        if (timer_tick_short(&pvars->timer)) {
            moby_set_state(moby, 7, -1);
            break;
        }
        draw_callback_add(orbit_boss_warp_draw, moby);
        break;
    case 7:
        if (moby_state_entered(moby)) {
            pvars->timer = 0x11;
        }
        if (timer_tick_short(&pvars->timer)) {
            orbit_boss_pick_goal(moby);
            orbit_boss_snap_to_goal(moby);
            orbit_boss_move(moby);
            pvars->unk_2B9 = 2;
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            class_sound_play(3, 0, moby, 0x1A13);
            pvars->timer = 100;
        }
        orbit_boss_move(moby);
        if (timer_tick_short(&pvars->timer)) {
            orbit_boss_pick_attack(moby);
            break;
        }
        draw_callback_add(orbit_boss_warp_draw, moby);
        break;
    /* States 9 to 14 are the beam attacks, 15 and 16 the lobbed shots. */
    case 9:
        if (moby_state_entered(moby)) {
            pvars->target = 4.6f;
            pvars->radius2 = 22.0f;
            pvars->unk_2BB = 3;
            pvars->unk_2BE = 1;
            pvars->timer = 0x7D;
            pvars->goal = 0;
        }
        orbit_boss_move(moby);
        pvars->unk_248 = -0.17453292f;
        pvars->unk_1C8 = 0.17453292f;
        if (timer_tick_short(&pvars->timer)) {
            moby_set_state(moby, 10, -1);
        }
        break;
    case 10:
        if (moby_state_entered(moby)) {
            pvars->timer = 0x75;
            class_sound_play(2, 4, moby, 0x1A13);
        }
        orbit_boss_move(moby);
        pvars->unk_248 = 0.69813168f;
        pvars->unk_1C8 = -0.69813168f;
        orbit_boss_beams_trace(moby);
        draw_callback2_add(orbit_boss_beams_draw, moby);
        if (timer_tick_short(&pvars->timer)) {
            if (pvars->phase >= 4) {
                moby_set_state(moby, 11, -1);
            } else {
                pvars->unk_2BE = 0;
                orbit_boss_pick_goal(moby);
                class_sounds_stop(2, moby);
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    case 11:
        if (moby_state_entered(moby)) {
            pvars->timer = 0x75;
        }
        orbit_boss_move(moby);
        pvars->unk_248 = -0.17453292f;
        pvars->unk_1C8 = 0.17453292f;
        orbit_boss_beams_trace(moby);
        draw_callback2_add(orbit_boss_beams_draw, moby);
        if (timer_tick_short(&pvars->timer)) {
            pvars->unk_2BE = 0;
            orbit_boss_pick_goal(moby);
            class_sounds_stop(2, moby);
            moby_set_state(moby, 6, -1);
        }
        break;
    case 12:
        if (moby_state_entered(moby)) {
            pvars->state = rand_int(0, 1);
            switch (pvars->state) {
            case 0:
                pvars->goal_angle_27C = angle_sub(pvars->goal_angle_278, 0.87266463f);
                pvars->unk_2BB = 2;
                break;
            case 1:
                pvars->goal_angle_27C = angle_add(pvars->goal_angle_278, 0.87266463f);
                pvars->unk_2BB = 1;
                break;
            }
            pvars->target = 4.6f;
            pvars->radius2 = 22.0f;
            pvars->unk_2BE = 1;
            pvars->unk_2BF = 1;
            pvars->timer = 0x96;
        }
        orbit_boss_move(moby);
        if (timer_tick_short(&pvars->timer)) {
            switch (pvars->state) {
            case 0:
                pvars->goal_angle_27C = angle_add(pvars->goal_angle_278, 1.0821041f);
                break;
            case 1:
                pvars->goal_angle_27C = angle_sub(pvars->goal_angle_278, 1.0821041f);
                break;
            }
            moby_set_state(moby, 0xD, -1);
        }
        break;
    case 13:
        if (moby_state_entered(moby)) {
            pvars->timer = 200;
            class_sound_play(2, 4, moby, 0x1A13);
        }
        orbit_boss_move(moby);
        orbit_boss_beams_trace(moby);
        draw_callback2_add(orbit_boss_beams_draw, moby);
        if (timer_tick_short(&pvars->timer)) {
            pvars->unk_2BE = 0;
            pvars->unk_2BF = 0;
            orbit_boss_pick_goal(moby);
            class_sounds_stop(2, moby);
            moby_set_state(moby, 0xE, -1);
        }
        break;
    case 14:
        if (moby_state_entered(moby)) {
            pvars->timer = 0x3E;
        }
        orbit_boss_move(moby);
        if (timer_tick_short(&pvars->timer)) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 15:
        if (moby_state_entered(moby)) {
            pvars->unk_2BD = rand_int(4, 6);
            pvars->timer = 100;
            pvars->counter = 0;
        }
        joint = orbit_boss_joint_index(pvars->state, 0);
        scale = moby->scale;
        scale = scale * 0.0009765625f;
        moby_pose_chain(moby, 1, &joint, joint_matrices);
        vec_scale(&point, &joint_matrices[3], scale);
        if (pvars->timer < 6) {
            struct Particle *r;
            target_point = point;
            scale = 3 - pvars->timer / 2;
            scale = scale * 0.8f;
            scale = scale + 1.5f;
            scale *= rand_range(0.9f, 1.1f);
            vec_jitter(&target_point, 0.3f);
            r = particle_spawn_on_moby(&target_point, moby, 0x30204080, -1, 0, 10, scale * 210000.0f, 0.0f, 0, -1, 0.92f, rand_below(2) ? 0xD0 : 0x30, 0);
            if (r != 0) {
                r->texture = *daxx_particle_textures[0];
            }
        }
        orbit_boss_move(moby);
        if (timer_tick_short(&pvars->timer)) {
            struct Moby *r;
            vec_rotate_by_matrix(&point, &point, moby->matrix);
            vec_add_ab(&point, &point, &moby->position);
            target_point = pvars->target_point;
            if (dist2_xy(&target_point, &orbit_boss_arena_center) > 118.80999f) {
                vec_sub_ab(&offset, &target_point, &orbit_boss_arena_center);
                offset.z = 0.0f;
                vec_set_length(&offset, &offset, 10.9f);
                vec_add_ab(&target_point, &orbit_boss_arena_center, &offset);
            }
            r = (struct Moby *)moby_group_find_near_point(moby, &target_point);
            if (r != 0) {
                target_point.z = r->position.z + 0.2f;
            } else {
                target_point.z = 32.35f;
            }
            lobbed_shot_spawn(moby, &point, &target_point, (s32)r, 0x3C, 1, pvars->damage.damage);
            class_sound_play(1, 0, moby, 0x1A13);
            if (pvars->counter >= pvars->unk_2BD) {
                moby_set_state(moby, 0x10, -1);
            } else {
                (pvars->counter)++;
                pvars->timer = 0x19;
                pvars->state ^= 1;
            }
        }
        break;
    case 16:
        if (moby_state_entered(moby)) {
            pvars->timer = 0x32;
        }
        orbit_boss_move(moby);
        if (timer_tick_short(&pvars->timer)) {
            moby_set_state(moby, 6, -1);
        }
        break;
    /* States 17 to 19 are the death sequence; 21 finishes the fight. */
    case 17:
        if (moby_state_entered(moby)) {
            pvars->goal_angle_27C = 0.0f;
            pvars->timer = 0x70;
            class_sound_play(5, 0, moby, 0x1A13);
        }
        if (pvars->timer % 6 == 0) {
            fire_bursts_near_moby(moby, 2.0f, 3.0f, 1.5f, moby->scale / moby->pclass->scale, 5, 0xFF, 2);
            if (pvars->timer % 42 == 0) {
                struct CameraPositionBossRecord *e = camera_position;
                e->unk_11A0 = 1.0f;
                e->unk_11A8 = 0x19;
                e->unk_11AC = 0;
                class_sound_play(5, 0, moby, 0x1A13);
            }
        }
        orbit_boss_move(moby);
        moby->position.z -= 0.6f;
        if (timer_tick_short(&pvars->timer)) {
            moby_set_state(moby, 0x12, -1);
        }
        break;
    case 18:
        if (moby_state_entered(moby)) {
            pvars->unk_29C = 0;
            pvars->timer = 0x19;
            class_sound_play(5, 0, moby, 0x1A13);
        }
        if (pvars->timer % 6 == 0) {
            fire_bursts_near_moby(moby, 0.0f, 3.0f, 1.7f, moby->scale / moby->pclass->scale, 5, 0xFF, 2);
        }
        orbit_boss_move(moby);
        moby->position.z -= 0.3f;
        if (timer_tick_short(&pvars->timer)) {
            moby_set_state(moby, 0x13, -1);
            break;
        }
        draw_callback2_add(orbit_boss_death_glow_draw, moby);
        break;
    case 19:
        if (moby_state_entered(moby)) {
            pvars->unk_29C = 0;
            pvars->timer = 0x43;
            pvars->angle = rand_angle();
            pvars->unk_2C1 = 1;
            class_sound_play(5, 0, moby, 0x1A13);
        }
        if (pvars->timer % 6 == 0) {
            fire_bursts_near_moby(moby, 0.0f, 5.0f, 2.0f, moby->scale / moby->pclass->scale, 5, 0xFF, 2);
        }
        if (timer_tick_short(&pvars->timer)) {
            moby_set_state(moby, 0x15, -1);
            break;
        }
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
        draw_callback2_add(orbit_boss_death_flash_draw, moby);
        if (pvars->unk_2C1 != 0) {
            crate_debris_spawn(moby, 0x3FFF, &zero_vector_phoenix_attack, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            {
                struct CameraPositionBossRecord *e = camera_position;
                e->unk_40 = 0.15f;
                e->unk_48 = 0x19;
                e->unk_2C = 0;
            }
            vec_set_length(&joint_matrices[0], &moby->matrix[2], 1.0f);
            vec_add_ab(&point, &moby->position, &joint_matrices[0]);
            explosion_spawn(&point, 0, 0x19, 0, 0x28, 0x19, 0x23, 1, 1.5f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            pvars->unk_2C1 = 0;
        }
        break;
    case 21:
        music_request_track(0, pvars->argument);
        moby_killed(moby, 0, 3);
        progress_flag_set(moby->mission);
        {
            u8 *a = cuboids + (pvars->cuboid_index << 7);
            checkpoint_save(a + 0x30, a + 0x70);
        }
        orbit_boss_fight_active = 0;
        {
            struct Moby *b;
            child_ids = pvars->unk_2A0;
            b = (u8 *)moby_array + (child_ids[2] << 8);
            b->mode_flags &= ~0x41;
            b->mode_flags |= b->pclass->mode_flags & 0x1000;
            b->collision = b->pclass->collision;
        }
        class_sound_play(5, 0, moby, 0x1A13);
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L05_003B00A8 */
