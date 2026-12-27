#include "common.h"
#include "names/us/levels/level_07.h"
#include "structs/moby.h"
#include "structs/annihilation_nation_records.h"

/* localdecomp:start func_L07_0030FBB8 */
extern s32 func_L07_0040C3A0(void *);
extern void func_L07_00436AE0(void *);
extern void func_L07_004039F8(void *, void *);
extern void func_L07_004A5C50(s32, void *);
extern void cone_wave_damage_us(void *, void *);
extern u8 D_L07_003101E8[];

/*
 * Per-frame update of a moby with a timer (f32) that counts up: plays sound 0x10 and removes the
 * moby when the +0x74 check finishes, else starts it after 120 ticks or calls
 * `cone_wave_damage_us`, then registers a draw callback.
 */
void cone_wave_update_us(struct Moby *object) {
    struct ConeWaveState *state = object->pvar;
    state->unk_78 = state->unk_78 + 1.0f;
    if (state->unk_74 != 0 && func_L07_0040C3A0(&state->unk_74) != 0) {
        func_L07_004A5C50(0x10, object);
        func_L07_00436AE0(object);
        return;
    }
    if (state->unk_78 > 120.0f && state->unk_74 == 0) {
        state->unk_74 = 0xF;
    } else {
        cone_wave_damage_us(object, state);
    }
    func_L07_004039F8(D_L07_003101E8, object);
}
/* localdecomp:end func_L07_0030FBB8 */
