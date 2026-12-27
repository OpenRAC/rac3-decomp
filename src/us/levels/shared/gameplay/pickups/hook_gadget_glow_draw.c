#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_002FD0A0 */
/* Ported from rac2-decomp/src/game/0030F7B0-g8.c. */
extern float D_001DC474_sda_002FD0A0 __attribute__((sda));
__asm__(".extern D_001DC474_sda_002FD0A0, 4");
extern char D_L01_001E1740_002FD0A0[] __attribute__((section(".sdata")));

/* Draw callback of the hook gadget: draws its electric arcs, then three pulsing glow billboards
   at its tip. */
void hook_gadget_glow_draw_us(void *object)
{
    extern float angle_add_us(float, float);
    extern float fast_cos_us(float);
    extern int colour_lerp_us(int, int, float);
    extern void electric_arcs_draw(void *);
    extern void fx_billboard_us(char *, int, unsigned int, int, float, float, float);
    float angle = angle_add_us(D_001DC474_sda_002FD0A0, 0.125f);
    float scale;
    float size_a;
    float size_b;
    float size_c;
    int colour_a;
    int colour_b;
    int colour_c;

    D_001DC474_sda_002FD0A0 = angle;
    scale = fast_cos_us(angle);
    scale = (scale + 1.0f) * 0.5f;
    size_b = scale * 0.0625f + 0.0625f;
    size_c = scale * 0.19999999f + 0.15f;
    size_a = scale * 0.125f + 0.125f;

    colour_a = colour_lerp_us(0x2F007F00, 0x3F007F00, scale);
    colour_b = colour_lerp_us(0x2F7F7F7F, 0x5F7F7F7F, scale);
    colour_c = colour_lerp_us(0x10208040, 0x10208040, scale);

    electric_arcs_draw(object);
    fx_billboard_us(D_L01_001E1740_002FD0A0, 0x31, colour_a, 1, size_a, 0.125f, 0.0f);
    fx_billboard_us(D_L01_001E1740_002FD0A0, 0x31, colour_b, 1, size_b, 0.124f, 0.0f);
    fx_billboard_us(D_L01_001E1740_002FD0A0, 0x0B, colour_c, 1, size_c, 0.123f, 0.0f);
}

/* localdecomp:end func_L01_002FD0A0 */
