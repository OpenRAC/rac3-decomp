#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/shared_audio.h"
#include "structs/tyhrranosis_records.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L09_003CA908 */
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern void hover_vehicle_dismount_hero_us(void *);
extern void hero_change_state_tyhrranosis_us(s32, s32);
extern s32 timer_tick_short_us(void *);
extern s32 timer_tick_us(void *);
extern void camera_flythrough_start(void *);
extern void moby_explosions_spawn(struct Moby *, s32, f32, f32, f32, f32, s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void crate_debris_spawn_us(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 challenge_mode_active(void);
extern void explosion_spawn_us(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void flag_vendor_item(void *);
extern void objective_report(void *, s32, s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern f32 fast_atan2_us(f32, f32);
extern float fast_cos_us(float);
extern float fast_sin_us(float);
extern void enemy_streak_shot_spawn_us(void *, void *, void *, f32, s32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern void class_sounds_stop(s32, void *);
extern s32 level_current_us, D_001D545C_sda;
extern u8 progress_flags_us[], zero_vector_tyhrranosis_us[8];
extern struct Hero hero_us;
extern struct CameraTransform camera_transform_tyhrranosis_us;
extern s16 D_001A4DBC[];
extern u8 annihilation_alt_scale_flag_us[];
extern f32 D_001DAA30_sda, challenge_damage_scale_by_level_us[];
extern u8 *moby_array_base_tyhrranosis_us;
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_001D545C_sda, 4");
__asm__(".extern D_001DAA30_sda, 4");
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_L09_001E2C00, 16");

/* Update of a large object that turns between random headings and fires shots until it is
   triggered, then plays a camera flythrough and blows up in stages, throwing debris. It stays
   hidden once its progress flag is set. */
void destructible_turret_update_us(struct Moby *m) {
    u8 pos[16] __attribute__((aligned(16)));
    u8 vel[16] __attribute__((aligned(16)));
    struct DestructibleTurretVars *p;
    s32 active;
    f32 t;
    if (!level_chunk_is_current_at(&m->position)) return;
    active = 1;
    p = m->pvar;
    switch (m->state) {
    case 0:
        m->update_dist = 255;
        if (!moby_state_entered(m)) {
            if (progress_flags_us[m->mission + (level_current_us << 4)] & 0x80) {
                m->mode_flags |= 0x41;
                moby_set_state(m, 6, -1);
            } else moby_set_state(m, 1, -1);
        } else p->rotation_z = m->rotation.z;
        return;
    case 2:
        if (moby_state_entered(m)) {
            p->timer_8 = 60;
            if (hero_us.vehicle_moby) hover_vehicle_dismount_hero_us(hero_us.vehicle_moby);
            hero_us.invulnerable_frames = 60;
            hero_change_state_tyhrranosis_us(116, 1);
        }
        if (timer_tick_short_us(&p->timer_8)) {
            camera_flythrough_start(p->record_index);
            moby_set_state(m, 3, -1);
        }
        break;
    case 3: {
        f32 y;
        s32 n;
        if (moby_state_entered(m)) {
            p->timer_8 = 120;
            D_001A4DBC[0] = 120;
        }
        if (p->timer_8 % 20 == 0) moby_explosions_spawn(m, 10, 7.0f, 2.0f, 4.0f, 1.0f, 128, 2);
        if (timer_tick_short_us(&p->timer_8)) {
            camera_transform_tyhrranosis_us.timer = 45;
            camera_transform_tyhrranosis_us.shake = 0.8f;
            camera_transform_tyhrranosis_us.timer_2C = 0;
            m->mode_flags |= 0x41;
            m->collision = 0;
            y = rand_range_us(10, 20);
            n = rand_int_us(90, 150);
            crate_debris_spawn_us(m, 0x1FFF, zero_vector_tyhrranosis_us, 2.0f, 3.0f, 5.0f, 7.0f, 255, 6.0f, y, n, 0, 0, 35, 1.0f, 1.0f, 0, 3);
            moby_spawn_at_moby(m, 0x1EF4, 0);
            moby_play_sound_us(0, 16, m);
            moby_play_sound_us(3, 16, m);
            p->timer_8 = 130;
            D_001A4DBC[0] = 180;
            m->class_byte = 0;
            *(vu0_q *)pos = *(vu0_q *)&m->position;
            ((struct LavaVars *)pos)->from.z += 7;
            if (challenge_mode_active()) {
                s32 index = D_001D545C_sda;
                if (index != 7 || !annihilation_alt_scale_flag_us[0]) t = challenge_damage_scale_by_level_us[index] * 30;
                else t = D_001DAA30_sda * 30;
            } else t = 30;
            explosion_spawn_us(pos, 8, 0, 30, 20, 20, 20, 15, 4, 0, t, 15, 0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            active = 0;
            moby_set_state(m, 4, -1);
        }
        break;
    }
    case 4:
        if (m->class_byte == 0) {
            if (p->timer_8 % 3 == 0) moby_explosions_spawn(m, 10, 10.0f, 4.0f, 4.0f, 1.0f, 128, 2);
            if (timer_tick_short_us(&p->timer_8)) {
                p->timer_8 = 50;
                m->class_byte = 1;
            }
        } else if (m->class_byte == 1) {
            if (timer_tick_short_us(&p->timer_8)) moby_set_state(m, 5, -1);
        }
        active = 0;
        break;
    case 5:
        D_001A4DBC[0] = 30;
        hero_change_state_tyhrranosis_us(0, 1);
        if (p->moby_index != -1) {
            flag_vendor_item(p->record_index);
            objective_report(moby_array_base_tyhrranosis_us + (p->moby_index << 8), p->checkpoint_cuboid, m->mission, p->save_offset);
        }
        active = 0;
        moby_set_state(m, 6, -1);
        break;
    case 6:
        m->mode_flags |= 2;
        active = 0;
        break;
    }
    if (active) {
        if (timer_tick_short_us(&p->timer_A)) {
            f32 x, z;
            p->timer_A = rand_int_us(45, 80);
            moby_point_position_us(m, 0, pos);
            x = fast_cos_us(fast_atan2_us(*(f32 *)pos - m->position.x, ((struct LavaVars *)pos)->from.y - m->position.y));
            x *= rand_range_us(62, 66) * NTSC_FRAME_TIME;
            *(f32 *)vel = x;
            z = fast_sin_us(fast_atan2_us(*(f32 *)pos - m->position.x, ((struct LavaVars *)pos)->from.y - m->position.y));
            z *= rand_range_us(62, 66) * NTSC_FRAME_TIME;
            ((struct DestructibleTurretVel *)vel)->unk_04 = z;
            ((struct DestructibleTurretVel *)vel)->unk_08 = 0;
            moby_play_sound_us(1, 0, m);
            enemy_streak_shot_spawn_us(m, vel, pos, 0, 0);
        }
        if (timer_tick_us(&p->timer_1C)) {
            p->timer_1C = (s32)(rand_int_us(5, 10) * 60.0f);
            p->goal = angle_add_us(p->rotation_z, rand_range_signed_us(10, 40) * DEG_TO_RAD(1.0f));
        }
        angle_approach(&m->rotation.z, p->rate, p->goal, 0.000277777785f, 0.000277777785f, 0.0833333358f, 0);
        if (angle_between_us(m->rotation.z, p->goal) > DEG_TO_RAD(2.0f)) {
            if (moby_substate_entered(m)) moby_play_sound_us(2, 4, m);
        } else {
            m->pending_flags &= 0xFD;
            class_sounds_stop(2, m);
        }
    } else class_sounds_stop(2, m);
}
/* localdecomp:end func_L09_003CA908 */
