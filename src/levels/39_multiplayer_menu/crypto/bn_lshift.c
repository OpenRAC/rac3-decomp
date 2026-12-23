#include "common.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BitSet_004FCA98;

/* declared by functions of L39_004FCA98.c, which this file was cut from */
extern void func_L39_004FC318(void *p);

/* localdecomp:start func_L39_004FCB28 */
/* BN_lshift */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
} BN_004FCB28;
extern BN_004FCB28 *func_L39_004FC4B8(BN_004FCB28 *, s32);
extern void *func_0011D534(void *, s32, s32);

/* BN_lshift: Shifts a big number left: r = a << n. Whole words are moved first, the rest by shifting each word and carrying into the next.
 * Parameters: r result, a source, n shift in bits. Returns 1, or 0 when r cannot grow. */
s32 func_L39_004FCB28(BN_004FCB28 *r, BN_004FCB28 *a, s32 n) {
    s32 i, word_shift, left_bits, right_bits;
    unsigned long *rp, *ap;
    unsigned long word;

    if (((a->top + n / 64 + 1 <= r->dmax) ? r : func_L39_004FC4B8(r, a->top + n / 64 + 1)) == 0) {
        return 0;
    }
    r->neg = a->neg;
    word_shift = n / 64;
    left_bits = n % 64;
    right_bits = 64 - left_bits;
    ap = a->d;
    rp = r->d;
    rp[a->top + word_shift] = 0;
    if (left_bits == 0) {
        for (i = a->top - 1; i >= 0; i--) {
            rp[word_shift + i] = ap[i];
        }
    } else {
        for (i = a->top - 1; i >= 0; i--) {
            word = ap[i];
            rp[word_shift + i + 1] |= word >> right_bits;
            rp[word_shift + i] = word << left_bits;
        }
    }
    func_0011D534(rp, 0, word_shift * 8);
    r->top = a->top + word_shift + 1;
    func_L39_004FC318(r);
    return 1;
}
/* localdecomp:end func_L39_004FCB28 */

/* localdecomp:start func_L39_004FCCC8 */
extern void *func_L39_004DBA08(void);

/* bn_method_call_default: Calls the method at +0x10 of an object, creating the object from the default method table (func_L39_004DBA08, slot +0xC) when none is given, and returns the value it stores through the out pointer when the call succeeds.
 * Parameters: a0 the optional object, a1 an optional out pointer (a local is used when 0). Returns the stored value, or 0 when the method reports an error. */
s32 func_L39_004FCCC8(void *object_in, s32 *out_in) {
    s32 out_local;
    s32 *out_ptr = out_in;
    void *object = object_in;
    s32 status;
    s32 (*make_default)(void) = *(s32 (**)(void))((char *)func_L39_004DBA08() + 0xC);
    if (out_ptr == 0) {
        out_ptr = &out_local;
    }
    if (object == 0) {
        object = (void *)make_default();
    }
    status = (*(s32 (**)(void *, s32 *))((char *)object + 0x10))(object, out_ptr);
    if (status != 0) {
        return 0;
    }
    return *out_ptr;
}
/* localdecomp:end func_L39_004FCCC8 */
