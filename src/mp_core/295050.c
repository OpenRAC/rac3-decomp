#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295050 */
extern void func_0027C118(void);
extern void func_0027DE90(void);
extern void func_002950A0(void);
extern void func_00284470(void);
extern s32 D_002442D8;
extern void (*D_00243650)(void);
void func_00295050(void) {
    func_0027C118();
    func_0027DE90();
    D_002442D8 = -1;
    if (D_00243650 != 0) {
        D_00243650();
    }
    func_002950A0();
    func_00284470();
}
/* localdecomp:end func_00295050 */
