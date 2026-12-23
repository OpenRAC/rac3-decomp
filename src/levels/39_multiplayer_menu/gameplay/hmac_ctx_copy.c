#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/hmac_ctx_copy.h"

/* localdecomp:start func_L39_004DF158 */
typedef struct { u8 b[64]; } HmacKeyBlock;
typedef struct {
    s32 method;
    s32 digest;
    s32 inner;
    s32 outer;
    s32 flags;
    s32 key_len;
    HmacKeyBlock key;
} HmacContext;
s32 EVP_MD_CTX_copy(s32, s32);

/* hmac_ctx_copy: Copy the three digest contexts, key and method from src to dst. Return 1 on
 * success or zero if a digest copy fails. */
s32 hmac_ctx_copy(HmacContext *dst, HmacContext *src) {
    dst->method = src->method;
    if (EVP_MD_CTX_copy(dst->digest, src->digest) == 0) {
        return 0;
    }
    if (EVP_MD_CTX_copy(dst->inner, src->inner) == 0) {
        return 0;
    }
    if (EVP_MD_CTX_copy(dst->outer, src->outer) == 0) {
        return 0;
    }
    dst->flags = src->flags;
    dst->key_len = src->key_len;
    dst->key = src->key;
    return 1;
}
/* localdecomp:end func_L39_004DF158 */

/* localdecomp:start func_L39_004DF260 */
extern s32 evp_md_size(void *);
extern s32 evp_digest_init(s32, s32);
extern void evp_digest_update(s32, void *, u32);
extern void evp_digest_final(s32, void *, void *);
extern void mp_memcpy_short(void *, void *, s32);
extern void mp_memset_short(void *, s32, s32);

/* OpenSSL's HMAC_Init, with the digest contexts as pointers */
/* HMAC_Init: Prepare the HMAC state in ctx with len bytes of key and digest md. Reuse omitted
 * settings. Return 1 if the inner digest was restored. */
s32 HMAC_Init(HmacContext *ctx, u8 *key, s32 len, s32 md)
{
    s32 i;
    s32 reset = 0;
    u8 pad[64];

    if (md != 0) {
        reset = 1;
        ctx->method = md;
    } else {
        md = ctx->method;
    }
    if (key != 0) {
        reset = 1;
        if (evp_md_size((void *)md) < len) {
            if (!evp_digest_init(ctx->digest, md)) {
                return 0;
            }
            evp_digest_update(ctx->digest, key, len);
            evp_digest_final(ctx->digest, ctx->key.b, &ctx->key_len);
        } else {
            mp_memcpy_short(ctx->key.b, key, len);
            { s32 remaining = 64 - len; mp_memset_short(&ctx->key.b[len], 0, remaining); }
            ctx->key_len = len;
        }
    }
    /* Prepare both padded prefixes once so the same key can be reused. */
    if (reset) {
        for (i = 0; i < 64; i++) {
            pad[i] = 0x36 ^ ctx->key.b[i];
        }
        if (!evp_digest_init(ctx->inner, md)) {
            return 0;
        }
        evp_digest_update(ctx->inner, pad, evp_md_size((void *)md));
        for (i = 0; i < 64; i++) {
            pad[i] = 0x5C ^ ctx->key.b[i];
        }
        evp_digest_init(ctx->outer, md);
        evp_digest_update(ctx->outer, pad, evp_md_size((void *)md));
    }
    return EVP_MD_CTX_copy(ctx->digest, ctx->inner) != 0;
}
/* localdecomp:end func_L39_004DF260 */

/* localdecomp:start func_L39_004DF408 */
/* OpenSSL's HMAC_Update, with the digest contexts as pointers */
/* HMAC_Update: Feed len bytes of data to the working digest of ctx. */
void HMAC_Update(HmacContext *ctx, void *data, u32 len) {
    evp_digest_update(ctx->digest, data, len);
}
/* localdecomp:end func_L39_004DF408 */

/* localdecomp:start func_L39_004DF410 */
/* OpenSSL's HMAC_Final, with the digest contexts as pointers */
/* HMAC_Final: Finish the inner digest and hash it with the outer state of ctx. Write md and len
 * and return 1 on success or zero on failure. */
s32 HMAC_Final(HmacContext *ctx, u8 *md, u32 *len)
{
    u32 inner_len;
    u8 inner_digest[20];

    evp_md_size((void *)ctx->method);
    evp_digest_final(ctx->digest, inner_digest, &inner_len);
    if (!EVP_MD_CTX_copy(ctx->digest, ctx->outer)) {
        return 0;
    }
    evp_digest_update(ctx->digest, inner_digest, inner_len);
    evp_digest_final(ctx->digest, md, len);
    return 1;
}
/* localdecomp:end func_L39_004DF410 */

LINKER_REMNANT("asm/levels", func_L39_004DF4A0);

/* localdecomp:start func_L39_004DF4A8 */
typedef struct {
    s32 top;
    s32 dmax;
    s32 d;
    s32 neg;
} BigNum;
typedef struct {
    s32 pad;
    s32 version;
    s32 write_params;
    BigNum *p;
    BigNum *q;
    BigNum *g;
} DsaKey;
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    s64 flags;
} Asn1String;
extern s32 BN_num_bits(BigNum *);
extern s32 ASN1_object_size(s32, s32, s32);
extern void ASN1_put_object(u8 **, s32, s32, s32, s32);
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 BN_bn2bin(BigNum *, u8 *);
extern s32 i2d_ASN1_INTEGER(Asn1String *, u8 **);

/* OpenSSL's i2d_DSAparams */
/* i2d_DSAparams: Encode the DSA parameters at cursor or measure them for a null cursor. Return
 * the DER byte count, zero for absent params or -1 on allocation failure. */
