#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"

/* localdecomp:start func_L36_00355290 */
/* Returns the joint point index that the given loose piece flies back to when the body
   reassembles. */
s32 vidcomic_body_piece_joint(s32 piece)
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
void *vidcomic_body_grab_piece(u8 *body, s32 skip) {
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
typedef struct { u8 pad[0x20]; V4_355388 a; V4_355388 b; u8 pad40[0x1C]; s32 n; } VidcomicThrownPieceVars;
/* Throws a held piece: gives both its points the velocity v and marks it as thrown. */
void vidcomic_body_piece_throw(u8 *piece, V4_355388 *velocity) {
    VidcomicThrownPieceVars *pvars;
    if (piece != 0) {
        pvars = *(VidcomicThrownPieceVars **)(piece + 0x68);
        pvars->a = *velocity;
        pvars->b = *velocity;
        pvars->n = 2;
    }
}
/* localdecomp:end func_L36_00355388 */

/* localdecomp:start func_L36_003553B8 */
__asm__(".extern D_L36_001DD7F8, 8");
extern f32 vidcomic_l36_boss_shed_health_fractions[2];
extern f32 vidcomic_l36_boss_burst_speed;
extern f32 vidcomic_l36_boss_burst_spread_angle;
extern f32 vidcomic_l36_boss_burst_spin_max;
extern f32 fast_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern u8 *vidcomic_body_piece_spawn(u8 *, f32 *, s32, f32);
typedef struct { u8 pad0[4]; s16 n; u8 pad6[0x7A]; s32 f80; u8 pad84[8]; u8 *arr[6]; } VidcomicBodyShedVars;
/* Breaks off the parts whose health thresholds lie between old_health and new_health: hides each
   on the body and spawns it as a loose piece flying in a randomized direction. */
void vidcomic_boss_body_shed_pieces(u8 *moby, f32 *push, f32 old_health, f32 new_health) {
    VidcomicBodyShedVars *pvars = *(VidcomicBodyShedVars **)(moby + 0x68);
    s32 i;
    f32 new_fraction;
    f32 old_fraction;
    f32 angle;
    f32 velocity[4];
    if (old_health != new_health) {
        old_fraction = old_health / (f32)pvars->n;
        new_fraction = new_health / (f32)pvars->n;
        for (i = 0; i < 6; i++) {
            if (new_fraction < vidcomic_l36_boss_shed_health_fractions[i] && vidcomic_l36_boss_shed_health_fractions[i] <= old_fraction) {
                pvars->f80 &= ~(1 << i);
                angle = fast_atan2(push[0], push[2]);
                velocity[0] = fast_cos(angle_wrap_front(angle + rand_range(-vidcomic_l36_boss_burst_spread_angle, vidcomic_l36_boss_burst_spread_angle))) * vidcomic_l36_boss_burst_speed;
                velocity[2] = fast_sin(angle_wrap_front(angle + rand_range(-vidcomic_l36_boss_burst_spread_angle, vidcomic_l36_boss_burst_spread_angle))) * vidcomic_l36_boss_burst_speed;
                velocity[1] = 0.0f;
                pvars->arr[i] = vidcomic_body_piece_spawn(moby, velocity, i, rand_range(-vidcomic_l36_boss_burst_spin_max, vidcomic_l36_boss_burst_spin_max));
            }
        }
    }
    *(s16 *)(moby + 0x7C) = *(u16 *)&pvars->f80 & 0x3F;
}
/* localdecomp:end func_L36_003553B8 */
