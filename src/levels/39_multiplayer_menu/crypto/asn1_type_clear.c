#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/crypto/asn1_type_clear.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BitSet_004FCA98;

/* localdecomp:start func_L39_004FB668 */
typedef struct {
    s32 f0;
    void *f4;
} Asn1Type;

extern void ASN1_OBJECT_free(void *);
extern void ASN1_STRING_free(void *);

/* asn1_type_clear: Frees the content of an ASN1_TYPE according to its type (an OBJECT or a string type) and resets it to type 0 with no value. A null pointer or an empty value is ignored.
 * Parameter p is the value. */
void asn1_type_clear(Asn1Type *atype) {
    void *value;
    if (atype != 0) {
        value = atype->f4;
        if (value != 0) {
            switch (atype->f0) {
            case 6:
                ASN1_OBJECT_free(value);
                break;
            case 2: case 3: case 4:
            case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17:
            case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1C:
            case 0x1E:
            case 0x102:
                ASN1_STRING_free(atype->f4);
                break;
            }
            atype->f0 = 0;
            atype->f4 = 0;
        }
    }
}
/* localdecomp:end func_L39_004FB668 */

/* localdecomp:start func_L39_004FB710 */
typedef struct {
    s32 length;
    s32 type;
    unsigned char *data;
} Asn1String;

typedef struct {
    void *algorithm;
} X509Algorithm;

extern void *pause_menu_open_weapons(void *obj);
extern void *evp_md_ctx_new(void);
extern void *CRYPTO_malloc(s32 n);
extern void ERR_put_error(s32 lib, s32 func, s32 reason, char *file, s32 line);
extern s32 evp_digest_init(void *ctx, void *type);
extern void evp_digest_update(void *ctx, void *buf, s32 n);
extern void mp_memset(void *, s32, s32);
extern s32 EVP_VerifyFinal(void *ctx, unsigned char *sig, s32 siglen, void *pkey);
extern void CRYPTO_free(void *p);
extern void evp_md_ctx_free(void *ctx);

/* ASN1_verify */
/* ASN1_verify: Checks a signature over a structure: re-encodes data with i2d, hashes it with the digest named by the algorithm, then verifies the signature with the public key.
 * Parameters: i2d the encoder, a the signature algorithm, signature the signature bit string, data the signed structure, pkey the public key.
 * Returns 1 when valid, 0 when the signature is wrong, -1 on another error (reasons 0x8D unknown digest, 0x21 out of memory, 0x806 bad signature). */
s32 ASN1_verify(s32 (*i2d)(void *, unsigned char **), X509Algorithm *a, Asn1String *signature,
                      void *data, void *pkey) {
    void *md_ctx = 0;
    void *type;
    unsigned char *out, *buf = 0;
    s32 ret = -1, buf_len;

    type = pause_menu_open_weapons(a->algorithm);
    if (type == 0) {
        ERR_put_error(13, 121, 141, 0, 0);
        goto err;
    }
    md_ctx = evp_md_ctx_new();
    if (md_ctx == 0) {
        goto err;
    }
    buf_len = i2d(data, 0);
    buf = CRYPTO_malloc(buf_len);
    if (buf == 0) {
        ERR_put_error(13, 121, 33, 0, 0);
        goto err;
    }
    out = buf;
    i2d(data, &out);
    if (!evp_digest_init(md_ctx, type)) {
        goto err;
    }
    evp_digest_update(md_ctx, buf, buf_len);
    mp_memset(buf, 0, buf_len);
    if (EVP_VerifyFinal(md_ctx, signature->data, signature->length, pkey) <= 0) {
        ERR_put_error(13, 121, 0x806, 0, 0);
        ret = 0;
        goto err;
    }
    ret = 1;
err:
    if (buf != 0) {
        CRYPTO_free(buf);
    }
    if (md_ctx != 0) {
        evp_md_ctx_free(md_ctx);
    }
    return ret;
}
/* localdecomp:end func_L39_004FB710 */

/* localdecomp:start func_L39_004FB898 */
typedef struct Bio Bio;
typedef struct {
    char _p0[0x14];
    s32 (*bgets)(Bio *, char *, s32);
} BioMethod;
struct Bio {
    BioMethod *method;
    long (*callback)(Bio *, s32, const char *, s32, long, long);
    s32 f8;
    s32 init;
};


