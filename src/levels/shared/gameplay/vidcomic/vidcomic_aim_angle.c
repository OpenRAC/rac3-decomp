#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"


extern struct Hero hero;


/* localdecomp:start func_L30_004E6988 */
/* Returns the aim angle in radians of the vid-comic hero's current aiming sequence (0, +-pi/4 or
   +-pi/2, only in state 0xA3), mirrored when he faces the other way. */
f32 vidcomic_aim_angle(void) {
    s32 sequence = hero.body_moby->cur_seq;
    f32 angle = 0.0f;
    if (hero.state == 0xA3) {
        if ((u32)(sequence - 0x11) < 3) {
            angle = 1.5707964f;
        }
        if ((u32)(sequence - 0x14) < 3) {
            angle = 0.7853982f;
        }
        if ((u32)(sequence - 0x1A) < 3) {
            angle = -0.7853982f;
        }
        if ((u32)(sequence - 0x1D) < 3) {
            angle = -1.5707964f;
        }
    }
    if (hero.body_moby->mode_flags & 0x8000) {
        angle = 3.1415927f - angle;
    }
    return angle;
}
/* localdecomp:end func_L30_004E6988 */
