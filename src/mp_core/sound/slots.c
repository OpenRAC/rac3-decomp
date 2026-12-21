#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_init_sound_slots(void);
extern void mp_set_menu_sound_parameter(void);
extern int mp_set_sound_volume(unsigned int, int);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_update_mix_levels */
typedef struct { u8 p[0xC]; s32 musicLevel; s32 effectsLevel; } VolumeSettings;
extern VolumeSettings mp_player_settings_00293CC0;
extern s32 mp_previous_mix_levels[];
extern void func_00280220(void *, void *, s32);
/* mp_update_mix_levels: Snapshot the old channel volumes, derive six new levels from the sound
   settings and flag each channel that changed. */
void mp_update_mix_levels(void) {
    s32 *previous = mp_previous_mix_levels;
    s32 *current = previous - 8;
    s32 *oldLevel, *newLevel, *changes;
    s32 channel, effectsLevel, reducedLevel, changed;
    func_00280220(previous, current, 0x20);
    effectsLevel = mp_player_settings_00293CC0.effectsLevel;
    current[1] = mp_player_settings_00293CC0.musicLevel;
    current[2] = effectsLevel;
    current[5] = effectsLevel * 25 / 32;
    previous[-8] = effectsLevel * 7 / 10;
    reducedLevel = effectsLevel * 6 / 10;
    current[3] = reducedLevel;
    current[4] = reducedLevel;
    oldLevel = previous;
    newLevel = current;
    changes = newLevel;
    for (channel = 0; channel < 6; channel++) {
        changed = (*oldLevel != *newLevel);
        changes[0x6C8] |= changed << channel;
        oldLevel++;
        newLevel++;
    }
}
/* localdecomp:end mp_update_mix_levels */

/* localdecomp:start mp_init_sound_slots */
typedef struct { s32 mode, delay, feedback, leftDepth, rightDepth; } EffectSettings;
typedef struct { u8 p0[8]; s32 outputMode; } OutputSettings;
extern OutputSettings mp_player_settings_00293DB0;
extern u8 mp_listener_history[];
extern u8 mp_sound_state[];
extern void sound_initialize(s32);
extern void sound_set_playback_mode(s32);
extern s32 sound_set_voice_mode(s32);
extern s32 sound_set_voice_range(s32, s32, s32);
extern void sound_set_master_volume(s32, s32); /* returns s32; retail calls it as void (func_003A4688) */
extern void sound_set_effect_settings(s32, EffectSettings *);
extern void mp_update_mix_levels(void);
extern void mp_reset_sound_properties(void);
typedef int Q_3A4390 __attribute__((mode(TI)));
/* mp_init_sound_slots: Clear the listener history and 52 sound slots. Set up voice groups,
   initial mix levels and effect parameters. */
void mp_init_sound_slots(void) {
    s32 index;
    u8 *audio, *slot;
    s32 *levels;
    EffectSettings effect;
    for (index = 0; index < 4; index++) {
        qzero(mp_listener_history + index * 0x10);
    }
    audio = mp_sound_state;
    *(s32 *)(audio + 0x48) = 0;
    *(s32 *)(audio + 0x4C) = 0;
    slot = audio;
    for (index = 0x33; index >= 0; index--) {
        *(s32 *)(slot + 0xC0) = 0;
        *(u8 *)(slot + 0xD0) = 0;
        slot += 0x80;
    }
    sound_initialize(2);
    sound_set_playback_mode(mp_player_settings_00293DB0.outputMode == 0);
    sound_set_voice_mode(1);
    sound_set_voice_range(1, 0x18, 0x2F);
    sound_set_voice_range(2, 0x18, 0x2F);
    sound_set_voice_range(4, 0x18, 0x2F);
    sound_set_voice_range(5, 0x18, 0x2F);
    sound_set_voice_range(6, 0x18, 0x2F);
    mp_update_mix_levels();
    levels = (s32 *)mp_sound_state;
    sound_set_master_volume(0, levels[0]);
    sound_set_master_volume(1, levels[1]);
    sound_set_master_volume(2, levels[2]);
    sound_set_master_volume(3, levels[3]);
    sound_set_master_volume(4, levels[4]);
    sound_set_master_volume(5, levels[5]);
    sound_set_master_volume(6, levels[2]);
    effect.mode = 6;
    effect.delay = 0x3B;
    effect.feedback = 0x6666;
    effect.leftDepth = 0x8000;
    effect.rightDepth = 0x8000;
    sound_set_effect_settings(0, &effect);
    mp_reset_sound_properties();
}
/* localdecomp:end mp_init_sound_slots */

