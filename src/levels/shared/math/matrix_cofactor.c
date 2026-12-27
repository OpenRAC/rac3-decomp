#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L12_00449F60 */
typedef struct Type1 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
} Type1;

/* from rac4-decomp's func_00476320, renamed */
void matrix_cofactor(Type1 *normal_matrix, Type1 *matrix) {
    normal_matrix->unk_00 = (f32) ((matrix->unk_28 * matrix->unk_14) - (matrix->unk_18 * matrix->unk_24));
    normal_matrix->unk_04 = (f32) ((matrix->unk_08 * matrix->unk_24) - (matrix->unk_28 * matrix->unk_04));
    normal_matrix->unk_08 = (f32) ((matrix->unk_18 * matrix->unk_04) - (matrix->unk_08 * matrix->unk_14));
    normal_matrix->unk_0C = 0.0f;
    normal_matrix->unk_10 = (f32) ((matrix->unk_18 * matrix->unk_20) - (matrix->unk_10 * matrix->unk_28));
    normal_matrix->unk_14 = (f32) ((matrix->unk_28 * matrix->unk_00) - (matrix->unk_08 * matrix->unk_20));
    normal_matrix->unk_18 = (f32) ((matrix->unk_10 * matrix->unk_08) - (matrix->unk_18 * matrix->unk_00));
    normal_matrix->unk_1C = 0.0f;
    normal_matrix->unk_20 = (f32) ((matrix->unk_10 * matrix->unk_24) - (matrix->unk_20 * matrix->unk_14));
    normal_matrix->unk_24 = (f32) ((matrix->unk_20 * matrix->unk_04) - (matrix->unk_00 * matrix->unk_24));
    normal_matrix->unk_28 = (f32) ((matrix->unk_00 * matrix->unk_14) - (matrix->unk_10 * matrix->unk_04));
    normal_matrix->unk_2C = 0.0f;
}
/* localdecomp:end func_L12_00449F60 */
