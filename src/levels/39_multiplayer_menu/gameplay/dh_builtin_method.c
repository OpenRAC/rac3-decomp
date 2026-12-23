#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/dh_builtin_method.h"

/* declared by functions of L39_004E1CB8.c, which this file was cut from */
extern void CRYPTO_free(void *);

/* localdecomp:start func_L39_004E2440 */
extern u8 dh_builtin_dispatch[];

/* dh_builtin_method: Return the method descriptor used for the default DH implementation. */
void *dh_builtin_method(void) {
    return dh_builtin_dispatch;
}
/* localdecomp:end func_L39_004E2440 */

/* localdecomp:start func_L39_004E2450 */
extern void BN_free(void *);
extern void method_call_finish(void *);
extern void CRYPTO_free(void *);

struct DhContext;

typedef struct DhParameters_004E2450 {
    u8 pad0[0xC];
    u8 p[0x14];
    u8 g[0x14];
    u8 pub[0x14];
    u8 priv[0x14];
    u8 pad5C[8];
    void *mont;
} DhParameters_004E2450;

typedef struct DhOwner_004E2450 {
    u8 pad0[8];
    DhParameters_004E2450 *dh;
} DhOwner_004E2450;

/* dh_method_cleanup: Release the four integers and modular arithmetic state owned by the DH
 * context and return zero. */
s32 dh_method_cleanup(struct DhContext *context) {
    DhOwner_004E2450 *ctx = (DhOwner_004E2450 *)context;
    DhParameters_004E2450 *dh;

    dh = ctx->dh;
    if (dh == 0) {
        return 0;
    }
    BN_free(dh->p);
    BN_free(dh->g);
    BN_free(dh->pub);
    BN_free(dh->priv);
    if (dh->mont != 0) {
        method_call_finish(dh->mont);
    }
    CRYPTO_free(dh);
    return 0;
}
/* localdecomp:end func_L39_004E2450 */

/* localdecomp:start func_L39_004E24B8 */
extern void *BN_CTX_new(void);
extern void BN_CTX_free(void *);
extern void BN_init(void *);
extern s32 BN_num_bits(void *);
extern void *BN_bin2bn(u8 *, s32, void *);
extern void mp_memset(void *, s32, s32);
extern void *CRYPTO_malloc(s32);
extern void bn_method_call_default(s32, void *);
extern s32 method_select_and_call(void *, void *, s32, s32, void *);

