#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_003EEB18();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EEB18 */
extern void func_003EDD40(void);
extern unsigned char D_001D9738[];

/* Constructs a frame element (a rectangle outline): a base element, half the parent's size, with
   bars 0.01 thick in color 0x80F00000 and no update callback. Returns it. */
void *func_003EEB18(unsigned char *element) {
    /* FAKEMATCH: register pins; plain C leaves the vtable in $v0 and the result move after its store (every plain wording tried gave 4-6 differences) */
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
    result = element;
    /* FAKEMATCH: empty asm barrier; keeps the result move before the vtable store */
    __asm__ volatile("" : "+r"(result));
    *(void **)(element + 8) = vtable;
    *(int *)(element + 0x30) = color;
    *(float *)(element + 0x18) = half;
    *(float *)(element + 0x34) = small;
    *(float *)(element + 0x1C) = half;
    *(float *)(element + 0x38) = small;
    *(int *)(element + 0x2C) = 0;
    /* FAKEMATCH: empty asm barrier; keeps object live in $s0 to the end */
    __asm__ volatile("" : "+r"(element));
    return result;
}
/* localdecomp:end func_003EEB18 */