/* OpenSSL BIO_gets */
/* BIO_gets: Reads one line from a BIO through its gets method, calling the BIO callback before (operation 5) and after (0x85).
 * Parameters: b the BIO, buf the buffer, size its size.
 * Returns the byte count, or -2 when the BIO has no gets method or is not initialised (reasons 0x6F, 0x6E). */
s32 BIO_gets(Bio *bio, char *buf, s32 size) {
    long (*cb)(Bio *, s32, const char *, s32, long, long);
    s32 ret;

    if (bio == 0 || bio->method == 0 || bio->method->bgets == 0) {
        ERR_put_error(32, 0x66, 0x6F, 0, 0);
        return -2;
    }
    cb = bio->callback;
    if (cb != 0 && (ret = (s32)cb(bio, 5, buf, size, 0, 1)) <= 0) {
        return ret;
    }
    if (!bio->init) {
        ERR_put_error(32, 0x66, 0x6E, 0, 0);
        return -2;
    }
    ret = bio->method->bgets(bio, buf, size);
    if (cb != 0) {
        ret = (s32)cb(bio, 0x85, buf, size, 0, (long)ret);
    }
    return ret;
}
/* localdecomp:end func_L39_004FB898 */

/* localdecomp:start func_L39_004FB9A0 */
typedef struct { u8 pad0[0xC]; s32 neg; } S_004FB9A0;
extern s32 BN_ucmp(S_004FB9A0 *, S_004FB9A0 *);
extern s32 BN_usub(S_004FB9A0 *, S_004FB9A0 *, S_004FB9A0 *);
extern s32 BN_uadd(S_004FB9A0 *, S_004FB9A0 *, S_004FB9A0 *);

/* BN_add: from OpenSSL. Adds two signed big numbers: result = lhs + rhs. When the signs differ
   it subtracts the smaller magnitude from the larger and takes the sign of the larger. Returns
   1, or 0 when the result cannot grow. */
s32 BN_add(S_004FB9A0 *result, S_004FB9A0 *lhs, S_004FB9A0 *rhs) {
    S_004FB9A0 *tmp;

    if (lhs->neg != rhs->neg) {
        if (lhs->neg != 0) {
            tmp = lhs;
            lhs = rhs;
            rhs = tmp;
        }
        if (BN_ucmp(lhs, rhs) < 0) {
            if (!BN_usub(result, rhs, lhs)) {
                return 0;
            }
            result->neg = 1;
        } else {
            if (!BN_usub(result, lhs, rhs)) {
                return 0;
            }
            result->neg = 0;
        }
        return 1;
    }
    if (lhs->neg != 0) {
        result->neg = 1;
    } else {
        result->neg = 0;
    }
    return BN_uadd(result, lhs, rhs) != 0;
}
/* localdecomp:end func_L39_004FB9A0 */

/* localdecomp:start func_L39_004FBA78 */
typedef struct 
{
  unsigned long *d;
  s32 top;
  s32 dmax;
  s32 neg;
} BN_004FBA78;
extern BN_004FBA78 *bn_expand_004FBA78(BN_004FBA78 *a, s32 words);
extern unsigned long bn_add_words(unsigned long *rp, unsigned long *ap, unsigned long *bp, s32 n);
/* BN_uadd: from OpenSSL. Adds the magnitudes of two big numbers, result = |lhs| + |rhs|, with
   carry propagation and ignoring signs. Returns 1, or 0 when the result cannot grow. */
