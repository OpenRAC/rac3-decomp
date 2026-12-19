#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002998E0 */
extern void func_00299C80(void);
extern s32 D_00243BDC;
extern void func_00288920();
extern void func_00299668();
extern void func_0029A0C8(void);
extern void func_00195008(s32);
extern s32 D_00243BE4;
extern s32 D_002403F8;
/* log: from boot_elf twin func_003B38E8 renamed through frontend_pairs.tsv (the US draft called func_003AE438, wrong: retail calls func_00299C88). */
__asm__(".extern D_002403F8, 16");
extern void func_00299C88(void);

/* from boot_elf's func_003B38E8 */
void func_002998E0(void) {
    switch (D_00243BDC) {
    case 0:
        func_00288920(func_00299668, 0, 0);
        func_00299C88();
        D_00243BE4 = 30;
        D_00243BDC++;
        break;
    case 1:
        func_00299C88();
        {
        s32 t = D_00243BE4;
        if (t > 0) {
            t--;
            D_00243BE4 = t;
        }
        D_00243BE4 = t;
        if (t == 0) {
            func_0029A0C8();
        }
        }
        break;
    case 2:
        if (D_002403F8 == 1 || D_002403F8 == 18) {
            func_00195008(1);
        }
        func_00299C80();
        break;
    }
}
/* localdecomp:end func_002998E0 */
