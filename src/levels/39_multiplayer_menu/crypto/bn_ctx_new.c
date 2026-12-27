#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/crypto_types.h"


/* declared by functions of L39_004FB668.c, which this file was cut from */
extern void *CRYPTO_malloc(s32);

/* localdecomp:start func_L39_004FC3C8 */
extern void BN_CTX_init(void *);

typedef struct S_004FC3C8 {
    char _p0[0x108];
    s32 unk_108;
    char _p10C[4];
} S_004FC3C8;

/*
 * Allocates a big number context (0x110 bytes: a counter and 12 temporary big numbers),
 * initialises it and marks it as heap allocated (flag 1). Returns the context, or 0 when out of
 * memory.
 */
void *BN_CTX_new(void) {
    S_004FC3C8 *obj = CRYPTO_malloc(sizeof(S_004FC3C8));

    if (obj == 0) {
        return 0;
    }
    BN_CTX_init(obj);
    obj->unk_108 = 1;
    return obj;
}
/* localdecomp:end func_L39_004FC3C8 */

/* localdecomp:start func_L39_004FC410 */
extern void mp_memset(void *, s32, s32);

/*
 * Clears a big number context: zeroes all 0x110 bytes, so the temporary counter and the flags are
 * 0. Parameter p is the context.
 */
void BN_CTX_init(void *ctx) {
    s32 *ctx_words = ctx;
    mp_memset(ctx_words, 0, 0x110);
    ctx_words[0] = 0;
    ctx_words[0x108 / 4] = 0;
}
/* localdecomp:end func_L39_004FC410 */

/* localdecomp:start func_L39_004FC448 */
extern void BN_clear_free(void *);
extern void CRYPTO_free(void *);

typedef struct BnCtxNewBigNumCtx {
    s32 unk_00;
    char items[12][0x14];
    char _pF4[0x108 - 0xF4];
    s32 unk_108;
} BnCtxNewBigNumCtx;

/*
 * Frees a big number context: clears each of its 12 temporary big numbers and frees the context
 * itself when it was heap allocated (flag 1). Parameter p is the context.
 */
void BN_CTX_free(void *ctx) {
    BnCtxNewBigNumCtx *ctx_obj = ctx;
    s32 i;

    for (i = 0; i < 12; i++) {
        BN_clear_free(ctx_obj->items[i]);
    }
    if (ctx_obj->unk_108 & 1) {
        CRYPTO_free(ctx_obj);
    }
}
/* localdecomp:end func_L39_004FC448 */

/* localdecomp:start func_L39_004FC4B8 */
typedef struct {
    void *data;
    s32 count;
    s32 capacity;
    s32 unk_0C;
    u32 flags;
} Vec;

extern s32 bn_expand_trace_count __attribute__((section(".data")));
extern char bn_lib_source_path[];
extern void *mp_memcpy(void *, const void *, unsigned int);
extern s32 trace_min_site(u32, s32, s32, s32);

/*
 * Makes sure a big number has room for newCap words (8 bytes each, plus one spare): allocates a
 * larger array, copies the used words and frees the old one. Fails when the array is static (flag
 * 2) or the allocation fails. The code also calls `trace_min_site` with a source line (340), a
 * debug leftover of the original. Parameters: arg0 the big number, newCap the wanted size in
 * words. Returns the big number, or 0 on failure.
 */
void *bn_expand(void *a, s32 words) {
    Vec *bn = a;
    char buf[16];
    void *new_d;

    buf[0] = 0;
    trace_min_site((u32)buf, (s32)bn_lib_source_path, 340, ++bn_expand_trace_count);
    if (bn->capacity < words) {
        if (bn->flags & 2) {
            return 0;
        }
        new_d = CRYPTO_malloc((words + 1) * 8);
        if (new_d == 0) {
            return 0;
        }
        if (bn->data != 0) {
            mp_memcpy(new_d, bn->data, bn->count * 8);
            CRYPTO_free(bn->data);
        }
        bn->data = new_d;
        bn->capacity = words;
    }
    return bn;
}
/* localdecomp:end func_L39_004FC4B8 */

/* localdecomp:start func_L39_004FC580 */
/* from rac4-decomp's func_L00_00538390 */
s32 BN_new();
s32 BN_copy(s32, s32);

/*
 * Makes a copy of a big number: creates a new one and copies into it. Returns the copy, or 0 on
 * failure. Parameter arg0 is the source.
 */
s32 BN_dup(s32 a) {
    s32 t = BN_new();
    if (t == 0) return 0;
    return BN_copy(t, a);
}
/* localdecomp:end func_L39_004FC580 */

/* localdecomp:start func_L39_004FC5C0 */
typedef struct {
    unsigned long *unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} S_004FC5C0;

extern void *bn_expand(void *, s32);

/*
 * Copies big number b into a: grows a when needed, copies the digits, the length and the sign.
 * Returns a, or 0 when it cannot grow. Parameters: arg0 the destination, arg1 the source.
 */