s32 BN_uadd(S_004FB9A0 *result_arg, S_004FB9A0 *lhs_arg, S_004FB9A0 *rhs_arg)
{
  BN_004FBA78 *result = (BN_004FBA78 *) result_arg;
  BN_004FBA78 *longer = (BN_004FBA78 *) lhs_arg;
  BN_004FBA78 *shorter = (BN_004FBA78 *) rhs_arg;
  s32 i;
  s32 longer_len;
  s32 shorter_len;
  unsigned long *longer_words;
  unsigned long *shorter_words;
  unsigned long *result_words;
  unsigned long carry;
  unsigned long word;
  BN_004FBA78 *tmp;
  longer_len = longer->top;
  shorter_len = shorter->top;
  if (longer_len < shorter_len)
  {
    tmp = longer;
    longer = shorter;
    shorter = tmp;
    longer_len = longer->top;
    shorter_len = shorter->top;
  }
  if ((((longer_len + 1) <= result->dmax) ? (result) : (bn_expand_004FBA78(result, longer_len + 1))) == 0)
  {
    return 0;
  }
  tmp = shorter;
  result->top = longer_len;
  longer_words = longer->d;
  shorter_words = tmp->d;
  result_words = result->d;
  carry = 0;
  carry = bn_add_words(result_words, longer_words, shorter_words, shorter_len);
  result_words += shorter_len;
  longer_words += shorter_len;
  shorter_words += shorter_len;
  i = shorter_len;
  if (carry)
  {
    while (i < longer_len)
    {
      i++;
      word = *(longer_words++);
      if ((*(result_words++) = word + 1) >= word)
      {
        carry = 0;
        break;
      }
    }

    if ((i >= longer_len) && carry)
    {
      *(result_words++) = 1;
      result->top++;
    }
  }
  if (result_words != longer_words)
  {
    for (; i < longer_len; i++)
    {
      *(result_words++) = *(longer_words++);
    }

  }
  return 1;
}
/* localdecomp:end func_L39_004FBA78 */

/* localdecomp:start func_L39_004FBBE8 */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
} BN_004FBBE8;
extern BN_004FBBE8 *bn_expand(BN_004FBBE8 *, s32);
extern void bn_fix_top(BN_004FBBE8 *);

/* BN_usub: from OpenSSL. Subtracts magnitudes, result = |minuend| - |subtrahend|, where
   |minuend| must be at least |subtrahend|. The borrow propagates through the longer operand.
   Returns 1 on success, 0 on failure. */
s32 BN_usub(S_004FB9A0 *result_arg, S_004FB9A0 *minuend_arg, S_004FB9A0 *subtrahend_arg) {
    BN_004FBBE8 *result = (BN_004FBBE8 *)result_arg;
    BN_004FBBE8 *minuend = (BN_004FBBE8 *)minuend_arg;
    BN_004FBBE8 *subtrahend = (BN_004FBBE8 *)subtrahend_arg;
    s32 minuend_len, subtrahend_len;
    register unsigned long minuend_word, subtrahend_word, *minuend_words, *subtrahend_words, *result_words;
    s32 i, borrow;

    minuend_len = minuend->top;
    subtrahend_len = subtrahend->top;
    if (minuend_len < subtrahend_len) {
        return 0;
    }
    if (((minuend_len <= result->dmax) ? result : bn_expand(result, minuend_len)) == 0) {
        return 0;
    }
    minuend_words = minuend->d;
    subtrahend_words = subtrahend->d;
    result_words = result->d;
    borrow = 0;
    for (i = 0; i < subtrahend_len; i++) {
        minuend_word = *(minuend_words++);
        subtrahend_word = *(subtrahend_words++);
        if (borrow) {
            borrow = (minuend_word <= subtrahend_word);
            minuend_word = minuend_word - subtrahend_word - 1;
        } else {
            borrow = (minuend_word < subtrahend_word);
            minuend_word = minuend_word - subtrahend_word;
        }
        *(result_words++) = minuend_word;
    }
    if (borrow) {
        while (i < minuend_len) {
            i++;
            minuend_word = *(minuend_words++);
            subtrahend_word = minuend_word - 1;
            *(result_words++) = subtrahend_word;
            if (minuend_word > subtrahend_word) break;
        }
    }
    if (result_words != minuend_words) {
        for (;;) {
            if (i++ >= minuend_len) break;
            result_words[0] = minuend_words[0];
            if (i++ >= minuend_len) break;
            result_words[1] = minuend_words[1];
            if (i++ >= minuend_len) break;
            result_words[2] = minuend_words[2];
            if (i++ >= minuend_len) break;
            result_words[3] = minuend_words[3];
            result_words += 4;
            minuend_words += 4;
        }
    }
    result->top = minuend_len;
    bn_fix_top(result);
    return 1;
}
/* localdecomp:end func_L39_004FBBE8 */

/* localdecomp:start func_L39_004FBDA0 */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_004FBDA0;

/* BN_sub: from OpenSSL. Subtracts signed big numbers: result = lhs - rhs. Mixed signs are added
   as magnitudes; equal signs take the larger magnitude minus the smaller and set the sign.
   Returns 1 on success, 0 on failure. */
