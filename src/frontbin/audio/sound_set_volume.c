#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/audio/sound_set_volume.h"
#include "structs/frontbin_records.h"
#include "structs/moby.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/audio_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void sound_reset(void);
extern s32 sound_set_volume(u32, s32);
extern void voice_update_callback();
extern void sound_slot_start_callback();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003A53E8 */
extern u8 sound_slots_base[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xCC];
    /* 0xCC */ u16 volume;
} SoundSetVolumeSlotBaseView;

/* Sets the volume scale of sound slot slot_index, ignoring indexes past the 52 slots. Always
   returns 1. */
s32 sound_set_volume(u32 slot_index, s32 volume) {
    if (slot_index < 0x34) {
        SoundSetVolumeSlotBaseView *slot_base = (u8 *)&sound_slots_base[0] + slot_index * 0x80;
        slot_base->volume = volume;
    }
    return 1;
}
/* localdecomp:end func_003A53E8 */

LINKER_REMNANT("asm/remnants", func_003A5410);

/* localdecomp:start func_003A5430 */
#include "vu0.h"
extern s32 front_sound_stop_timeout;
extern u8 front_sound_listener_history[];
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern void snd_queue_command_18(void);
extern s32 sce_gs_sync_v(s32);
extern void sound_records_reset_front(void);
/* Stops all sound: tells the sound library to stop, waits up to 180 frames for it to finish,
   then clears the listener history, the slots and the records at `front_sound_records`. */
void sound_reset(void) {
    s32 frames_left;
    s32 i;
    struct SoundResetSound *manager;
    func_13CA28();
    snd_Pump();
    snd_queue_command_18();
    front_sound_stop_timeout = 0xB4;
    while (snd_Pump() != 0) {
        sce_gs_sync_v(0);
        frames_left = front_sound_stop_timeout;
        if (frames_left == 0) break;
        front_sound_stop_timeout = frames_left - 1;
    }
    for (i = 3; i >= 0; i--) {
        qzero(front_sound_listener_history + i * 0x10);
    }
    manager = (struct SoundResetSound *)sound_slots_base;
    manager->unk_48 = 0;
    for (i = 0x33; i >= 0; i--) {
        manager->unk_C0 = 0;
        manager->unk_D0 = 0;
        manager = (struct SoundResetSound *)(manager->unk_80);
    }
    sound_records_reset_front();
}
/* localdecomp:end func_003A5430 */

/* localdecomp:start func_003A54F0 */
/* Completion callback: stores result in the word at address user_data, unless that is 0. */
void callback_store_result(s32 result, long user_data) {
    s32 *p = (s32 *)(u32)user_data;
    if (p != 0) {
        *p = result;
    }
}
/* localdecomp:end func_003A54F0 */

/* localdecomp:start func_003A5508 */
/* Callback for a started sound: stores the handle in the slot and marks a starting slot as
   playing, or frees the slot when the handle is 0. */
void sound_slot_start_callback(s32 handle, long slot_address) {
    struct SoundSlotStartRecord2 *slot = (struct SoundSlotStartRecord2 *)(s32)slot_address;
    if (slot != 0) {
        slot->handle = handle;
        if (handle != 0) {
            if (slot->unk_10 == 1) {
                slot->unk_10 = 2;
            }
        } else {
    slot->unk_1C = 0;
    slot->unk_40 = 0;
    slot->unk_10 = 0;
        }
    }
}
/* localdecomp:end func_003A5508 */

/* localdecomp:start func_003A5550 */
/* Callback for an updated or stopped sound: unless the slot has been reused since the request
   (its serial differs), stores the handle and frees the slot when the handle is 0. */
void voice_update_callback(s32 handle, long slot_address) {
    struct VoiceUpdateCallbackRecord2 *slot = (struct VoiceUpdateCallbackRecord2 *)(u32)slot_address;
    if (slot == 0) return;
    if (slot->unk_13 != slot->unk_4C) return;
    slot->handle = handle;
    if (handle == 0) {
        slot->unk_1C = 0;
        slot->unk_40 = 0;
        slot->unk_10 = 0;
    }
    slot->unk_13 = 0;
}
/* localdecomp:end func_003A5550 */

LINKER_REMNANT("asm/remnants", func_003A5590);

/* localdecomp:start func_003A5598 */
/*
 * Sets one field of record, chosen by field_id: 0 and 1 copy 16 bytes to +0x40 and +0x50, 2 sets
 * the float at +8, 3, 4 and 6 set the words, and 5 stores the pointer value itself.
 */
