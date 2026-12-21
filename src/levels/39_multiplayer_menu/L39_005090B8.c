#include "common.h"
#include "dnas.h"

/* localdecomp:start func_L39_005090B8 */
typedef struct N_005090B8 {
    s32 w[3];
} N_005090B8;
typedef struct S_005090B8 {
    s32 len;
    void *buf;
    s32 f8;
    N_005090B8 n;
    N_005090B8 e;
} S_005090B8;
typedef struct In_005090B8 {
    u8 *n;
    s32 nlen;
    u8 *e;
    s32 elen;
} In_005090B8;

extern void func_L39_005128E8(void *);
extern void func_L39_005128F8(void *);
extern s32 func_L39_005115B8(u8 *, s32, void *);
extern s32 func_L39_005119F0(s32, void *);
extern s32 func_L39_00510F60(void *, void *);
extern s32 func_L39_00511540(void *);
extern void *func_L39_004F7590(s32);
extern s32 func_L39_0050CA80(s32);

/* rsa_public_key_load: Loads an RSA public key (a modulus and an exponent, each as bytes and length) into big numbers, checks the exponent is valid, and allocates a block buffer of the modulus length in bytes. Returns 0, or a mapped error code.
 * Parameters: s the key record, in the two byte strings. */
s32 func_L39_005090B8(S_005090B8 *key, In_005090B8 *src) {
    N_005090B8 one;
    s32 status;

    func_L39_005128E8(&key->n);
    func_L39_005128E8(&key->e);
    func_L39_005128E8(&one);
    key->buf = 0;
    do {
        if ((status = func_L39_005115B8(src->n, src->nlen, &key->n)) != 0)
            break;
        if ((status = func_L39_005115B8(src->e, src->elen, &key->e)) != 0)
            break;
        if ((status = func_L39_005119F0(1, &one)) != 0)
            break;
        if (!func_L39_00510F60(&key->e, &one)) {
            status = 0x11;
            break;
        }
        key->len = (func_L39_00511540(&key->n) + 7) / 8;
        if ((key->buf = func_L39_004F7590(key->len)) == 0) {
            status = 0x10;
            break;
        }
        key->f8 = 0;
    } while (0);
    func_L39_005128F8(&one);
    if (status == 0) {
        return 0;
    }
    return func_L39_0050CA80(status);
}
/* localdecomp:end func_L39_005090B8 */

/* localdecomp:start func_L39_005091E8 */
typedef struct {
    u32 blockSize;
    u8 *buf;
    u32 bufLen;
} S_005091E8;

extern void func_L39_004F7510(void *, void *, u32);
struct S_005093A8;
extern s32 func_L39_005093A8(struct S_005093A8 *, u8 *, u32 *, u32, u8 *, void *);

/* rsa_public_encrypt_update: Feeds data to the RSA public operation block by block: bytes are collected until a whole block (the modulus length) is available, each full block is processed by func_L39_005093A8 and its output appended. The rest stays in the key buffer. Returns 0 or the mapped error code.
 * Parameters: ctx the key (block size, buffer, filled count), out the output, outl receives the byte count, outSize the output size, in the input, inl its length, arg6 passed on. */
s32 func_L39_005091E8(S_005091E8 *key, u8 *out, u32 *outl, u32 out_size, u8 *in, u32 inl, s32 arg6) {
    u32 written;
    u32 buffered;
    u32 block_size;
    s32 status;
    u8 *key_buf;

    *outl = 0;
    buffered = key->bufLen;
    block_size = key->blockSize;
    if (buffered + inl < block_size) {
        func_L39_004F7510(key->buf + buffered, in, inl);
        key->bufLen += inl;
        return 0;
    }
    if (buffered != 0) {
        block_size -= buffered;
        func_L39_004F7510(key->buf + buffered, in, block_size);
        in += block_size;
        inl -= block_size;
        status = func_L39_005093A8((struct S_005093A8 *)key, out, &written, out_size, key->buf, (void *)arg6);
        if (status != 0) {
            return func_L39_0050CA80(status);
        }
        out_size -= written;
        out += written;
        *outl += written;
        block_size = key->blockSize;
    }
    if (inl >= block_size) {
        do {
            status = func_L39_005093A8((struct S_005093A8 *)key, out, &written, out_size, in, (void *)arg6);
            if (status != 0) {
                return func_L39_0050CA80(status);
            }
            out_size -= written;
            inl -= key->blockSize;
            in += key->blockSize;
            out += written;
            *outl += written;
        } while (inl >= key->blockSize);
    }
    key_buf = key->buf;
    key->bufLen = inl;
    func_L39_004F7510(key_buf, in, inl);
    return 0;
}
/* localdecomp:end func_L39_005091E8 */

/* localdecomp:start func_L39_00509388 */
/* rsa_public_final: Finishes the public operation: returns 6 when data is still buffered, otherwise 0.
 * Parameter s is the key. */
s32 func_L39_00509388(S_005090B8 *key) {
    if (key->f8 != 0) {
        return 6;
    }
    key->f8 = 0;
    return 0;
}
/* localdecomp:end func_L39_00509388 */

