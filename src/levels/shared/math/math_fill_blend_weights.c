#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_math_records.h"

/* localdecomp:start func_L39_00600B60 */
extern void assert_failed(char *, int, char *);
extern char math_fill_blend_weights_assert_file[];
extern char math_fill_blend_weights_assert_expr[];

/* from rac2-decomp's func_003358A0 */
void math_fill_blend_weights(void *unused, struct MathFillBlendWeightsOut *out, float factor) {
    if (out == 0)
        assert_failed(math_fill_blend_weights_assert_file, 61, math_fill_blend_weights_assert_expr);
    out->factor = factor;
    out->unk_04 = factor * 0.5f;
    out->unk_08 = 1.0f - factor;
    out->unk_0C = (1.0f - factor) * 0.5f;
}
/* localdecomp:end func_L39_00600B60 */
