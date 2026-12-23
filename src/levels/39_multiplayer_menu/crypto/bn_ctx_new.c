#include "common.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BitSet_004FCA98;

/* declared by functions of L39_004FB668.c, which this file was cut from */
extern void *func_L39_004BEED8(s32);

/* localdecomp:start func_L39_004FC3C8 */
extern void *func_L39_004BEED8(s32);
extern void func_L39_004FC410(void *);

typedef struct S_004FC3C8 {
    char _p0[0x108];
    s32 f108;
    char _p10C[4];
} S_004FC3C8;

/* BN_CTX_new: Allocates a big number context (0x110 bytes: a counter and 12 temporary big numbers), initialises it and marks it as heap allocated (flag 1 at +0x108).
 * Returns the context, or 0 when out of memory. */
void *func_L39_004FC3C8(void) {
    S_004FC3C8 *obj = func_L39_004BEED8(sizeof(S_004FC3C8));

    if (obj == 0) {
        return 0;
    }
    func_L39_004FC410(obj);
    obj->f108 = 1;
    return obj;
}
/* localdecomp:end func_L39_004FC3C8 */

/* localdecomp:start func_L39_004FC410 */
extern void func_0011D534(void *, s32, s32);

/* BN_CTX_init: Clears a big number context: zeroes all 0x110 bytes, so the temporary counter and the flags are 0.
 * Parameter p is the context. */
void func_L39_004FC410(void *ctx) {
    s32 *ctx_words = (s32 *)ctx;
    func_0011D534(ctx_words, 0, 0x110);
    ctx_words[0] = 0;
    ctx_words[0x108 / 4] = 0;
}
/* localdecomp:end func_L39_004FC410 */

/* localdecomp:start func_L39_004FC448 */
extern void func_L39_004FC1A0(void *);
extern void func_L39_004BEF28(void *);

typedef struct S_004FC448 {
    s32 f0;
    char items[12][0x14];
    char _pF4[0x108 - 0xF4];
    s32 f108;
} S_004FC448;

/* BN_CTX_free: Frees a big number context: clears each of its 12 temporary big numbers and frees the context itself when it was heap allocated (flag 1).
 * Parameter p is the context. */
void func_L39_004FC448(void *ctx) {
    S_004FC448 *ctx_obj = ctx;
    s32 i;

    for (i = 0; i < 12; i++) {
        func_L39_004FC1A0(ctx_obj->items[i]);
    }
    if (ctx_obj->f108 & 1) {
        func_L39_004BEF28(ctx_obj);
    }
}
/* localdecomp:end func_L39_004FC448 */

/* localdecomp:start func_L39_004FC4B8 */
typedef struct {
    void *data;
    s32 count;
    s32 capacity;
    s32 unkC;
    u32 flags;
} Vec_004FC4B8;

extern s32 D_L39_0046EA50 __attribute__((section(".data")));
extern char D_L39_00478F08[];
extern void *func_0011D380(void *, const void *, unsigned int);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern s32 func_L39_00505980(u32, s32, s32, s32);

/* bn_expand: Makes sure a big number has room for newCap words (8 bytes each, plus one spare): allocates a larger array, copies the used words and frees the old one. Fails when the array is static (flag 2) or the allocation fails. The code also calls func_L39_00505980 with a source line (340), a debug leftover of the original.
 * Parameters: arg0 the big number, newCap the wanted size in words. Returns the big number, or 0 on failure. */
void *func_L39_004FC4B8(void *a, s32 words) {
    Vec_004FC4B8 *bn = a;
    char buf[16];
    void *new_d;

    buf[0] = 0;
    func_L39_00505980((u32)buf, (s32)D_L39_00478F08, 340, ++D_L39_0046EA50);
    if (bn->capacity < words) {
        if (bn->flags & 2) {
            return 0;
        }
        new_d = func_L39_004BEED8((words + 1) * 8);
        if (new_d == 0) {
            return 0;
        }
        if (bn->data != 0) {
            func_0011D380(new_d, bn->data, bn->count * 8);
            func_L39_004BEF28(bn->data);
        }
        bn->data = new_d;
        bn->capacity = words;
    }
    return bn;
}
/* localdecomp:end func_L39_004FC4B8 */