typedef struct BigNumber_004E24B8 {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNumber_004E24B8;

typedef struct DhParameters {
    u8 pad0[4];
    u32 flags;
    s32 bits;
    BigNumber_004E24B8 p;
    BigNumber_004E24B8 g;
    BigNumber_004E24B8 pub;
    BigNumber_004E24B8 priv;
    u8 *rng;
    u8 *options;
    void *mont;
} DhParameters;

typedef struct DhContext {
    u8 pad0[8];
    DhParameters *dh;
} DhContext;

typedef struct CryptoAttribute {
    s32 group;
    s32 id;
    s32 kind;
    u8 *data;
    s32 len;
} CryptoAttribute;

extern s32 dh_method_cleanup(DhContext *);
extern s32 crypto_attrs_find(void *container, u32 category, u32 key, s32 *cursor, CryptoAttribute **output, u32 flags);

/* dh_method_init: Load the DH group and any supplied keys from params into ctx. Prepare modular
 * arithmetic and return zero on success or nonzero on failure. */
s32 dh_method_init(DhContext *ctx, void *params) {
    s32 cursor;
    CryptoAttribute *attr;
    void *bnctx;
    DhParameters *dh;
    s32 status = 1;

    bnctx = BN_CTX_new();
    if (bnctx == 0) {
        return 1;
    }
    dh = ctx->dh;
    if (dh != 0) {
        dh_method_cleanup(ctx);
    }
    dh = CRYPTO_malloc(0x68);
    if (dh == 0) goto end;
    mp_memset(dh, 0, 0x68);
    ctx->dh = dh;
    BN_init(&dh->p);
    BN_init(&dh->g);
    BN_init(&dh->pub);
    BN_init(&dh->priv);
    /* Flag 1 marks the group, 2 the public value and 4 the private value. */
    dh->flags = 0;

    cursor = 0;
    crypto_attrs_find(params, 1, 2, &cursor, &attr, 4);
    dh->rng = attr != 0 ? attr->data : 0;
    crypto_attrs_find(params, 1, 3, &cursor, &attr, 4);
    dh->options = attr != 0 ? attr->data : 0;

    cursor = 0;
    crypto_attrs_find(params, 0x12, 1, &cursor, &attr, 4);
    if (attr == 0) goto end;
    BN_bin2bn(attr->data, attr->len, &dh->p);
    if (dh->p.top <= 0 || ((dh->p.d[0] ^ 1) & 1)) goto end;
    crypto_attrs_find(params, 0x12, 2, &cursor, &attr, 4);
    if (attr == 0) goto end;
    BN_bin2bn(attr->data, attr->len, &dh->g);
    dh->flags |= 1;
    bn_method_call_default(0, &dh->mont);
    if (method_select_and_call(dh->mont, &dh->p, 1, 0, bnctx) != 0) goto end;

    crypto_attrs_find(params, 0x12, 5, &cursor, &attr, 4);
    cursor = BN_num_bits(&dh->p);
    if (attr == 0) {
        dh->bits = cursor;
    } else {
        dh->bits = cursor < attr->len ? cursor : attr->len;
    }
    if (crypto_attrs_find(params, 0x12, 4, &cursor, &attr, 4) == 0) {
        BN_bin2bn(attr->data, attr->len, &dh->priv);
        dh->flags |= 4;
    }
    if (crypto_attrs_find(params, 0x12, 3, &cursor, &attr, 4) == 0) {
        BN_bin2bn(attr->data, attr->len, &dh->pub);
        dh->flags |= 2;
    }
    status = 0;
end:
    if (bnctx != 0) {
        BN_CTX_free(bnctx);
    }
    return status;
}
/* localdecomp:end func_L39_004E24B8 */

/* localdecomp:start func_L39_004E27B8 */
extern void *BN_CTX_new(void);
extern void BN_CTX_free(void *);
extern s32 bnrand(void *, void *, s32, s32, s32);
extern s32 bn_mod_exp_dispatch(void *, void *, void *, void *, void *, void *);

typedef struct DhParameters_004E27B8 {
    u8 pad0[4];
    u32 flags;
    s32 bits;
    u8 p[0x14];
    u8 g[0x14];
    u8 pub[0x14];
    u8 priv[0x14];
    void *rng;
    u8 pad60[4];
    void *mont;
} DhParameters_004E27B8;

typedef struct DhContext_004E27B8 {
    u8 pad0[8];
    DhParameters_004E27B8 *dh;
} DhContext_004E27B8;

/* dh_method_generate: Handle command 5 by generating the public value in ctx. Mode bit 0
 * requests reuse of a present private value. Return zero or a method error. */
s32 dh_method_generate(DhContext_004E27B8 *ctx, s32 cmd, void *unused, s32 mode) {
    void *bnctx;
    DhParameters_004E27B8 *dh;
    s32 status;

    if (cmd != 5) {
        return 2;
    }
    bnctx = BN_CTX_new();
    if (bnctx == 0) {
        return 1;
    }
    dh = ctx->dh;
    if (!(dh->flags & 1)) {
        status = 3;
    } else if (dh->rng == 0) {
        status = 4;
    } else {
        if (!(mode & 1) || !(dh->flags & 4)) {
            bnrand(dh->priv, dh->rng, dh->bits, 1, 0);
        }
        status = bn_mod_exp_dispatch(dh->mont, dh->pub, dh->g, dh->priv, 0, bnctx);
        if (status == 0) {
            dh->flags |= 6;
        }
    }
    if (bnctx != 0) {
        BN_CTX_free(bnctx);
    }
    return status;
}
/* localdecomp:end func_L39_004E27B8 */

/* localdecomp:start func_L39_004E28B8 */
extern void *BN_CTX_new(void);
extern void BN_CTX_free(void *);
extern void BN_init(void *);
extern void BN_free(void *);
extern s32 BN_num_bits(void *);
extern void *BN_bin2bn(u8 *, s32, void *);
extern s32 bn_mod_exp_dispatch(void *, void *, void *, void *, void *, void *);
extern void mp_memset(void *, s32, s32);
extern s32 BN_bn2bin(void *, u8 *);

typedef struct BigNum {
    u64 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNum;

typedef struct DhParameters_004E28B8 {
    u8 pad0[4];
    u32 flags;
    s32 bits;
    BigNum p;
    BigNum g;
    BigNum pub;
    BigNum priv;
    void *rng;
    u8 pad60[4];
    void *mont;
} DhParameters_004E28B8;

typedef struct DhContext_004E28B8 {
    u8 pad0[8];
    DhParameters_004E28B8 *dh;
} DhContext_004E28B8;

/* dh_method_agree: Handle command 6 with peerlen bytes at peer. Write a group-width result in
 * buf within bufsize and set outlen. Return zero or a method error. */
s32 dh_method_agree(DhContext_004E28B8 *ctx, s32 cmd, u8 *buf, s32 *outlen, u32 bufsize, u8 *peer, s32 peerlen) {
    BigNum public_value;
    BigNum shared;
    void *bnctx;
    DhParameters_004E28B8 *dh;
    s32 status = 1;
    u32 width;
    s32 padding;

    if (cmd != 6) {
        return 2;
    }
    bnctx = BN_CTX_new();
    if (bnctx == 0) {
        return 1;
    }
    BN_init(&public_value);
    BN_init(&shared);
    dh = ctx->dh;
    if ((dh->flags & 5) != 5) {
        status = 3;
    } else {
        width = (BN_num_bits(&dh->p) + 7) / 8;
        if (bufsize < width) {
            status = 4;
        } else {
            BN_bin2bn(peer, peerlen, &public_value);
            /* BN_is_zero(&a) || BN_is_one(&a) */
            if ((public_value.top == 0 || (public_value.top == 1 && public_value.d[0] == 0)) || (public_value.top == 1 && public_value.d[0] == 1)) {
                status = 5;
            } else {
                status = bn_mod_exp_dispatch(dh->mont, &shared, &public_value, &dh->priv, 0, bnctx);
                if (status == 0) {
                    padding = width - (BN_num_bits(&shared) + 7) / 8;
                    if (padding != 0) {
                        mp_memset(buf, 0, padding);
                    }
                    *outlen = BN_bn2bin(&shared, buf + padding) + padding;
                }
            }
        }
    }
    if (bnctx != 0) {
        BN_CTX_free(bnctx);
    }
    BN_free(&public_value);
    BN_free(&shared);
    return status;
}
/* localdecomp:end func_L39_004E28B8 */

/* localdecomp:start func_L39_004E2A98 */
extern s32 BN_num_bits(void *);
extern void mp_memset(void *, s32, s32);
extern s32 BN_bn2bin(void *, u8 *);

typedef struct DhParameters_004E2A98 {
    u8 pad0[4];
    u32 flags;
    u8 pad8[4];
    u8 p[0x28];
    u8 pub[0x14];
} DhParameters_004E2A98;

typedef struct DhContext_004E2A98 {
    u8 pad0[8];
    DhParameters_004E2A98 *dh;
} DhContext_004E2A98;

/* dh_method_export_public: Handle command 8 by exporting the public value of ctx to optional buf
 * and reporting the padded width in outlen. Return zero or a method error. */
s32 dh_method_export_public(DhContext_004E2A98 *ctx, s32 cmd, u8 *buf, s32 *outlen) {
    DhParameters_004E2A98 *dh;
    s32 length;
    s32 padding;
    s32 width;

    if (cmd != 8) {
        return 2;
    }
    dh = ctx->dh;
    if (!(dh->flags & 2)) {
        return 3;
    }
    width = (BN_num_bits(dh->p) + 7) / 8;
    length = (BN_num_bits(dh->pub) + 7) / 8;
    padding = width - length;
    if (buf != 0) {
        if (padding != 0) {
            mp_memset(buf, 0, padding);
        }
        *outlen = BN_bn2bin(dh->pub, buf + padding) + padding;
    } else {
        *outlen = length + padding;
    }
    return 0;
}
/* localdecomp:end func_L39_004E2A98 */

/* localdecomp:start func_L39_004E2B80 */
extern s32 BN_num_bits(void *);
extern void *CRYPTO_malloc(s32);
extern s32 BN_bn2bin(void *, u8 *);
extern void crypto_attr_set(void *, s32, s32, u8 *, s32, s32);
extern char dh_engine_fallback_name[];

typedef struct ModExpEngineMethod {
    u8 pad0[4];
    char *name;
} ModExpEngineMethod;

typedef struct ModExpEngine {
    ModExpEngineMethod *meth;
} ModExpEngine;

typedef struct DhParameters_004E2B80 {
    u8 pad0[4];
    u32 flags;
    s32 bits;
    u8 p[0x14];
    u8 g[0x14];
    u8 pub[0x14];
    u8 priv[0x14];
    void *rng;
    u8 pad60[4];
    struct ModExpEngine *engine;
} DhParameters_004E2B80;

typedef struct DhContext_004E2B80 {
    u8 pad0[8];
    DhParameters_004E2B80 *dh;
} DhContext_004E2B80;

typedef struct QueryResult_004E2B80 {
    s32 result;
    u8 pad4[4];
    s32 kind;
    u8 padC[8];
    u32 flags;
} QueryResult_004E2B80;

/* dh_method_query: Write a parameter selected by which, a method name or the group width from
 * ctx into out according to cmd. Return zero or a method error. */
s32 dh_method_query(DhContext_004E2B80 *ctx, s32 cmd, s32 which, QueryResult_004E2B80 *out) {
    DhParameters_004E2B80 *dh;
    void *number;
    u8 *bytes;
    s32 length;

    if (ctx == 0 || (dh = ctx->dh) == 0) {
        return 2;
    }
    if (cmd == 0x101) {
        if (out == 0) {
            return 2;
        }
        if (which == 4) {
            number = dh->priv;
        } else if (which == 3 && (dh->flags & 2)) {
            number = dh->pub;
        } else if (which == 1) {
            number = dh->p;
        } else if (which == 2) {
            number = dh->g;
        } else {
            return 2;
        }
        if (number == 0) {
            return 3;
        }
        length = (BN_num_bits(number) + 7) / 8;
        bytes = CRYPTO_malloc(length);
        if (bytes == 0) {
            return 1;
        }
        BN_bn2bin(number, bytes);
        crypto_attr_set(out, 0x12, which, bytes, length, 0);
        out->kind = 2;
        out->flags |= 2;
        return 0;
    } else if (cmd == 0x102) {
        ModExpEngine *engine;

        engine = dh->engine;
        if (engine == 0 || engine->meth == 0) {
            out->result = (s32)dh_engine_fallback_name;
        } else {
            out->result = (s32)engine->meth->name;
        }
    } else if (cmd == 0x103) {
        out->result = (BN_num_bits(dh->p) + 7) / 8;
    }
    return 0;
}
/* localdecomp:end func_L39_004E2B80 */

/* localdecomp:start func_L39_004E2D18 */
/* dh_method_unsupported: Return method status 2 for an unsupported operation. */
s32 dh_method_unsupported(void) {
    return 2;
}
/* localdecomp:end func_L39_004E2D18 */