void sound_record_set_field_front(struct SoundRecordSetRecord *record, s32 field_id, s32 *value) {
    switch (field_id) {
    case 3:
        record->unk_0C = *value;
        break;
    case 0:
        *(vu0_q *)&record->unk_40 = *(vu0_q *)value;
        break;
    case 1:
        *(vu0_q *)&record->unk_50 = *(vu0_q *)value;
        break;
    case 2:
        record->unk_08 = *(f32 *)value;
        break;
    case 4:
        record->unk_10 = *value;
        break;
    case 5:
        record->unk_14 = value;
        break;
    case 6:
        record->unk_18 = *value;
        break;
    }
}
/* localdecomp:end func_003A5598 */

LINKER_REMNANT("asm/remnants", func_003A5618);

/* localdecomp:start func_003A5620 */
extern SoundRecord front_sound_records[];
/* Resets the 12 records at `front_sound_records` to their empty values. */
void sound_records_reset_front(void) {
    s32 i;
    for (i = 0; i < 12; i++) {
        SoundRecord *record = &front_sound_records[i];
        record->unk_00 = 0;
        record->unk_01 = -1;
        record->unk_02 = -1;
        record->unk_03 = -1;
        record->unk_0C = 0;
        record->unk_08 = 0;
        record->unk_04 = 0xFFFF;
        record->unk_10 = 0xFFFFFFFF;
        record->unk_14 = 0;
        record->unk_18 = -1;
    }
}
/* localdecomp:end func_003A5620 */

LINKER_REMNANT("asm/remnants", func_003A5688);

/* localdecomp:start func_003A56A0 */
extern s32 screen_ship_parts[];
extern void moby_remove(s32 p);
/* Removes the ship's part mobys listed in `screen_ship_parts` (20 entries) and clears the list. */
void ship_parts_remove_front(void) {
    s32 *part = screen_ship_parts;
    s32 i;
    for (i = 19; i >= 0; i--) {
        if (*part) moby_remove(*part);
        *part = 0;
        part++;
    }
}
/* localdecomp:end func_003A56A0 */

typedef struct ShipPartVars {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ void *unk_08;
} ShipPartVars;
extern struct Moby *D_0016C580_003A56F8[];
extern u32 ship_config;
extern s16 front_ship_body_classes[4];
extern s16 front_ship_single_part_class;
extern s16 front_ship_first_pair_class;
extern s16 front_ship_second_pair_class;
extern s16 front_ship_third_pair_class;
extern struct Moby *moby_spawn(s32, s32);
/* localdecomp:start func_003A56F8 */
/* from boot_elf's twin `create_ship_parts` (names through config/frontend_pairs.tsv) */
__asm__(".extern D_001D54D0, 16");
__asm__(".extern D_001D5BB0, 16");
__asm__(".extern D_001D5BB6, 16");
__asm__(".extern D_001D5BB8, 16");
__asm__(".extern D_001D5BBA, 16");
__asm__(".extern D_001D5BBC, 16");
/* Creates the nine part mobys of the ship (the moby at D_0016C580 when ship is 0), choosing the
   body class from the ship configuration and flagging the second of each pair (probably
   mirrored). */
void create_ship_parts(struct Moby *ship) {
    s16 *body_class;
    struct Moby **parts;
    s32 i;
    if (ship == 0) ship = D_0016C580_003A56F8[0];
    ship_parts_remove_front();
    ship->update_dist = 255;
    parts = (struct Moby **)screen_ship_parts;
    body_class = (s16 *)((u8 *)front_ship_body_classes + ((ship_config >> 1) & 6));
    parts[0] = moby_spawn(*body_class, 128);
    parts[1] = moby_spawn(*body_class, 128);
    parts[1]->mode_flags |= 0x8000;
    parts[2] = moby_spawn(front_ship_single_part_class, 128);
    parts[3] = moby_spawn(front_ship_first_pair_class, 128);
    parts[4] = moby_spawn(front_ship_first_pair_class, 128);
    parts[4]->mode_flags |= 0x8000;
    parts[5] = moby_spawn(front_ship_second_pair_class, 128);
    parts[6] = moby_spawn(front_ship_second_pair_class, 128);
    parts[6]->mode_flags |= 0x8000;
    parts[7] = moby_spawn(front_ship_third_pair_class, 128);
    parts[8] = moby_spawn(front_ship_third_pair_class, 128);
    parts[8]->mode_flags |= 0x8000;
    for (i = 0; parts[i] != 0; i++) {
        if (parts[i]->metal_dist != 0) parts[i]->metal_dist = 8;
        parts[i]->mode_flags |= 0x124;
        parts[i]->draw_dist = 0x1FF;
        ((struct ShipPartVars *)parts[i]->pvar)->unk_08 = (u8 *)parts[i]->pvar + 0x30;
    }
    ship->mode_flags |= 0x20;
    ((struct ShipPartVars *)ship->pvar)->unk_08 = (u8 *)ship->pvar + 0x30;
}
/* localdecomp:end func_003A56F8 */
