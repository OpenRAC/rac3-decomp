#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EEB80 */
extern s32 D_001D9730_g;
extern s32 func_003EDF60(s32, s32);
/* Returns whether the element is a frame for type_id (D_001D9730), falling back on the plain
   element's test. */
s32 func_003EEB80(s32 element, s32 type_id) {
    if (type_id != D_001D9730_g) return func_003EDF60(element, type_id);
    return 1;
}
/* localdecomp:end func_003EEB80 */

/* localdecomp:start func_003EEBB0 */
extern s32 D_001D9730_g;
/* Returns the frame element's type id. */
s32 func_003EEBB0(void) { return D_001D9730_g; }
/* localdecomp:end func_003EEBB0 */
