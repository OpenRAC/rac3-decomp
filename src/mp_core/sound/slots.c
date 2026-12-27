#include "common.h"
#include "structs/mp_core_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_movie.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_init_sound_slots(void);
extern void mp_set_menu_sound_parameter(void);
extern int mp_set_sound_volume(unsigned int, int);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_update_mix_levels */
extern struct MpPlayerSettings mp_player_settings_00293CC0;
extern s32 mp_previous_mix_levels[];
extern void func_00280220(void *, void *, s32);
/*
 * Snapshot the old channel volumes, derive six new levels from the sound settings and flag each
 * channel that changed.
 */
void mp_update_mix_levels(void) {
    s32 *previous = mp_previous_mix_levels;
    struct MpUpdateMixCurrent *current = previous - 8;
    s32 *oldLevel, *newLevel, *changes;
    s32 channel, effectsLevel, reducedLevel, changed;
    func_00280220(previous, current, 0x20);
    effectsLevel = mp_player_settings_00293CC0.effects_volume;
    current->group_one_volume = mp_player_settings_00293CC0.group_one_volume;
    current->effects_level = effectsLevel;
    current->unk_14 = effectsLevel * 25 / 32;
    previous[-8] = effectsLevel * 7 / 10;
    reducedLevel = effectsLevel * 6 / 10;
    current->reduced_level_C = reducedLevel;
    current->reduced_level_10 = reducedLevel;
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
typedef struct {
    /* 0x00 */ s32 mode;
    /* 0x04 */ s32 delay;
    /* 0x08 */ s32 feedback;
    /* 0x0C */ s32 leftDepth;
    /* 0x10 */ s32 rightDepth;
} EffectSettings;
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 outputMode;
} OutputSettings;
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
/*
 * Clear the listener history and 52 sound slots. Set up voice groups, initial mix levels and
 * effect parameters.
 */
