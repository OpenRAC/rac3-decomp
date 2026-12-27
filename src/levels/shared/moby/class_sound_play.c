#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_L01_004AAC98 */
extern u8 moby_class_slots_l01[];
extern u8 *moby_class_table[];
extern u8 sound_slots_base[];
extern s32 sound_start(u8 *a0, s32 a1, s32 a2, s32 a3, s32 t0);
/* Plays sound `sound_index` from the sound table of moby class `class_id` on `owner` at full
   volume, and records the sound and class in the slot. Returns the slot, or -1 if the class has
   no such sound or none could be started. */
s32 class_sound_play(s32 sound_index, s32 flags, s32 owner, s32 class_id) {
    struct ClassSoundPlayClassData *class_data = moby_class_table[moby_class_slots_l01[class_id]];
    u8 *sounds;
    s32 slot;
    struct ClassSoundPlaySlotBase *slot_base;
    if (class_data == 0) {
        return -1;
    }
    sounds = class_data->unk_28;
    if (sounds == 0) {
        return -1;
    }
    if (sound_index >= class_data->unk_0D) {
        return -1;
    }
    slot = sound_start(sounds + sound_index * 32, flags, owner, 0, 1024);
    if (slot >= 0) {
        slot_base = sound_slots_base + slot * 128;
        slot_base->owner = owner;
        slot_base->sound_index = sound_index;
        slot_base->class_id = class_id;
    }
    return slot;
}
/* localdecomp:end func_L01_004AAC98 */