s32 BN_copy(s32 a_, s32 b_) {
    S_004FC5C0 *a = (S_004FC5C0 *)a_;
    S_004FC5C0 *b = (S_004FC5C0 *)b_;
    if (a == b) {
        return (s32)a;
    }
    if (b->unk_04 > a->unk_08) {
        if (bn_expand(a, b->unk_04) == 0) {
            return 0;
        }
    } else if (a == 0) {
        return 0;
    }
    mp_memcpy(a->unk_00, b->unk_00, b->unk_04 * 8);
    if ((a->unk_04 = b->unk_04) == 0) {
        if (a->unk_00 != 0) {
            *a->unk_00 = 0;
        }
    }
    a->unk_0C = b->unk_0C;
    return (s32)a;
}
/* localdecomp:end func_L39_004FC5C0 */

/* localdecomp:start func_L39_004FC668 */
extern s32 BN_num_bits(BitSet *);
/*
 * Returns the value of a big number when it fits in one word, otherwise -1 (all ones). Parameter a
 * is the big number.
 */
unsigned long BN_get_word(BitSet *a) {
    unsigned long ret = 0;
    s32 i;
    if ((BN_num_bits(a) + 7) / 8 > 8) return -1;
    for (i = a->top - 1; i >= 0; i--) ret = a->unk_00[i];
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

/*
 * Sets a big number to the single word w (the sign is cleared, the length is 0 for zero, else 1).
 * Parameters: a the big number, w the value. Returns 1, or 0 when it cannot grow.
 */
s32 BN_set_word(BN_004FC6F8 *a, unsigned long w) {
    s32 i;
    s32 n;

    if (((a->dmax > 0) ? a : bn_expand(a, 2)) == 0) {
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


/*
 * Reads a big-endian byte string into a big number (creating one when ret is 0): packs the bytes 8
 * per word, most significant word last, then trims leading zero words. Parameters: s the bytes,
 * len their count, ret an optional destination. Returns the big number, or 0 on failure.
 */
void *BN_bin2bn(const u8 *bytes, s32 len, Asn1TypeClearBigNum *bn) {
    u32 words;
    u32 byte_in_word;
    u32 remaining;
    unsigned long word;

    if (bn == 0) {
        bn = (Asn1TypeClearBigNum *) BN_new();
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
    if (((((s32) (remaining + 2) * 8 + 63) / 64 <= bn->dmax) ? bn : bn_expand(bn, (s32) (remaining + 2) * 8 / 64 + 1)) == 0) {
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
    bn_fix_top(bn);
    return bn;
}
/* localdecomp:end func_L39_004FC780 */

/* localdecomp:start func_L39_004FC8C0 */
/*
 * Writes a big number as big-endian bytes, without leading zeros. Parameters: p the big number,
 * out the buffer. Returns the number of bytes written.
 */
s32 BN_bn2bin(BitSet *a, u8 *out) {
    s32 nbytes = (BN_num_bits(a) + 7) / 8;
    s32 idx = nbytes;
    while (idx-- > 0) *out++ = a->unk_00[idx / 8] >> ((idx % 8) * 8);
    return nbytes;
}
/* localdecomp:end func_L39_004FC8C0 */

/* localdecomp:start func_L39_004FC960 */
/*
 * Compares magnitudes of two big numbers: by length first, then digit by digit from the top.
 * Parameters: a0, a1. Returns a positive, negative or zero value.
 */
s32 BN_ucmp(BitSet *a, BitSet *b) {
    s32 i;
    unsigned long *ap;
    unsigned long *bp;
    i = a->top - b->top;
    if (i != 0) {
        return i;
    }
    ap = a->unk_00;
    bp = b->unk_00;
    for (i = a->top - 1; i >= 0; i--) {
        if (ap[i] != bp[i]) {
            return (ap[i] > bp[i]) ? 1 : -1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004FC960 */

/* localdecomp:start func_L39_004FC9D0 */

/*
 * Compares two signed big numbers: negative numbers sort below positive ones; then the lengths,
 * then the digits from the top. A null argument sorts below a non-null one. Parameters: a, b.
 * Returns 1 when a is greater, -1 when it is smaller, 0 when equal.
 */
s32 BN_cmp(S_004FC5C0 *a, S_004FC5C0 *b) {
    s32 gt, lt;
    s32 i;
    if (a == 0 || b == 0) {
        if (a != 0) return -1;
        else if (b != 0) return 1;
        else return 0;
    }
    if (a->unk_0C != b->unk_0C) {
        return a->unk_0C == 0 ? 1 : -1;
    }
    if (a->unk_0C == 0) {
        gt = 1;
        lt = -1;
    } else {
        gt = -1;
        lt = 1;
    }
    if (a->unk_04 > b->unk_04) return gt;
    if (a->unk_04 < b->unk_04) return lt;
    for (i = a->unk_04 - 1; i >= 0; i--) {
        if (a->unk_00[i] > b->unk_00[i]) return gt;
        if (b->unk_00[i] > a->unk_00[i]) return lt;
    }
    return 0;
}
/* localdecomp:end func_L39_004FC9D0 */
