#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern char D_001B8AF0[];
extern char D_001B8B20[];
extern void func_00118E98(char *, s32, char *);
extern void *func_0011D380(void *, const void *, u32);
extern void func_0015B860(u32 *, u32);
extern s32 func_0015B8B0(const u32 *);
extern void func_0015B9A0();
extern u32 func_0015C0C4(const u32 *);
extern void func_0015CC7C(u32 *, const u32 *, const u32 *, const u32 *);

LINKER_REMNANT("asm/mp_core/remnants", func_0015B9F8);
/* localdecomp:start func_0015BA00 */
/* out = base ^ exp mod m on 1024-bit numbers, square and multiply from the low bit of exp.
   An invalid modulus is reported and copied to out. */
void func_0015BA00(u32 *out, const u32 *base, const u32 *exp, const u32 *mod) {
    u32 r[32];
    u32 x[32];
    u32 bits;
    u32 i;
    u32 mask;
    u32 w;

    mask = 1;
    bits = func_0015C0C4(exp);
    func_0015B9A0(x, base, mod);
    if (func_0015B8B0(mod)) {
        func_00118E98(D_001B8AF0, 0x2A7, D_001B8B20);
        func_0011D380(out, mod, sizeof(r));
        return;
    }
    func_0015B860(r, 1);
    w = 0;
    for (i = 0; i < bits; i++) {
        if (i != 0) {
            mask <<= 1;
            func_0015CC7C(x, x, x, mod);
            if (mask == 0) {
                mask = 1;
                w++;
            }
        }
        if (mask & exp[w]) {
            func_0015CC7C(r, r, x, mod);
        }
    }
    func_0011D380(out, r, sizeof(r));
}
/* localdecomp:end func_0015BA00 */
