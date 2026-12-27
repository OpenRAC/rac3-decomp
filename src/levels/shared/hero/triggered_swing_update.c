#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L31_003AB8D0 */
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);
extern s32 timer_tick(void *);
extern f32 angle_add(f32, f32);
extern f32 angle_wrap_front(f32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 angle_lerp(f32, f32, f32);
extern u8 sound_slots_base[];

/*
 * Update of a triggered swinging part: when triggered it eases its angle from rest to the open
 * angle, holds it there while the trigger stays, then swings back, playing a sound while it moves.
 */
void triggered_swing_update(struct Moby *moby) {
    struct TriggeredSwingVars *vars = moby->pvar;
    s32 sound_slot;
    struct SoundSlot *sound;
    f32 rest_angle;

    switch (moby->state) {
    case 0:
        vars->angle = vars->angle * 3.1415927f / 180.0f;
        /* The duration is converted from 60 Hz to 50 Hz frames; the open angle from degrees to
           radians. */
        vars->total = (vars->total * 5 + 2) / 6;
        rest_angle = moby->rotation.y;
        vars->rest_angle = rest_angle;
        vars->angle = angle_add(vars->angle, rest_angle);
        vars->sound_slot = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            sound_slot = vars->sound_slot;
            if (sound_slot != -1) {
                sound = sound_slots_base + (sound_slot << 7);
                if (sound->owner == moby && sound->state != 0) {
                    sound_stop(sound_slot);
                }
            }
            vars->sound_slot = -1;
            moby->rotation.y = vars->rest_angle;
            moby->collision = moby->pclass->collision;
        }
        if (moby_is_triggered(moby)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            vars->timer = vars->total;
            if (vars->unk_14 == 0) {
                moby->collision = 0;
            }
        }
        if (vars->sound_slot == -1 || (sound = sound_slots_base + (vars->sound_slot << 7), sound->owner != moby) || sound->state == 0) {
            vars->sound_slot = moby_play_sound(0, 4, moby);
        }
        moby->rotation.y = angle_lerp(vars->rest_angle, vars->angle, progress_ease_in(vars->timer, vars->total, 0.0f));
        if (timer_tick(&vars->timer)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            sound_slot = vars->sound_slot;
            if (sound_slot != -1) {
                sound = sound_slots_base + (sound_slot << 7);
                if (sound->owner == moby && sound->state != 0) {
                    sound_stop(sound_slot);
                }
            }
            vars->sound_slot = -1;
            moby->rotation.y = vars->angle;
            moby->collision = moby->pclass->collision;
        }
        if (moby_is_triggered(moby) == 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            vars->timer = vars->total;
            if (vars->unk_14 == 0) {
                moby->collision = 0;
            }
        }
        if (vars->sound_slot == -1 || (sound = sound_slots_base + (vars->sound_slot << 7), sound->owner != moby) || sound->state == 0) {
            vars->sound_slot = moby_play_sound(0, 4, moby);
        }
        moby->rotation.y = angle_wrap_front(vars->angle * (1.0f - progress_ease_in(vars->timer, vars->total, 0.0f)));
        if (timer_tick(&vars->timer)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L31_003AB8D0 */
