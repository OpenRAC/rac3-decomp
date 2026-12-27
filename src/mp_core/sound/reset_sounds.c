#include "common.h"
#include "structs/mp_core_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_reset_sounds */
#include "vu0.h"

extern u8 mp_sound_state[];
extern u8 mp_listener_history[];
extern s32 mp_sound_stop_timeout;
extern void sound_before_pump_stub(void);
extern s32 sound_pump(void);
extern void sound_stop_all(void);
extern s32 mp_sce_gs_sync_v(s32);
extern void mp_reset_sound_properties(void);

/*
 * Request a stop and wait up to 180 polls. Clear listener history, sound handles and auxiliary
 * slots for the level change.
 */
void mp_reset_sounds(void) {
    s32 index;
    struct MpResetSoundsSlot *slot;

    sound_before_pump_stub();
    sound_pump();
    sound_stop_all();
    mp_sound_stop_timeout = 0xB4;
    while (sound_pump() != 0) {
        mp_sce_gs_sync_v(0);
        if (mp_sound_stop_timeout == 0) {
            break;
        }
        mp_sound_stop_timeout--;
    }
    for (index = 3; index >= 0; index--) {
        qzero(mp_listener_history + index * 0x10);
    }
    slot = (struct MpResetSoundsSlot *)mp_sound_state;
    slot->unk_48 = 0;
    for (index = 0x33; index >= 0; index--) {
        slot->unk_C0 = 0;
        slot->unk_D0 = 0;
        slot = (struct MpResetSoundsSlot *)((u8 *)slot + 0x80);
    }
    mp_reset_sound_properties();
}
/* localdecomp:end mp_reset_sounds */
TEXT_PADDING(2);

/* The switch starts at 00294450, like the boot routine at 003A5998. */
LINKER_REMNANT("asm/mp_core/remnants", func_00294448);

/* localdecomp:start mp_set_sound_property */
typedef unsigned int Q_00294450 __attribute__((mode(TI)));

/*
 * Set the property selected by type on object. Types 0 and 1 copy vectors. Type 5 stores the
 * supplied pointer itself.
 */
void mp_set_sound_property(struct MpSetSoundObject *object, u32 property, void *value) {
    switch (property) {
    case 3:
        object->unk_0C = *(s32 *)value;
        break;
    case 0:
        *(vu0_q *)&object->unk_40 = *(Q_00294450 *)value;
        break;
    case 1:
        *(vu0_q *)&object->unk_50 = *(Q_00294450 *)value;
        break;
    case 2:
        object->unk_08 = *(f32 *)value;
        break;
    case 4:
        object->unk_10 = *(s32 *)value;
        break;
    case 5:
        object->unk_14 = value;
        break;
    case 6:
        object->unk_18 = *(s32 *)value;
        break;
    }
}
/* localdecomp:end mp_set_sound_property */
LINKER_REMNANT("asm/mp_core/remnants", func_002944D0);
