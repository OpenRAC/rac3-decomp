#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L01_004AB040);

/* localdecomp:start func_L01_004AB048 */
extern u8 sound_slots_base[];

/* Stores `value` in sound slot `slot` at +0x14, which the sound update passes to the driver when
   it plays the voice (probably a pitch offset). Always returns 1. */
s32 func_L01_004AB048(u32 slot, s32 value) {
    if (slot < 0x34) {
        u8 *sound_state = sound_slots_base;
        *(s32 *)(sound_state + slot * 128 + 0xd4) = value;
    }
    return 1;
}
/* localdecomp:end func_L01_004AB048 */

/* localdecomp:start func_L01_004AB070 */
typedef struct { s32 id; s32 val; } LookupEntry;
extern LookupEntry lookup_record_table[];
typedef struct { s16 id; s16 idx; s32 val; } LookupRecord;
/* Looks up the record's id in the -1 terminated table at `lookup_record_table` and stores the entry's
   index and value in the record; an unknown id gets the terminator's. */
void func_L01_004AB070(LookupRecord *record) {
    s32 i;
    for (i = 0; lookup_record_table[i].id != -1 && lookup_record_table[i].id != record->id; i++) {
    }
    record->idx = i;
    record->val = lookup_record_table[i].val;
}
/* localdecomp:end func_L01_004AB070 */

/* localdecomp:start func_L01_004AB0E0 */
extern u8 sound_slots_base[];
typedef struct Ent144 {
    s32 a;
    void (*fn)(struct Ent144 *);
    u8 pad[136];
} Ent144;

typedef struct {
    u8 used;
    u8 pad[95];
} Ent96;

typedef struct {
    u8 pad[184];
    s32 count;
    Ent144 *ents;
} Mgr;

extern Ent96 line_sound_emitters[12];
extern void line_sound_emitter_update(Ent96 *);

/* Per-frame update of the sound emitters: calls each registered emitter's callback, then updates
   the 12 line emitters in use. */
void sound_emitters_update(void) {
    s32 i;

    for (i = 0; i < (*(Mgr *)&sound_slots_base).count; i++) {
        if ((*(Mgr *)&sound_slots_base).ents[i].fn != 0) {
            (*(Mgr *)&sound_slots_base).ents[i].fn(&(*(Mgr *)&sound_slots_base).ents[i]);
        }
    }
    for (i = 0; i < 12; i++) {
        if (line_sound_emitters[i].used != 0) {
            line_sound_emitter_update(&line_sound_emitters[i]);
        }
    }
}
/* localdecomp:end func_L01_004AB0E0 */

/* localdecomp:start func_L01_004AB188 */
typedef struct {
    unsigned char prefix_00[0x40];
    unsigned char selector_40;
    unsigned char axis_41;
    unsigned char mode_42;
    unsigned char dirty_43;
    unsigned char pad_44[0xB0 - 0x44];
    unsigned int value_B0;
    int value_B4;
} SoundReverbState;

/* from rac2-decomp's func_L00_0035F8D0 */
void func_L01_004AB188(int requester, int reverb_type, int depth, int delay, int feedback)
{
    SoundReverbState *state = sound_slots_base;
    state->value_B0 = requester;
    if (state->selector_40 != reverb_type) {
        state->selector_40 = reverb_type;
        state->dirty_43 |= 1;
    }
    if (state->value_B4 != depth) {
        state->value_B4 = depth;
        state->dirty_43 |= 4;
    }
    if (state->axis_41 != delay || state->mode_42 != feedback) {
        state->mode_42 = feedback;
        state->axis_41 = delay;
        state->dirty_43 |= 2;
    }
}
/* localdecomp:end func_L01_004AB188 */
