#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"

/* localdecomp:start func_L09_003E9FD0 */
#include "vu0.h"

extern struct Hero hero;
extern struct Pad *hero_pad;
extern s32 message_slot0_owner[];
extern u8 *moby_array;
extern f32 chunk_fade_tyhrranosis;
__asm__(".extern D_L09_001DF2F0, 8");
extern s32 lift_chunk2_hero_position_tyhrranosis[2];
__asm__(".extern D_L09_001DF300, 8");
extern s32 lift_chunk2_hero_angles_tyhrranosis[2];
__asm__(".extern D_L09_001DF310, 8");
extern s32 lift_chunk1_hero_position_tyhrranosis[2];
__asm__(".extern D_L09_001DF320, 8");
extern s32 lift_chunk1_hero_angles_tyhrranosis[2];
extern f32 lift_chunk2_boarding_yaw_tyhrranosis;
extern f32 lift_chunk1_boarding_yaw_tyhrranosis;
extern s32 loaded_chunk_tyhrranosis[];
extern void moby_set_state(void *, s32, s32);
extern void lift_l09_init(struct Moby *);
extern s32 moby_state_entered(void *);
extern void class_sounds_stop(s32, void *);
extern void moby_set_phase(void *, u8);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_move_to(void *, s32, f32);
extern s32 hero_move_to_status(void);
extern void camera_set_distance(s32, s32, f32, f32);
extern void hero_state_stop_or_run(void);
extern void hero_change_state_tyhrranosis(s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 timer_tick_short(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void level_chunk_load(s32, s32);
extern f32 cosine_ease(f32, f32, f32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update for a lift that moves 10 units with a cosine ease. At one end a message offers to use
   it and the triangle button walks the hero into place; rides change the loaded level chunk,
   with a fade (probably) driven by `chunk_fade_tyhrranosis`. */
void lift_l09_update(struct Moby *moby) {
    struct LiftL09Vars *pvars = moby->pvar;
    vu0_v4 movement;
    struct Hero *hero_base;

    lift_l09_init(moby);
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby)) {
            class_sounds_stop(0, moby);
            moby_set_phase(moby, 0);
        }
        {
        s32 phase = moby->class_byte;
        s16 y = phase;
        u8 b;
        if (phase == 0 && hero.body_kind == 0 && hero.guise_timer == 0
            && hero.ground_moby == moby && hero.ground_frames >= 2) {
            message_slot_show(0, 9, 0x11EA, 1, 0, 0, 0);
            if (message_slot0_owner[0] == 9 && (hero_pad->pressed & 0x10)) {
                moby_set_phase(moby_array + (pvars->moby_index << 8), 1);
                hero_move_to(&moby->position, 0, lift_chunk1_boarding_yaw_tyhrranosis);
                moby_set_phase(moby, 1);
            }
        } else if ((b = y) == 1) {
            if (hero_move_to_status() == 2) {
                camera_set_distance(0, 0, 2.5f, 0.003f);
                hero_state_stop_or_run();
                hero_change_state_tyhrranosis(0x74, 1);
                moby_set_state(moby, 2, -1);
            } else if (moby->class_byte == b) {
                if (hero_move_to_status()) {
                    camera_set_distance(0, 0, 2.5f, 0.003f);
                }
            }
        }
        }
        if (loaded_chunk_tyhrranosis[0] == 1) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            pvars->timer = 150;
            pvars->unk_70 = 0.006666667f;
            moby_play_sound(0, 4, moby);
        }
        if (timer_tick_short(&pvars->timer)) {
            if (loaded_chunk_tyhrranosis[0] != 1) {
                hero_teleport(lift_chunk1_hero_position_tyhrranosis, lift_chunk1_hero_angles_tyhrranosis, 0x74, 1);
                chunk_fade_tyhrranosis = 1.5f;
                level_chunk_load(1, 0);
            }
            moby_set_state(moby, 3, -1);
        } else {
            moby->position.z = cosine_ease(pvars->position_z + 10.0f, pvars->position_z,
                                                (f32)pvars->timer * pvars->unk_70);
            camera_set_distance(0, 0, 2.5f, 0.003f);
            if (pvars->timer < 50) {
                chunk_fade_tyhrranosis += 0.060000002f;
                if (chunk_fade_tyhrranosis >= 1.0f) {
                    chunk_fade_tyhrranosis = 1.0f;
                }
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            class_sounds_stop(0, moby);
            moby_set_phase(moby, 0);
        }
        hero_base = &hero;
        if ((hero_base->ground_moby == moby && hero_base->ground_frames >= 2)
            || loaded_chunk_tyhrranosis[0] == 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            pvars->timer = 150;
            pvars->unk_70 = 0.006666667f;
            moby_play_sound(0, 4, moby);
        }
        if (timer_tick_short(&pvars->timer)) {
            if (moby->class_byte == 1) {
                hero_change_state_tyhrranosis(0, 1);
            }
            moby_set_state(moby, 1, -1);
        } else {
            moby->position.z = cosine_ease(pvars->position_z, pvars->position_z + 10.0f,
                                                (f32)pvars->timer * pvars->unk_70);
            if (pvars->timer < 0x85) {
                chunk_fade_tyhrranosis -= 0.060000002f;
                if (chunk_fade_tyhrranosis <= 0.0f) {
                    chunk_fade_tyhrranosis = 0.0f;
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            class_sounds_stop(0, moby);
            moby_set_phase(moby, 0);
        }
        hero_base = &hero;
        if ((hero_base->ground_moby == moby && hero_base->ground_frames >= 2)
            || loaded_chunk_tyhrranosis[0] == 1) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            pvars->timer = 150;
            pvars->unk_70 = 0.006666667f;
            moby_play_sound(0, 4, moby);
        }
        if (timer_tick_short(&pvars->timer)) {
            if (moby->class_byte == 1) {
                hero_change_state_tyhrranosis(0, 1);
            }
            moby_set_state(moby, 7, -1);
        } else {
            moby->position.z = cosine_ease(pvars->position_z, pvars->position_z - 10.0f,
                                                (f32)pvars->timer * pvars->unk_70);
            if (pvars->timer < 0x85) {
                chunk_fade_tyhrranosis -= 0.060000002f;
                if (chunk_fade_tyhrranosis <= 0.0f) {
                    chunk_fade_tyhrranosis = 0.0f;
                }
            }
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            class_sounds_stop(0, moby);
            moby_set_phase(moby, 0);
        }
        {
        s32 phase = moby->class_byte;
        s16 y = phase;
        u8 b;
        if (phase == 0 && hero.body_kind == 0 && hero.guise_timer == 0
            && hero.ground_moby == moby && hero.ground_frames >= 2) {
            message_slot_show(0, 9, 0x11EB, 1, 0, 0, 0);
            if (message_slot0_owner[0] == 9 && (hero_pad->pressed & 0x10)) {
                moby_set_phase(moby_array + (pvars->moby_index << 8), 1);
                hero_move_to(&moby->position, 0, lift_chunk2_boarding_yaw_tyhrranosis);
                moby_set_phase(moby, 1);
            }
        } else if ((b = y) == 1) {
            if (hero_move_to_status() == 2) {
                camera_set_distance(0, 0, 2.5f, 0.003f);
                hero_state_stop_or_run();
                hero_change_state_tyhrranosis(0x74, 1);
                moby_set_state(moby, 8, -1);
            } else if (moby->class_byte == b) {
                if (hero_move_to_status()) {
                    camera_set_distance(0, 0, 2.5f, 0.003f);
                }
            }
        }
        }
        if (loaded_chunk_tyhrranosis[0] == 2) {
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            pvars->timer = 150;
            pvars->unk_70 = 0.006666667f;
            moby_play_sound(0, 4, moby);
        }
        if (timer_tick_short(&pvars->timer)) {
            if (loaded_chunk_tyhrranosis[0] != 2 && loaded_chunk_tyhrranosis[0] != 0) {
                hero_teleport(lift_chunk2_hero_position_tyhrranosis, lift_chunk2_hero_angles_tyhrranosis, 0x74, 1);
                chunk_fade_tyhrranosis = 1.5f;
                level_chunk_load(2, 0);
            }
            moby_set_state(moby, 5, -1);
        } else {
            moby->position.z = cosine_ease(pvars->position_z - 10.0f, pvars->position_z,
                                                (f32)pvars->timer * pvars->unk_70);
            camera_set_distance(0, 0, 2.5f, 0.003f);
            if (pvars->timer < 50) {
                chunk_fade_tyhrranosis += 0.060000002f;
                if (chunk_fade_tyhrranosis >= 1.0f) {
                    chunk_fade_tyhrranosis = 1.0f;
                }
            }
        }
        break;
    }
    vec_sub_ba(&movement, &moby->position, &pvars->position);
    moby_record_motion(pvars->unk_30, &movement, &moby->rotation, &moby->rotation);
    pvars->position = moby->position;
}
/* localdecomp:end func_L09_003E9FD0 */
