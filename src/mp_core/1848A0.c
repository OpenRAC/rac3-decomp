#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_001841B8(f32 *, f32 *, s32);
extern void func_00183F50(f32 *, f32 *, s32);
extern void func_00184078(f32 *, f32 *, s32);
extern void func_001841B8(f32 *, f32 *, s32);

/* localdecomp:start func_001848A0 */
void func_001848A0(f32 *first, f32 *second, s32 length) {
    s32 half = length / 2;

    func_001841B8(first, second, half);
    func_00183F50(first, second, half);
}
/* localdecomp:end func_001848A0 */

/* localdecomp:start func_001848F8 */
void func_001848F8(f32 *first, f32 *second, s32 length) {
    s32 half = length / 2;

    func_00184078(first, second, half);
    func_001841B8(second, first, half);
}
/* localdecomp:end func_001848F8 */