s32 i2d_DSAparams(DsaKey *params, u8 **cursor)
{
    BigNum *numbers[3];
    Asn1String integer;
    u32 bits, i, content_len = 0, len, max = 0;
    s32 encoded_len, result = -1;
    u8 *next;

    if (params == 0) {
        return 0;
    }
    numbers[0] = params->p;
    numbers[1] = params->q;
    numbers[2] = params->g;

    for (i = 0; i < 3; i++) {
        if (numbers[i] == 0) {
            continue;
        }
        bits = BN_num_bits(numbers[i]);
        len = (bits == 0) ? 0 : ((bits / 8) + 1);
        if (len > max) {
            max = len;
        }
        len = ASN1_object_size(0, len, numbers[i]->neg ? 0x102 : 2);
        content_len += len;
    }

    encoded_len = ASN1_object_size(1, content_len, 16);
    if (cursor == 0) {
        return encoded_len;
    }

    next = *cursor;
    ASN1_put_object(&next, 1, content_len, 16, 0);

    integer.type = 2;
    integer.data = CRYPTO_malloc(max + 4);
    if (integer.data == 0) {
        ERR_put_error(13, 0xB2, 0x21, 0, 0);
        goto err;
    }

    for (i = 0; i < 3; i++) {
        if (numbers[i] == 0) {
            continue;
        }
        integer.length = BN_bn2bin(numbers[i], integer.data);
        i2d_ASN1_INTEGER(&integer, &next);
    }
    CRYPTO_free(integer.data);
    result = encoded_len;
err:
    *cursor = next;
    return result;
}
/* localdecomp:end func_L39_004DF4A8 */

/* localdecomp:start func_L39_004DF668 */
extern u8 ssl_last_registered_digest[];
/* evp_digest_registration_last: Return the final digest descriptor installed before the DSA
 * callbacks. */
void *evp_digest_registration_last(void) {
    return ssl_last_registered_digest;
}
/* localdecomp:end func_L39_004DF668 */

/* localdecomp:start func_L39_004DF678 */
extern u8 ssl_first_registered_digest[];
/* evp_digest_registration_first: Return the first digest descriptor registered during SSL
 * startup. */
void *evp_digest_registration_first(void) {
    return ssl_first_registered_digest;
}
/* localdecomp:end func_L39_004DF678 */

/* localdecomp:start func_L39_004DF688 */
extern u8 ssl_second_registered_digest[];
/* evp_digest_registration_second: Return the second digest descriptor registered before the
 * first two aliases. */
void *evp_digest_registration_second(void) {
    return ssl_second_registered_digest;
}
/* localdecomp:end func_L39_004DF688 */

/* localdecomp:start func_L39_004DF698 */
extern u8 md5_digest_method[];
/* evp_md5: Return the MD5 method used by PEM and the SSL key block calculation. */
void *evp_md5(void) {
    return md5_digest_method;
}
/* localdecomp:end func_L39_004DF698 */

/* localdecomp:start func_L39_004DF6A8 */
extern u8 sha1_digest_method[];
/* evp_sha1: Return the SHA-1 method paired with MD5 for SSL key material. */
void *evp_sha1(void) {
    return sha1_digest_method;
}
/* localdecomp:end func_L39_004DF6A8 */

/* localdecomp:start func_L39_004DF6B8 */
extern char ssl_third_registered_digest[];

/* evp_digest_registration_third: Return the third digest descriptor registered at startup before
 * the last alias. */
void *evp_digest_registration_third(void) {
    return ssl_third_registered_digest;
}
/* localdecomp:end func_L39_004DF6B8 */

LINKER_REMNANT("asm/levels", func_L39_004DF6C8);

/* localdecomp:start func_L39_004DF6D0 */
extern void *func_L39_0011D534(void *, s32, s32);

typedef struct Md2InitView_004DF6D0 {
    s32 num;
    u8 data[16];
    u32 cksm[16];
    u32 state[16];
} Md2InitView_004DF6D0;

/* md2_init: Clear the MD2 state, checksum and partial block in ctx. */
void md2_init(Md2InitView_004DF6D0 *ctx) {
    ctx->num = 0;
    func_L39_0011D534(ctx->state, 0, 0x40);
    func_L39_0011D534(ctx->cksm, 0, 0x40);
    func_L39_0011D534(ctx->data, 0, 0x10);
}
/* localdecomp:end func_L39_004DF6D0 */

/* localdecomp:start func_L39_004DF720 */
/* OpenSSL MD2_Update (md2_dgst.c) */
typedef struct {
    s32 num;
    u8 data[16];
    u32 cksm[16];
    u32 state[16];
} MD2_004DF720;

extern void *mp_memcpy(void *, const void *, unsigned int);
extern void md2_block(void *, u8 *);

/* MD2_Update: Feed len bytes of data to ctx in 16-byte blocks and buffer any tail. */
void MD2_Update(MD2_004DF720 *ctx, u8 *data, u64 len) {
    u8 *block;

    if (len == 0)
        return;

    block = ctx->data;
    if (ctx->num != 0) {
        if ((ctx->num + len) >= 16) {
            mp_memcpy(&block[ctx->num], data, 16 - ctx->num);
            md2_block(ctx, ctx->data);
            data += 16 - ctx->num;
            len -= 16 - ctx->num;
            ctx->num = 0;
        } else {
            mp_memcpy(&block[ctx->num], data, (s32)len);
            ctx->num += (s32)len;
            return;
        }
    }
    while (len >= 16) {
        md2_block(ctx, data);
        data += 16;
        len -= 16;
    }
    mp_memcpy(block, data, (s32)len);
    ctx->num = (s32)len;
}
/* localdecomp:end func_L39_004DF720 */

/* localdecomp:start func_L39_004DF820 */
typedef struct {
    s32 num;
    u8 data[16];
    u32 cksm[16];
    u32 state[16];
} Md2Context;
extern u32 md2_substitution_table[];
extern void *memcpy(void *, const void *, unsigned int);

