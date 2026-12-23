#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L10_003BA538 */
typedef struct {
    s32 f0;
    f32 f4;
    s32 f8;
    s32 pad0C;
    s32 f10;
    f32 f14;
    f32 f18;
    s32 f1C;
    s32 pad20;
    s32 sound;
} EscapeAlarmVars;
extern u8 story_flags[];
extern u8 sound_slots_base[];
typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad230[8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 f250;
    s32 f254;
    s32 f258;
} EscapeAlarmViewFog;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    s32 pad24;
    s32 f28;
    s32 f2C;
    f32 f30;
    s32 pad34;
    s32 f38;
    s32 pad3C;
    f32 f40;
    s32 pad44;
    s32 f48;
} EscapeAlarmCameraShake;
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
extern void func_L10_003BA8E0(void *, s32);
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
void escape_alarm_update(u8 *moby) {
    EscapeAlarmVars *pvars = *(EscapeAlarmVars **)(moby + 0x68);
    u8 *slot;
    s32 sound_slot;
    f32 pulse;
    f32 shake_strength;
    s32 shake_frames;

    if (moby_is_triggered(moby) != 0 || story_flags[2] == 0 || story_flags[0x7A] != 0) {
        sound_slot = pvars->sound;
        if (sound_slot != -1) {
            slot = sound_slots_base + (sound_slot << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound = -1;
        func_L10_003BA8E0(moby, 0);
        return;
    }
    func_L10_003BA8E0(moby, 1);
    switch (moby[0x20]) {
    case 0:
        pvars->sound = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby[0x95] = 1;
        }
        {
            s32 k = pvars->sound;
            if (k == -1 || *(u8 **)((slot = sound_slots_base + (k << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
                pvars->sound = moby_play_sound(0, 4, moby);
            }
        }
        view_fog_starport.f250 = 0xF0;
        view_fog_starport.f254 = 0x1E;
        view_fog_starport.f258 = 0x14;
        view_fog_starport.f22C = 20480.0f;
        view_fog_starport.f228 = 0.0f;
        if (timer_tick(&pvars->f1C) != 0) {
            pvars->f1C = pvars->f10;
        }
        pulse = fast_sin((f32)pvars->f1C * 6.2831855f / (f32)pvars->f10) * 0.5f + 0.5f;
        pulse = lerp(1.0f - pvars->f14, 1.0f - pvars->f18, pulse * pulse) * 255.0f;
        view_fog_starport.f238 = pulse;
        view_fog_starport.f23C = pulse - 1.0f;
        view_projection_setup();
        if (rand_below(pvars->f0 - 1) == 0) {
            shake_strength = rand_range(pvars->f4 * 0.25f, pvars->f4);
            shake_frames = (rand_int(pvars->f8 >> 2, pvars->f8) * 5 + 2) / 6;
            moby_play_sound(1, 0x110, moby);
            switch (rand_below(3)) {
            case 0:
                camera_transform_starport.f20 = shake_strength;
                camera_transform_starport.f28 = shake_frames;
                camera_transform_starport.f2C = 0;
                break;
            case 1:
                camera_transform_starport.f30 = shake_strength;
                camera_transform_starport.f38 = shake_frames;
                camera_transform_starport.f2C = 0;
                break;
            case 2:
                camera_transform_starport.f40 = shake_strength * 0.3f;
                camera_transform_starport.f48 = shake_frames;
                camera_transform_starport.f2C = 0;
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
    //P{
            view_fog_starport.f250 = starport_alarm_fog_red;
            view_fog_starport.f254 = starport_alarm_fog_green;
            view_fog_starport.f258 = starport_alarm_fog_blue;
            view_fog_starport.f22C = starport_alarm_fog_far_distance;
            view_fog_starport.f228 = starport_alarm_fog_near_distance;
            view_fog_starport.f23C = starport_alarm_fog_far_intensity;
            view_fog_starport.f238 = starport_alarm_fog_near_intensity;
            view_projection_setup();
        }
        break;
    }
}
/* localdecomp:end func_L10_003BA538 */

/* localdecomp:start func_L10_003BA8E0 */
/* If the word at pvars+0x20 is positive, sets the word at pvars+0x80 to 0 when active is 1 and
   to 1 when active is 0. */
void func_L10_003BA8E0(void *moby, s32 active) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    if ((*(s32 *)((u8 *)pvars + 0x20)) > 0) {
        *(s32 *)((u8 *)pvars + 0x80) = (s32) (active ^ 1);
    }
}
/* localdecomp:end func_L10_003BA8E0 */
