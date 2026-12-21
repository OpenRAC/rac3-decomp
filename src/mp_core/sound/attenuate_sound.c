#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_attenuate_sound */
typedef struct {
    u8 pad0[8];
    s32 farVolume;
    s32 nearVolume;
    u8 pad10[9];
    u8 flags;
} SoundRange;
extern s32 func_00285820(void);

/* mp_attenuate_sound: Return the sound volume at distance, clamped at the near and far limits.
   Use quadratic falloff when requested by the caller or the sound flags. */
s32 mp_attenuate_sound(SoundRange *sound, s32 quadratic, f32 distance, f32 nearLimit, f32 farLimit) {
    s32 farVolume = sound->farVolume;
    s32 volume;
    if (func_00285820()) {
        farVolume = 0;
    }
    if ((sound->flags & 1) || quadratic) {
        if (distance <= nearLimit) {
            volume = sound->nearVolume;
        } else if (farLimit <= distance) {
            volume = farVolume;
        } else {
            volume = farVolume + (s32)((farLimit - distance) * (farLimit - distance) * (f32)(sound->nearVolume - farVolume) / ((farLimit - nearLimit) * (farLimit - nearLimit)));
        }
    } else {
        if (distance <= nearLimit) {
            volume = sound->nearVolume;
        } else if (farLimit <= distance) {
            volume = farVolume;
        } else {
            volume = farVolume + (s32)((farLimit - distance) * (f32)(sound->nearVolume - farVolume) / (farLimit - nearLimit));
        }
    }
    return volume;
}
/* localdecomp:end mp_attenuate_sound */

/* localdecomp:start mp_measure_sound_volume */
extern s32 mp_camera_position[];
extern f32 func_00280348(void *, void *);
extern s32 mp_attenuate_sound(SoundRange *, s32, f32, f32, f32);
typedef struct { s32 pad; f32 *range; } SoundSlot;
/* mp_measure_sound_volume: Measure distance from source to listener or the active camera and
   apply the slot's falloff with the quadratic override. The caller reads the final volume
   through an integer alias. */
void mp_measure_sound_volume(SoundSlot *slot, void *source, void *listener, void *quadratic) {
    f32 distance;
    if (listener == 0) listener = mp_camera_position;
    distance = func_00280348(source, listener);
    mp_attenuate_sound((SoundRange *)slot->range, (s32)quadratic, distance, slot->range[0], slot->range[1]);
}
/* localdecomp:end mp_measure_sound_volume */

LINKER_REMNANT("asm/mp_core/remnants", func_00293CB8);
