#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_reset_sound_properties(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_reset_sound_properties */
#include "vu0.h"
typedef struct { u8 active; s8 firstIndex; s8 secondIndex; s8 thirdIndex; u16 slot; u16 reserved; s32 scalarBits; s32 flags; u32 property4; s32 object; s32 property6; u8 pad[0x60-0x1C]; } SoundProperties;
extern SoundProperties mp_sound_properties[];
/* mp_reset_sound_properties: Initialize twelve auxiliary sound records. Clear active state and
   use negative sentinels for unassigned indices. */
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
