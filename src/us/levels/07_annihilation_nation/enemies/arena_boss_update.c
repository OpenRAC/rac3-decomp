#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_U_L07_003B5C58 */
#include "vu0.h"
extern u8 annihilation_camera_us[];
extern u8 *annihilation_moby_base_us;
extern s32 zero_vector_l07_us;
__asm__(".extern D_L07_001D66B0, 16");
extern void arena_boss_init_us(struct Moby *);
extern void arena_boss_take_damage_us(struct Moby *);
extern s32 walker_step_in_place(void *);
extern s32 timer_tick_short_us(void *);
extern void arena_boss_set_state_us(void *, s32);
extern void arena_boss_leap_to_cuboid_us(struct Moby *);
extern s32 moby_state_entered(void *);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);
extern f32 vec3_scale_in_place_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void arena_boss_flame_burst_us(struct Moby *);
extern void cone_wave_spawn_us(void *, void *, s32, f32);
extern void arena_boss_return_and_attack_us(struct Moby *);
extern f32 moby_anim_frame_number(void *);
extern void whip_request_hit(s32);
extern void func_U_L07_003A5CA8(s32, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void arena_boss_leap_around_target(struct Moby *);
extern void arena_boss_jets(void *);
extern void arena_boss_face_target(struct Moby *);
extern s32 walker_step_facing_point(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 func_00382468(s32);
extern void arena_boss_leap_near_target(struct Moby *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void enemy_group_kill(void *);
extern void arena_boss_run_travel_callback(int, void (*)(void));

/* Per-frame update of a large arena enemy with a three-phase health bar, probably a boss: runs
   setup and damage handling, then its state machine of attacks, leaps and death. */
void arena_boss_update_us(struct Moby *self) {
    struct ArenaBossVars *p;

    if (self->state == 0) arena_boss_init_us(self);
    arena_boss_take_damage_us(self);
    p = self->pvar;
    switch (self->state) {
    case 1:
        break;
    case 2:
        walker_step_in_place(self);
        if (timer_tick_short_us(p->unk_19E)) arena_boss_set_state_us(self, 3);
        break;
    case 3:
        p->unk_1AE = 1;
        arena_boss_leap_to_cuboid_us(self);
        break;
    case 5:
        if (moby_state_entered(self)) {
            self->mode_flags |= 0x5000;
            if (p->timer_29C == 0) {
                sound_stream_queue_add(16, (s32)self, 0, 120);
                p->timer_29C = 400;
            }
        }
        if (self->anim_flags & 2) arena_boss_set_state_us(self, 6);
        break;
    case 6:
        if (moby_state_entered(self)) p->counter = 0;
        walker_step_in_place(self);
        p->layer.target.z = angle_sub_us(vec3_scale_in_place_us(p->target_info.position.x - self->position.x,
                                                          p->target_info.position.y - self->position.y),
                                            self->rotation.z);
        if (self->prev_seq == 6 && anim_frame_reached_us(self, 20.5f)) {
            vu0_v4 pos;
            {
                struct AnnihilationCameraRecord *g = annihilation_camera_us;
                f32 a;
                p->counter++;
                g->unk_20 = 0.1f;
                g->unk_28 = 30;
                g->unk_2C = 0;
                g->unk_40 = 0.1f;
                g->unk_48 = 30;
                arena_boss_flame_burst_us(self);
                pos = self->position;
                a = angle_add_us(self->rotation.z, p->layer.rotation.z);
                cone_wave_spawn_us(self, &pos, p->damage.damage, a);
            }
        }
        if (self->anim_flags & 2) {
            if (p->unk_296 == 0) {
                if (p->counter >= 4) arena_boss_set_state_us(self, 7);
            } else if (p->counter >= 5) {
                arena_boss_return_and_attack_us(self);
            }
        }
        break;
    case 7:
        walker_step_in_place(self);
        if (self->anim_flags & 2) arena_boss_return_and_attack_us(self);
        break;
    case 8:
        if (self->prev_seq == 4) {
            f32 d = moby_anim_frame_number(self);
            if (d >= 30.0f && d <= 50.0f) whip_request_hit(p->effect_moby);
            if (anim_frame_reached_us(self, 20.0f)) func_U_L07_003A5CA8(p->effect_moby, 1, 10);
            if (anim_frame_reached_us(self, 45.0f)) {
                class_sound_play(10, 0, self, 0x1A1F);
                func_U_L07_003A5CA8(p->effect_moby, 2, 10);
            }
        }
        walker_step_in_place(self);
        if (self->anim_flags & 2) {
            func_U_L07_003A5CA8(p->effect_moby, 0, 10);
            arena_boss_leap_around_target(self);
        }
        break;
    case 9:
        if (self->prev_seq == 5) {
            f32 d = moby_anim_frame_number(self);
            if (d >= 30.0f && d <= 90.0f) whip_request_hit(p->effect_moby);
            if (anim_frame_reached_us(self, 15.0f) || anim_frame_reached_us(self, 55.0f))
                func_U_L07_003A5CA8(p->effect_moby, 1, 10);
            if (anim_frame_reached_us(self, 45.0f) || anim_frame_reached_us(self, 80.0f)) {
                class_sound_play(10, 0, self, 0x1A1F);
                func_U_L07_003A5CA8(p->effect_moby, 2, 10);
            }
        }
        walker_step_in_place(self);
        if (self->anim_flags & 2) {
            func_U_L07_003A5CA8(p->effect_moby, 0, 10);
            arena_boss_leap_around_target(self);
        }
        break;
    case 10:
        if (moby_state_entered(self)) {
            struct ClassU_l07_003b5c58Record *q = &p->walker.radius;
            q->unk_38 |= 0x415;
            q->unk_20 = 0.05f;
            q->unk_28 = 0.33333334f;
            q->unk_24 = 0.05f;
        }
        if (self->prev_seq == 1 && moby_anim_frame_number(self) > 5.0f) {
            arena_boss_jets(self);
            arena_boss_face_target(self);
            walker_step_facing_point(self, &p->point);
        } else {
            walker_step_in_place(self);
        }
        if (self->anim_flags & 2) arena_boss_set_state_us(self, 11);
        break;
    case 11: {
        vu0_v4 v;
        vu0_v4 *pv;
        f32 t;
        if (moby_state_entered(self)) p->distance = vec_distance_xy_us(&self->position, &p->point);
        arena_boss_jets(self);
        arena_boss_run_travel_callback((s32)self, p->unk_290);
        arena_boss_face_target(self);
        pv = &v;
        *pv = p->point;
        t = vec_distance_xy_us(&self->position, pv);
        v.z += t * 20.0f / p->distance + 2.0f;
        if (walker_step_facing_point(self, pv) & 0x80) arena_boss_set_state_us(self, 12);
        break;
    }
    case 12:
        arena_boss_run_travel_callback((s32)self, p->unk_290);
        if (self->prev_seq != 3 || moby_anim_frame_number(self) <= 3.0f) {
            arena_boss_jets(self);
            arena_boss_face_target(self);
            walker_step_facing_point(self, &p->point);
        } else {
            if (moby_state_entered(self)) {
                if (p->next_state != 14) {
                    struct AnnihilationCameraRecord *g = annihilation_camera_us;
                    g->unk_2C = 0;
                    g->unk_20 = 0.05f;
                    g->unk_28 = 15;
                    g->unk_48 = 15;
                    g->unk_40 = 0.05f;
                }
                arena_boss_flame_burst_us(self);
            }
            p->walker.flags &= ~0x415;
            walker_step_in_place(self);
        }
        if (self->anim_flags & 2) {
            if (p->unk_296 == 0 && (p->unk_29B & 1)) {
                sound_stream_queue_add(9, (s32)self, 0, 120);
                p->unk_29B |= 1;
            }
            arena_boss_set_state_us(self, p->next_state);
        }
        break;
    case 13:
        if (moby_state_entered(self)) {
            p->walker.flags &= ~0x415;
            self->mode_flags &= ~0x5000;
            if (p->walker.velocity.z > 0.0f) p->walker.velocity.z = 0.0f;
            if (p->unk_296 == 1) sound_stream_queue_add(3, (s32)(annihilation_moby_base_us + (p->moby_index << 8)), 0, 120);
        }
        walker_step_in_place(self);
        if (self->anim_flags & 2) arena_boss_leap_to_cuboid_us(self);
        break;
    case 14:
        if (moby_state_entered(self)) p->timer_294 = func_00382468(120) + 240;
        walker_step_in_place(self);
        timer_tick_short_us(&p->timer_294);
        if (self->class_byte == 3) {
            arena_boss_leap_near_target(self);
        } else if (p->timer_294 == 0) {
            if (self->class_byte == 2) {
                arena_boss_set_state_us(self, 15);
                self->class_byte = 0;
            } else if (self->class_byte == 1) {
                arena_boss_set_state_us(self, 16);
                self->class_byte = 0;
            }
        }
        break;
    case 15:
    case 16:
        walker_step_in_place(self);
        if (self->anim_flags & 2) arena_boss_set_state_us(self, 14);
        break;
    case 17:
        walker_step_in_place(self);
        if (self->anim_flags & 2) {
            ArenaBossDamageBlock saved = *(ArenaBossDamageBlock *)&p->pulse;
            moby_set_colour(self, saved.b[4], saved.b[5], saved.b[6]);
            sound_stream_queue_add(7, (s32)(annihilation_moby_base_us + (p->moby_index << 8)), 0, 120);
            crate_debris_spawn_us(self, 0x3FFF, &zero_vector_l07_us, 3.0f, 6.0f, 10.0f, 16.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                              255, 180, 0, 0, 35, 0, 3);
            enemy_group_kill(self);
        }
        break;
    }
}
/* localdecomp:end func_U_L07_003B5C58 */
