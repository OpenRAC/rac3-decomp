#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_002FFBC8 */
extern u8 *moby_spawn(s32, s32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void moby_point_position(u8 *, s32, u8 *);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_update_bounds(u8 *);
/* Spawns a moby of class 0xD1 attached to owner: it takes owner's matrix and the position of
   owner's point 0, keeps owner and a float (+0x04) in its pvars and starts in state 0. Returns
   the new moby, or 0 when none is free. */
u8 *hook_gadget_hook_spawn(u8 *owner, f32 f12) {
    u8 *moby;
    u8 *pvars;
    moby = moby_spawn(209, 128);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 104);
        *(u8 **)pvars = owner;
        *(f32 *)(pvars + 4) = f12;
        moby[49] = 0;
        moby[48] = 255;
        *(s16 *)(moby + 50) = 255;
        moby_set_colour(moby, 128, 128, 128);
        moby_point_position(owner, 0, moby + 16);
        *(u128_t *)(moby + 192) = *(u128_t *)(owner + 192);
        *(u128_t *)(moby + 208) = *(u128_t *)(owner + 208);
        *(u128_t *)(moby + 224) = *(u128_t *)(owner + 224);
        if (moby[67] != 0)
            moby_anim_blend(moby, 0, 0, 8);
        moby_update_bounds(moby);
        moby[32] = 0;
        *(u16 *)(moby + 52) |= 5;
        moby[49] = 0;
    }
    return moby;
}
/* localdecomp:end func_L01_002FFBC8 */