void mp_init_sound_slots(void) {
    s32 index;
    struct MpSoundState2 *audio;
    struct MpSoundState2 *slot;
    struct MpSoundState2 *levels;
    EffectSettings effect;
    for (index = 0; index < 4; index++) {
        qzero(mp_listener_history + index * 0x10);
    }
    audio = mp_sound_state;
    audio->unk_48 = 0;
    audio->unk_4C = 0;
    slot = audio;
    for (index = 0x33; index >= 0; index--) {
        slot->unk_C0 = 0;
        slot->unk_D0 = 0;
        slot = (struct MpSoundState2 *)((u8 *)slot + 0x80);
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
    levels = (struct MpSoundState2 *)mp_sound_state;
    sound_set_master_volume(0, levels->volume_0);
    sound_set_master_volume(1, levels->volume_4);
    sound_set_master_volume(2, levels->volume_8);
    sound_set_master_volume(3, levels->volume_C);
    sound_set_master_volume(4, levels->volume_10);
    sound_set_master_volume(5, levels->volume_14);
    sound_set_master_volume(6, levels->volume_8);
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
/* Send the menu disc table value to sound service parameter 2 before loading the common bank. */
void mp_set_menu_sound_parameter(void) {
    sound_reserve_reverb(2, mp_menu_sound_parameter[0]);
}
/* localdecomp:end mp_set_menu_sound_parameter */

LINKER_REMNANT("asm/mp_core/remnants", func_00293F68);

/* localdecomp:start mp_find_free_sound_slot */
typedef struct {
    u8 pad0[128];
    struct MpSoundStateSlots slots[52];
} SlotTable;
extern SlotTable mp_sound_state_00293F80;
/*
 * Return the first inactive slot or -1 if full. Sources without an object may use only the first
 * 42 of the 52 slots.
 */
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
typedef struct
{
  u8 unk_00[0xC4];
  u8 *definition;
  u8 unk_C8[0x18];
  vu0_q position;
  vu0_q velocity;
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
/*
 * Start a sound from its definition, playback flags, optional source or position and volume.
 * Return the slot index or -1 on a loop mismatch, exhaustion or inaudible volume.
 */
s32 mp_allocate_sound(struct MpAllocateSoundDefinition *definition, u32 flags, struct Moby *source, u8 *position, s32 volume) {
    s32 slot;
    s32 offset;
    s32 audibleVolume = 0;
    s32 oneShot = definition->unk_18 == 0;
    s32 pitchHigh, pitchLow, pitch;
    /* Flag 4 must agree with the loop byte in the sound definition. */
    if ((!(flags & 4) ? oneShot ^ 1 : oneShot) != 0) return -1;
    slot = mp_find_free_sound_slot_00293FD8((s32)source);
    if (slot >= 0) {
        {
            struct SoundSlot *entry;
            offset = slot * 128;
            entry = (struct SoundSlot *)(offset + mp_sound_state);
            entry->unk_114 = 0;
            entry->definition = definition;
            entry->unk_C8 = definition->unk_1A;
            entry->unk_CA = -1;
            entry->unk_110 = -1.0f;
            entry->volume = volume;
            entry->owner = 0;
            entry->unk_100 = 0;
            qzero(offset + (mp_sound_state + 0xF0));
            if (position != 0 || source != 0) {
                if (source != 0) {
                    ((vu0_q (*)[8])mp_sound_state)[slot][14] = *(vu0_q *)&source->position;
                    entry->position.z += 1.0f;
                } else {
                    ((vu0_q (*)[8])mp_sound_state)[slot][14] = *(vu0_q *)position;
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
            struct SoundSlot *entry = (struct SoundSlot *)(slot * 128 + (s32)mp_sound_state);
            entry->flags = flags;
            entry->state = 7;
            entry->unk_CE = 0;
        }
        pitchHigh = definition->pitch_high;
        pitchLow = definition->pitch_low;
        if (pitchHigh != pitchLow) pitch = mp_random_below(pitchHigh - pitchLow) + definition->pitch_low;
        else pitch = pitchHigh;
        {
            struct SoundSlot *entry = (struct SoundSlot *)(slot * 128 + (s32)mp_sound_state);
            u8 serial = mp_sound_serial;
            entry->pitch = pitch;
            entry->unk_C0 = 0xFFFFFFFF;
            mp_sound_serial = serial + 1;
            entry->pitch_offset = 0;
            entry->serial = serial;
        }
    } else {
        slot = -1;
    }
    return slot;
}
/* localdecomp:end mp_allocate_sound */

/* localdecomp:start mp_play_moby_sound */
typedef struct {
    /* 0x00 */ u8 pad[0xD];
    /* 0x0D */ u8 soundCount;
    /* 0x0E */ u8 pad2[0x1A];
    /* 0x28 */ s32 sounds;
} SoundClass;
extern s32 mp_allocate_sound();
/*
 * Play the indexed sound from the moby's class with flags and full volume. Return its slot or -1
 * for missing data or failed playback.
 */
s32 mp_play_moby_sound(s32 index, s32 flags, struct Moby *moby) {
    SoundClass *soundClass;
    s32 slot;
    struct MpPlayMobyRecord *entry;
    if (moby == 0) return -1;
    soundClass = moby->pclass;
    if (soundClass == 0) return -1;
    if (soundClass->sounds == 0) return -1;
    if (index >= soundClass->soundCount) return -1;
    slot = mp_allocate_sound((u8 *)(soundClass->sounds + index * 32), flags, (u8 *)moby, 0, 0x400);
    if (slot >= 0) {
        entry = mp_sound_state + slot * 128;
        entry->moby = (s32)moby;
        entry->unk_CA = index;
        entry->unk_108 = -1;
    }
    return slot;
}
/* localdecomp:end mp_play_moby_sound */

LINKER_REMNANT("asm/mp_core/remnants", func_00294328);

/* localdecomp:start mp_set_sound_volume */

typedef struct {
    /* 0x00 */ u8 pad_00[0xCC];
    /* 0xCC */ u16 volume;
} SlotsSlot;

/*
 * Write volume to the indexed slot when below the 52-slot limit. Return 1 even when the write is
 * skipped.
 */
s32 mp_set_sound_volume(u32 index, s32 volume) {
    if (index < 0x34) {
        SlotsSlot *slot = (u8 *)&mp_sound_state[0] + index * 0x80;
        slot->volume = volume;
    }
    return 1;
}
/* localdecomp:end mp_set_sound_volume */

LINKER_REMNANT("asm/mp_core/remnants", func_00294360);
