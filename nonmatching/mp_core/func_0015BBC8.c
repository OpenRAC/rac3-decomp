/* Near miss of func_0015BBC8 (src/mp_core/15BB50.c), flags @ee296 @eeas -O2 -G0 (the file's
   line): 7 diff (tools/check.py --target mp_core), all of them order or branch kind, no
   missing or extra instruction.
   What differs: in both assert calls the two `lui` of the strings come out the other way
   round (so the other one lands in the delay slot of the test before them); the two
   `||` tests on the top bit of the product use `bnel` where the original has `bnez` with the
   same `daddu $4, $22` in the delay slot; and `exp + n * 4` is added the other way round
   (`addu $2, $2, $3` for `addu $2, $3, $2`). The order of the four buffers, of the
   locals and of the statements is fixed by the stack slots and the matching rest; an
   if/else chain for the early returns, other assert prototypes, a word or pointer
   local for the exponent and the other ee296 flag lines all give the same 7.
   It computes out = base ^ exp mod m on 1024-bit numbers with Montgomery products, from
   the low bit of exp: first the inverse of m mod 2^bits, then x = base * R and r = R mod m,
   then one square of x per exponent bit and one product into r per set bit, and a last
   reduction of r. A zero modulus is reported and copied to out; an even one is reported
   and handed to func_0015BA00, the plain square and multiply. */
#include "common.h"

extern u32 func_0015C0C4(const u32 *);
extern void func_0015C688(u32 *, u32);
extern void *func_0011D380(void *, const void *, u32);
extern char D_001B8AF0[];
extern char D_001B8B20[];
extern void func_00118E98(char *, s32, char *);
extern void func_0015B860(u32 *, u32);
extern s32 func_0015B8A0(const u32 *);
extern s32 func_0015B8B0(const u32 *);
extern s32 func_0015B8F0(u32 *, u32);
extern void func_0015B918(u32 *, u32);
extern void func_0015B940(u32 *, u32);
extern void func_0015BA00(u32 *, const u32 *, const u32 *, const u32 *);
extern void func_0015BB60(u32 *, u32);
extern s32 func_0015C144(const u32 *, const u32 *);
extern void func_0015C1C4(u32 *, u32);
extern void func_0015C2FC(u32 *, u32);
extern void func_0015C448(u32 *, const u32 *);
extern void func_0015C4CC(u32 *, const u32 *, u32);
extern void func_0015C568(u32 *, const u32 *);
extern void func_0015C5EC(u32 *, const u32 *, u32);
extern void func_0015CAB4(u32 *, const u32 *, const u32 *);

/* out = base ^ exp mod m on 1024-bit numbers with Montgomery products, from the low bit of exp.
   A zero modulus is copied to out; an even one falls back to func_0015BA00. */
void func_0015BBC8(u32 *out, const u32 *base, const u32 *exp, const u32 *mod) {
    u32 t[32];
    u32 x[32];
    u32 inv[32];
    u32 r[32];
    u32 bits;
    u32 mask;
    u32 expBits;
    u32 i;
    u32 n;

    bits = func_0015C0C4(mod);
    expBits = func_0015C0C4(exp);
    if (func_0015B8B0(mod)) {
        func_00118E98(D_001B8AF0, 0x3E4, D_001B8B20);
        func_0011D380(out, mod, sizeof(t));
        return;
    }
    if (func_0015B8A0(mod)) {
        func_00118E98(D_001B8AF0, 0x3EE, D_001B8B20);
        func_0015BA00(out, base, exp, mod);
        return;
    }
    n = 0;
    func_0015B860(inv, 0);
    func_0015B860(r, 1);
    i = 0;
    while (i + n < bits) {
        if (func_0015B8F0(r, n)) {
            if (n != 0) {
                i += n;
                func_0015C1C4(r, n);
                n = 0;
            }
            func_0015B918(inv, i);
            func_0015C4CC(r, mod, bits - i);
        } else {
            n++;
        }
    }
    func_0011D380(x, base, sizeof(x));
    func_0015C2FC(x, bits);
    n = 0;
    mask = 1;
    func_0015C688(x, (u32)mod);
    func_0015B860(r, 1);
    func_0015C2FC(r, bits);
    func_0015C688(r, (u32)mod);
    for (i = 0; i < expBits; i++) {
        if (i != 0) {
            func_0015CAB4(t, x, x);
            func_0011D380(x, t, sizeof(t));
            func_0015BB60(x, bits);
            func_0015CAB4(x, x, inv);
            func_0015BB60(x, bits);
            func_0015CAB4(x, x, mod);
            if (func_0015B8F0(x, bits - 1) || func_0015B8F0(t, bits - 1)) {
                func_0015C1C4(x, bits);
                func_0015C1C4(t, bits);
                func_0015C4CC(x, t, bits);
                func_0015B940(x, 1);
            } else {
                func_0015C1C4(x, bits);
                func_0015C1C4(t, bits);
                func_0015C4CC(x, t, bits);
            }
            if (func_0015C144(x, mod)) {
                func_0015C5EC(x, mod, bits);
            }
            mask <<= 1;
            if (mask == 0) {
                mask = 1;
                n++;
            }
        }
        if (mask & exp[n]) {
            func_0015CAB4(t, r, x);
            func_0011D380(r, t, sizeof(t));
            func_0015BB60(r, bits);
            func_0015CAB4(r, r, inv);
            func_0015BB60(r, bits);
            func_0015CAB4(r, r, mod);
            if (func_0015B8F0(r, bits - 1) || func_0015B8F0(t, bits - 1)) {
                func_0015C1C4(r, bits);
                func_0015C1C4(t, bits);
                func_0015C4CC(r, t, bits);
                func_0015B940(r, 1);
            } else {
                func_0015C1C4(r, bits);
                func_0015C1C4(t, bits);
                func_0015C4CC(r, t, bits);
            }
            if (func_0015C144(r, mod)) {
                func_0015C5EC(r, mod, bits);
            }
        }
    }
    func_0011D380(t, r, sizeof(t));
    func_0015BB60(r, bits);
    func_0015CAB4(r, r, inv);
    func_0015BB60(r, bits);
    func_0015CAB4(r, r, mod);
    func_0015C448(r, t);
    func_0015C1C4(r, bits);
    if (func_0015C144(r, mod)) {
        func_0015C568(r, mod);
    }
    func_0011D380(out, r, sizeof(r));
}