/* localdecomp:start mp_set_menu_sound_parameter */
extern s32 mp_menu_sound_parameter[];
extern void sound_reserve_reverb(s32, s32);
/* mp_set_menu_sound_parameter: Send the menu disc table value to sound service parameter 2
   before loading the common bank. */
void mp_set_menu_sound_parameter(void) {
    sound_reserve_reverb(2, mp_menu_sound_parameter[0]);
}
/* localdecomp:end mp_set_menu_sound_parameter */

LINKER_REMNANT("asm/mp_core/remnants", func_00293F68);

/* localdecomp:start mp_find_free_sound_slot */
typedef struct {
    u8 pad0[80];
    u8 state;
    u8 pad51[47];
} SlotStatus;
typedef struct {
    u8 pad0[128];
    SlotStatus slots[52];
} SlotTable;
extern SlotTable mp_sound_state_00293F80;
/* mp_find_free_sound_slot: Return the first inactive slot or -1 if full. Sources without an
   object may use only the first 42 of the 52 slots. */
s32 mp_find_free_sound_slot(s32 object) {
    s32 limit = object == 0 ? 42 : 52;
    s32 index;
    for (index = 0; index < limit; index++) {
        if (mp_sound_state_00293F80.slots[index].state == 0) {
            break;
        }
    }
    return index == limit ? -1 : index;
}
/* localdecomp:end mp_find_free_sound_slot */

/* localdecomp:start mp_allocate_sound */
extern s32 mp_find_free_sound_slot_00293FD8(s32);
extern f32 func_00280348(void *, void *);
extern s32 mp_attenuate_sound(f32 *, void *, f32, f32, f32);
extern u8 mp_sound_state[];
typedef int u128_39FBD8 __attribute__((mode(TI)));
typedef struct
{
  u8 p0[0xC4];
  u8 *definition;
  u8 pC8[0x18];
  u128_39FBD8 position;
  u128_39FBD8 velocity;
} SoundSlot;
extern s32 mp_last_local_view_00293FD8;
extern u8 mp_sound_serial;
extern u8 mp_camera_table[];
extern s32 mp_random_below(s32);
#include "vu0.h"
__asm__(".extern mp_sound_serial, 1");
__asm__(".extern mp_listener_volume_reserve, 16");
extern s32 mp_listener_volume_reserve;
extern s32 mp_measure_sound_volume_00293FD8(void *, void *, void *, void *);
/* mp_allocate_sound: Start a sound from its definition, playback flags, optional source or
   position and volume. Return the slot index or -1 on a loop mismatch, exhaustion or inaudible
   volume. */
