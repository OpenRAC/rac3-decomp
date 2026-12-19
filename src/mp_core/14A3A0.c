#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0014A3A0(void *, s32);
extern s32 func_0014A3C8(void *);
extern s32 func_0014A3F0(DmeBuffer *, u32, u32);
extern s32 func_0014A418(DmeBuffer *);
/* --- end of declarations from other files --- */

extern s32 func_001520D8(void *, unsigned long);
extern s32 func_001521C0(void *);
extern s32 func_00152218(DmeBuffer *, u32, u16);
extern s32 func_00152318(DmeBuffer *);

/* localdecomp:start func_0014A3A0 */
s32 func_0014A3A0(void *out, s32 size) {
    return func_001520D8(out, size) ? -1 : 0;
}
/* localdecomp:end func_0014A3A0 */

/* localdecomp:start func_0014A3C8 */
s32 func_0014A3C8(void *slot) {
    return func_001521C0(slot) ? -1 : 0;
}
/* localdecomp:end func_0014A3C8 */

/* localdecomp:start func_0014A3F0 */
s32 func_0014A3F0(DmeBuffer *out, u32 size, u32 alignment) {
    return func_00152218(out, size, alignment) ? -1 : 0;
}
/* localdecomp:end func_0014A3F0 */

/* localdecomp:start func_0014A418 */
s32 func_0014A418(DmeBuffer *buffer) {
    return func_00152318(buffer) ? -1 : 0;
}
/* localdecomp:end func_0014A418 */
