#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L10_003BA538 */
extern u8 story_flags[];
extern u8 sound_slots_base[];
extern EscapeAlarmViewFog view_fog_starport;
extern EscapeAlarmCameraShake camera_transform_starport;
__asm__(".extern D_L10_001E6700, 16");
__asm__(".extern D_L10_001E1BC0, 16");
extern u8 starport_alarm_fog_red;
extern u8 starport_alarm_fog_green;
extern u8 starport_alarm_fog_blue;
extern f32 starport_alarm_fog_near_distance;
extern f32 starport_alarm_fog_far_distance;
extern f32 starport_alarm_fog_near_intensity;
extern f32 starport_alarm_fog_far_intensity;
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern void escape_alarm_set_active(struct Moby *, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick(void *);
extern f32 fast_sin(f32);
extern f32 lerp(f32, f32, f32);
extern void view_projection_setup(void);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);

/* Alarm ambience during the escape: keeps a looping sound, pulses a red fog and now and then
   shakes the camera (probably) with a rumble. In state 2 it applies the stored fog setting
   instead. It goes quiet when the moby is triggered or the escape is not under way. */
void escape_alarm_update(struct Moby *moby) {
    struct EscapeAlarmVars *pvars = moby->pvar;
    struct SoundSlot *slot;
    s32 sound_slot;
    f32 pulse;
    f32 shake_strength;
    s32 shake_frames;

    if (moby_is_triggered(moby) != 0 || story_flags[2] == 0 || story_flags[0x7A] != 0) {
        sound_slot = pvars->sound;
        if (sound_slot != -1) {
            slot = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7));
            if (slot->owner == moby && slot->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound = -1;
        escape_alarm_set_active(moby, 0);
        return;
    }
    escape_alarm_set_active(moby, 1);
    switch (moby->state) {
    case 0:
        pvars->sound = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby->behavior = 1;
        }
        {
            s32 k = pvars->sound;
            if (k == -1 || (slot = (struct SoundSlot *)(sound_slots_base + (k << 7)))->owner != moby || slot->state == 0) {
                pvars->sound = moby_play_sound(0, 4, moby);
            }
        }
        view_fog_starport.unk_250 = 0xF0;
        view_fog_starport.unk_254 = 0x1E;
        view_fog_starport.unk_258 = 0x14;
        view_fog_starport.unk_22C = 20480.0f;
        view_fog_starport.unk_228 = 0.0f;
        if (timer_tick(&pvars->timer) != 0) {
            pvars->timer = pvars->timer2;
        }
        pulse = fast_sin((f32)pvars->timer * 6.2831855f / (f32)pvars->timer2) * 0.5f + 0.5f;
        pulse = lerp(1.0f - pvars->unk_14, 1.0f - pvars->unk_18, pulse * pulse) * 255.0f;
        view_fog_starport.pulse = pulse;
        view_fog_starport.unk_23C = pulse - 1.0f;
        view_projection_setup();
        if (rand_below(pvars->unk_00 - 1) == 0) {
            shake_strength = rand_range(pvars->unk_04 * 0.25f, pvars->unk_04);
            shake_frames = (rand_int(pvars->unk_08 >> 2, pvars->unk_08) * 5 + 2) / 6;
            moby_play_sound(1, 0x110, moby);
            switch (rand_below(3)) {
            case 0:
                camera_transform_starport.shake_strength = shake_strength;
                camera_transform_starport.shake_frames = shake_frames;
                camera_transform_starport.unk_2C = 0;
                break;
            case 1:
                camera_transform_starport.shake_strength2 = shake_strength;
                camera_transform_starport.shake_frames2 = shake_frames;
                camera_transform_starport.unk_2C = 0;
                break;
            case 2:
                camera_transform_starport.unk_40 = shake_strength * 0.3f;
                camera_transform_starport.shake_frames3 = shake_frames;
                camera_transform_starport.unk_2C = 0;
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
    //P{
            view_fog_starport.unk_250 = starport_alarm_fog_red;
            view_fog_starport.unk_254 = starport_alarm_fog_green;
            view_fog_starport.unk_258 = starport_alarm_fog_blue;
            view_fog_starport.unk_22C = starport_alarm_fog_far_distance;
            view_fog_starport.unk_228 = starport_alarm_fog_near_distance;
            view_fog_starport.unk_23C = starport_alarm_fog_far_intensity;
            view_fog_starport.pulse = starport_alarm_fog_near_intensity;
            view_projection_setup();
        }
        break;
    }
}
/* localdecomp:end func_L10_003BA538 */

/* localdecomp:start func_L10_003BA8E0 */
/* If the word at pvars+0x20 is positive, sets the word at pvars+0x80 to 0 when active is 1 and
   to 1 when active is 0. */
void escape_alarm_set_active(struct Moby *moby, s32 active) {
    struct EscapeAlarmVars *pvars;

    pvars = moby->pvar;
    if ((pvars->unk_20) > 0) {
        pvars->unk_80 = (s32) (active ^ 1);
    }
}
/* localdecomp:end func_L10_003BA8E0 */