/* localdecomp:start func_L39_004FC580 */
/* from rac4-decomp's func_L00_00538390 */
s32 func_L39_004FC380();
s32 func_L39_004FC5C0(s32, s32);

/* BN_dup: Makes a copy of a big number: creates a new one and copies into it. Returns the copy, or 0 on failure.
 * Parameter arg0 is the source. */
s32 func_L39_004FC580(s32 a) {
    s32 t = func_L39_004FC380();
    if (t == 0) return 0;
    return func_L39_004FC5C0(t, a);
}
/* localdecomp:end func_L39_004FC580 */

/* localdecomp:start func_L39_004FC5C0 */
typedef struct {
    unsigned long *f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_004FC5C0;

extern void *func_L39_004FC4B8(void *, s32);
extern void *func_0011D380(void *, const void *, unsigned int);

/* BN_copy: Copies big number b into a: grows a when needed, copies the digits, the length and the sign. Returns a, or 0 when it cannot grow.
 * Parameters: arg0 the destination, arg1 the source. */
s32 func_L39_004FC5C0(s32 a_, s32 b_) {
    S_004FC5C0 *a = (S_004FC5C0 *)a_;
    S_004FC5C0 *b = (S_004FC5C0 *)b_;
    if (a == b) {
        return (s32)a;
    }
    if (b->f4 > a->f8) {
        if (func_L39_004FC4B8(a, b->f4) == 0) {
            return 0;
        }
    } else if (a == 0) {
        return 0;
    }
    func_0011D380(a->f0, b->f0, b->f4 * 8);
    if ((a->f4 = b->f4) == 0) {
        if (a->f0 != 0) {
            *a->f0 = 0;
        }
    }
    a->fC = b->fC;
    return (s32)a;
}
/* localdecomp:end func_L39_004FC5C0 */

/* localdecomp:start func_L39_004FC668 */
extern s32 func_L39_004FC158(BitSet_004FCA98 *);
/* BN_get_word: Returns the value of a big number when it fits in one word, otherwise -1 (all ones).
 * Parameter a is the big number. */
unsigned long func_L39_004FC668(BitSet_004FCA98 *a) {
    unsigned long ret = 0;
    s32 i;
    if ((func_L39_004FC158(a) + 7) / 8 > 8) return -1;
    for (i = a->f4 - 1; i >= 0; i--) ret = a->f0[i];
    return ret;
}
/* localdecomp:end func_L39_004FC668 */

/* localdecomp:start func_L39_004FC6F8 */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
} BN_004FC6F8;
extern void *func_L39_004FC4B8(void *, s32);

/* BN_set_word: Sets a big number to the single word w (the sign is cleared, the length is 0 for zero, else 1).
 * Parameters: a the big number, w the value. Returns 1, or 0 when it cannot grow. */
