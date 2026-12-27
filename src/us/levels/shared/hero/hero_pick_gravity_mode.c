#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

extern struct Hero hero_us;

/* localdecomp:start func_L01_0050CE68 */
extern s32 D_L01_001D673C_0050CE68;
extern s32 D_L01_001D6740_0050CE68;
__asm__(".extern D_L01_001D6740_0050CE68, 4");
extern u8 gravity_boots_owned_us[];

/*
 * Chooses the hero's gravity mode (written to +0x25F4 by the caller): normally the requested mode,
 * forced to 1 or 2 by certain states and flags.
 */
s32 hero_pick_gravity_mode_us(void) {
    s32 r = hero_us.gravity_boots_on;
    if (D_L01_001D673C_0050CE68 != 0 && D_L01_001D6740_0050CE68 == 0) {
        r = 2;
    }
    if (D_L01_001D6740_0050CE68 != 0 || hero_us.state == 0x3B || (hero_us.state == 0x73 && hero_us.on_no_jump_ground == 0) || hero_us.state == 0x72 ||
        hero_us.unk_218 != 0 || (hero_us.walk_slow_flag != 0 && gravity_boots_owned_us[0] != 0 && hero_us.state == 0 && hero_us.air_frames < 4)) {
        r = 1;
    }
    if (r == 1 && hero_us.on_no_jump_ground != 0 && hero_us.walk_slow_flag == 0) {
        r = 0;
    }
    return r;
}
/* localdecomp:end func_L01_0050CE68 */
