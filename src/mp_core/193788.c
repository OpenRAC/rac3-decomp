#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00193788(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00193788 */
__asm__(".extern D_00240B80, 4");
__asm__(".extern D_00240B84, 4");
__asm__(".extern D_00240BF8, 4");
/* the size hint over 8 keeps the assembler from making this small data:
   retail builds the address with lui/addiu (one macro), not with $gp */
__asm__(".extern D_00240040_00193788, 16");
extern s32 D_00240B84;
extern s32 *D_00240B80;
extern s32 D_00240BF8;
extern s32 D_00240040_00193788[2];
extern char D_001C29C8[];
extern void func_001264E0(s32);
extern s32 func_0012A018(void *);
extern s32 func_0011E718_00193788(const char *, ...);
s32 func_00193788(void) {
    s32 *p;
    func_001264E0(0);
    if (D_00240B80 == 0) return 1;
    if (func_0012A018(D_00240040_00193788) != 0) return 0;
    p = D_00240B80;
    if ((u32)p[0] == 0xFFFFFFFF && p[D_00240B84 + 1] == p[0]) {
        D_00240B80 = 0;
        return 1;
    }
    if (D_00240BF8 == 0) func_0011E718_00193788(D_001C29C8);
    return 0;
}
/* localdecomp:end func_00193788 */
