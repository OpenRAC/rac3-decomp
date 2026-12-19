#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00193A00 */
__asm__(".extern D_00240BF8, 4");
__asm__(".extern D_00240140_00193A00, 16");
__asm__(".extern D_00240144_00193A00, 16");
__asm__(".extern D_00240180_00193A00, 16");
__asm__(".extern D_00240100_00193A00, 16");
/* func_00193A00: D_00240BD0 is the callback slot {fn, pad, long arg} (the layout of E_13B620).  The arg
 store goes through a per-function struct alias in .sdata: gcc sees D_00240BD0_00193A00+8 (a CONST,
 address of a small-data symbol), so it neither splits it nor counts it one insn long, and reorg leaves
 the loop-entry b + nop as retail (a plain long scalar was put in the delay slot). */
__asm__(".extern D_00240140_00193A00, 16");
__asm__(".extern D_00240144_00193A00, 16");
__asm__(".extern D_00240180_00193A00, 16");
__asm__(".extern D_00240100_00193A00, 16");
extern s32 D_00240B88;
extern s32 D_00240BC8;
extern s32 D_00240BF8;
extern s32 D_00240BD0;
extern u32 D_00240140_00193A00[2];
extern s32 D_00240144_00193A00[2];
extern s32 D_00240180_00193A00[2];
extern u8 D_00240100_00193A00[8];
typedef struct { s32 fn; s32 pad; long arg; } E_0013BC30;
extern E_0013BC30 D_00240BD0_00193A00 __attribute__((section(".sdata")));
extern char D_00240DF8[];
extern char D_00240C78[];
extern void func_0011E718();
extern void func_00126B28(void *, void *);
extern s32 func_0012A018();
extern s32 func_00129E18();
extern s32 func_00193590(void);
extern void func_001264E0(s32);
void func_00193A00(s32 a, void *b, unsigned long c) {
    D_00240B88 = 0;
    if (D_00240BC8 != 0) {
        if (D_00240BF8 == 0) func_0011E718(D_00240DF8);
        return;
    }
    D_00240140_00193A00[0] = -1u;
    func_00126B28(D_00240140_00193A00, D_00240144_00193A00);
    D_00240180_00193A00[0] = a;
    D_00240BD0 = (s32)b;
    D_00240BD0_00193A00.arg = c;
    while (func_0012A018(D_00240100_00193A00) != 0) {
        if (D_00240BF8 == 0) func_0011E718(D_00240C78);
        func_00193590();
        func_001264E0(0);
    }
    D_00240BC8 = 1;
    func_00129E18(D_00240100_00193A00, 0x57, 1, D_00240180_00193A00, 4, D_00240140_00193A00, 4, 0, 0);
}
/* localdecomp:end func_00193A00 */
