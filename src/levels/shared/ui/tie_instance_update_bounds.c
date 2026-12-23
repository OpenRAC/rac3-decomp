#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_004B32E8 */
/* Ps2EeAs only uses $gp for this if it knows it is small before the use. */
__asm__(".extern D_L01_001DAAB0, 4");
extern u8 *D_L01_001DAAB0;
extern void mat4_scale_uniform(void *a0, f32 a1);
/* Resets the four matrices at D_L01_001DAAB0 to unit scale. */
void func_L01_004B32E8(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        mat4_scale_uniform(D_L01_001DAAB0 + i * 64, 1.0f);
    }
}
/* localdecomp:end func_L01_004B32E8 */

/* localdecomp:start func_L01_004B3338 */
extern u8 *tie_bounds;
extern u8 *tie_instances;
extern u8 *tie_class_table[];
extern void func_L01_0040E800(void *, void *, void *);
extern f32 func_L01_0040E468(void *);
extern void func_L01_0040E3F0(void *, void *, f32);

/* Recomputes the world bounding sphere of static instance `index` from its class sphere and
   matrix, and stores the inverse length of each matrix row in the row's fourth word. A nonzero
   `flag` sets bit 0 of the instance's byte at +0x1E. */
void tie_instance_update_bounds(s32 index, s32 flag) {
    u8 *sphere = tie_bounds + (index << 5);
    u8 *matrix = tie_instances + (index << 6);
    s32 saved_bits0 = 0;
    s32 saved_bits1 = 0;
    s32 saved_bits2 = 0;
    f32 one;
    f32 max_scale;
    /* The low six bits of bytes 0, 4 and 8 hold data that survives the recompute. */
    if (sphere[0x1E] & 2) {
        saved_bits0 = sphere[0] & 0x3F;
        saved_bits1 = sphere[4] & 0x3F;
        saved_bits2 = sphere[8] & 0x3F;
    }
    one = 1.0f;
    func_L01_0040E800(sphere, tie_class_table[sphere[0x1D]] + 0x50, matrix);
    max_scale = func_L01_0040E468(matrix);
    max_scale = fmax_asm(max_scale, func_L01_0040E468(matrix + 0x10));
    max_scale = fmax_asm(max_scale, func_L01_0040E468(matrix + 0x20));
    *(f32 *)(sphere + 0xC) = *(f32 *)(tie_class_table[sphere[0x1D]] + 0x5C) * max_scale;
    func_L01_0040E3F0(sphere, sphere, *(f32 *)(matrix + 0x3C));
    vec_add_ba(sphere, sphere, matrix + 0x30);
    *(f32 *)(matrix + 0xC) = one / func_L01_0040E468(matrix);
    *(f32 *)(matrix + 0x1C) = one / func_L01_0040E468(matrix + 0x10);
    *(f32 *)(matrix + 0x2C) = one / func_L01_0040E468(matrix + 0x20);
    if (flag != 0) {
        sphere[0x1E] |= 1;
    }
    if (sphere[0x1E] & 2) {
        sphere[0] = saved_bits0 | (sphere[0] & 0xC0);
        sphere[4] = saved_bits1 | (sphere[4] & 0xC0);
        sphere[8] = saved_bits2 | (sphere[8] & 0xC0);
    }
}
/* localdecomp:end func_L01_004B3338 */

ASM_FUNC("asm/levels", func_L01_004B44CC);
