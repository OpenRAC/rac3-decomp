#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003CAE10 */
/* log: PAL port of the NTSC draft (func_L07_003C9438): 0x11 frames, 0.05882353f */
#include "vu0.h"

typedef int u128_003CAE10 __attribute__((mode(TI)));

extern u8 *moby_spawn(s32, s32);

/* Spawns a bolt (class 0x1B35) at pos with the given velocity and returns it, or 0. owner is the
   moby its collision skips, color_count and colors are used for impact debris, max_step caps the
   movement per frame and damage is what a hit deals. */
u8 *laser_bolt_spawn(u128_003CAE10 *pos, u128_003CAE10 *velocity, s32 owner, s32 color_count, s32 colors, s32 t1, s32 damage_flags, f32 max_step, f32 damage)
{
    u8 *moby = moby_spawn(0x1B35, 0x80);
    u8 *vars;

    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(u16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) |= 0x41;
        *(s32 *)(moby + 0xB8) = owner;
        moby[0x20] = 0;
        vars = *(u8 **)(moby + 0x68);
        *(u128_003CAE10 *)(moby + 0x10) = *pos;
        *(s32 *)(vars + 0x40) = t1;
        *(s32 *)(vars + 0x44) = damage_flags;
        *(s32 *)(vars + 0x24) = 0x11;
        *(f32 *)(vars + 0x28) = 0.05882353f;
        *(f32 *)(vars + 0x20) = max_step;
        *(u128_003CAE10 *)vars = *velocity;
        *(s32 *)(vars + 0x3C) = colors;
        qzero(vars + 0x10);
        *(f32 *)(vars + 0x34) = damage;
        *(s32 *)(vars + 0x38) = color_count;
        *(s32 *)(vars + 0x30) = 0;
    }
    return moby;
}
/* localdecomp:end func_L07_003CAE10 */
