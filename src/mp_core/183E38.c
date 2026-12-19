#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00183E38(f32 *real, f32 *imag, s32 size);
/* --- end of declarations from other files --- */

extern void func_00183F40(f32 *, f32 *, s32);
extern void func_00183F50(f32 *, f32 *, s32);
extern void func_00184078(f32 *, f32 *, s32);
extern void func_00183F40(f32 *, f32 *, s32);

/* localdecomp:start func_00183E38 */
void func_00183E38(f32 *first, f32 *second, s32 length) {
    s32 half = length / 2;

    func_00183F40(first, second, half);
    func_00183F50(first, second, half);
}
/* localdecomp:end func_00183E38 */

/* localdecomp:start func_00183E90 */
void func_00183E90(f32 *first, f32 *second, s32 length) {
    s32 half = length / 2;

    func_00183F40(first, second, half);
    func_00183F50(first, second, half);
}
/* localdecomp:end func_00183E90 */

/* localdecomp:start func_00183EE8 */
void func_00183EE8(f32 *first, f32 *second, s32 length) {
    s32 half = length / 2;

    func_00184078(first, second, half);
    func_00183F40(second, first, half);
}
/* localdecomp:end func_00183EE8 */