s32 BN_sub(BN_004FBDA0 *result, BN_004FBDA0 *lhs, BN_004FBDA0 *rhs) {
    s32 max;
    s32 add_magnitudes = 0, result_neg = 0;
    BN_004FBDA0 *tmp;

    if (lhs->neg) {
        if (rhs->neg) {
            tmp = lhs;
            lhs = rhs;
            rhs = tmp;
        } else {
            add_magnitudes = 1;
            result_neg = 1;
        }
    } else {
        if (rhs->neg) {
            add_magnitudes = 1;
            result_neg = 0;
        }
    }
    if (add_magnitudes) {
        if (!BN_uadd((S_004FB9A0 *)result, (S_004FB9A0 *)lhs, (S_004FB9A0 *)rhs)) return 0;
        result->neg = result_neg;
        return 1;
    }
    max = (lhs->top > rhs->top) ? lhs->top : rhs->top;
    if (((max <= result->dmax) ? result : (BN_004FBDA0 *)bn_expand((BN_004FBBE8 *)result, max)) == 0) return 0;
    if (BN_ucmp((S_004FB9A0 *)lhs, (S_004FB9A0 *)rhs) < 0) {
        if (!BN_usub((S_004FB9A0 *)result, (S_004FB9A0 *)rhs, (S_004FB9A0 *)lhs)) return 0;
        result->neg = 1;
    } else {
        if (!BN_usub((S_004FB9A0 *)result, (S_004FB9A0 *)lhs, (S_004FB9A0 *)rhs)) return 0;
        result->neg = 0;
    }
    return 1;
}
/* localdecomp:end func_L39_004FBDA0 */

/* localdecomp:start func_L39_004FBED8 */
typedef struct BN_004FBED8 BN_004FBED8;
extern s32 BN_div(BN_004FBED8 *, BN_004FBED8 *, const BN_004FBED8 *, const BN_004FBED8 *, void *);

/* BN_mod: Remainder of a big number division: rem = m mod d. Calls BN_div with no quotient.
 * Parameters: rem the result, m the dividend, d the divisor, ctx the temporary pool. Returns what BN_div returns (1 or 0). */
s32 BN_mod(BN_004FBED8 *rem, const BN_004FBED8 *m, const BN_004FBED8 *d, void *ctx) {
    return BN_div(0, rem, m, d, ctx);
}
/* localdecomp:end func_L39_004FBED8 */

/* localdecomp:start func_L39_004FBF10 */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNum;

typedef struct {
    s32 tos;
    BigNum bn[16];
} BigNumCtx;

extern BigNum *BN_new(void);
extern s32 BN_set_word(BigNum *, s32);
extern s32 BN_copy(BigNum *, BigNum *);
extern s32 BN_mul(BigNum *, BigNum *, BigNum *, BigNumCtx *);
extern void BN_free(void *);

/* OpenSSL BN_mod_inverse (0.9.5 style, BN_CTX with an inline bn[] array) */
/* BN_mod_inverse: Modular inverse by the extended Euclidean algorithm: finds r with a * r = 1 (mod n). It tracks the sign of the cofactor and adds n at the end when it is negative. Fails (0) when a and n are not coprime.
 * Parameters: in an optional result, a the number, n the modulus, ctx the temporaries. Returns the result, or 0. */
