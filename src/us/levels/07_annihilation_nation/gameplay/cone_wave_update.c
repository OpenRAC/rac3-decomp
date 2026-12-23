#include "common.h"
#include "names/us/levels/level_07.h"

/* localdecomp:start func_L07_0030FBB8 */
extern s32 func_L07_0040C3A0(void *);
extern void func_L07_00436AE0(void *);
extern void func_L07_004039F8(void *, void *);
extern void func_L07_004A5C50(s32, void *);
extern void cone_wave_damage(void *, void *);
extern u8 D_L07_003101E8[];

/* Per-frame update of a moby with a timer (f32 at +0x78) that counts up: plays sound 0x10 and
 * removes the moby when the +0x74 check finishes, else starts it after 120 ticks or calls
 * `cone_wave_damage`, then registers a draw callback. */
void cone_wave_update(void *object) {
    u8 *state = *(u8 **)((u8 *)object + 0x68);
    *(f32 *)(state + 0x78) = *(f32 *)(state + 0x78) + 1.0f;
    if (*(s32 *)(state + 0x74) != 0 && func_L07_0040C3A0(state + 0x74) != 0) {
        func_L07_004A5C50(0x10, object);
        func_L07_00436AE0(object);
        return;
    }
    if (*(f32 *)(state + 0x78) > 120.0f && *(s32 *)(state + 0x74) == 0) {
        *(s32 *)(state + 0x74) = 0xF;
    } else {
        cone_wave_damage(object, state);
    }
    func_L07_004039F8(D_L07_003101E8, object);
}
/* localdecomp:end func_L07_0030FBB8 */
