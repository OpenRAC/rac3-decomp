#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L10_003BA538 (src/levels/10_zeldrin_starport/L10_003BA538.c) */
/* localdecomp:start func_L10_003B8468 */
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
extern u8 story_flags_us[];
extern u8 sound_slots_base_us[];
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
} ViewFogSettings;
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
extern ViewFogSettings view_fog_settings_starport_us;
extern EscapeAlarmCameraShake camera_shake_record_starport_us;
__asm__(".extern D_L10_001E6780, 16");
__asm__(".extern D_L10_001E1C40, 16");
extern u8 starport_alarm_fog_red_us;
extern u8 starport_alarm_fog_green_us;
extern u8 starport_alarm_fog_blue_us;
extern f32 starport_alarm_fog_near_distance_us;
extern f32 starport_alarm_fog_far_distance_us;
extern f32 starport_alarm_fog_near_intensity_us;
extern f32 starport_alarm_fog_far_intensity_us;
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern void func_L10_003B87F8(void *, s32);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 func_00388398(void *);
extern f32 func_00388978(f32);
extern f32 func_003BEB48(f32, f32, f32);
extern void func_003830E8(void);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);

/* Steps a machine moby's state machine: stops its sound and exits when disabled, otherwise runs
 * states that play a sound, tick timers, set camera and effect globals, and call moby_set_state. */
void escape_alarm_update_us(u8 *m) {
    EscapeAlarmVars *v = *(EscapeAlarmVars **)(m + 0x68);
    u8 *e;
    s32 h;
    f32 f;
    f32 r;
    s32 n;

    if (moby_is_triggered(m) != 0 || story_flags_us[2] == 0 || story_flags_us[0x7A] != 0) {
        h = v->sound;
        if (h != -1) {
            e = sound_slots_base_us + (h << 7);
            if (*(u8 **)(e + 0xDC) == m && e[0xD0] != 0) {
                func_0039FB08(h);
            }
        }
        v->sound = -1;
        func_L10_003B87F8(m, 0);
        return;
    }
    func_L10_003B87F8(m, 1);
    switch (m[0x20]) {
    case 0:
        v->sound = -1;
        moby_set_state(m, 1, -1);
        break;
    case 1:
        if (moby_state_entered(m) != 0) {
            m[0x95] = 1;
        }
        {
            s32 k = v->sound;
            if (k == -1 || *(u8 **)((e = sound_slots_base_us + (k << 7)) + 0xDC) != m || e[0xD0] == 0) {
                v->sound = func_0039FE80(0, 4, m);
            }
        }
        view_fog_settings_starport_us.f250 = 0xF0;
        view_fog_settings_starport_us.f254 = 0x1E;
        view_fog_settings_starport_us.f258 = 0x14;
        view_fog_settings_starport_us.f22C = 20480.0f;
        view_fog_settings_starport_us.f228 = 0.0f;
        if (func_00388398(&v->f1C) != 0) {
            v->f1C = v->f10;
        }
        f = func_00388978((f32)v->f1C * 6.2831855f / (f32)v->f10) * 0.5f + 0.5f;
        f = func_003BEB48(1.0f - v->f14, 1.0f - v->f18, f * f) * 255.0f;
        view_fog_settings_starport_us.f238 = f;
        view_fog_settings_starport_us.f23C = f - 1.0f;
        func_003830E8();
        if (func_0037E1D8(v->f0 - 1) == 0) {
            r = func_0037E250(v->f4 * 0.25f, v->f4);
            n = func_0037E208(v->f8 >> 2, v->f8);
            func_0039FE80(1, 0x110, m);
            switch (func_0037E1D8(3)) {
            case 0:
                camera_shake_record_starport_us.f20 = r;
                camera_shake_record_starport_us.f28 = n;
                camera_shake_record_starport_us.f2C = 0;
                break;
            case 1:
                camera_shake_record_starport_us.f30 = r;
                camera_shake_record_starport_us.f38 = n;
                camera_shake_record_starport_us.f2C = 0;
                break;
            case 2:
                camera_shake_record_starport_us.f40 = r * 0.3f;
                camera_shake_record_starport_us.f48 = n;
                camera_shake_record_starport_us.f2C = 0;
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
    //P{
            view_fog_settings_starport_us.f250 = starport_alarm_fog_red_us;
            view_fog_settings_starport_us.f254 = starport_alarm_fog_green_us;
            view_fog_settings_starport_us.f258 = starport_alarm_fog_blue_us;
            view_fog_settings_starport_us.f22C = starport_alarm_fog_far_distance_us;
            view_fog_settings_starport_us.f228 = starport_alarm_fog_near_distance_us;
            view_fog_settings_starport_us.f23C = starport_alarm_fog_far_intensity_us;
            view_fog_settings_starport_us.f238 = starport_alarm_fog_near_intensity_us;
            func_003830E8();
        }
        break;
    }
}
/* localdecomp:end func_L10_003B8468 */
