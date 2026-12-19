#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_00240480;
extern s32 D_00240484;
extern char D_002414D8[];
extern char D_00241500[];
extern s32 func_0012C220(char *);
extern s32 func_00138190(void *, s32);
extern s32 func_001260B0(s32);
extern s32 func_00126070(s32);
extern s32 func_00126270(s32);
extern s32 func_0012B610(char *, s32, s32, s32, s32, s32);

/* localdecomp:start func_00195338 */
void func_00195338(void)
{
    if (func_0012C220(D_00241500) >= 0) {
        func_00138190(0, 0);
        func_001260B0(D_00240484);
        func_00126070(D_00240484);
        func_00126270(D_00240480);
        while (func_0012B610(D_002414D8, 0x4402, 0, 0, 0, 0) < 0) {
        }
    }
}
/* localdecomp:end func_00195338 */
