#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L22_003E9550 (src/levels/shared/L22_003E9550.c) */
/* localdecomp:start func_L22_003E7528 */
typedef struct {
    u8 pad0[0x80];
    u8 pad80[0x25C4 - 0x80];
    s32 f25C4;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 f25E4;
    u8 pad25E5[0x284C - 0x25E5];
    f32 f284C;
} DeathVolumeHeroView;

extern DeathVolumeHeroView D_001A4BE0_003E7528;
extern s32 point_in_shape_group(void *, s32);
extern void func_00385B60(s32);
extern void hero_death_done_us(void);
extern void hero_change_state_us(s32, s32);

/* Trigger moby: in state 1 it checks whether the hero is inside up to three regions, then raises a
 * hero value, shows hero_death_done after a fade, or switches the hero state to 0x79. */
void death_volume_update(u8 *obj)
{
    s32 *p = *(s32 **)(obj + 0x68);

    switch (obj[0x20]) {
    case 0:
        obj[0x20] = 1;
        obj[0x30] = 0xFF;
        break;
    case 1:
        if (p[2] >= 0 && point_in_shape_group((u8 *)&D_001A4BE0_003E7528 + 0x80, p[2]) != 0) {
            break;
        }
        if (p[0] >= 0 && point_in_shape_group((u8 *)&D_001A4BE0_003E7528 + 0x80, p[0]) != 0) {
            if (p[4] != 0) {
                D_001A4BE0_003E7528.f284C = 0.25f;
            } else if (D_001A4BE0_003E7528.f25E4 != 0) {
                func_00385B60(10);
                hero_death_done_us();
            } else {
                if (D_001A4BE0_003E7528.f25C4 != 0x79) {
                    hero_change_state_us(0x79, 1);
                }
            }
        }
        if (p[1] >= 0 && point_in_shape_group((u8 *)&D_001A4BE0_003E7528 + 0x80, p[1]) != 0) {
            func_00385B60(10);
            hero_death_done_us();
        }
        break;
    }
}
/* localdecomp:end func_L22_003E7528 */
