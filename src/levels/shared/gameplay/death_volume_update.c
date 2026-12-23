#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/death_volume_update.h"

typedef struct {
    u8 pad0[0x80];
    u8 pad80[0x25C4 - 0x80];
    s32 f25C4;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 f25E4;
    u8 pad25E5[0x284C - 0x25E5];
    f32 f284C;
} DeathVolumeHeroView;

/* localdecomp:start func_L22_003E9550 */
/* PAL port of the NTSC-U match src/us/levels/func_L22_003E7528.c */


extern DeathVolumeHeroView hero;
extern s32 point_in_shape_group(void *, s32);
extern void fade_to_black(s32);
extern void hero_death_done(void);
extern void hero_change_state(s32, s32);

/* Update function of an invisible trigger that kills the hero. While the hero is not in the
   exempt shape group (pvars[2]), being in group pvars[0] puts him into the death state (or
   finishes the death at once when not playing as Ratchet's normal body), and group pvars[1]
   finishes it at once. A non-zero pvars[4] replaces the group pvars[0] effect with setting a
   hero value to 0.25. */
void death_volume_update(u8 *moby)
{
    s32 *pvars = *(s32 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        moby[0x30] = 0xFF;
        break;
    case 1:
        if (pvars[2] >= 0 && point_in_shape_group((u8 *)&hero + 0x80, pvars[2]) != 0) {
            break;
        }
        if (pvars[0] >= 0 && point_in_shape_group((u8 *)&hero + 0x80, pvars[0]) != 0) {
            if (pvars[4] != 0) {
                hero.f284C = 0.25f;
            } else if (hero.f25E4 != 0) {
                fade_to_black(8);
                hero_death_done();
            } else {
                if (hero.f25C4 != 0x79) {
                    hero_change_state(0x79, 1);
                }
            }
        }
        if (pvars[1] >= 0 && point_in_shape_group((u8 *)&hero + 0x80, pvars[1]) != 0) {
            fade_to_black(8);
            hero_death_done();
        }
        break;
    }
}
/* localdecomp:end func_L22_003E9550 */
