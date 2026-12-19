#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00151578(s32 *channel, ReceiveHandler receive);
extern s32 func_001514F8(void);
extern s32 func_00151550(u32 id, u32 kind, ReceiveHandler handler);
/* --- end of declarations from other files --- */

extern u8 D_001CF5F0[0x2C00];
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00152E30(s32 *, u32, ReceiveHandler);
extern s32 func_00152EE0(u32, u32, ReceiveHandler);

/* localdecomp:start func_001514F8 */
s32 func_001514F8(void) {
    func_0011D534(D_001CF5F0, 0, sizeof(D_001CF5F0));
    return 0;
}
/* localdecomp:end func_001514F8 */
TEXT_FILL(1);

/* localdecomp:start func_00151528 */
s32 func_00151528(s32 *id, u32 kind, ReceiveHandler handler) {
    return func_00152E30(id, kind, handler) ? 30 : 0;
}
/* localdecomp:end func_00151528 */

/* localdecomp:start func_00151550 */
s32 func_00151550(u32 id, u32 kind, ReceiveHandler handler) {
    return func_00152EE0(id, kind, handler) ? 30 : 0;
}
/* localdecomp:end func_00151550 */

/* localdecomp:start func_00151578 */
s32 func_00151578(s32 *id, ReceiveHandler handler) {
    return func_00151528(id, 2, handler);
}
/* localdecomp:end func_00151578 */
