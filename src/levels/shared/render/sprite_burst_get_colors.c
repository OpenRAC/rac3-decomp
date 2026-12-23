#include "common.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003F4520 */
extern s32 sprite_burst_set0_color_a;
extern s32 sprite_burst_set0_color_b;
extern s32 sprite_burst_set1_color_a;
extern s32 sprite_burst_set1_color_b;
extern s32 sprite_burst_set2_color_a;
extern s32 sprite_burst_set2_color_b;
extern s32 sprite_burst_set3_color_a;
extern s32 sprite_burst_set3_color_b;
extern s32 sprite_burst_set4_color_a;
extern s32 sprite_burst_set4_color_b;

/* Looks up the two values and the flag for set *selector (0 to 4) from a table of globals; other
   values write nothing, and set 0 leaves the flag alone. The values are used as particle colors. */
void sprite_burst_get_colors(s32 *selector, s32 *colour_a, s32 *colour_b, s32 *flag) {
    switch (*selector) {
    case 0:
        *colour_a = sprite_burst_set0_color_a;
        *colour_b = sprite_burst_set0_color_b;
        break;
    case 1:
        *colour_a = sprite_burst_set1_color_a;
        *colour_b = sprite_burst_set1_color_b;
        *flag = 0;
        break;
    case 2:
        *colour_a = sprite_burst_set2_color_a;
        *colour_b = sprite_burst_set2_color_b;
        *flag = 1;
        break;
    case 3:
        *colour_a = sprite_burst_set3_color_a;
        *colour_b = sprite_burst_set3_color_b;
        *flag = 0;
        break;
    case 4:
        *colour_a = sprite_burst_set4_color_a;
        *colour_b = sprite_burst_set4_color_b;
        *flag = 0;
        break;
    }
}
/* localdecomp:end func_L20_003F4520 */
