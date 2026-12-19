#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00193590 */
extern s32 *D_00240BA0[2];
extern u8 *D_00240BB8[2];
extern s32 D_00240BC8;
extern s32 D_00240BD0;
extern s32 D_00240140;
typedef struct { void (*fn)(s32, long); s32 pad; long arg; } E_13B620;
extern s32 *D_00240B80;
extern s32 D_00240B90;
extern s32 D_00240B94;
extern s32 D_00240B98;
extern s32 D_00240B9C;
extern E_13B620 *D_00240BB0_00193590[2];
extern s32 D_00240BC0;
extern s32 D_00240BC4;
extern void (*D_00240BE4)(s32, long);
extern long D_00240BE8;
extern s32 func_00193788(void);
extern void func_001264E0(s32);
extern void func_00194550(void);
extern s32 func_00194A38(s32);
__asm__(".extern D_00240B80, 4");
__asm__(".extern D_00240B90, 4");
__asm__(".extern D_00240B94, 4");
__asm__(".extern D_00240B98, 4");
__asm__(".extern D_00240B9C, 4");
__asm__(".extern D_00240BA0, 8");
__asm__(".extern D_00240BB0_00193590, 8");
__asm__(".extern D_00240BB8, 8");
__asm__(".extern D_00240BC0, 4");
__asm__(".extern D_00240BC4, 4");
__asm__(".extern D_00240BC8, 4");
__asm__(".extern D_00240BD0, 4");
__asm__(".extern D_00240BE4, 4");
__asm__(".extern D_00240BE8, 8");
extern s32 D_00240080[2];
extern E_13B620 D_00240BD0_00193590 __attribute__((section(".sdata")));

s32 func_00193590(void) {
    if (D_00240B80 != 0 && func_00193788() != 0) {
        if (D_00240B9C != 0) {
            if (D_00240BE4 != 0) {
                D_00240BE4(D_00240080[1], D_00240BE8);
            }
            D_00240BE4 = 0;
            D_00240B9C = 0;
        } else {
            s32 i = D_00240BC0 != 1;
            s32 j;
            for (j = 0; j < *D_00240BA0[i]; j++) {
                E_13B620 *e = (E_13B620 *)((j << 4) + (s32)D_00240BB0_00193590[i]);
                if (e->fn != 0) e->fn(((s32 *)D_00240BB8[i])[j + 1], e->arg);
            }
        }
    }
    if (D_00240BC8 != 0) {
        func_001264E0(0);
        if ((u32)D_00240140 != 0xFFFFFFFF) {
            void (*fn)(s32, long) = (void (*)(s32, long))D_00240BD0;
            if (fn != 0) {
                long a = D_00240BD0_00193590.arg;
                D_00240BD0 = 0;
                D_00240BD0_00193590.arg = 0;
                fn(D_00240140, a);
            }
            D_00240140 = 0;
            D_00240BC8 = 0;
        }
    }
    if (D_00240B80 == 0) {
        if (*D_00240BA0[D_00240BC0] != 0 && D_00240BC4 == 0) func_00194550();
    }
    if (D_00240B94 != 0) {
        func_00194A38(1);
        if (D_00240B98 != 0) {
            D_00240B94 = 0;
            D_00240B98 = 0;
            if (D_00240B90 != 0) ((void (*)(s32))D_00240B90)(1);
        }
    }
    return D_00240B80 != 0 || D_00240BC8 != 0;
}
/* localdecomp:end func_00193590 */
