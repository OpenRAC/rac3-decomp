#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"

/* localdecomp:start func_L09_003E8270 */
#include "vu0.h"

extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
extern s32 message_slot0_owner_tyhrranosis_us[];
extern u8 *moby_array_base_tyhrranosis_us;
extern f32 chunk_fade_tyhrranosis_us;
__asm__(".extern D_L09_001DF330, 8");
extern s32 lift_chunk2_hero_position_tyhrranosis_us[2];
__asm__(".extern D_L09_001DF340, 8");
extern s32 lift_chunk2_hero_angles_tyhrranosis_us[2];
__asm__(".extern D_L09_001DF350, 8");
extern s32 lift_chunk1_hero_position_tyhrranosis_us[2];
__asm__(".extern D_L09_001DF360, 8");
extern s32 lift_chunk1_hero_angles_tyhrranosis_us[2];
extern f32 lift_chunk2_boarding_yaw_tyhrranosis_us;
extern f32 lift_chunk1_boarding_yaw_tyhrranosis_us;
extern s32 loaded_chunk_tyhrranosis_us[];
extern void moby_set_state(void *, s32, s32);
extern void lift_l09_init(struct Moby *);
extern s32 moby_state_entered(void *);
extern void class_sounds_stop(s32, void *);
extern void moby_set_phase(void *, u8);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_move_to(void *, s32, f32);
extern s32 hero_move_to_status(void);
extern void camera_set_distance(s32, s32, f32, f32);
extern void hero_state_stop_or_run_us(void);
extern void hero_change_state_tyhrranosis_us(s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 timer_tick_short_us(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void level_chunk_load(s32, s32);
extern f32 cosine_ease_us(f32, f32, f32);
extern void moby_record_motion_us(void *, void *, void *, void *);

/* Update for a lift that moves 10 units with a cosine ease. At one end a message offers to use it
   and the triangle button walks the hero into place; rides change the loaded level chunk, with a
   fade (probably) driven by `chunk_fade_tyhrranosis`. */
void lift_l09_update_us(struct Moby *a0) {
    struct LiftL09Vars *v = a0->pvar;
    vu0_v4 d;
    struct Hero *h;

    lift_l09_init(a0);
    switch (a0->state) {
    case 1:
        if (moby_state_entered(a0)) {
            class_sounds_stop(0, a0);
            moby_set_phase(a0, 0);
        }
        {
        s32 x = a0->class_byte;
        s16 y = x;
        u8 b;
        if (x == 0 && hero_us.body_kind == 0 && hero_us.guise_timer == 0
            && hero_us.ground_moby == a0 && hero_us.ground_frames >= 2) {
            message_slot_show(0, 9, 0x11EA, 1, 0, 0, 0);
            if (message_slot0_owner_tyhrranosis_us[0] == 9 && (hero_pad_us->pressed & 0x10)) {
                moby_set_phase(moby_array_base_tyhrranosis_us + (v->moby_index << 8), 1);
                hero_move_to(&a0->position, 0, lift_chunk1_boarding_yaw_tyhrranosis_us);
                moby_set_phase(a0, 1);
            }
        } else if ((b = y) == 1) {
            if (hero_move_to_status() == 2) {
                camera_set_distance(0, 0, 2.5f, 0.003f);
                hero_state_stop_or_run_us();
                hero_change_state_tyhrranosis_us(0x74, 1);
                moby_set_state(a0, 2, -1);
            } else if (a0->class_byte == b) {
                if (hero_move_to_status()) {
                    camera_set_distance(0, 0, 2.5f, 0.003f);
                }
            }
        }
        }
        if (loaded_chunk_tyhrranosis_us[0] == 1) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(a0)) {
            v->timer = 180;
            v->unk_70 = 0.00555555569f;
            moby_play_sound_us(0, 4, a0);
        }
        if (timer_tick_short_us(&v->timer)) {
            if (loaded_chunk_tyhrranosis_us[0] != 1) {
                hero_teleport(lift_chunk1_hero_position_tyhrranosis_us, lift_chunk1_hero_angles_tyhrranosis_us, 0x74, 1);
                chunk_fade_tyhrranosis_us = 1.5f;
                level_chunk_load(1, 0);
            }
            moby_set_state(a0, 3, -1);
        } else {
            a0->position.z = cosine_ease_us(v->position_z + 10.0f, v->position_z,
                                                (f32)v->timer * v->unk_70);
            camera_set_distance(0, 0, 2.5f, 0.003f);
            if (v->timer < 60) {
                chunk_fade_tyhrranosis_us += 0.05f;
                if (chunk_fade_tyhrranosis_us >= 1.0f) {
                    chunk_fade_tyhrranosis_us = 1.0f;
                }
            }
        }
        break;
    case 3:
        if (moby_state_entered(a0)) {
            class_sounds_stop(0, a0);
            moby_set_phase(a0, 0);
        }
        h = &hero_us;
        if ((h->ground_moby == a0 && h->ground_frames >= 2)
            || loaded_chunk_tyhrranosis_us[0] == 2) {
            moby_set_state(a0, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a0)) {
            v->timer = 180;
            v->unk_70 = 0.00555555569f;
            moby_play_sound_us(0, 4, a0);
        }
        if (timer_tick_short_us(&v->timer)) {
            if (a0->class_byte == 1) {
                hero_change_state_tyhrranosis_us(0, 1);
            }
            moby_set_state(a0, 1, -1);
        } else {
            a0->position.z = cosine_ease_us(v->position_z, v->position_z + 10.0f,
                                                (f32)v->timer * v->unk_70);
            if (v->timer < 0xA0) {
                chunk_fade_tyhrranosis_us -= 0.05f;
                if (chunk_fade_tyhrranosis_us <= 0.0f) {
                    chunk_fade_tyhrranosis_us = 0.0f;
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(a0)) {
            class_sounds_stop(0, a0);
            moby_set_phase(a0, 0);
        }
        h = &hero_us;
        if ((h->ground_moby == a0 && h->ground_frames >= 2)
            || loaded_chunk_tyhrranosis_us[0] == 1) {
            moby_set_state(a0, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered(a0)) {
            v->timer = 180;
            v->unk_70 = 0.00555555569f;
            moby_play_sound_us(0, 4, a0);
        }
        if (timer_tick_short_us(&v->timer)) {
            if (a0->class_byte == 1) {
                hero_change_state_tyhrranosis_us(0, 1);
            }
            moby_set_state(a0, 7, -1);
        } else {
            a0->position.z = cosine_ease_us(v->position_z, v->position_z - 10.0f,
                                                (f32)v->timer * v->unk_70);
            if (v->timer < 0xA0) {
                chunk_fade_tyhrranosis_us -= 0.05f;
                if (chunk_fade_tyhrranosis_us <= 0.0f) {
                    chunk_fade_tyhrranosis_us = 0.0f;
                }
            }
        }
        break;
    case 7:
        if (moby_state_entered(a0)) {
            class_sounds_stop(0, a0);
            moby_set_phase(a0, 0);
        }
        {
        s32 x = a0->class_byte;
        s16 y = x;
        u8 b;
        if (x == 0 && hero_us.body_kind == 0 && hero_us.guise_timer == 0
            && hero_us.ground_moby == a0 && hero_us.ground_frames >= 2) {
            message_slot_show(0, 9, 0x11EB, 1, 0, 0, 0);
            if (message_slot0_owner_tyhrranosis_us[0] == 9 && (hero_pad_us->pressed & 0x10)) {
                moby_set_phase(moby_array_base_tyhrranosis_us + (v->moby_index << 8), 1);
                hero_move_to(&a0->position, 0, lift_chunk2_boarding_yaw_tyhrranosis_us);
                moby_set_phase(a0, 1);
            }
        } else if ((b = y) == 1) {
            if (hero_move_to_status() == 2) {
                camera_set_distance(0, 0, 2.5f, 0.003f);
                hero_state_stop_or_run_us();
                hero_change_state_tyhrranosis_us(0x74, 1);
                moby_set_state(a0, 8, -1);
            } else if (a0->class_byte == b) {
                if (hero_move_to_status()) {
                    camera_set_distance(0, 0, 2.5f, 0.003f);
                }
            }
        }
        }
        if (loaded_chunk_tyhrranosis_us[0] == 2) {
            moby_set_state(a0, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(a0)) {
            v->timer = 180;
            v->unk_70 = 0.00555555569f;
            moby_play_sound_us(0, 4, a0);
        }
        if (timer_tick_short_us(&v->timer)) {
            if (loaded_chunk_tyhrranosis_us[0] != 2 && loaded_chunk_tyhrranosis_us[0] != 0) {
                hero_teleport(lift_chunk2_hero_position_tyhrranosis_us, lift_chunk2_hero_angles_tyhrranosis_us, 0x74, 1);
                chunk_fade_tyhrranosis_us = 1.5f;
                level_chunk_load(2, 0);
            }
            moby_set_state(a0, 5, -1);
        } else {
            a0->position.z = cosine_ease_us(v->position_z - 10.0f, v->position_z,
                                                (f32)v->timer * v->unk_70);
            camera_set_distance(0, 0, 2.5f, 0.003f);
            if (v->timer < 60) {
                chunk_fade_tyhrranosis_us += 0.05f;
                if (chunk_fade_tyhrranosis_us >= 1.0f) {
                    chunk_fade_tyhrranosis_us = 1.0f;
                }
            }
        }
        break;
    }
    vec_sub_ba(&d, &a0->position, &v->position);
    moby_record_motion_us(v->unk_30, &d, &a0->rotation, &a0->rotation);
    v->position = a0->position;
}
/* localdecomp:end func_L09_003E8270 */
