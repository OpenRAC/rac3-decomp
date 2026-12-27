#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/tie_instance_update_bounds.h"
#include "structs/shared_ui_records.h"
#include "vu0.h"

/* localdecomp:start func_L01_004B32E8 */
__asm__(".extern D_L01_001DAAB0, 4");
extern u8 *D_L01_001DAAB0;
extern void mat4_scale_uniform(void *a0, f32 a1);
/*
 * Resets the four matrices at D_L01_001DAAB0 to unit scale. Ps2EeAs only uses $gp for this if it
 * knows it is small before the use.
 */
void tie_matrices_reset(void) {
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
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec4_scale(void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ f32 unk_5C;
} TieClassTableData;


/*
 * Recomputes the world bounding sphere of static instance `index` from its class sphere and
 * matrix, and stores the inverse length of each matrix row in the row's fourth word. A nonzero
 * `flag` sets bit 0 of the instance's byte.
 */
void tie_instance_update_bounds(s32 index, s32 flag) {
    struct TieInstanceUpdateRecord *sphere = tie_bounds + (index << 5);
    struct TieInstanceUpdateMatrix *matrix = tie_instances + (index << 6);
    s32 saved_bits0 = 0;
    s32 saved_bits1 = 0;
    s32 saved_bits2 = 0;
    f32 one;
    f32 max_scale;
    /* The low six bits of bytes 0, 4 and 8 hold data that survives the recompute. */
    if (sphere->unk_1E & 2) {
        saved_bits0 = sphere->unk_00 & 0x3F;
        saved_bits1 = sphere->unk_04 & 0x3F;
        saved_bits2 = sphere->unk_08 & 0x3F;
    }
    one = 1.0f;
    vec_rotate_by_matrix(sphere, tie_class_table[sphere->tie_class_index] + 0x50, matrix);
    max_scale = vec_length(matrix);
    max_scale = fmax_asm(max_scale, vec_length(matrix->unk_10));
    max_scale = fmax_asm(max_scale, vec_length(matrix->unk_20));
    sphere->unk_0C = ((TieClassTableData *)tie_class_table[sphere->tie_class_index])->unk_5C * max_scale;
    vec4_scale(sphere, sphere, matrix->unk_30.w);
    vec_add_ba(sphere, sphere, &matrix->unk_30);
    matrix->unk_0C = one / vec_length(matrix);
    matrix->unk_1C = one / vec_length(matrix->unk_10);
    matrix->unk_2C = one / vec_length(matrix->unk_20);
    if (flag != 0) {
        sphere->unk_1E |= 1;
    }
    if (sphere->unk_1E & 2) {
        sphere->unk_00 = saved_bits0 | (sphere->unk_00 & 0xC0);
        sphere->unk_04 = saved_bits1 | (sphere->unk_04 & 0xC0);
        sphere->unk_08 = saved_bits2 | (sphere->unk_08 & 0xC0);
    }
}
/* localdecomp:end func_L01_004B3338 */

ASM_FUNC("asm/levels", func_L01_004B44CC);
