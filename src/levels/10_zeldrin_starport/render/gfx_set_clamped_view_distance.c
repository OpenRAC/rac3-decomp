#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"

/* localdecomp:start func_L10_003E5E68 */
extern float view_distance_scaled_starport[];
extern int D_L10_001E0194[] __attribute__((section(".sdata")));
extern int D_L10_001DF2D0[] __attribute__((section(".sdata")));
extern float view_distance_margin_scaled_starport __attribute__((section(".sdata")));
extern void view_projection_setup(void);

/* from rac2-decomp's func_L00_002E54E0, renamed */
void gfx_set_clamped_view_distance(float value)
{
    int quantized;
    if (value < 1024.0f)
        value = 1024.0f;
    if (value > 4096.0f)
        value = 4096.0f;
    quantized = (int)value - 0x40;
    view_distance_scaled_starport[0] = value * 1024.0f;
    D_L10_001E0194[0] = quantized;
    D_L10_001DF2D0[0] = quantized;
    view_distance_margin_scaled_starport = (value - 64.0f) * 1024.0f;
    view_projection_setup();
}
/* localdecomp:end func_L10_003E5E68 */