/* from OpenSSL's md2_block */
/* md2_block: Update the checksum and chaining words of ctx for one 16-byte MD2 block. */
void md2_block(void *ctx, u8 *block)
{
    Md2Context *digest = ctx;
    u32 t, *chaining, *checksum;
    s32 i, j;
    u32 state[48];

    chaining = digest->state;
    checksum = digest->cksm;
    j = checksum[16 - 1];
    for (i = 0; i < 16; i++) {
        state[i] = chaining[i];
        state[i + 16] = t = block[i];
        state[i + 32] = (t ^ chaining[i]);
        j = checksum[i] ^= md2_substitution_table[t ^ j];
    }
    t = 0;
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 48; j += 8) {
            t = state[j + 0] ^= md2_substitution_table[t];
            t = state[j + 1] ^= md2_substitution_table[t];
            t = state[j + 2] ^= md2_substitution_table[t];
            t = state[j + 3] ^= md2_substitution_table[t];
            t = state[j + 4] ^= md2_substitution_table[t];
            t = state[j + 5] ^= md2_substitution_table[t];
            t = state[j + 6] ^= md2_substitution_table[t];
            t = state[j + 7] ^= md2_substitution_table[t];
        }
        t = (t + i) & 0xff;
    }
    memcpy(chaining, state, 16 * sizeof(u32));
    mp_memset_short(state, 0, 48 * sizeof(u32));
}
/* localdecomp:end func_L39_004DF820 */

/* localdecomp:start func_L39_004DFA48 */
/* OpenSSL MD2_Final (md2_dgst.c) */
typedef struct {
    s32 num;
    u8 data[16];
    u32 cksm[16];
    u32 state[16];
} MD2_004DFA48;

extern void md2_block(void *, u8 *);

/* MD2_Final: Finish ctx with padding and the checksum block. Write the 16-byte digest to md. */
void MD2_Final(u8 *md, MD2_004DFA48 *ctx) {
    s32 i, padding;
    u8 *block;
    u32 *state, *checksum;

    block = ctx->data;
    state = ctx->state;
    checksum = ctx->cksm;
    padding = 16 - ctx->num;
    for (i = ctx->num; i < 16; i++)
        block[i] = (u8)padding;

    md2_block(ctx, block);

    for (i = 0; i < 16; i++)
        block[i] = (u8)checksum[i];
    md2_block(ctx, block);

    for (i = 0; i < 16; i++)
        md[i] = (u8)(state[i] & 0xff);
}
/* localdecomp:end func_L39_004DFA48 */

/* localdecomp:start func_L39_004DFB38 */
typedef struct Md5InitView_004DFB38 {
    u32 A;
    u32 B;
    u32 C;
    u32 D;
    u32 Nl;
    u32 Nh;
    u32 data[16];
    s32 num;
} Md5InitView_004DFB38;

/* MD5 context initialisation: the four chaining words, counts cleared, block buffer zeroed */
/* MD5_Init: Initialize the four MD5 chaining words in ctx and clear the bit count and buffer. */
void MD5_Init(Md5InitView_004DFB38 *ctx) {
    ctx->A = 0x67452301;
    ctx->B = 0xEFCDAB89;
    ctx->C = 0x98BADCFE;
    ctx->D = 0x10325476;
    ctx->Nl = 0;
    ctx->Nh = 0;
    ctx->num = 0;
    mp_memset_short(ctx->data, 0, sizeof(ctx->data));
}
/* localdecomp:end func_L39_004DFB38 */

/* localdecomp:start func_L39_004DFB88 */
typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[64];
    s32 len;
} Md5Context;
typedef struct { u8 b[64]; } __attribute__((packed)) S_004DFB88_blk;
extern void md5_transform();
extern void *mp_memcpy(void *, const void *, unsigned int);
/* md5_update: Count len bytes of data and process full MD5 blocks, saving any remainder in ctx. */
void md5_update(Md5Context *ctx, u8 *data, u64 len) {
    u8 *buf = ctx->buf;
    u64 old_low;
    u64 new_low;
    s32 chunk;

    if (len == 0)
        return;
    old_low = ctx->count[0];
    new_low = (old_low + (len << 3)) & 0xFFFFFFFF;
    if (new_low < old_low)
        ctx->count[1]++;
    ctx->count[1] += len >> 29;
    ctx->count[0] = new_low;
    if (ctx->len != 0) {
                if (ctx->len + len < 64) {
            chunk = len;
            mp_memcpy(buf + ctx->len, data, chunk);
            ctx->len += chunk;
            return;
        }
        chunk = 64;
        chunk -= ctx->len;
        mp_memcpy(buf + ctx->len, data, chunk);
        md5_transform(ctx, buf);
        len -= chunk;
        data += chunk;
        ctx->len = 0;
    }
    while (len >= 64) {
        len -= 64;
        *(S_004DFB88_blk *)buf = *(S_004DFB88_blk *)data;
        md5_transform(ctx, buf);
        data += 64;
    }
    ctx->len = len;
    if (len != 0)
        mp_memcpy(buf, data, len);
}
/* localdecomp:end func_L39_004DFB88 */

/* localdecomp:start func_L39_004DFD50 */
extern unsigned int md5_round_constants[];
extern unsigned char md5_message_order[];
extern int md5_byte_order_probe[];

/* Hash one 64-byte block into the four-word state, byte-swapping it first on a big-endian host. */

/* md5_transform: Mix a 64-byte block into the four chaining words in state, converting byte
 * order if needed. */
