/* c9 (2026-12-07): written as a g++ 2.95 constructor, which is what it is (func_003ED988 calls its own base
 * constructor, stores its vtable at +8 and returns the object): class Root { int f0, f4; virtual ... } (vptr at 8),
 * Mid (the base, with an asm label for func_003ED988), Leaf with f2C/f30/f34/f38, `Leaf::Leaf() { ... }`, compiled
 * by SN's cc1plus (-x c++ on the file's line). All 1370 forms (each subset of Leaf's members in the mem-initializer
 * list, the rest and f18/f1C in the body in every order; also with a virtual destructor) give 6 at best, 2 of them
 * the unresolved vtable symbol: the vtable address takes $v0 and `move $v0, $s0` follows its store, as in C. */
/* s7 (2026-12-01): the callee takes and returns the object (src/frontbin/3ED988.c defines `O_3E8420 *func_003ED988(O_3E8420 *p)`, src/frontbin/3EDDA0.c calls it with the object): that prototype and a struct type for the object are the natural form, but alone they leave 6 (best store order f8, f30, f18, f2C, f1C, f34, f38; the vtable address then takes $v0 where retail has $a0). sched1 ranks the `$v0 = p` move (priority 1, register weight +1) below every store, so it never comes before the vtable store as retail needs. Field types (f2C float or int, f30 unsigned, f8 a pointer) do not change it. */
/* s6 (2026-12-01): all 5040 orders of the seven plain stores tried (tools/check.py --target frontbin): none below 6; 6 also with the two float pairs as chained assignments (x18 = x1C = 0.5f, x34 = x38 = 0.01f) in every statement order. The store order is not what is missing. */
/* r2d (2026-11-30): the file line plus -fno-schedule-insns (9) or -fno-schedule-insns2 (10), natural store order and the 6-diff order: no flag lever either. */
/* w2a (2026-11-30), tried without gain: inline helpers: a base wrapper that calls func_003ED988 and returns the object, an init helper (void, or returning the object, as the return value), a statement expression; with the 6-diff and the natural store order: 6 / 10. */
/* US draft of func_003EE760 (rac3-uya-decomp func_003E91F8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */
/* Plain-C near miss (2026-11-22): the C below has no pins, barriers or volatile and is
   6 differences (tools/check.py, see nonmatching/README.md). The US draft's form, which reaches
   MATCH only with register pins and empty asm barriers (not allowed here), is kept as a study
   aid in the comment at the end of this file. */

/* localdecomp:start func_003EE760 */
extern void func_003ED988(void);
extern unsigned char D_001D9738[];

void *func_003EE760(unsigned char *object) {
    func_003ED988();
    *(float *)(object + 0x18) = 0.5f;
    *(int *)(object + 0x2C) = 0;
    *(float *)(object + 0x34) = 0.01f;
    *(float *)(object + 0x1C) = 0.5f;
    *(void **)(object + 8) = D_001D9738;
    *(int *)(object + 0x30) = 0x80F00000;
    *(float *)(object + 0x38) = 0.01f;
    return object;
}
/* localdecomp:end func_003EE760 */

/* The US draft's form, as Flavius imported it in e923010e (rac3-uya-decomp 13cf5c5): register
   pins and asm barriers, so a study aid only, never matched C and not a candidate here:

extern void func_003ED988(void);
extern unsigned char D_001D9738[];

void *func_003EE760(unsigned char *object) {
    register float half __asm__("$f0");
    register float small __asm__("$f1");
    register void *vtable __asm__("$4");
    register void *result __asm__("$2");
    register int color __asm__("$3");

    func_003ED988();
    half = 0.5f;
    vtable = D_001D9738;
    small = 0.01f;
    color = 0x80F00000;
    result = object;
    __asm__ volatile("" : "+r"(result));
    *(void **)(object + 8) = vtable;
    *(int *)(object + 0x30) = color;
    *(float *)(object + 0x18) = half;
    *(float *)(object + 0x34) = small;
    *(float *)(object + 0x1C) = half;
    *(float *)(object + 0x38) = small;
    *(int *)(object + 0x2C) = 0;
    __asm__ volatile("" : "+r"(object));
    return result;
}
*/
