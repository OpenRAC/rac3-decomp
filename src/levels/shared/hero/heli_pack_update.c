#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00300678 */
extern s32 hero_state[];
extern void moby_anim_blend(void *, s32, s32, s32);

/* Update of the heli-pack moby: while the hero is in state 8 (the glide) it blends into sequence
   6, the spinning rotor. */
void heli_pack_update(u8 *moby) {
    if (hero_state[0] == 8) {
        if (moby[0x43] != 6) {
            moby_anim_blend(moby, 6, 0, 8);
        }
    }
}
/* localdecomp:end func_L01_00300678 */
