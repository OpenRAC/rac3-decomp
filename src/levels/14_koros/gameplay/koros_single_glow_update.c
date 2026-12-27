#include "common.h"
#include "names/levels/level_14.h"
#include "pvars/koros.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_00363510 */
extern s32 koros_single_glow_width;
extern s32 koros_single_glow_length;
extern s32 koros_single_glow_point;
extern s32 koros_single_glow_sprite_size;
extern s32 koros_single_glow_near_colour;
extern s32 koros_single_glow_far_colour;
extern void koros_glow_sprites_update(void *);
/* Update of a glow emitter: on the first frame fills its pvars with one emitter's point, size
   and color tables, then runs the shared update. */
void koros_single_glow_update(struct Moby *moby) {
    struct KorosSingleGlowVars *pvars = moby->pvar;
    s32 x, y;
    if (moby->state == 0) {
        moby->state = 1;
        x = koros_single_glow_near_colour;
        y = koros_single_glow_far_colour;
        pvars->unk_14 = (s32)&koros_single_glow_width;
        pvars->unk_10 = (s32)&koros_single_glow_length;
        pvars->unk_0C = 1;
        pvars->unk_04 = (s32)&koros_single_glow_point;
        pvars->unk_1C = y;
        pvars->unk_08 = (s32)&koros_single_glow_sprite_size;
        pvars->unk_18 = x;
        pvars->unk_00 = 0;
        pvars->unk_20 = x;
    }
    koros_glow_sprites_update(moby);
}
/* localdecomp:end func_L14_00363510 */
