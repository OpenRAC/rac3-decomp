#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/shared_collision_records.h"
#include "structs/sound.h"
#include "vu0.h"
#include "structs/globals_system.h"


/* localdecomp:start func_L04_004BB1A0 */
extern u8 *line_sound_alloc(void);
extern void sound_record_set_field_front(u8 *p, s32 i, s32 v);
extern struct LineSounds line_sounds_marcadia[];

/* Creates a line-sound record and sets fields from n / 2 (field id, value pointer) pairs.
   Returns a handle (slot in the high half, id in the low half), or -1 if n is odd or no record
   is free. */
u32 line_sound_create(s32 count, s32 *pairs) {
    struct LineSoundSetSourceRecord *record;
    s32 i;
    u32 handle;

    if (count & 1) {
        handle = -1;
    } else {
        record = (struct LineSoundSetSourceRecord *)line_sound_alloc();
        if (record != 0 && count > 0) {
            i = 0;
            do {
                i += 2;
                sound_record_set_field_front((u8 *)record, pairs[0], pairs[1]);
                pairs += 2;
            } while (i < count);
        }
        handle = -1;
        if (record != 0) {
            handle = record->unk_04 | ((u32)((u8 *)record - (u8 *)line_sounds_marcadia) / 96 << 16);
        }
    }
    return handle;
}
/* localdecomp:end func_L04_004BB1A0 */

/* localdecomp:start func_L04_004BB268 */
extern u32 line_sound_create(s32, s32 *);

/* Creates a line-sound record with no fields set; callers read the new handle from the return
   register. */
void line_sound_create_empty(void) {
    line_sound_create(0, 0);
}
/* localdecomp:end func_L04_004BB268 */

/* localdecomp:start func_L04_004BB288 */
/* Sets the radius of the line sound with this handle. Returns 0 if the handle is stale. */
s32 line_sound_set_radius(u32 handle, f32 radius) {
    u32 slot = handle >> 16;
    struct LineSounds *found = 0;
    if (slot < 12) {
        struct LineSounds *record = &line_sounds_marcadia[slot];
        if (record->active != 0 && record->id == (handle & 0xFFFF)) found = record;
    }
    if (found) {
        found->radius = radius;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_004BB288 */

/* localdecomp:start func_L04_004BB2E0 */
/* Sets the two endpoints of the line sound with this handle. Returns 0 if the handle is stale. */
s32 line_sound_set_ends(u32 handle, vu0_q *start, vu0_q *end) {
    u32 slot = handle >> 16;
    struct LineSounds *found = 0;
    if (slot < 12) {
        struct LineSounds *record = &line_sounds_marcadia[slot];
        if (record->active != 0 && record->id == (handle & 0xFFFF)) found = record;
    }
    if (found) {
        found->unk_40 = *start;
        found->unk_50 = *end;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_004BB2E0 */

/* localdecomp:start func_L04_004BB348 */
/*
 * Sets the three words of the line sound with this handle (the second is the owning moby). Returns
 * 0 if the handle is stale.
 */
s32 line_sound_set_source(u32 handle, s32 value_10, s32 owner, s32 value_18) {
    struct LineSoundSetFound *found = 0;
    u32 slot = handle >> 16;
    if (slot < 12) {
        struct LineSoundSetSourceRecord *record = ((u8 *)&line_sounds_marcadia) + slot * 96;
        if (record->unk_00 != 0 && record->unk_04 == (handle & 0xFFFF)) {
            found = record;
        }
    }
    if (found != 0) {
        found->unk_10 = value_10;
        found->owner = owner;
        found->unk_18 = value_18;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_004BB348 */

/* localdecomp:start func_L04_004BB3A8 */
extern u8 sound_slots_base[];
extern void sound_stop(s32);

/* Frees the line sound with this handle and stops those of its three sound slots that still
   belong to its owner. Returns 0 if the handle is stale. */
s32 line_sound_release(u32 handle) {
    u32 slot = handle >> 16;
    struct LineSounds *found = 0;
    s32 sound_index;
    struct SoundSlot *sound_slot;

    if (slot < 12) {
        struct LineSounds *record = &((struct LineSounds *)&line_sounds_marcadia)[slot];
        if (record->active != 0) {
            if (record->id == (handle & 0xFFFF)) {
                found = record;
            }
        }
    }
    if (found == 0) {
        return 0;
    }
    found->active = 0;
    sound_index = found->unk_01;
    if (sound_index != -1) {
        sound_slot = sound_slots_base + sound_index * 128;
        if (sound_slot->owner == found->unk_14 && sound_slot->state != 0) {
            sound_stop(sound_index);
        }
    }
    found->unk_01 = -1;
    sound_index = found->unk_02;
    if (sound_index != -1) {
        sound_slot = sound_slots_base + sound_index * 128;
        if (sound_slot->owner == found->unk_14 && sound_slot->state != 0) {
            sound_stop(sound_index);
        }
    }
    found->unk_02 = -1;
    sound_index = found->unk_03;
    if (sound_index != -1) {
        sound_slot = sound_slots_base + sound_index * 128;
        if (sound_slot->owner == found->unk_14 && sound_slot->state != 0) {
            sound_stop(sound_index);
        }
    }
    found->unk_03 = -1;
    return 1;
}
/* localdecomp:end func_L04_004BB3A8 */
