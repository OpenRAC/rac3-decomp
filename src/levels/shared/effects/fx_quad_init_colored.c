#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00336088 */
extern void fx_quad_setup(u8 *a0, s32 a1, s32 a2, s32 a3);

/* Sets up an effect quad with the given texture, one color on all four corners and the whole
   texture mapped across it. */
void fx_quad_init_colored(u8 *quad, s32 texture, s32 a2, s32 color) {
    fx_quad_setup(quad, texture, a2, 128);
    *(s32 *)(quad + 76) = color;
    *(s32 *)(quad + 72) = color;
    *(s32 *)(quad + 68) = color;
    *(s32 *)(quad + 64) = color;
    *(s32 *)(quad + 80) = 0;
    *(s32 *)(quad + 84) = 0;
    *(s32 *)(quad + 88) = 0;
    *(f32 *)(quad + 92) = 1.0f;
    *(f32 *)(quad + 96) = 1.0f;
    *(s32 *)(quad + 100) = 0;
    *(f32 *)(quad + 104) = 1.0f;
    *(f32 *)(quad + 108) = 1.0f;
    *(long *)(quad + 112) = 5;
}
/* localdecomp:end func_L19_00336088 */
