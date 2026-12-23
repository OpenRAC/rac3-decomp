#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005CD408 */
typedef struct {
    f32 f0;
    f32 f4;
    s32 w8;
    s32 wC;
    f32 f10;
} ColorSizeBlendData;
extern s32 timer_tick_short(u8 *);
extern void particle_free(u8 *);
extern s32 colour_lerp(s32, s32, f32);
/* Updates a type 52 particle: blends its color and size from the start values to the end values
   as its lifetime runs down, then frees it. */
void particle_update_color_size_blend_mp(u8 *particle) {
    ColorSizeBlendData *data;
    f32 life_frac;
    if (timer_tick_short(particle + 10) != 0) {
        particle_free(particle);
        return;
    }
    data = (ColorSizeBlendData *)(particle + 32);
    life_frac = (f32)*(s16 *)(particle + 10) * data->f10;
    *(s32 *)(particle + 4) = colour_lerp(data->wC, data->w8, life_frac);
    *(f32 *)(particle + 12) = ((*(f32 *)(particle + 32) - data->f4) * life_frac + data->f4) * 210000.0f;
}
/* localdecomp:end func_L39_005CD408 */
