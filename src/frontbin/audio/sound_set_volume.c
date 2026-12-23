#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/audio/sound_set_volume.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void sound_reset(void);
extern s32 sound_set_volume(u32, s32);
extern void voice_update_callback();
extern void sound_slot_start_callback();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003A53E8 */
extern u8 sound_slots_base[];
/* Sets the volume scale of sound slot slot_index, ignoring indexes past the 52 slots. Always
   returns 1. */
s32 sound_set_volume(u32 slot_index, s32 volume) {
    if (slot_index < 0x34) {
        u8 *slot_base = (u8 *)&sound_slots_base[0] + slot_index * 0x80;
        *(u16 *)(slot_base + 0xcc) = volume;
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
    u8 *manager;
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
    manager = sound_slots_base;
    *(s32 *)(manager + 0x48) = 0;
    for (i = 0x33; i >= 0; i--) {
        *(s32 *)(manager + 0xC0) = 0;
        *(u8 *)(manager + 0xD0) = 0;
        manager += 0x80;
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
    u8 *slot = (u8 *)(s32)slot_address;
    if (slot != 0) {
        *(s32 *)slot = handle;
        if (handle != 0) {
            if (slot[0x10] == 1) {
                slot[0x10] = 2;
            }
        } else {
    *(s32 *)(slot + 0x1C) = 0;
    *(s32 *)(slot + 0x40) = 0;
    slot[0x10] = 0;
        }
    }
}
/* localdecomp:end func_003A5508 */

/* localdecomp:start func_003A5550 */
/* Callback for an updated or stopped sound: unless the slot has been reused since the request
   (its serial differs), stores the handle and frees the slot when the handle is 0. */
void voice_update_callback(s32 handle, long slot_address) {
    u8 *slot = (u8 *)(u32)slot_address;
    if (slot == 0) return;
    if (slot[0x13] != *(s32 *)(slot + 0x4C)) return;
    *(s32 *)slot = handle;
    if (handle == 0) {
        *(s32 *)(slot + 0x1C) = 0;
        *(s32 *)(slot + 0x40) = 0;
        slot[0x10] = 0;
    }
    slot[0x13] = 0;
}
/* localdecomp:end func_003A5550 */

LINKER_REMNANT("asm/remnants", func_003A5590);

/* localdecomp:start func_003A5598 */
/* Sets one field of record, chosen by field_id: 0 and 1 copy 16 bytes to +0x40 and +0x50, 2 sets
   the float at +8, 3, 4 and 6 set the words at +0xC, +0x10 and +0x18, and 5 stores the pointer
   value itself at +0x14. */
void sound_record_set_field_front(u8 *record, s32 field_id, s32 *value) {
    switch (field_id) {
    case 3:
        *(s32 *)(record + 0xC) = *value;
        break;
    case 0:
        *(u128_t *)(record + 0x40) = *(u128_t *)value;
        break;
    case 1:
        *(u128_t *)(record + 0x50) = *(u128_t *)value;
        break;
    case 2:
        *(f32 *)(record + 8) = *(f32 *)value;
        break;
    case 4:
        *(s32 *)(record + 0x10) = *value;
        break;
    case 5:
        *(s32 **)(record + 0x14) = value;
        break;
    case 6:
        *(s32 *)(record + 0x18) = *value;
        break;
    }
}
/* localdecomp:end func_003A5598 */

LINKER_REMNANT("asm/remnants", func_003A5618);

/* localdecomp:start func_003A5620 */
typedef struct { u8 x0; s8 x1; s8 x2; s8 x3; u16 x4; u16 x6; s32 x8; s32 xC; u32 x10; s32 x14; s32 x18; u8 pad[0x60-0x1C]; } SoundRecord;
extern SoundRecord front_sound_records[];
/* Resets the 12 records at `front_sound_records` to their empty values. */
void sound_records_reset_front(void) {
    s32 i;
    for (i = 0; i < 12; i++) {
        SoundRecord *record = &front_sound_records[i];
        record->x0 = 0;
        record->x1 = -1;
        record->x2 = -1;
        record->x3 = -1;
        record->xC = 0;
        record->x8 = 0;
        record->x4 = 0xFFFF;
        record->x10 = 0xFFFFFFFF;
        record->x14 = 0;
        record->x18 = -1;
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

typedef struct ShipPartVars { u8 pad[8]; void *f8; } ShipPartVars;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; ShipPartVars *f68; } ShipPartMoby;
typedef struct { ShipPartMoby *f0; u8 pad[0x40]; } ShipState;
extern ShipState D_0016C580_003A56F8;
extern u32 ship_config;
extern s16 front_ship_body_classes[4];
extern s16 front_ship_single_part_class;
extern s16 front_ship_first_pair_class;
extern s16 front_ship_second_pair_class;
extern s16 front_ship_third_pair_class;
extern ShipPartMoby *moby_spawn(s32, s32);
/* localdecomp:start func_003A56F8 */
/* from boot_elf's twin func_003A5AF8 (names through config/frontend_pairs.tsv) */
__asm__(".extern D_001D54D0, 16");
__asm__(".extern D_001D5BB0, 16");
__asm__(".extern D_001D5BB6, 16");
__asm__(".extern D_001D5BB8, 16");
__asm__(".extern D_001D5BBA, 16");
__asm__(".extern D_001D5BBC, 16");
/* Creates the nine part mobys of the ship (the moby at D_0016C580 when ship is 0), choosing the
   body class from the ship configuration and flagging the second of each pair (probably
   mirrored). */
void create_ship_parts(ShipPartMoby *ship) {
    s16 *body_class;
    ShipPartMoby **parts;
    s32 i;
    if (ship == 0) ship = D_0016C580_003A56F8.f0;
    ship_parts_remove_front();
    ship->f30 = 255;
    parts = (ShipPartMoby **)screen_ship_parts;
    body_class = (s16 *)((u8 *)front_ship_body_classes + ((ship_config >> 1) & 6));
    parts[0] = moby_spawn(*body_class, 128);
    parts[1] = moby_spawn(*body_class, 128);
    parts[1]->f34 |= 0x8000;
    parts[2] = moby_spawn(front_ship_single_part_class, 128);
    parts[3] = moby_spawn(front_ship_first_pair_class, 128);
    parts[4] = moby_spawn(front_ship_first_pair_class, 128);
    parts[4]->f34 |= 0x8000;
    parts[5] = moby_spawn(front_ship_second_pair_class, 128);
    parts[6] = moby_spawn(front_ship_second_pair_class, 128);
    parts[6]->f34 |= 0x8000;
    parts[7] = moby_spawn(front_ship_third_pair_class, 128);
    parts[8] = moby_spawn(front_ship_third_pair_class, 128);
    parts[8]->f34 |= 0x8000;
    for (i = 0; parts[i] != 0; i++) {
        if (parts[i]->f63 != 0) parts[i]->f63 = 8;
        parts[i]->f34 |= 0x124;
        parts[i]->f32 = 0x1FF;
        parts[i]->f68->f8 = (u8 *)parts[i]->f68 + 0x30;
    }
    ship->f34 |= 0x20;
    ship->f68->f8 = (u8 *)ship->f68 + 0x30;
}
/* localdecomp:end func_003A56F8 */