void md5_transform(unsigned int *state, unsigned int *block)
{
    unsigned int state_a, state_b, state_c, state_d;
    long next_b;
    int i, rotation, rotation_step;
    unsigned int *word;
    unsigned long swapped;

    rotation = 0;
    rotation_step = 0;
    state_a = state[0];
    state_b = state[1];
    state_c = state[2];
    state_d = state[3];
    if (md5_byte_order_probe[0] != *(unsigned char *)md5_byte_order_probe) {
        word = block;
        for (i = 0; i < 16; i++) {
            swapped = *word;
            swapped = ((swapped & 0xFF00FF00) >> 8) | ((swapped & 0x00FF00FF) << 8);
            *word++ = (swapped << 16) | ((swapped & 0xFFFFFFFF) >> 16);
        }
    }
    for (i = 0; i < 16; i++) {
        if (!(i & 3))
            rotation = 7;
        else
            rotation += 5;
        state_a = state_a + md5_round_constants[i] + (((state_c ^ state_d) & state_b) ^ state_d) + block[i];
        state_a = (state_a << rotation) | (state_a >> (32 - rotation));
        state_a += state_b;
        next_b = state_a;
        state_a = state_d;
        state_d = state_c;
        state_c = state_b;
        state_b = next_b;
    }
    for (i = 16; i < 32; i++) {
        rotation += rotation_step;
        if (!(i & 3)) {
            rotation = 5;
            rotation_step = 4;
        } else {
            rotation_step++;
        }
        state_a = state_a + md5_round_constants[i] + (((state_b ^ state_c) & state_d) ^ state_c) + block[md5_message_order[i]];
        state_a = (state_a << rotation) | (state_a >> (32 - rotation));
        state_a += state_b;
        next_b = state_a;
        state_a = state_d;
        state_d = state_c;
        state_c = state_b;
        state_b = next_b;
    }
    for (i = 32; i < 48; i++) {
        rotation += 7;
        if (!(i & 3))
            rotation = 4;
        else if (!(i & 1))
            rotation -= 2;
        state_a = state_a + md5_round_constants[i] + (state_b ^ state_c ^ state_d) + block[md5_message_order[i]];
        state_a = (state_a << rotation) | (state_a >> (32 - rotation));
        state_a += state_b;
        next_b = state_a;
        state_a = state_d;
        state_d = state_c;
        state_c = state_b;
        state_b = next_b;
    }
    for (i = 48; i < 64; i++) {
        rotation += rotation_step;
        if (!(i & 3)) {
            rotation = 6;
            rotation_step = 4;
        } else {
            rotation_step++;
        }
        state_a = state_a + md5_round_constants[i] + ((~state_d | state_b) ^ state_c) + block[md5_message_order[i]];
        state_a = (state_a << rotation) | (state_a >> (32 - rotation));
        state_a += state_b;
        next_b = state_a;
        state_a = state_d;
        state_d = state_c;
        state_c = state_b;
        state_b = next_b;
    }
    state_a += state[0];
    state_b += state[1];
    state_c += state[2];
    state_d += state[3];
    state[0] = state_a;
    state[1] = state_b;
    state[2] = state_c;
    state[3] = state_d;
}
/* localdecomp:end func_L39_004DFD50 */

/* localdecomp:start func_L39_004E00C8 */
typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buf[64];
    s32 len;
} Md5FinalView_004E00C8;
extern void mp_memset(void *, s32, s32);
/* md5_final: Pad the last block of ctx, append the bit count and write the little-endian digest
 * to out. */
void md5_final(u8 *out, Md5FinalView_004E00C8 *ctx) {
    u8 *buf = ctx->buf;
    s32 used = ctx->len;
    u32 word;

    buf[used++] = 0x80;
    /* The final eight bytes of the block hold the bit count. */
    if (ctx->len >= 0x38) {
        while (used < 64)
            buf[used++] = 0;
        ((void (*)(Md5FinalView_004E00C8 *, u8 *))md5_transform)(ctx, buf);
        used = 0;
    }
    mp_memset(buf + used, 0, 0x38 - used);
    word = ctx->count[0];
    buf[0x38] = word;
    buf[0x39] = word >> 8;
    buf[0x3A] = word >> 16;
    buf[0x3B] = word >> 24;
    word = ctx->count[1];
    buf[0x3C] = word;
    buf[0x3D] = word >> 8;
    buf[0x3E] = word >> 16;
    buf[0x3F] = word >> 24;
    ((void (*)(Md5FinalView_004E00C8 *, u8 *))md5_transform)(ctx, buf);
    buf = out;
    word = ctx->state[0];
    *buf++ = word;
    *buf++ = word >> 8;
    *buf++ = word >> 16;
    *buf++ = word >> 24;
    word = ctx->state[1];
    *buf++ = word;
    *buf++ = word >> 8;
    *buf++ = word >> 16;
    *buf++ = word >> 24;
    word = ctx->state[2];
    *buf++ = word;
    *buf++ = word >> 8;
    *buf++ = word >> 16;
    *buf++ = word >> 24;
    word = ctx->state[3];
    *buf++ = word;
    *buf++ = word >> 8;
    *buf++ = word >> 16;
    *buf++ = word >> 24;
    ctx->len = 0;
}
/* localdecomp:end func_L39_004E00C8 */

/* localdecomp:start func_L39_004E0280 */
/* OpenSSL OBJ_NAME_init (o_names.c) */
extern void *obj_name_table __attribute__((section(".data")));
extern void *lh_new(void *, void *);
extern unsigned long obj_name_hash();
extern s32 obj_name_cmp();

/* OBJ_NAME_init: Create the object name hash table on demand. Return 1 if available or zero on
 * failure. */
s32 OBJ_NAME_init(void) {
    if (obj_name_table != 0)
        return 1;
    obj_name_table = lh_new(obj_name_hash, obj_name_cmp);
    return obj_name_table != 0;
}
/* localdecomp:end func_L39_004E0280 */

/* localdecomp:start func_L39_004E02C8 */
/* OpenSSL obj_name_cmp (o_names.c) */
typedef struct {
    s32 type;
    s32 alias;
    const char *name;
    const char *data;
} ON_004E02C8;
typedef struct {
    s32 num;
    s32 (**data)(const char *, const char *);
} STK_004E02C8;
extern void *obj_name_comparators __attribute__((section(".data")));
extern s32 mp_strcmp(const char *, const char *);

/* obj_name_cmp: Compare left and right by type, then use the registered comparator or lexical
 * order. Return the signed ordering. */
s32 obj_name_cmp(ON_004E02C8 *left, ON_004E02C8 *right) {
    s32 order;

    order = left->type - right->type;
    if (order == 0) {
        if (obj_name_comparators != 0 && ((STK_004E02C8 *)obj_name_comparators)->num > left->type) {
            order = ((STK_004E02C8 *)obj_name_comparators)->data[left->type](left->name, right->name);
        } else {
            order = mp_strcmp(left->name, right->name);
        }
    }
    return order;
}
/* localdecomp:end func_L39_004E02C8 */

