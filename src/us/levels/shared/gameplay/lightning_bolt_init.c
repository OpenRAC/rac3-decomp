#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
} LightningBoltInitUnk00Entry;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
} LightningBoltInitUnk04Entry;



/* localdecomp:start func_L01_0034DF10 */
/*
 * Resets a lightning effect's state: zeroes 10 and 20 sixteen-byte entries (w = 1.0), clears its
 * counters and sets a field to 6.
 */
void lightning_bolt_init_us(struct LightningBoltObject *object) {
    struct LightningBoltRecord *state = object->unk_68;
    s32 index;
    for (index = 0; index < 10; index++) {
        ((LightningBoltInitUnk00Entry *)state->unk_00)[index].unk_00 = 0;
        ((LightningBoltInitUnk00Entry *)state->unk_00)[index].unk_04 = 0;
        ((LightningBoltInitUnk00Entry *)state->unk_00)[index].unk_08 = 0;
        ((LightningBoltInitUnk00Entry *)state->unk_00)[index].unk_0C = 1.0f;
    }
    for (index = 0; index < 20; index++) {
        ((LightningBoltInitUnk04Entry *)state->unk_04)[index].unk_00 = 0;
        ((LightningBoltInitUnk04Entry *)state->unk_04)[index].unk_04 = 0;
        ((LightningBoltInitUnk04Entry *)state->unk_04)[index].unk_08 = 0;
        ((LightningBoltInitUnk04Entry *)state->unk_04)[index].unk_0C = 1.0f;
    }
    state->unk_0C = 0;
    state->unk_1C = 6;
    state->unk_10 = 0;
    state->unk_14 = 0;
    state->unk_08 = 0;
}
/* localdecomp:end func_L01_0034DF10 */