s32 mp_allocate_sound(u8 *definition, u32 flags, u8 *source, u8 *position, s32 volume) {
    s32 slot;
    s32 offset;
    s32 audibleVolume = 0;
    s32 oneShot = definition[0x18] == 0;
    s32 pitchHigh, pitchLow, pitch;
    /* Flag 4 must agree with the loop byte in the sound definition. */
    if ((!(flags & 4) ? oneShot ^ 1 : oneShot) != 0) return -1;
    slot = mp_find_free_sound_slot_00293FD8((s32)source);
    if (slot >= 0) {
        {
            u8 *entry;
            offset = slot * 128;
            entry = (u8 *)(offset + (s32)mp_sound_state);
            *(s32 *)(entry + 0x114) = 0;
            *(u8 **)(entry + 0xC4) = definition;
            *(s16 *)(entry + 0xC8) = *(s16 *)(definition + 0x1A);
            *(s16 *)(entry + 0xCA) = -1;
            *(f32 *)(entry + 0x110) = -1.0f;
            *(s16 *)(entry + 0xCC) = volume;
            *(s32 *)(entry + 0xDC) = 0;
            *(s32 *)(entry + 0x100) = 0;
            qzero(offset + (mp_sound_state + 0xF0));
            if (position != 0 || source != 0) {
                if (source != 0) {
                    ((u128_39FBD8 (*)[8])mp_sound_state)[slot][14] = *(u128_39FBD8 *)(source + 0x10);
                    *(f32 *)(entry + 0xE8) += 1.0f;
                } else {
                    ((u128_39FBD8 (*)[8])mp_sound_state)[slot][14] = *(u128_39FBD8 *)position;
                }
            } else {
                flags |= 0x11;
                qzero(slot * 128 + (mp_sound_state + 0xE0));
            }
        }
        if (!(flags & 0x10)) {
            if (mp_last_local_view_00293FD8 != 0) {
                s32 listener;
                for (listener = 0; listener < mp_last_local_view_00293FD8 + 1; listener++) {
                    f32 *range;
                    f32 distance = func_00280348(slot * 128 + (mp_sound_state + 0xE0), mp_camera_table + listener * 0x460);
                    range = (f32 *)((SoundSlot *)(mp_sound_state + slot * 128))->definition;
                    audibleVolume += mp_attenuate_sound(range, (void *)1, distance, range[0], range[1]);
                }
                {
                    s32 limit = 0x400 - mp_listener_volume_reserve;
                    if (audibleVolume >= limit) audibleVolume = limit;
                }
            } else {
                audibleVolume = mp_measure_sound_volume_00293FD8(slot * 128 + (mp_sound_state + 0xC0), slot * 128 + (mp_sound_state + 0xE0), 0, 0);
            }
        } else {
            audibleVolume = volume;
        }
        /* Reject quiet sounds before marking a slot active. */
        if (audibleVolume < 0x20) return -1;
        {
            u8 *entry = (u8 *)(slot * 128 + (s32)mp_sound_state);
            *(u32 *)(entry + 0x118) = flags;
            entry[0xD0] = 7;
            *(s16 *)(entry + 0xCE) = 0;
        }
        pitchHigh = *(s32 *)(definition + 0x14);
        pitchLow = *(s32 *)(definition + 0x10);
        if (pitchHigh != pitchLow) pitch = mp_random_below(pitchHigh - pitchLow) + *(s32 *)(definition + 0x10);
        else pitch = pitchHigh;
        {
            u8 *entry = (u8 *)(slot * 128 + (s32)mp_sound_state);
            u8 serial = mp_sound_serial;
            *(s32 *)(entry + 0xD4) = pitch;
            *(u32 *)(entry + 0xC0) = 0xFFFFFFFF;
            mp_sound_serial = serial + 1;
            *(s32 *)(entry + 0xD8) = 0;
            entry[0xD3] = serial;
        }
    } else {
        slot = -1;
    }
    return slot;
}
/* localdecomp:end mp_allocate_sound */

/* localdecomp:start mp_play_moby_sound */
typedef struct { u8 pad[0xD]; u8 soundCount; u8 pad2[0x1A]; s32 sounds; } SoundClass;
typedef struct { u8 pad[0x24]; SoundClass *soundClass; } SoundMoby;
extern u8 mp_sound_state[];
extern s32 mp_allocate_sound();
/* mp_play_moby_sound: Play the indexed sound from the moby's class with flags and full volume.
   Return its slot or -1 for missing data or failed playback. */
s32 mp_play_moby_sound(s32 index, s32 flags, SoundMoby *moby) {
    SoundClass *soundClass;
    s32 slot;
    u8 *entry;
    if (moby == 0) return -1;
    soundClass = moby->soundClass;
    if (soundClass == 0) return -1;
    if (soundClass->sounds == 0) return -1;
    if (index >= soundClass->soundCount) return -1;
    slot = mp_allocate_sound((u8 *)(soundClass->sounds + index * 32), flags, (u8 *)moby, 0, 0x400);
    if (slot >= 0) {
        entry = mp_sound_state + slot * 128;
        *(s32 *)(entry + 0xDC) = (s32)moby;
        *(s16 *)(entry + 0xCA) = index;
        *(s32 *)(entry + 0x108) = -1;
    }
    return slot;
}
/* localdecomp:end mp_play_moby_sound */

LINKER_REMNANT("asm/mp_core/remnants", func_00294328);

/* localdecomp:start mp_set_sound_volume */
extern u8 mp_sound_state[];
/* mp_set_sound_volume: Write volume to the indexed slot when below the 52-slot limit. Return 1
   even when the write is skipped. */
s32 mp_set_sound_volume(u32 index, s32 volume) {
    if (index < 0x34) {
        u8 *slot = (u8 *)&mp_sound_state[0] + index * 0x80;
        *(u16 *)(slot + 0xcc) = volume;
    }
    return 1;
}
/* localdecomp:end mp_set_sound_volume */

LINKER_REMNANT("asm/mp_core/remnants", func_00294360);