s32 func_L39_004FC6F8(BN_004FC6F8 *a, unsigned long w) {
    s32 i;
    s32 n;

    if (((a->dmax > 0) ? a : func_L39_004FC4B8(a, 2)) == 0) {
        return 0;
    }
    n = sizeof(unsigned long) / 8;
    a->neg = 0;
    a->top = 0;
    a->d[0] = w;
    if (a->d[0] != 0) {
        a->top = 1;
    }
    for (i = 1; i < n; i++) {
        a->d[i] = w >> 32;
        if (a->d[i] != 0) {
            a->top = i + 1;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004FC6F8 */

/* localdecomp:start func_L39_004FC780 */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNum_004FC780;

extern void *func_L39_004FC4B8(void *, s32);

/* BN_bin2bn: Reads a big-endian byte string into a big number (creating one when ret is 0): packs the bytes 8 per word, most significant word last, then trims leading zero words.
 * Parameters: s the bytes, len their count, ret an optional destination. Returns the big number, or 0 on failure. */
void *func_L39_004FC780(const u8 *bytes, s32 len, BigNum_004FC780 *bn) {
    u32 words;
    u32 byte_in_word;
    u32 remaining;
    unsigned long word;

    if (bn == 0) {
        bn = (BigNum_004FC780 *) func_L39_004FC380();
    }
    if (bn == 0) {
        return 0;
    }
    word = 0;
    remaining = len;
    if (remaining == 0) {
        bn->top = 0;
        return bn;
    }
    if (((((s32) (remaining + 2) * 8 + 63) / 64 <= bn->dmax) ? bn : func_L39_004FC4B8(bn, (s32) (remaining + 2) * 8 / 64 + 1)) == 0) {
        return 0;
    }
    words = ((remaining - 1) / 8) + 1;
    byte_in_word = (remaining - 1) % 8;
    bn->top = words;
    while (remaining-- > 0) {
        word = (word << 8) | *(bytes++);
        if (byte_in_word-- == 0) {
            unsigned long *d = bn->d;

            d[--words] = word;
            word = 0;
            byte_in_word = 7;
        }
    }
    func_L39_004FC318(bn);
    return bn;
}
/* localdecomp:end func_L39_004FC780 */

/* localdecomp:start func_L39_004FC8C0 */
extern s32 func_L39_004FC158(BitSet_004FCA98 *);
/* BN_bn2bin: Writes a big number as big-endian bytes, without leading zeros.
 * Parameters: p the big number, out the buffer. Returns the number of bytes written. */
s32 func_L39_004FC8C0(BitSet_004FCA98 *a, u8 *out) {
    s32 nbytes = (func_L39_004FC158(a) + 7) / 8;
    s32 idx = nbytes;
    while (idx-- > 0) *out++ = a->f0[idx / 8] >> ((idx % 8) * 8);
    return nbytes;
}
/* localdecomp:end func_L39_004FC8C0 */

/* localdecomp:start func_L39_004FC960 */
/* BN_ucmp: Compares magnitudes of two big numbers: by length first, then digit by digit from the top.
 * Parameters: a0, a1. Returns a positive, negative or zero value. */
s32 func_L39_004FC960(BitSet_004FCA98 *a, BitSet_004FCA98 *b) {
    s32 i;
    unsigned long *ap;
    unsigned long *bp;
    i = a->f4 - b->f4;
    if (i != 0) {
        return i;
    }
    ap = a->f0;
    bp = b->f0;
    for (i = a->f4 - 1; i >= 0; i--) {
        if (ap[i] != bp[i]) {
            return (ap[i] > bp[i]) ? 1 : -1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004FC960 */

/* localdecomp:start func_L39_004FC9D0 */
typedef struct {
    unsigned long *f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_004FC9D0;

/* BN_cmp: Compares two signed big numbers: negative numbers sort below positive ones; then the lengths, then the digits from the top. A null argument sorts below a non-null one.
 * Parameters: a, b. Returns 1 when a is greater, -1 when it is smaller, 0 when equal. */
s32 func_L39_004FC9D0(S_004FC9D0 *a, S_004FC9D0 *b) {
    s32 gt, lt;
    s32 i;
    if (a == 0 || b == 0) {
        if (a != 0) return -1;
        else if (b != 0) return 1;
        else return 0;
    }
    if (a->fC != b->fC) {
        return a->fC == 0 ? 1 : -1;
    }
    if (a->fC == 0) {
        gt = 1;
        lt = -1;
    } else {
        gt = -1;
        lt = 1;
    }
    if (a->f4 > b->f4) return gt;
    if (a->f4 < b->f4) return lt;
    for (i = a->f4 - 1; i >= 0; i--) {
        if (a->f0[i] > b->f0[i]) return gt;
        if (b->f0[i] > a->f0[i]) return lt;
    }
    return 0;
}
/* localdecomp:end func_L39_004FC9D0 */
