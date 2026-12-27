#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_sounds_stop_mp.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"
#include "structs/boot_elf_records.h"
#include "structs/sound.h"
#include "structs/camera.h"
#include "structs/globals_moby.h"

typedef struct {
    u8 pad0[0x1C];
    u8 *owner;
    u8 pad20[0x38];
    s32 flags;
    u8 pad5C[0x24];
} E_005F2FF8;

/* localdecomp:start func_L39_005F2FF8 */
extern E_005F2FF8 mp_sound_slots[];
extern void sound_stop_mp(s32);

/*
 * Stops the sounds attached to a moby; with only_flagged set, only those with flag 4. Also clears
 * the moby's byte to 0xFF.
 */
void moby_sounds_stop_mp(struct Moby *moby, s32 only_flagged) {
    E_005F2FF8 *sound;
    s32 i;

    if (moby != 0) {
        sound = mp_sound_slots;
        for (i = 0; i < 52; i++) {
            if (moby == sound->owner) {
                if (only_flagged == 0 || (sound->flags & 4)) {
                    sound_stop_mp(i);
                }
            }
            sound++;
        }
        moby->sound_slot = 0xFF;
    }
}
/* localdecomp:end func_L39_005F2FF8 */

/* localdecomp:start func_L39_005F3088 */
extern u8 mp_sound_block_005F3088[];

/* Stops a sound slot: one waiting to start (state 7) is freed at once, an active one is marked
   to be stopped (state 4). */
void sound_stop_mp(s32 slot) {
    struct SoundSlot *sound;
    s32 state;
    if ((u32)slot < 0x34) {
        sound = mp_sound_block_005F3088 + slot * 0x80;
        state = sound->state;
        if (state == 7) {
            sound->owner = 0;
            sound->unk_100 = 0;
            sound->state = 0;
            return;
        }
        if (state != 0 && state != 6) {
            sound->state = 4;
        }
    }
}
/* localdecomp:end func_L39_005F3088 */

/* localdecomp:start func_L39_005F30E0 */
typedef struct {
    u8 pad0[128];
    struct MpSoundBlockUnk80 e[52];
} T_5F09E0;
extern T_5F09E0 mp_sound_block;
/* Returns the first free sound slot, or -1; without a moby only slots 0 to 41 are searched. */
s32 sound_find_free_slot_mp(s32 moby) {
    s32 limit = moby == 0 ? 42 : 52;
    s32 i;
    for (i = 0; i < limit; i++) {
        if (mp_sound_block.e[i].unk_50 == 0) {
            break;
        }
    }
    return i == limit ? -1 : i;
}
/* localdecomp:end func_L39_005F30E0 */

/* localdecomp:start func_L39_005F3138 */
#include "vu0.h"

typedef struct {
    u32 unk_00;
    u8 *sound_def;
    s16 unk_08;
    s16 unk_0A;
    s16 volume;
    s16 unk_0E;
    u8 unk_10;
    u8 unk_11[2];
    u8 unk_13;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    vu0_v4 position;
    vu0_v4 unk_30;
    s32 unk_40;
    u8 unk_44[0xC];
    f32 unk_50;
    s32 unk_54;
    s32 flags;
    u8 unk_5C[0x24];
} SoundSlotMp;
typedef struct {
    u8 unk_00[0xC0];
    SoundSlotMp s[52];
} SoundStateMp;

extern SoundStateMp mp_sound_block_005F3138;
extern struct GameCamera mp_game_cameras[];
extern s32 mp_last_local_player_index;
__asm__(".extern D_L39_00242914, 16");
extern s32 mp_sound_volume_reduction;
__asm__(".extern D_L39_002410E8, 16");
extern u8 D_001D8704_sda;
extern f32 vec_distance(void *, void *);
extern s32 sound_volume_at_distance(void *, s32, f32, f32, f32);
extern s32 sound_volume_at(void *, void *, void *, void *);
extern s32 rand_below_mp(s32);
extern s32 sound_find_free_slot_mp(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ vu0_v4 unk_E0;
} MobySoundsStopMpMpSoundBlock;


/* Starts a sound from its definition at a moby or position: fills a free slot and picks a random
   pitch in range. Returns the slot, or -1 if it cannot be heard or no slot is free. */
