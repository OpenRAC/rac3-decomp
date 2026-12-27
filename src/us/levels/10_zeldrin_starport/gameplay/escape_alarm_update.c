#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L10_003B8468 */
extern u8 story_flags_us[];
extern u8 sound_slots_base_us[];
extern EscapeAlarmViewFog view_fog_settings_starport_us;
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
extern void escape_alarm_set_active(void *, s32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_us(void *);
extern f32 fast_sin_us(f32);
extern f32 lerp_us(f32, f32, f32);
extern void view_projection_setup_us(void);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);

/* Steps a machine moby's state machine: stops its sound and exits when disabled, otherwise runs
 * states that play a sound, tick timers, set camera and effect globals, and call moby_set_state. */
void escape_alarm_update_us(struct Moby *m) {
    struct EscapeAlarmVars *v = m->pvar;
    struct SoundSlot *e;
    s32 h;
    f32 f;
    f32 r;
    s32 n;

    if (moby_is_triggered(m) != 0 || story_flags_us[2] == 0 || story_flags_us[0x7A] != 0) {
        h = v->sound;
        if (h != -1) {
            e = (struct SoundSlot *)(sound_slots_base_us + (h << 7));
            if (e->owner == m && e->state != 0) {
                sound_stop_us(h);
            }
        }
        v->sound = -1;
        escape_alarm_set_active(m, 0);
        return;
    }
    escape_alarm_set_active(m, 1);
    switch (m->state) {
    case 0:
        v->sound = -1;
        moby_set_state(m, 1, -1);
        break;
    case 1:
        if (moby_state_entered(m) != 0) {
            m->behavior = 1;
        }
        {
            s32 k = v->sound;
            if (k == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (k << 7)))->owner != m || e->state == 0) {
                v->sound = moby_play_sound_us(0, 4, m);
            }
        }
        view_fog_settings_starport_us.unk_250 = 0xF0;
        view_fog_settings_starport_us.unk_254 = 0x1E;
        view_fog_settings_starport_us.unk_258 = 0x14;
        view_fog_settings_starport_us.unk_22C = 20480.0f;
        view_fog_settings_starport_us.unk_228 = 0.0f;
        if (timer_tick_us(&v->timer) != 0) {
            v->timer = v->timer2;
        }
        f = fast_sin_us((f32)v->timer * 6.2831855f / (f32)v->timer2) * 0.5f + 0.5f;
        f = lerp_us(1.0f - v->unk_14, 1.0f - v->unk_18, f * f) * 255.0f;
        view_fog_settings_starport_us.pulse = f;
        view_fog_settings_starport_us.unk_23C = f - 1.0f;
        view_projection_setup_us();
        if (rand_below_us(v->unk_00 - 1) == 0) {
            r = rand_range_us(v->unk_04 * 0.25f, v->unk_04);
            n = rand_int_us(v->unk_08 >> 2, v->unk_08);
            moby_play_sound_us(1, 0x110, m);
            switch (rand_below_us(3)) {
            case 0:
                camera_shake_record_starport_us.shake_strength = r;
                camera_shake_record_starport_us.shake_frames = n;
                camera_shake_record_starport_us.unk_2C = 0;
                break;
            case 1:
                camera_shake_record_starport_us.shake_strength2 = r;
                camera_shake_record_starport_us.shake_frames2 = n;
                camera_shake_record_starport_us.unk_2C = 0;
                break;
            case 2:
                camera_shake_record_starport_us.unk_40 = r * 0.3f;
                camera_shake_record_starport_us.shake_frames3 = n;
                camera_shake_record_starport_us.unk_2C = 0;
                break;
            }
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
    //P{
            view_fog_settings_starport_us.unk_250 = starport_alarm_fog_red_us;
            view_fog_settings_starport_us.unk_254 = starport_alarm_fog_green_us;
            view_fog_settings_starport_us.unk_258 = starport_alarm_fog_blue_us;
            view_fog_settings_starport_us.unk_22C = starport_alarm_fog_far_distance_us;
            view_fog_settings_starport_us.unk_228 = starport_alarm_fog_near_distance_us;
            view_fog_settings_starport_us.unk_23C = starport_alarm_fog_far_intensity_us;
            view_fog_settings_starport_us.pulse = starport_alarm_fog_near_intensity_us;
            view_projection_setup_us();
        }
        break;
    }
}
/* localdecomp:end func_L10_003B8468 */