/* localdecomp:start func_L39_004E0340 */
/* OpenSSL obj_name_hash (o_names.c) */
typedef struct {
    s32 type;
    s32 alias;
    const char *name;
    const char *data;
} ON_004E0340;
typedef struct {
    s32 num;
    unsigned long (**data)(const char *);
} STK_004E0340;
extern void *obj_name_hash_functions __attribute__((section(".data")));
extern unsigned long lh_string_hash(const char *);

/* obj_name_hash: Return the registered or default name hash combined with the type of entry. */
unsigned long obj_name_hash(ON_004E0340 *entry) {
    unsigned long hash;

    if (obj_name_hash_functions != 0 && ((STK_004E0340 *)obj_name_hash_functions)->num > entry->type) {
        hash = ((STK_004E0340 *)obj_name_hash_functions)->data[entry->type](entry->name);
    } else {
        hash = lh_string_hash(entry->name);
    }
    hash ^= entry->type;
    return hash;
}
/* localdecomp:end func_L39_004E0340 */

/* localdecomp:start func_L39_004E03B8 */
/* OpenSSL OBJ_NAME_get */
typedef struct {
    s32 type;
    s32 alias;
    const char *name;
    const char *data;
} ObjName;
extern void *obj_name_table __attribute__((section(".data")));
extern s32 OBJ_NAME_init(void);
extern ObjName *lh_retrieve(void *, ObjName *);

/* OBJ_NAME_get: Return data for name and type or null on failure. Resolve up to ten aliases
 * unless type includes 0x8000. */
const char *OBJ_NAME_get(const char *name, s32 type) {
    ObjName query, *entry;
    s32 hops = 0;
    s32 keep_alias;

    if (name == 0) {
        return 0;
    }
    if (obj_name_table == 0 && !OBJ_NAME_init()) {
        return 0;
    }
    keep_alias = type & 0x8000;
    type &= ~0x8000;
    query.name = name;
    query.type = type;
    for (;;) {
        entry = lh_retrieve(obj_name_table, &query);
        if (entry == 0) {
            return 0;
        }
        if (entry->alias && !keep_alias) {
            if (++hops > 10) {
                return 0;
            }
            query.name = entry->data;
        } else {
            return entry->data;
        }
    }
}
/* localdecomp:end func_L39_004E03B8 */

/* localdecomp:start func_L39_004E0490 */
/* OpenSSL OBJ_NAME_add */
typedef struct {
    s32 num;
    void (**data)(const char *, s32, const char *);
} STK_004E0490;
typedef struct {
    char _p0[0xA0];
    s32 error;
} LH_004E0490;
extern void *obj_name_destructors __attribute__((section(".data")));
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);
extern void *lh_insert(void *, void *);

/* OBJ_NAME_add: Add or replace name and data under type. Bit 0x8000 marks an alias. Return 1 on
 * success or zero on failure. */
