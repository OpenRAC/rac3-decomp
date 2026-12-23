#include "common.h"

/* localdecomp:start func_L39_005CD408 */
typedef struct {
    f32 f0;
    f32 f4;
    s32 w8;
    s32 wC;
    f32 f10;
} T_005CAFF8;
extern s32 func_0038CB00(u8 *);
extern void func_003CD250(u8 *);
extern s32 func_0038DBD8(s32, s32, f32);
/* Updates a type 52 particle: blends its color and size from the start values to the end values
   as its lifetime runs down, then frees it. */
void func_L39_005CD408(u8 *particle) {
    T_005CAFF8 *data;
    f32 life_frac;
    if (func_0038CB00(particle + 10) != 0) {
        func_003CD250(particle);
        return;
    }
    data = (T_005CAFF8 *)(particle + 32);
    life_frac = (f32)*(s16 *)(particle + 10) * data->f10;
    *(s32 *)(particle + 4) = func_0038DBD8(data->wC, data->w8, life_frac);
    *(f32 *)(particle + 12) = ((*(f32 *)(particle + 32) - data->f4) * life_frac + data->f4) * 210000.0f;
}
/* localdecomp:end func_L39_005CD408 */
