#include "common.h"

/* localdecomp:start func_L36_00355290 */
/* Returns the joint point index that the given loose piece flies back to when the body
   reassembles. */
s32 func_L36_00355290(s32 piece)
{
    s32 joint;

    if ((u32)piece < 2) {
        return 4;
    }
    if (piece == 2 || piece == 9) {
        return 8;
    }
    if (piece == 3 || piece == 10) {
        return 0xB;
    }
    if (piece == 4 || piece == 11) {
        return 0xE;
    }
    if (piece == 5 || piece == 12) {
        return 0x11;
    }
    if (piece == 6) {
        return 3;
    }
    if (piece == 7) {
        return 4;
    }
    joint = 5;
    if (piece != 8) {
        joint = 4;
    }
    return joint;
}
/* localdecomp:end func_L36_00355290 */

/* localdecomp:start func_L36_00355330 */
/* Finds a one-point loose piece of the body after skipping the first skip of them, marks it as
   held and returns it, or 0 if there are not that many. */
void *func_L36_00355330(u8 *body, s32 skip) {
    u8 **slot = (u8 **)(*(u8 **)(body + 0x68) + 0x8C);
    s32 i;
    u8 *piece_pvars;

    for (i = 0; i < 13; i++, slot++) {
        if (*slot != 0) {
            piece_pvars = *(u8 **)(*slot + 0x68);
            if (*(s16 *)(piece_pvars + 0x46) == 0) {
                if (skip == 0) {
                    *(s32 *)(piece_pvars + 0x5C) = 1;
                    return *slot;
                }
                skip--;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L36_00355330 */

/* localdecomp:start func_L36_00355388 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_355388;
typedef struct { u8 pad[0x20]; V4_355388 a; V4_355388 b; u8 pad40[0x1C]; s32 n; } O_355388;
/* Throws a held piece: gives both its points the velocity v and marks it as thrown. */
void func_L36_00355388(u8 *piece, V4_355388 *velocity) {
    O_355388 *pvars;
    if (piece != 0) {
        pvars = *(O_355388 **)(piece + 0x68);
        pvars->a = *velocity;
        pvars->b = *velocity;
        pvars->n = 2;
    }
}
/* localdecomp:end func_L36_00355388 */

/* localdecomp:start func_L36_003553B8 */
__asm__(".extern D_L36_001DD7F8, 8");
extern f32 D_L36_001DD7F8[2];
extern f32 D_L36_001DD87C;
extern f32 D_L36_001DD92C;
extern f32 D_L36_001DD930;
extern f32 func_0038D160(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern u8 *func_L36_00353F58(u8 *, f32 *, s32, f32);
typedef struct { u8 pad0[4]; s16 n; u8 pad6[0x7A]; s32 f80; u8 pad84[8]; u8 *arr[6]; } S_3553B8;
/* Breaks off the parts whose health thresholds lie between old_health and new_health: hides each
   on the body and spawns it as a loose piece flying in a randomized direction. */
void func_L36_003553B8(u8 *moby, f32 *push, f32 old_health, f32 new_health) {
    S_3553B8 *pvars = *(S_3553B8 **)(moby + 0x68);
    s32 i;
    f32 new_fraction;
    f32 old_fraction;
    f32 angle;
    f32 velocity[4];
    if (old_health != new_health) {
        old_fraction = old_health / (f32)pvars->n;
        new_fraction = new_health / (f32)pvars->n;
        for (i = 0; i < 6; i++) {
            if (new_fraction < D_L36_001DD7F8[i] && D_L36_001DD7F8[i] <= old_fraction) {
                pvars->f80 &= ~(1 << i);
                angle = func_0038D160(push[0], push[2]);
                velocity[0] = func_0038D098(func_0038DB48(angle + func_003824E0(-D_L36_001DD92C, D_L36_001DD92C))) * D_L36_001DD87C;
                velocity[2] = func_0038D0B0(func_0038DB48(angle + func_003824E0(-D_L36_001DD92C, D_L36_001DD92C))) * D_L36_001DD87C;
                velocity[1] = 0.0f;
                pvars->arr[i] = func_L36_00353F58(moby, velocity, i, func_003824E0(-D_L36_001DD930, D_L36_001DD930));
            }
        }
    }
    *(s16 *)(moby + 0x7C) = *(u16 *)&pvars->f80 & 0x3F;
}
/* localdecomp:end func_L36_003553B8 */