s32 OBJ_NAME_add(void *name, s32 type, void *data) {
    ObjName *entry, *previous;
    s32 alias;

    if (obj_name_table == 0 && !OBJ_NAME_init()) {
        return 0;
    }
    alias = type & 0x8000;
    type &= ~0x8000;
    entry = CRYPTO_malloc(sizeof(ObjName));
    if (entry == 0) {
        return 0;
    }
    entry->type = type;
    entry->name = name;
    entry->alias = alias;
    entry->data = data;
    previous = lh_insert(obj_name_table, entry);
    if (previous != 0) {
        if (obj_name_destructors != 0 && ((STK_004E0490 *)obj_name_destructors)->num > previous->type) {
            ((STK_004E0490 *)obj_name_destructors)->data[previous->type](previous->name, previous->type, previous->data);
        }
        CRYPTO_free(previous);
    } else {
        if (((LH_004E0490 *)obj_name_table)->error) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004E0490 */

/* localdecomp:start func_L39_004E05B0 */
/* OpenSSL OBJ_NAME_remove (o_names.c) */
typedef struct {
    s32 type;
    s32 alias;
    const char *name;
    const char *data;
} ON_004E05B0;
typedef struct {
    s32 num;
    void (**data)(const char *, s32, const char *);
} ObjNameFuncStack;
extern void *obj_name_table __attribute__((section(".data")));
extern void *obj_name_destructors __attribute__((section(".data")));
extern ON_004E05B0 *lh_delete(void *, void *);
extern void CRYPTO_free(void *);

/* OBJ_NAME_remove: Remove name of the given type, run its cleanup hook and return 1 if found or
 * zero otherwise. */
s32 OBJ_NAME_remove(const char *name, s32 type) {
    ON_004E05B0 query, *entry;

    if (obj_name_table == 0) {
        return 0;
    }
    type &= ~0x8000;
    query.name = name;
    query.type = type;
    entry = lh_delete(obj_name_table, &query);
    if (entry != 0) {
        if (obj_name_destructors != 0 && ((ObjNameFuncStack *)obj_name_destructors)->num > type) {
            ((ObjNameFuncStack *)obj_name_destructors)->data[type](entry->name, entry->type, entry->data);
        }
        CRYPTO_free(entry);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004E05B0 */

/* localdecomp:start func_L39_004E0668 */
typedef struct ObjNameCleanupEntryView_004E0668 {
    s32 type;
    s32 alias;
    const char *name;
} ObjNameCleanupEntryView_004E0668;
extern s32 obj_name_cleanup_filter __attribute__((section(".data")));
extern s32 OBJ_NAME_remove(const char *, s32);

/* obj_name_cleanup_entry: Remove the supplied name record if its type matches the cleanup
 * filter. */
void obj_name_cleanup_entry(void *record) {
    ObjNameCleanupEntryView_004E0668 *entry = record;
    if (obj_name_cleanup_filter < 0 || obj_name_cleanup_filter == entry->type) {
        OBJ_NAME_remove(entry->name, entry->type);
    }
}
/* localdecomp:end func_L39_004E0668 */

/* localdecomp:start func_L39_004E0698 */
/* OpenSSL OBJ_NAME_cleanup */
typedef struct {
    char _p0[0x28];
    u64 down_load;
} LHash;
extern s32 obj_name_cleanup_filter __attribute__((section(".data")));
extern void *obj_name_comparators __attribute__((section(".data")));
extern void *obj_name_hash_functions __attribute__((section(".data")));
extern void *obj_name_destructors __attribute__((section(".data")));
extern void obj_name_cleanup_entry(void *);
extern void lh_doall(void *, void (*)(void *, void *));
extern void lh_free(void *);
extern void sk_free(void *);

/* OBJ_NAME_cleanup: Remove names of type while hash shrinking is disabled. A negative type
 * releases the entire registry. */
void OBJ_NAME_cleanup(s32 type) {
    u64 saved_threshold;

    if (obj_name_table == 0) {
        return;
    }
    obj_name_cleanup_filter = type;
    saved_threshold = ((LHash *)obj_name_table)->down_load;
    ((LHash *)obj_name_table)->down_load = 0;
    lh_doall(obj_name_table, (void (*)(void *, void *))obj_name_cleanup_entry);
    if (type < 0) {
        lh_free(obj_name_table);
        sk_free(obj_name_hash_functions);
        sk_free(obj_name_comparators);
        sk_free(obj_name_destructors);
        obj_name_table = 0;
        obj_name_hash_functions = 0;
        obj_name_comparators = 0;
        obj_name_destructors = 0;
    } else {
        ((LHash *)obj_name_table)->down_load = saved_threshold;
    }
}
/* localdecomp:end func_L39_004E0698 */

/* localdecomp:start func_L39_004E0748 */
/* OpenSSL add_hash (obj_dat.c) */
typedef struct {
    const char *sn;
    const char *ln;
    s32 nid;
    s32 length;
    u8 *data;
    s32 flags;
} Asn1Object;

typedef struct {
    s32 type;
    Asn1Object *obj;
} AddedObjectIndex;

extern unsigned long lh_string_hash(const char *);

/* add_hash: Hash the object in record by its selected key and return the hash with the key type
 * in the top two bits. */
unsigned long add_hash(void *record) {
    AddedObjectIndex *entry = record;
    Asn1Object *object;
    s32 i;
    unsigned long hash = 0;
    u8 *bytes;

    object = entry->obj;
    switch (entry->type) {
    case 0:
        hash = object->length << 20;
        bytes = object->data;
        for (i = 0; i < object->length; i++)
            hash ^= bytes[i] << ((i * 3) % 24);
        break;
    case 1:
        hash = lh_string_hash(object->sn);
        break;
    case 2:
        hash = lh_string_hash(object->ln);
        break;
    case 3:
        hash = object->nid;
        break;
    }
    hash &= 0x3fffffff;
    hash |= entry->type << 30;
    return hash;
}
/* localdecomp:end func_L39_004E0748 */

/* localdecomp:start func_L39_004E0840 */
/* OpenSSL add_cmp (obj_dat.c) */
typedef struct {
    const char *sn;
    const char *ln;
    s32 nid;
    s32 length;
    u8 *data;
    s32 flags;
} Asn1Object_004E0840;

typedef struct {
    s32 type;
    Asn1Object_004E0840 *obj;
} ObjectIndex_004E0840;

extern s32 mp_memcmp_short(void *, void *, s32);
extern s32 mp_strcmp(const char *, const char *);

/* add_cmp: Return the ordering of left and right by key type and then by encoding, short name,
 * long name or numeric ID. */
s32 add_cmp(void *left, void *right) {
    ObjectIndex_004E0840 *first = left;
    ObjectIndex_004E0840 *second = right;
    Asn1Object_004E0840 *lhs, *rhs;
    s32 order;

    order = first->type - second->type;
    if (order)
        return order;
    lhs = first->obj;
    rhs = second->obj;
    switch (first->type) {
    case 0:
        order = lhs->length - rhs->length;
        if (order)
            return order;
        return mp_memcmp_short(lhs->data, rhs->data, lhs->length);
    case 1:
        if (lhs->sn == 0)
            return -1;
        else if (rhs->sn == 0)
            return 1;
        else
            return mp_strcmp(lhs->sn, rhs->sn);
    case 2:
        if (lhs->ln == 0)
            return -1;
        else if (rhs->ln == 0)
            return 1;
        else
            return mp_strcmp(lhs->ln, rhs->ln);
    case 3:
        return lhs->nid - rhs->nid;
    }
    return 1;
}
/* localdecomp:end func_L39_004E0840 */

/* localdecomp:start func_L39_004E0920 */
/* OpenSSL init_added (obj_dat.c) */
extern void *obj_added_table __attribute__((section(".data")));
extern void *lh_new(void *, void *);
extern unsigned long add_hash(void *);
extern s32 add_cmp(void *, void *);

/* init_added: Allocate the extra object table if absent and return 1 if it is available. */
s32 init_added(void) {
    if (obj_added_table != 0) {
        return 1;
    }
    obj_added_table = lh_new(add_hash, add_cmp);
    return obj_added_table != 0;
}
/* localdecomp:end func_L39_004E0920 */

/* localdecomp:start func_L39_004E0968 */
typedef struct {
    u8 pad0[0x8];
    s32 count;
    u8 padC[0x8];
    s32 flags;
} AddedObject_004E0968;

typedef struct {
    s32 type;
    AddedObject_004E0968 *object;
} ObjectIndex_004E0968;

/* obj_reset_added_references: Reset the added object's count and mark its allocations for
 * cleanup before counting aliases. */
void obj_reset_added_references(ObjectIndex_004E0968 *entry) {
    entry->object->count = 0;
    entry->object->flags |= 0xD;
}
/* localdecomp:end func_L39_004E0968 */

/* localdecomp:start func_L39_004E0988 */
typedef struct AddedObject_004E0988 { u8 pad[8]; s32 count; } AddedObject_004E0988;
typedef struct ObjectIndex_004E0988 { s32 type; AddedObject_004E0988 *object; } ObjectIndex_004E0988;
/* obj_count_added_reference: Count one index entry referring to this added object. */
void obj_count_added_reference(ObjectIndex_004E0988 *entry) {
    entry->object->count++;
}
/* localdecomp:end func_L39_004E0988 */

/* localdecomp:start func_L39_004E09A0 */
typedef struct AddedObject_004E09A0 { u8 pad[8]; s32 count; } AddedObject_004E09A0;
typedef struct ObjectIndex_004E09A0 { s32 type; AddedObject_004E09A0 *object; } ObjectIndex_004E09A0;
extern void ASN1_OBJECT_free(void *);
extern void CRYPTO_free(void *);

/* obj_release_added_entry: Release the object at its last index reference, then free the index
 * record. */
void obj_release_added_entry(void *record) {
    ObjectIndex_004E09A0 *entry = record;
    if (--entry->object->count == 0) {
        ASN1_OBJECT_free(entry->object);
    }
    CRYPTO_free(entry);
}
/* localdecomp:end func_L39_004E09A0 */

/* localdecomp:start func_L39_004E09E0 */
typedef struct {
    char _p0[0x28];
    u64 down_load;
} LH_004E09E0;
extern void *obj_added_table __attribute__((section(".data")));
extern void lh_doall(void *, void (*)(void *, void *));
extern void lh_free(void *);
extern void obj_reset_added_references(ObjectIndex_004E0968 *);
extern void obj_count_added_reference(ObjectIndex_004E0988 *);
extern void obj_release_added_entry(void *);

/* obj_cleanup: Count references across indices, release every dynamic object once and discard
 * the table. */
void obj_cleanup(void) {
    if (obj_added_table == 0) {
        return;
    }
    ((LH_004E09E0 *)obj_added_table)->down_load = 0;
    lh_doall(obj_added_table, (void (*)(void *, void *))obj_reset_added_references);
    lh_doall(obj_added_table, (void (*)(void *, void *))obj_count_added_reference);
    lh_doall(obj_added_table, (void (*)(void *, void *))obj_release_added_entry);
    lh_free(obj_added_table);
    obj_added_table = 0;
}
/* localdecomp:end func_L39_004E09E0 */

LINKER_REMNANT("asm/levels", func_L39_004E0A48);

/* localdecomp:start func_L39_004E0A58 */
typedef struct BuiltinObject_004E0A58 {
    u8 pad0[8];
    s32 nid;
    u8 pad1[0xC];
} BuiltinObject_004E0A58;

typedef struct AddedObjectQuery {
    s32 type;
    void *object;
    u8 pad8[8];
    u8 storage[8];
    u32 object_nid;
    u8 pad1C[0x14];
} AddedObjectQuery;

typedef struct ObjectIndex_004E0A58 {
    s32 type;
    void *object;
} ObjectIndex_004E0A58;

extern BuiltinObject_004E0A58 obj_builtin_table_004E0A58[];
extern s32 obj_added_table_004E0A58[];
extern ObjectIndex_004E0A58 *lh_retrieve_004E0A58(s32, void *);
extern void ERR_put_error_004E0A58(s32, s32, s32, s32, s32);

/* obj_nid2obj: Return the built-in or added ASN.1 object with numeric ID nid, or null if
 * unknown. */
void *obj_nid2obj(u32 nid) {
    AddedObjectQuery query;
    ObjectIndex_004E0A58 *entry;

    if (nid < 0x8C) {
        if (nid != 0 && obj_builtin_table_004E0A58[nid].nid == 0) {
            ERR_put_error_004E0A58(8, 0x67, 0x65, 0, 0);
            return 0;
        }
        return &obj_builtin_table_004E0A58[nid];
    }
    if (obj_added_table_004E0A58[0] == 0) {
        return 0;
    }
    query.type = 3;
    query.object = query.storage;
    query.object_nid = nid;
    entry = lh_retrieve_004E0A58(obj_added_table_004E0A58[0], &query);
    if (entry != 0) {
        return entry->object;
    }
    ERR_put_error_004E0A58(8, 0x67, 0x65, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004E0A58 */

/* localdecomp:start func_L39_004E0B10 */
typedef struct {
    const char *sn;
    const char *ln;
    s32 nid;
    s32 length;
    u8 *data;
    s32 flags;
} Asn1Object_004E0B10;

typedef struct {
    s32 type;
    Asn1Object_004E0B10 *obj;
} ObjectIndex_004E0B10;

extern Asn1Object_004E0B10 obj_builtin_table[];
extern void *obj_added_table __attribute__((section(".data")));
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* obj_nid2sn: Return the short name for built-in or added object number nid, or null. */
const char *obj_nid2sn(int nid) {
    ObjectIndex_004E0B10 query;
    Asn1Object_004E0B10 object;
    ObjectIndex_004E0B10 *entry;

    if (nid >= 0 && nid < 140) {
        if (nid != 0 && obj_builtin_table[nid].nid == 0) {
            ERR_put_error(8, 0x68, 0x65, 0, 0);
            return 0;
        }
        return obj_builtin_table[nid].sn;
    }
    if (obj_added_table == 0)
        return 0;
    query.type = 3;
    query.obj = &object;
    object.nid = nid;
    entry = ((ObjectIndex_004E0B10 *(*)(void *, ObjectIndex_004E0B10 *))lh_retrieve)(obj_added_table, &query);
    if (entry != 0)
        return entry->obj->sn;
    ERR_put_error(8, 0x68, 0x65, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004E0B10 */

/* localdecomp:start func_L39_004E0BC8 */
typedef struct {
    const char *sn;
    const char *ln;
    s32 nid;
    s32 length;
    u8 *data;
    s32 flags;
} Asn1Object_004E0BC8;

typedef struct {
    s32 type;
    Asn1Object_004E0BC8 *obj;
} ObjectIndex_004E0BC8;

extern Asn1Object_004E0BC8 obj_builtin_table_004E0BC8[];
extern void *obj_added_table __attribute__((section(".data")));
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* obj_nid2ln: Return the long name for built-in or added object number nid, or null. */
const char *obj_nid2ln(int nid) {
    ObjectIndex_004E0BC8 query;
    Asn1Object_004E0BC8 object;
    ObjectIndex_004E0BC8 *entry;

    if (nid >= 0 && nid < 140) {
        if (nid != 0 && obj_builtin_table_004E0BC8[nid].nid == 0) {
            ERR_put_error(8, 0x66, 0x65, 0, 0);
            return 0;
        }
        return obj_builtin_table_004E0BC8[nid].ln;
    }
    if (obj_added_table == 0)
        return 0;
    query.type = 3;
    query.obj = &object;
    object.nid = nid;
    entry = ((ObjectIndex_004E0BC8 *(*)(void *, ObjectIndex_004E0BC8 *))lh_retrieve)(obj_added_table, &query);
    if (entry != 0)
        return entry->obj->ln;
    ERR_put_error(8, 0x66, 0x65, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004E0BC8 */

/* localdecomp:start func_L39_004E0C88 */
/* OpenSSL OBJ_obj2nid (obj_dat.c) */
typedef struct {
    const char *sn;
    const char *ln;
    s32 nid;
    s32 length;
    u8 *data;
    s32 flags;
} Asn1Object_004E0C88;

typedef struct {
    s32 type;
    Asn1Object_004E0C88 *obj;
} ObjectIndex_004E0C88;

extern Asn1Object_004E0C88 *obj_sorted_encodings[];
extern s32 obj_cmp(void *, void *);
extern void *obj_bsearch(void *, void *, s32, s32, s32 (*)(void *, void *));

/* OBJ_obj2nid: Return the numeric ID of object, searching dynamic and built-in encodings if
 * necessary. Return zero if unknown. */
s32 OBJ_obj2nid(Asn1Object_004E0C88 *object) {
    Asn1Object_004E0C88 **match;
    ObjectIndex_004E0C88 query, *entry;

    if (object == 0)
        return 0;
    if (object->nid != 0)
        return object->nid;
    if (obj_added_table != 0) {
        query.type = 0;
        query.obj = object;
        entry = ((ObjectIndex_004E0C88 *(*)(void *, ObjectIndex_004E0C88 *))lh_retrieve)(obj_added_table, &query);
        if (entry != 0)
            return entry->obj->nid;
    }
    match = obj_bsearch(&object, obj_sorted_encodings, 0x65, 4, obj_cmp);
    if (match == 0)
        return 0;
    return (*match)->nid;
}
/* localdecomp:end func_L39_004E0C88 */

LINKER_REMNANT("asm/levels", func_L39_004E0D18);

/* localdecomp:start func_L39_004E0D20 */
/* OpenSSL obj_cmp (obj_dat.c) */
typedef struct {
    const char *sn;
    const char *ln;
    s32 nid;
    s32 length;
    u8 *data;
    s32 flags;
} Asn1Object_004E0D20;
extern s32 mp_memcmp_short(void *, void *, s32);

/* obj_cmp: Compare two object pointer slots by encoded length and then bytes. Return the signed
 * ordering. */
s32 obj_cmp(void *left, void *right) {
    Asn1Object_004E0D20 *lhs = *(Asn1Object_004E0D20 **)left;
    Asn1Object_004E0D20 *rhs = *(Asn1Object_004E0D20 **)right;
    s32 order;

    order = lhs->length - rhs->length;
    if (order) {
        return order;
    }
    return mp_memcmp_short(lhs->data, rhs->data, lhs->length);
}
/* localdecomp:end func_L39_004E0D20 */

/* localdecomp:start func_L39_004E0D60 */
/* obj_bsearch: Search num sorted entries of size bytes at base with cmp. Return the matching
 * address for key or null. */
void *obj_bsearch(void *key, void *base, s32 num, s32 size, s32 (*cmp)(void *, void *))
{
    s32 low, high, mid, order;
    char *entry;

    if (num == 0) {
        return 0;
    }
    low = 0;
    high = num;
    while (low < high) {
        mid = (low + high) / 2;
        entry = &((char *)base)[mid * size];
        order = (*cmp)(key, entry);
        if (order < 0) {
            high = mid;
        } else if (order > 0) {
            low = mid + 1;
        } else {
            return entry;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004E0D60 */

LINKER_REMNANT("asm/levels", func_L39_004E0E38);

/* localdecomp:start func_L39_004E0E48 */
/* OpenSSL obj_dat.c's sn_cmp: qsort comparator of two ASN1_OBJECT pointers by short name */
extern s32 mp_strcmp(const char *, const char *);

/* sn_cmp: Return the lexical order of the short names in two object pointer slots. */
s32 sn_cmp(const void *left, const void *right) {
    Asn1Object_004E0BC8 *const *ap = (Asn1Object_004E0BC8 *const *)left;
    Asn1Object_004E0BC8 *const *bp = (Asn1Object_004E0BC8 *const *)right;

    return mp_strcmp((*ap)->sn, (*bp)->sn);
}
/* localdecomp:end func_L39_004E0E48 */

/* localdecomp:start func_L39_004E0E70 */
/* OpenSSL obj_dat.c's ln_cmp: qsort comparator of two ASN1_OBJECT pointers by long name */
extern s32 mp_strcmp(const char *, const char *);

/* ln_cmp: Return the lexical order of the long names in two object pointer slots. */
s32 ln_cmp(const void *left, const void *right) {
    Asn1Object_004E0BC8 *const *ap = (Asn1Object_004E0BC8 *const *)left;
    Asn1Object_004E0BC8 *const *bp = (Asn1Object_004E0BC8 *const *)right;

    return mp_strcmp((*ap)->ln, (*bp)->ln);
}
/* localdecomp:end func_L39_004E0E70 */

/* localdecomp:start func_L39_004E0E98 */
typedef struct ObjCmpEncodingView_004E0E98 {
    char _p0[0xC];
    s32 len;
    void *data;
} ObjCmpEncodingView_004E0E98;
extern s32 mp_memcmp(void *, void *, s32);

/* obj_cmp_encoding: Return the signed ordering of two encoded object identifiers by length and
 * then content. */
s32 obj_cmp_encoding(ObjCmpEncodingView_004E0E98 *left, ObjCmpEncodingView_004E0E98 *right) {
    s32 order = left->len - right->len;
    if (order != 0) {
        return order;
    }
    return mp_memcmp(left->data, right->data, left->len);
}
/* localdecomp:end func_L39_004E0E98 */
