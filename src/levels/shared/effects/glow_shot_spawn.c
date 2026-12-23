#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003E3C90 */
typedef int u128_003E3C90 __attribute__((mode(TI)));

extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern f32 rand_angle(void);

/* Spawns a shot moby (class 0x1EC4) from parent at pos with the given velocity and returns it,
   or 0. lifetime is in frames, coll_mask goes to the collision line test, scale multiplies the
   class size and gravity is added to the vertical speed each frame. */
u8 *glow_shot_spawn(u8 *parent, u128_003E3C90 *pos, u128_003E3C90 *velocity, f32 damage, s32 damage_flags, s32 lifetime, s32 coll_mask, f32 scale, f32 gravity)
{
    u8 *moby = moby_spawn(0x1EC4, 0x80);
    u8 *vars;
    u128_003E3C90 velocity_copy;

    if (moby != 0) {
        moby_follow_parent(moby, parent);
        moby[0x20] = 0;
        moby[0x30] = *(u16 *)(moby + 0x32) = 0xFF;
        vars = *(u8 **)(moby + 0x68);
        *(u128_003E3C90 *)(moby + 0x10) = *pos;
        velocity_copy = *velocity;
        *(s32 *)(vars + 0x28) = damage_flags;
        *(u128_003E3C90 *)vars = velocity_copy;
        *(u8 **)(vars + 0x1C) = parent;
        *(f32 *)(vars + 0x10) = rand_angle();
        *(f32 *)(vars + 0x24) = damage;
        *(s32 *)(vars + 0x18) = -1;
        *(s32 *)(vars + 0x14) = 0;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * scale;
        *(s32 *)(vars + 0x2C) = lifetime;
        *(f32 *)(vars + 0x34) = gravity;
        *(s32 *)(vars + 0x38) = coll_mask;
        *(s32 *)(moby + 0x98) = 0;
    }
    return moby;
}
/* localdecomp:end func_L07_003E3C90 */