s32 sound_start_mp(void *def, s32 flags, void *moby, s32 position, s32 volume) {
    struct SoundStartSoundDef *sound_def = def;
    struct Moby *owner = moby;
    s32 audible_volume = 0;
    s32 slot;
    s32 i;
    s32 v;
    s32 is_global = sound_def->unk_18 == 0;

    if ((flags & 4) ? is_global : (is_global ^ 1) != 0) {
        return -1;
    }
    slot = sound_find_free_slot_mp((s32)owner);
    if (slot >= 0) {
        mp_sound_block_005F3138.s[slot].unk_54 = 0;
        mp_sound_block_005F3138.s[slot].sound_def = sound_def;
        mp_sound_block_005F3138.s[slot].unk_08 = sound_def->unk_1A;
        mp_sound_block_005F3138.s[slot].unk_0A = -1;
        mp_sound_block_005F3138.s[slot].unk_50 = -1.0f;
        mp_sound_block_005F3138.s[slot].volume = volume;
        mp_sound_block_005F3138.s[slot].unk_1C = 0;
        mp_sound_block_005F3138.s[slot].unk_40 = 0;
        qzero(&mp_sound_block_005F3138.s[slot].unk_30);
        if (position != 0 || owner != 0) {
            if (owner != 0) {
                *(vu0_v4 *)&((MobySoundsStopMpMpSoundBlock *)((u8 *)&mp_sound_block_005F3138 + slot * 128))->unk_E0 = owner->position;
                mp_sound_block_005F3138.s[slot].position.z += 1.0f;
            } else {
                *(vu0_v4 *)&((MobySoundsStopMpMpSoundBlock *)((u8 *)&mp_sound_block_005F3138 + slot * 128))->unk_E0 = *(vu0_v4 *)position;
            }
        } else {
            flags |= 0x11;
            qzero(&mp_sound_block_005F3138.s[slot].position);
        }
        if (!(flags & 0x10)) {
            if (mp_last_local_player_index != 0) {
                for (i = 0; i < mp_last_local_player_index + 1; i++) {
                    f32 d = vec_distance(&mp_sound_block_005F3138.s[slot].position, &mp_game_cameras[i]);
                    f32 *q = (f32 *)mp_sound_block_005F3138.s[slot].sound_def;
                    audible_volume += sound_volume_at_distance(q, 1, d, q[0], q[1]);
                }
                {
                    s32 lim = 0x400 - mp_sound_volume_reduction;
                    if (audible_volume >= lim) {
                        audible_volume = lim;
                    }
                }
            } else {
                audible_volume = sound_volume_at(&mp_sound_block_005F3138.s[slot], &mp_sound_block_005F3138.s[slot].position, 0, 0);
            }
        } else {
            audible_volume = volume;
        }
        if (audible_volume < 0x20) {
            return -1;
        }
        mp_sound_block_005F3138.s[slot].flags = flags;
        mp_sound_block_005F3138.s[slot].unk_10 = 7;
        mp_sound_block_005F3138.s[slot].unk_0E = 0;
        v = sound_def->pitch_low == sound_def->unk_10 ? sound_def->pitch_low : rand_below_mp(sound_def->pitch_low - sound_def->unk_10) + sound_def->unk_10;
        mp_sound_block_005F3138.s[slot].unk_14 = v;
        mp_sound_block_005F3138.s[slot].unk_00 = -1;
        mp_sound_block_005F3138.s[slot].unk_18 = 0;
        mp_sound_block_005F3138.s[slot].unk_13 = D_001D8704_sda++;
    } else {
        slot = -1;
    }
    return slot;
}
/* localdecomp:end func_L39_005F3138 */

/* localdecomp:start func_L39_005F33E0 */
extern s32 sound_start_mp(void *, s32, void *, s32, s32);

/* Plays sound number index from a moby's class sound list on that moby. Returns the slot or -1. */
s32 moby_play_sound_mp(s32 index, s32 flags, struct Moby *moby) {
    s32 class_data;
    s32 sound_table;
    s32 slot;
    struct MobyPlaySoundRecord *sound;

    if (moby == 0) {
        return -1;
    }
    class_data = (s32)moby->pclass;
    if (class_data == 0) {
        return -1;
    }
    sound_table = ((struct MobyPlaySoundClassData *)class_data)->sound_table;
    if (sound_table == 0) {
        return -1;
    }
    class_data = ((struct MobyPlaySoundClassData *)class_data)->class_data;
    if (index >= class_data) {
        return -1;
    }
    slot = sound_start_mp((u8 *)(sound_table + index * 32), flags, moby, 0, 1024);
    if (slot >= 0) {
        sound = (u8 *)&mp_sound_block + slot * 128;
        sound->moby = (s32)moby;
        sound->sound_index = index;
        sound->unk_108 = -1;
    }
    return slot;
}
/* localdecomp:end func_L39_005F33E0 */

/* localdecomp:start func_L39_005F3488 */
extern u8 mp_moby_class_slot_by_id[];
extern char *mp_moby_class_headers[];

/* Plays sound number index from the sound list of class number kind at an object. Returns the
   slot or -1. */
s32 class_sound_play_mp(s32 index, s32 flags, struct Moby *moby, s32 class_id) {
    struct ClassSoundPlayClassData *header = (struct ClassSoundPlayClassData *)mp_moby_class_headers[mp_moby_class_slot_by_id[class_id]];
    char *sound_table;
    s32 slot;
    struct ClassSoundPlayRecord *sound;

    if (header == 0) {
        return -1;
    }
    sound_table = header->unk_28;
    if (sound_table == 0) {
        return -1;
    }
    if (index >= (u8)*(s8 *)&header->unk_0D) {
        return -1;
    }
    slot = sound_start_mp(sound_table + index * 32, flags, moby, 0, 0x400);
    if (slot >= 0) {
        sound = (u8 *)&mp_sound_block + slot * 128;
        sound->moby = moby;
        sound->sound_index = index;
        sound->class_id = class_id;
    }
    return slot;
}
/* localdecomp:end func_L39_005F3488 */

/* localdecomp:start func_L39_005F3548 */
extern u8 mp_sound_state[];
extern u8 *mp_level_sound_defs;
__asm__(".extern D_L39_0024BB6C, 16");
extern s32 mp_level_sound_count;
__asm__(".extern D_L39_00242918, 16");


/* Plays sound number index from the level's sound list, optionally on an object. Returns the
   slot or -1. */
s32 level_sound_play_mp(s32 index, s32 flags, struct Moby *moby) {
    s32 slot;
    struct LevelSoundPlaySlotData *sound;
    if (mp_level_sound_defs == 0) return -1;
    if (index >= mp_level_sound_count) {
        return -1;
    }
    slot = sound_start_mp(mp_level_sound_defs + index * 32, flags, moby, 0, 0x400);
    if (slot >= 0) {
        sound = (struct LevelSoundPlaySlotData *)(mp_sound_state + slot * 0x80);
        sound->moby = moby;
        sound->sound_index = index;
    }
    return slot;
}
/* localdecomp:end func_L39_005F3548 */
