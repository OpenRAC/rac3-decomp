#include "common.h"
#include "names/us/levels/level_21.h"
#include "structs/obani_draco_records.h"

/* localdecomp:start func_L21_003AFDA8 */
extern s32 func_L21_003E4720(void *);
extern void func_L21_0040F5A0(void *);
extern void func_L21_003DB978(void *, void *);
extern void obani_shockwave_damage_us(void *, void *);
extern u8 D_L21_003B0358[];

/*
 * Per-frame update of a moby with a tick counter: when the +0x78 timer is running and finishes it
 * calls func_L21_0040F5A0, after 121 ticks it starts the timer at 0xF, else it calls
 * `obani_shockwave_damage_us`; then registers a draw callback.
 */
void obani_shockwave_update_us(struct ObaniShockwaveRecord *object) {
    struct ObaniShockwaveState *state = object->unk_68;
    state->unk_7A = state->unk_7A + 1;
    if (state->unk_78 != 0 && func_L21_003E4720(&state->unk_78) != 0) {
        func_L21_0040F5A0(object);
        return;
    }
    if ((s16)state->unk_7A >= 0x79 && state->unk_78 == 0) {
        state->unk_78 = 0xF;
    } else {
        obani_shockwave_damage_us(object, state);
    }
    func_L21_003DB978(D_L21_003B0358, object);
}
/* localdecomp:end func_L21_003AFDA8 */
