#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00299BB8 */
extern s32 D_00243BD8;
extern void func_00299850(void);
extern void func_002997C0(void);
extern void func_002999F8(void);
extern void func_002998E0(void);
extern void func_00299A90(void);
extern void func_00299B50(void);
extern void func_00299728(void);
extern void func_00299688(void);
extern s32 func_0028C3D0(s32, s32);

void func_00299BB8(void)
{
    switch (D_00243BD8) {
    case 1:
        func_00299850();
        break;
    case 2:
        func_002997C0();
        break;
    case 3:
        func_002999F8();
        break;
    case 7:
        func_002998E0();
        break;
    case 8:
        func_00299A90();
        break;
    case 5:
        func_00299B50();
        break;
    case 4:
        func_00299728();
        break;
    case 6:
        func_00299688();
        break;
    case 0:
    default:
        func_0028C3D0(0, 0);
        break;
    }
}
/* localdecomp:end func_00299BB8 */