BigNum *BN_mod_inverse(BigNum *result_in, BigNum *a, BigNum *n, BigNumCtx *ctx) {
    BigNum *rem_a, *rem_b, *coef_x, *coef_y, *rem_m, *quot, *r = 0;
    BigNum *tmp, *ret = 0;
    s32 sign;

    rem_a = &ctx->bn[ctx->tos];
    rem_b = &ctx->bn[ctx->tos + 1];
    coef_x = &ctx->bn[ctx->tos + 2];
    quot = &ctx->bn[ctx->tos + 3];
    rem_m = &ctx->bn[ctx->tos + 4];
    coef_y = &ctx->bn[ctx->tos + 5];
    ctx->tos += 6;
    if (result_in == 0) {
        r = BN_new();
    } else {
        r = result_in;
    }
    if (r == 0) goto err;

    BN_set_word(coef_x, 0);
    BN_set_word(coef_y, 1);
    if (BN_copy(rem_a, a) == 0) goto err;
    if (BN_copy(rem_b, n) == 0) goto err;
    sign = 1;

    while (!(rem_b->top == 0 || (rem_b->top == 1 && rem_b->d[0] == 0))) {
        if (!BN_div((void *)quot, (void *)rem_m, (void *)rem_a, (void *)rem_b, ctx)) goto err;
        tmp = rem_a;
        rem_a = rem_b;
        rem_b = rem_m;
        if (!BN_mul(tmp, quot, coef_x, ctx)) goto err;
        if (!BN_add((void *)tmp, (void *)tmp, (void *)coef_y)) goto err;
        rem_m = coef_y;
        coef_y = coef_x;
        coef_x = tmp;
        sign = -sign;
    }
    if (sign < 0) {
        if (!BN_sub((void *)coef_y, (void *)n, (void *)coef_y)) goto err;
    }
    if (rem_a->top == 1 && rem_a->d[0] == 1) {
        ret = BN_mod((void *)r, (void *)coef_y, (void *)n, ctx) ? r : 0;
    }
err:
    if (ret == 0 && result_in == 0) BN_free(r);
    ctx->tos -= 6;
    return ret;
}
/* localdecomp:end func_L39_004FBF10 */

/* localdecomp:start func_L39_004FC158 */
extern s32 BN_num_bits_word(unsigned long);

/* BN_num_bits: Number of significant bits of a big number: 64 bits for every full word below the top one, plus the bits of the top word. A zero number gives 0.
 * Parameter a0 is the big number. */
s32 BN_num_bits(BitSet_004FCA98 *a) {
    s32 top = a->f4;
    s32 r = 0;
    if (top != 0) {
        s32 bits = (top - 1) << 6;
        r = bits + BN_num_bits_word(a->f0[top - 1]);
    }
    return r;
}
/* localdecomp:end func_L39_004FC158 */

/* localdecomp:start func_L39_004FC1A0 */
typedef struct {
    void *buf;
    int pad4;
    int count;
    int padC;
    unsigned int flags;
} S_004FC1A0;
extern void mp_memset(void *, int, int);
extern void CRYPTO_free(void *);

/* BN_clear_free: Wipes a big number: zeroes its digit array and frees it unless the array is static (flag 2), then zeroes the structure and frees it when it was heap allocated (flag 1). A null pointer is ignored.
 * Parameter p is the big number. */
void BN_clear_free(S_004FC1A0 *a)
{
    unsigned int malloced;
    if (a == 0)
        return;
    if (a->buf != 0) {
        mp_memset(a->buf, 0, a->count << 3);
        if (!(a->flags & 2))
            CRYPTO_free(a->buf);
    }
    malloced = a->flags & 1;
    mp_memset(a, 0, 0x14);
    if (malloced)
        CRYPTO_free(a);
}
/* localdecomp:end func_L39_004FC1A0 */

/* localdecomp:start func_L39_004FC228 */
extern void CRYPTO_free(void *p);

typedef struct S_004FC228 {
    void *f0;
    char _p4[0xC];
    s32 f10;
} S_004FC228;

/* BN_free: Frees a big number without wiping it: the digit array (unless static, flag 2), marks it freed (flag 0x8000), then frees the structure if it was heap allocated (flag 1).
 * Parameter arg0 is the big number. */
void BN_free(void *a) {
    S_004FC228 *bn = (S_004FC228 *)a;

    if (bn == 0) {
        return;
    }
    if (bn->f0 != 0 && !(bn->f10 & 2)) {
        CRYPTO_free(bn->f0);
    }
    bn->f10 |= 0x8000;
    if (bn->f10 & 1) {
        CRYPTO_free(bn);
    }
}
/* localdecomp:end func_L39_004FC228 */

/* localdecomp:start func_L39_004FC288 */
/* bn_zero_extend: Raises a big number to at least n words: grows the array when it is too small and zeroes the new top words. The length (top) is left unchanged.
 * Parameters: a the big number, n the word count. */
void bn_zero_extend(BN_004FBBE8 *a, s32 n) {
    s32 i;
    if (a->top < n) {
        if (a->dmax < n) {
            bn_expand(a, n);
        }
        for (i = a->top; i < n; i++) {
            a->d[i] = 0;
        }
    }
}
/* localdecomp:end func_L39_004FC288 */
