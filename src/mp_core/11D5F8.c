#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0011D5F8(void *);
extern void func_0011D678(void *);
extern void func_0011D5F8();
extern void func_0011D678();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011D5F8 */
extern s32 D_0019DCE0;
extern s32 D_0019DCE4;
extern s32 D_0019E420;
extern s32 func_00126150(void);
extern void func_001262A0(s32);
void func_0011D5F8(void *ptr) {
    s32 tid = func_00126150();
    if (D_0019DCE0 == tid) {
        D_0019DCE4 = D_0019DCE4 + 1;
    } else {
        func_001262A0(D_0019E420);
        D_0019DCE0 = tid;
        D_0019DCE4 = D_0019DCE4 + 1;
    }
}
/* localdecomp:end func_0011D5F8 */

/* localdecomp:start func_0011D678 */
extern s32 D_0019DCE0;
extern s32 D_0019DCE4;
extern s32 D_0019E420;
extern void func_00126280(s32);
void func_0011D678(void *ptr) {
    D_0019DCE4 = D_0019DCE4 - 1;
    if (D_0019DCE4 == 0) {
        D_0019DCE0 = -1;
        func_00126280(D_0019E420);
    }
}
/* localdecomp:end func_0011D678 */
TEXT_FILL(1);
