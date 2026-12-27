#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

typedef struct {
    u8 pad0[0x43];
    u8 kind;
} VidcomicRecoilBody;


/* localdecomp:start func_L30_004E2E08 */
extern struct Hero hero_us;
extern void func_L30_004DC648(s32, s32, f32);

/* When bit 2 of the hero's flags is set and not disabled, calls func_L30_004DC648 for part kinds
 * 19, 22, 25, 28 or 31, and clears the changed flag; also clears it when a change is pending but
 * inactive. */
void vidcomic_end_firing_us(void) {
    if ((hero_us.anim_flags & 2) != 0 &&
        hero_us.firing_held == 0) {
        s32 kind = ((VidcomicRecoilBody *)hero_us.body_moby)->kind;
        if (kind == 19 || kind == 22 || kind == 25 || kind == 28 || kind == 31) {
            func_L30_004DC648(((VidcomicRecoilBody *)hero_us.body_moby)->kind - 2, 0, 4.0f);
        }
        hero_us.firing = 0;
    }
    if (hero_us.state_type != 0) {
        if (*(s32 *)&((struct Hero *)&(*(struct Hero *)&hero_us))->anim_layers[1].layer == 0) {
            hero_us.firing = 0;
        }
    }
}
/* localdecomp:end func_L30_004E2E08 */
