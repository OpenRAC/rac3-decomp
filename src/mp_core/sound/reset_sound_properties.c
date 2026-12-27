#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_reset_sound_properties(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_reset_sound_properties */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ s8 firstIndex;
    /* 0x02 */ s8 secondIndex;
    /* 0x03 */ s8 thirdIndex;
    /* 0x04 */ u16 slot;
    /* 0x06 */ u16 reserved;
    /* 0x08 */ s32 scalarBits;
    /* 0x0C */ s32 flags;
    /* 0x10 */ u32 property4;
    /* 0x14 */ s32 object;
    /* 0x18 */ s32 property6;
    /* 0x1C */ u8 pad[0x60-0x1C];
} SoundProperties;
extern SoundProperties mp_sound_properties[];
/*
 * Initialize twelve auxiliary sound records. Clear active state and use negative sentinels for
 * unassigned indices.
 */
void mp_reset_sound_properties(void) {
    s32 index;
    for (index = 0; index < 12; index++) {
        SoundProperties *record = &mp_sound_properties[index];
        record->active = 0;
        record->firstIndex = -1;
        record->secondIndex = -1;
        record->thirdIndex = -1;
        record->flags = 0;
        record->scalarBits = 0;
        record->slot = 0xFFFF;
        record->property4 = 0xFFFFFFFF;
        record->object = 0;
        record->property6 = -1;
    }
}
/* localdecomp:end mp_reset_sound_properties */

LINKER_REMNANT("asm/mp_core/remnants", func_00294540);
