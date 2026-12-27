#include "common.h"
#include "names/levels/level_14.h"
#include "pvars/koros.h"
#include "structs/moby.h"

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
void koros_six_glow_update(struct Moby *moby) {
    struct KorosSixGlowVars *vars = moby->pvar;
    s32 near_color, far_color;
    if (moby->state == 0) {
        moby->state = 1;
        near_color = koros_six_glow_near_colour;
        far_color = koros_six_glow_far_colour;
        vars->unk_14 = (s32)&koros_six_glow_widths;
        vars->unk_10 = (s32)&koros_six_glow_lengths;
        vars->unk_0C = 6;
        vars->unk_04 = (s32)koros_six_glow_points;
        vars->far_color = far_color;
        vars->unk_08 = (s32)&koros_six_glow_sprite_sizes;
        vars->near_color_18 = near_color;
        vars->unk_00 = 0;
        vars->near_color_20 = near_color;
    }
    koros_glow_sprites_update(moby);
}
/* localdecomp:end func_L14_0034DD98 */
