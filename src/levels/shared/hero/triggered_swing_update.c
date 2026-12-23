#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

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

/* Update of a triggered swinging part: when triggered it eases its angle at +0xF4 from rest to
   the open angle, holds it there while the trigger stays, then swings back, playing a sound
   while it moves. */
void triggered_swing_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 sound_slot;
    u8 *sound;
    f32 rest_angle;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)vars = *(f32 *)vars * 3.1415927f / 180.0f;
        /* The duration is converted from 60 Hz to 50 Hz frames; the open angle from degrees to
           radians. */
        *(s32 *)(vars + 4) = (*(s32 *)(vars + 4) * 5 + 2) / 6;
        rest_angle = *(f32 *)(moby + 0xF4);
        *(f32 *)(vars + 0xC) = rest_angle;
        *(f32 *)vars = angle_add(*(f32 *)vars, rest_angle);
        *(s32 *)(vars + 0x10) = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            sound_slot = *(s32 *)(vars + 0x10);
            if (sound_slot != -1) {
                sound = sound_slots_base + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    sound_stop(sound_slot);
                }
            }
            *(s32 *)(vars + 0x10) = -1;
            *(f32 *)(moby + 0xF4) = *(f32 *)(vars + 0xC);
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        if (moby_is_triggered(moby)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            *(s32 *)(vars + 8) = *(s32 *)(vars + 4);
            if (*(s32 *)(vars + 0x14) == 0) {
                *(s32 *)(moby + 0x98) = 0;
            }
        }
        if (*(s32 *)(vars + 0x10) == -1 || (sound = sound_slots_base + (*(s32 *)(vars + 0x10) << 7), *(u8 **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
            *(s32 *)(vars + 0x10) = moby_play_sound(0, 4, moby);
        }
        *(f32 *)(moby + 0xF4) = angle_lerp(*(f32 *)(vars + 0xC), *(f32 *)vars, progress_ease_in(*(s32 *)(vars + 8), *(s32 *)(vars + 4), 0.0f));
        if (timer_tick(vars + 8)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            sound_slot = *(s32 *)(vars + 0x10);
            if (sound_slot != -1) {
                sound = sound_slots_base + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    sound_stop(sound_slot);
                }
            }
            *(s32 *)(vars + 0x10) = -1;
            *(f32 *)(moby + 0xF4) = *(f32 *)vars;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        if (moby_is_triggered(moby) == 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            *(s32 *)(vars + 8) = *(s32 *)(vars + 4);
            if (*(s32 *)(vars + 0x14) == 0) {
                *(s32 *)(moby + 0x98) = 0;
            }
        }
        if (*(s32 *)(vars + 0x10) == -1 || (sound = sound_slots_base + (*(s32 *)(vars + 0x10) << 7), *(u8 **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
            *(s32 *)(vars + 0x10) = moby_play_sound(0, 4, moby);
        }
        *(f32 *)(moby + 0xF4) = angle_wrap_front(*(f32 *)vars * (1.0f - progress_ease_in(*(s32 *)(vars + 8), *(s32 *)(vars + 4), 0.0f)));
        if (timer_tick(vars + 8)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L31_003AB8D0 */