/* localdecomp:start func_L39_005093A8 */
/* log (func_L39_005093A8): best 63 diff with the file's flags (this do-while(0) form gives retail's block layout).
 * - nested ifs / if-else chain / gotos: 74 diff, wrong layout (no "b test" at the top)
 * - do { ... break; } while (0) (also for(;;)/while(1)): 63 diff, layout right, registers differ
 * - inits inside the do: 72; pointer temp pa = &a: 71 (CSEs &a like retail, but hoists the -1 into $fp)
 * - (n + 7) / 8 in every form (temp, explicit if (x < 0), ?:, >> 31, s64, @ee29, -O1/-Os): the compiler
 *   always emits "addiu -1; slt; movz/movn"; retail has "slti x, 0; movn x, x+7" (known gap, see
 *   docs/research/us/permuter_todo.md func_0038F3F8). In the loop form the extra -1 gets a saved register.
 * - @ee29: 77-79 diff; vperm (240 s): base 66, best 54 by moving key->len reads (not a real improvement)
 */
typedef struct {
    u8 data[12];
} N_005093A8;

typedef struct S_005093A8 {
    u32 len;
    u8 pad4[8];
    N_005093A8 mod;
    N_005093A8 exp;
    s32 (*op)(N_005093A8 *, N_005093A8 *, N_005093A8 *, N_005093A8 *, void *);
} S_005093A8;

extern s32 func_L39_00511750(void *, u32, u32, u32 *, u8 *);

/* rsa_public_op: Applies the public operation to one block: reads the input as a big number, runs the key's operation (modular exponentiation with its exponent and modulus) and writes the result as bytes of the modulus length. Returns 0, 10 when the output is too small, or the mapped error code.
 * Parameters: key the key, out the output, outlen receives the length, outmax the output size, in the input block, ctx the temporaries. */
s32 func_L39_005093A8(S_005093A8 *key, u8 *out, u32 *outlen, u32 out_max, u8 *in_block, void *temps) {
    N_005093A8 input;
    N_005093A8 result;
    s32 status;

    func_L39_005128E8(&result);
    func_L39_005128E8(&input);
    do {
        *outlen = key->len;
        if (*outlen > out_max) {
            status = 10;
            break;
        }
        if ((status = func_L39_005115B8(in_block, key->len, &input)) != 0) {
            break;
        }
        if ((status = key->op(&input, &key->exp, &key->mod, &result, temps)) != 0) {
            break;
        }
        status = func_L39_00511750(&result, (func_L39_00511540(&key->mod) + 7) / 8, out_max, outlen, out);
    } while (0);
    func_L39_005128F8(&input);
    func_L39_005128F8(&result);
    if (status == 0) {
        return 0;
    }
    return func_L39_0050CA80(status);
}
/* localdecomp:end func_L39_005093A8 */

/* localdecomp:start func_L39_005094F8 */
extern void func_L39_004F74E8(void *, s32, s32);
extern void func_L39_004F7620(void *);

/* rsa_public_key_free: Releases an RSA public key: clears its modulus and exponent and wipes and frees its block buffer.
 * Parameter s is the key. */
void func_L39_005094F8(S_005090B8 *key) {
    func_L39_005128F8(&key->n);
    func_L39_005128F8(&key->e);
    if (key->buf != 0) {
        func_L39_004F74E8(key->buf, 0, key->len);
        func_L39_004F7620(key->buf);
    }
}
/* localdecomp:end func_L39_005094F8 */

DNAS_KEY_TABLE("asm/levels", func_L39_00509558);

/* localdecomp:start func_L39_00509DF8 */
/* alg_id_not_in_list: Returns 0 when the key value appears in the list of count values, 1 when it does not.
 * Parameters: key the value, count the list length, list the values. */
s32 func_L39_00509DF8(s32 value, s32 count, s32 *values) {
    s32 idx = 0;
    if (count > 0) {
        do {
            if (value == *values++) return 0;
        } while (++idx < count);
    }
    return 1;
}
/* localdecomp:end func_L39_00509DF8 */

/* localdecomp:start func_L39_00509E38 */
/* Ported from rac4-decomp/src/pal/game/00405D38.c. */

/* alg_mask_nibbles: Keeps the low three bits of each of the seven low nibbles of a value and rebuilds the top nibble from the value's top four bits (the top bit of that nibble is dropped).
 * Parameter value is the input. Returns the result. */
u32 func_L39_00509E38(s32 value) {
    u32 result;
    s32 top_nibble;
    s32 nibble;
    s32 high_bits;
    s32 i;

    result = 0;
    top_nibble = value >> 28;
    nibble = 0xF;
    nibble = top_nibble & nibble;
    if ((top_nibble & 7) != 0) {
        high_bits = nibble - (nibble & 8);
    } else {
        high_bits = 5;
    }
    for (i = 0; i < 7; i++) {
        result |= ((value >> (i * 4)) & 7) << (i * 4);
    }
    return (result & 0xFFFFFFF) | (high_bits << 28);
}

/* localdecomp:end func_L39_00509E38 */
