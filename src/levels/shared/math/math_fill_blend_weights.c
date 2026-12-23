#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00600B60 */
extern void assert_failed(char *, int, char *);
extern char math_fill_blend_weights_assert_file[];
extern char math_fill_blend_weights_assert_expr[];

/* from rac2-decomp's func_003358A0 */
void func_L39_00600B60(void *unused, char *out, float factor) {
    if (out == 0)
        assert_failed(math_fill_blend_weights_assert_file, 61, math_fill_blend_weights_assert_expr);
    *(float *)(out + 0x0) = factor;
    *(float *)(out + 0x4) = factor * 0.5f;
    *(float *)(out + 0x8) = 1.0f - factor;
    *(float *)(out + 0xC) = (1.0f - factor) * 0.5f;
}
/* localdecomp:end func_L39_00600B60 */
