#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L30_0034A880 */
extern f32 D_001DD490_sda;
__asm__(".extern D_001DD490_sda, 4");
extern f32 D_001DD498_sda;
__asm__(".extern D_001DD498_sda, 4");
extern s32 D_L30_001DF2C0_0034A880;
extern void vidcomic_turret_take_hits(void *);
extern void vidcomic_turret_track_hero(void *);
extern s32 vidcomic_turret_aim_joint(u8 *a0);
extern void vidcomic_turret_fire(void *);
extern s32 moby_state_entered(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Per-frame state machine of a moby (states 0-4): state 0 loads its tuning and starts a state from
 * its data, other states wait for the animation, blend to animation 2 or 4 and run follow-up
 * checks. */
void vidcomic_turret_update(u8 *a0) {
    s32 two = 2;
    u8 *p;
    s32 st;
    s32 v;

    p = *(u8 **)(a0 + 0x68);
    vidcomic_turret_take_hits(a0);
    st = a0[0x20];
    if (st == two) {
        goto state2;
    }
    if (st < 3) {
        if (st == 0) {
            goto state0;
        }
        if (st == 1) {
            goto state13;
        }
        return;
    }
    if (st == 4) {
        goto state4;
    }
    if (st < 4) {
        goto state13;
    }
    return;
state0:
    *(s32 *)(p + 0x228) = 0;
    *(f32 *)(p + 0x210) = *(f32 *)(p + 0x220);
    if (*(f32 *)(p + 0x224) <= 0.0f) {
        *(f32 *)(p + 0x224) = D_001DD498_sda;
    }
    if ((u32)(*(s32 *)(p + 0x214) - 1) < 0x41) {
        moby_set_state(a0, *(s32 *)(p + 0x214), -1);
    }
    return;
state2:
    if (moby_state_entered(a0) != 0) {
        if (a0[0x43] != 2) {
            func_003BE4F0(a0, 2, 0, 0);
        }
    }
    vidcomic_turret_track_hero(a0);
    if (vidcomic_turret_aim_joint(a0) != 0) {
        vidcomic_turret_fire(a0);
    }
    return;
state13:
    if (moby_state_entered(a0) != 0) {
        if (a0[0x43] != two) {
            func_003BE4F0(a0, 2, 0, 0);
        }
    }
    if (vidcomic_turret_aim_joint(a0) != 0) {
        vidcomic_turret_fire(a0);
    }
    return;
state4:
    if (moby_state_entered(a0) != 0) {
        if (a0[0x43] != 4) {
            func_003BE4F0(a0, 4, 0, 0);
        }
    }
    if (a0[0x60] & 2) {
        v = a0[0x43];
        if (v == 4) {
            func_003BE4F0(a0, 0, 0, 0);
        } else if (v == 0) {
            if ((f32)*(s32 *)(p + 0x228) + D_001DD490_sda < (f32)D_L30_001DF2C0_0034A880) {
                func_003BE4F0(a0, 1, 0, 0);
            }
        } else if (v == 1) {
            *(f32 *)(p + 0x50) = (f32)*(s16 *)(p + 0x54);
            moby_set_state(a0, *(s32 *)(p + 0x214), -1);
        }
    }
}
/* localdecomp:end func_L30_0034A880 */
