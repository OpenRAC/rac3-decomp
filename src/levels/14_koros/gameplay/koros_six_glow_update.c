#include "common.h"
#include "names/levels/level_14.h"

/* localdecomp:start func_L14_0034DD98 */
extern s32 koros_six_glow_widths;
extern s32 koros_six_glow_lengths;
extern s32 koros_six_glow_sprite_sizes;
extern s32 koros_six_glow_near_colour;
extern s32 koros_six_glow_far_colour;
extern u8 koros_six_glow_points[];
extern void koros_glow_sprites_update(void *);
/* Glow object update: on the first frame fills its pvars with the tables of points, sizes and
   colors for 6 glows, then runs the shared glow sprite update. */
void koros_six_glow_update(u8 *moby) {
    s32 *vars = *(s32 **)(moby + 0x68);
    s32 near_color, far_color;
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
        near_color = koros_six_glow_near_colour;
        far_color = koros_six_glow_far_colour;
        vars[5] = (s32)&koros_six_glow_widths;
        vars[4] = (s32)&koros_six_glow_lengths;
        vars[3] = 6;
        vars[1] = (s32)koros_six_glow_points;
        vars[7] = far_color;
        vars[2] = (s32)&koros_six_glow_sprite_sizes;
        vars[6] = near_color;
        vars[0] = 0;
        vars[8] = near_color;
    }
    koros_glow_sprites_update(moby);
}
/* localdecomp:end func_L14_0034DD98 */
