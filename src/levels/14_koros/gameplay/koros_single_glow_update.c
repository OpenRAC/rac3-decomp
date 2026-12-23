#include "common.h"
#include "names/levels/level_14.h"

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
void koros_single_glow_update(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 x, y;
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
        x = koros_single_glow_near_colour;
        y = koros_single_glow_far_colour;
        pvars[5] = (s32)&koros_single_glow_width;
        pvars[4] = (s32)&koros_single_glow_length;
        pvars[3] = 1;
        pvars[1] = (s32)&koros_single_glow_point;
        pvars[7] = y;
        pvars[2] = (s32)&koros_single_glow_sprite_size;
        pvars[6] = x;
        pvars[0] = 0;
        pvars[8] = x;
    }
    koros_glow_sprites_update(moby);
}
/* localdecomp:end func_L14_00363510 */
