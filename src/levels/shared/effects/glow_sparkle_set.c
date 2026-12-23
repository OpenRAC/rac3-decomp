#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003DA8D8 */
typedef int u128_003DA8D8 __attribute__((mode(TI)));

extern u8 *particle_spawn_follow_sparkle(u8 *a0, s32 a1, s32 a2, s32 a3);

/* glow_sparkle_set: sets sparkle number slot_index of a glow moby: the first time it starts a follow sparkle (particle_spawn_follow_sparkle) at position and fills its colour,
 * by the team byte pVar +0x43; later calls move it and add 4 to its byte +8. The four slot pointers sit at pVar +0x30.
 * @param moby the glow moby
 * @param position where the sparkle goes
 * @param slot_index 0..3 */
void glow_sparkle_set(u8 *moby, u128_003DA8D8 *position, s32 slot_index) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 **slots = (u8 **)(vars + 0x30);
    u8 **slot = &slots[slot_index];

    if (*slot == 0) {
        u8 *o = particle_spawn_follow_sparkle((u8 *)position, 0, 1, 0);
        *slot = o;
        if (o != 0) {
            o += 0x20;
            *(s32 *)(o + 0xC) = 0;
            *(f32 *)(o + 0x8) = 0.25f;
            *(f32 *)(*slot + 0xC) = 60000.0f;
            if (vars[0x43] != 0) {
                *(u32 *)(*slot + 4) = 0x7F003F7F;
            } else {
                *(u32 *)(*slot + 4) = 0x7F7F4040;
            }
        }
    } else {
        *(u128_003DA8D8 *)(*slot + 0x10) = *position;
        (*slot)[8] += 4;
    }
}
/* localdecomp:end func_L40_003DA8D8 */
