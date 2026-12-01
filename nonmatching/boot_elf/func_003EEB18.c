/* s7 (2026-12-01): the callee takes and returns the object (src/frontbin/3ED988.c defines `O_3E8420 *func_003ED988(O_3E8420 *p)`, src/frontbin/3EDDA0.c calls it with the object): that prototype and a struct type for the object are the natural form, but alone they leave 6 (best store order f8, f30, f18, f2C, f1C, f34, f38; the vtable address then takes $v0 where retail has $a0). sched1 ranks the `$v0 = p` move (priority 1, register weight +1) below every store, so it never comes before the vtable store as retail needs. Field types (f2C float or int, f30 unsigned, f8 a pointer) do not change it. */
/* s6 (2026-12-01): all 5040 orders of the seven plain stores tried (tools/check.py --target frontbin): none below 6; 6 also with the two float pairs as chained assignments (x18 = x1C = 0.5f, x34 = x38 = 0.01f) in every statement order. The store order is not what is missing. */
/* r2e (2026-11-30, nobetter): 6 with --as ps2as stays. New forms: the result copied into a local before the call (10), func_003EDD40 taking the object (6, the same bytes), the matched sibling func_003EF4C8's `new_var = &arg0; return *new_var` (6), a struct type with chained stores `o->x1C = o->x18 = 0.5f` in three orders (8-10), retail's store order through struct fields (6). Still needs @ps2as on its file (needs cut). */
/* US draft of func_003EEB18 (rac3-uya-decomp func_003EE9B8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */
/* Plain-C near miss (2026-11-22): the C below has no pins, barriers or volatile and is
   15 differences with its file's line and 6 with `--as ps2as` (tools/check.py, see
   nonmatching/README.md). The US draft's form, which reaches
   MATCH only with register pins and empty asm barriers (not allowed here), is kept as a study
   aid in the comment at the end of this file.
   CLOSEOUT attempt 1 of 2 (2026-11-24): still 15 / 6 (`--as ps2as`); six more plain wordings
   (inline helpers, a `register` local, an `int` parameter, a comma return, a result local) give
   the same 6 wrong words. See nonmatching/README.md. */

/* localdecomp:start func_003EEB18 */
extern void func_003EDD40(void);
extern unsigned char D_001D9738[];

void *func_003EEB18(unsigned char *object) {
    func_003EDD40();
    *(float *)(object + 0x18) = 0.5f;
    *(int *)(object + 0x2C) = 0;
    *(float *)(object + 0x34) = 0.01f;
    *(float *)(object + 0x1C) = 0.5f;
    *(void **)(object + 8) = D_001D9738;
    *(int *)(object + 0x30) = 0x80F00000;
    *(float *)(object + 0x38) = 0.01f;
    return object;
}
/* localdecomp:end func_003EEB18 */

/* The US draft's form, as Flavius imported it in e923010e (rac3-uya-decomp 13cf5c5): register
   pins and asm barriers, so a study aid only, never matched C and not a candidate here:

extern void func_003EDD40(void);
extern unsigned char D_001D9738[];

void *func_003EEB18(unsigned char *object) {
    register float half __asm__("$f0");
    register float small __asm__("$f1");
    register void *vtable __asm__("$4");
    register void *result __asm__("$2");
    register int color __asm__("$3");

    func_003EDD40();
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
