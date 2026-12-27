#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L08_003C7660 */
#include "vu0.h"

extern u8 sound_slots_base[];
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sprite_jet_emit(void *, void *, void *);
extern s32 timer_tick(void *);
extern void sound_stop(s32);

/* Updates a timed emitter: in state 1 it throws spinning sprites along the reverse of its +0xD0
   axis until its timer of 90 to 170 sixtieths of a second runs out. */
void sprite_jet_timed_update(struct Moby *moby) {
    struct SpriteJetTimedVars *pvars = moby->pvar;
    vu0_v4 origin;
    s32 slot;
    struct SoundSlot *sound;

    switch (moby->state) {
    case 0:
        pvars->unk_14 = moby->scale / moby->pclass->scale;
        vec_scale(pvars, &moby->matrix[1], -1.0f);
        pvars->timer = (rand_int(0x5A, 0xAA) * 5 + 2) / 6;
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        s32 i = pvars->sound;
        if (i == -1 || (sound = sound_slots_base + (i << 7), sound->owner != moby) || sound->state == 0) {
            pvars->sound = moby_play_sound(0, 4, moby);
        }
        vec_scale(&origin, &moby->matrix[1], pvars->unk_14 * -0.75199997f);
        vec_add_ba(&origin, &moby->position, &origin);
        sprite_jet_emit(moby, &origin, pvars);
        if (timer_tick(&pvars->timer) != 0) {
            moby_set_state(moby, 2, -1);
        }
    }
    /* State 1 falls through to here, so the sound it has just found or started is stopped in the
       same frame. */
    case 2:
        slot = pvars->sound;
        if (slot != -1) {
            sound = sound_slots_base + (slot << 7);
            if (sound->owner == moby && sound->state != 0) {
                sound_stop(slot);
            }
        }
        pvars->sound = -1;
        break;
    }
    moby->hit = 0xFF;
}
/* localdecomp:end func_L08_003C7660 */

/* localdecomp:start func_L08_003C7828 */
#include "vu0.h"
#include "structs/hero.h"


extern struct Hero hero;
extern SlidingDoorUpdateView D_L08_00242140;
extern HelpSlotShownCounts help_slots;
extern struct Pad *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern f32 help_terminal_hero_facing_dot;
extern f32 help_terminal_hero_side_dot;
__asm__(".extern D_L08_001E1748, 4");
__asm__(".extern D_L08_001E174C, 4");

extern void mat3_from_euler_vu0(void *, void *);
extern s32 points_within_radius(f32, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern s32 help_show(s32, s32);

/* Updates a terminal the hero can use from one side: it shows a prompt, opens a screen on the
   button press and then, while waiting, shows the first help message not yet seen. */
void aquatos_help_terminal_update(struct Moby *moby) {
    struct AquatosHelpTerminalVars *pvars = moby->pvar;
    f32 side;
    vu0_v4 to_hero;

    switch (moby->state) {
    case 0:
        *(s32 *)&moby->rotation.z = 0;
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (timer_tick(pvars) == 0)
            break;
        if (points_within_radius(4.0f, &hero.pos, &moby->position) == 0)
            break;
        help_terminal_hero_facing_dot = vec3_dot(&moby->matrix[1], hero.body_moby->matrix);
        vec_sub_ab(&to_hero, &hero.pos, &moby->position);
        vec_set_length(&to_hero, &to_hero, 1.0f);
        side = vec3_dot(&moby->matrix[1], &to_hero);
        help_terminal_hero_side_dot = side;
        if (hero.body_kind != 0)
            break;
        if (hero.guise_timer != 0)
            break;
        if (help_terminal_hero_facing_dot > 0.25f && side < -0.25f) {
            if (hero.ground_frames != 0) {
                message_slot_show(0, 1, 0x856, 1, 0, 0, 0);
                if (hero_pad->pressed & 0x10) {
                    game_mode_push(5, 1, 6, 0, 0);
                    pvars->timer = 0x19;
                    moby_set_state(moby, 2, -1);
                }
            }
        }
        break;
    case 2:
        if (D_L08_00242140.unk_68 >= 0 && D_L08_00242140.unk_774 != 0) {
            if (help_slots.unk_BF4 == 0) {
                if (help_show(0x13CB, 0xFF) != 0)
                    pvars->unk_04 = 1;
            } else if (help_slots.unk_D20 == 0) {
                if (help_show(0x149F, 0x118) != 0)
                    pvars->unk_04 = 1;
            } else if (help_slots.unk_C0C == 0) {
                if (help_show(0x13CD, 0x101) != 0)
                    pvars->unk_04 = 1;
            } else if (help_slots.unk_C18 == 0) {
                if (help_show(0x13CE, 0x102) != 0)
                    pvars->unk_04 = 1;
            } else if (help_slots.unk_C24 == 0) {
                if (help_show(0x13CF, 0x103) != 0)
                    pvars->unk_04 = 1;
            }
        }
        if (timer_tick(pvars) != 0 || pvars->unk_04 != 0)
            moby_set_state(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L08_003C7828 */

/* localdecomp:start func_L08_003C7AC0 */
#include "vu0.h"
extern u8 hero_position[];
extern void alert_group_e81e0(s32, s32);
extern void moby_set_triggered(void *, s32);
extern f32 vec_distance_xy(void *, void *);

/* Opens a sliding door: it waits for its group's signal (byte +0xBC), or for the hero to come
   within 7 units when it has no group, then slides for 30 frames. */
void sliding_door_update(struct Moby *moby) {
    vu0_v4 lift;
    vu0_v4 slide;

    if (moby->state == 0) {
        if (moby->group != 0xFF) {
            if (moby->class_byte != 0) {
                if (moby->class_byte != 2) {
                    moby_play_sound(0, 0, moby);
                    alert_group_e81e0(moby->group, 2);
                }
                moby_set_state(moby, 1, -1);
                moby_set_triggered(moby, 1);
            }
        } else if (vec_distance_xy(&moby->position, hero_position) < 7.0f) {
            moby_play_sound(0, 0, moby);
            moby_set_state(moby, 1, -1);
            moby_set_triggered(moby, 1);
        }
    }
    if (moby->state == 1) {
        moby->state_time++;
        vec_set_length(&lift, &moby->matrix[2], 0.070000008f);
        vec_set_length(&slide, &moby->matrix[0], -0.070000008f);
        vec_add_ab(&moby->position, &moby->position, &lift);
        vec_add_ab(&moby->position, &moby->position, &slide);
        if (moby->state_time > 30) {
            moby_set_state(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L08_003C7AC0 */
