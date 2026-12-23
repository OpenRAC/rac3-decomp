#include "common.h"

/* declared by functions of L39_004E1CB8.c, which this file was cut from */
extern void func_L39_004BEF28(void *);

/* localdecomp:start func_L39_004E2440 */
extern u8 D_L39_0046D290[];

/* dh_builtin_method: Return the method descriptor used for the default DH implementation. */
void *func_L39_004E2440(void) {
    return D_L39_0046D290;
}
/* localdecomp:end func_L39_004E2440 */

/* localdecomp:start func_L39_004E2450 */
extern void func_L39_004FC228(void *);
extern void func_L39_004FCD30(void *);
extern void func_L39_004BEF28(void *);

struct DhContext_004E24B8;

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
s32 func_L39_004E2450(struct DhContext_004E24B8 *context) {
    DhOwner_004E2450 *ctx = (DhOwner_004E2450 *)context;
    DhParameters_004E2450 *dh;

    dh = ctx->dh;
    if (dh == 0) {
        return 0;
    }
    func_L39_004FC228(dh->p);
    func_L39_004FC228(dh->g);
    func_L39_004FC228(dh->pub);
    func_L39_004FC228(dh->priv);
    if (dh->mont != 0) {
        func_L39_004FCD30(dh->mont);
    }
    func_L39_004BEF28(dh);
    return 0;
}
/* localdecomp:end func_L39_004E2450 */

/* localdecomp:start func_L39_004E24B8 */
extern void *func_L39_004FC3C8(void);
extern void func_L39_004FC448(void *);
extern void func_L39_004FC370(void *);
extern s32 func_L39_004FC158(void *);
extern void *func_L39_004FC780(u8 *, s32, void *);
extern void func_11D534(void *, s32, s32);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004FCCC8(s32, void *);
extern s32 func_L39_004FCD58(void *, void *, s32, s32, void *);

typedef struct BigNumber_004E24B8 {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNumber_004E24B8;

typedef struct DhParameters_004E24B8 {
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
} DhParameters_004E24B8;

typedef struct DhContext_004E24B8 {
    u8 pad0[8];
    DhParameters_004E24B8 *dh;
} DhContext_004E24B8;

typedef struct DhAttribute_004E24B8 {
    s32 group;
    s32 id;
    s32 kind;
    u8 *data;
    s32 len;
} DhAttribute_004E24B8;

extern s32 func_L39_004E2450(DhContext_004E24B8 *);
extern s32 func_L39_004E4AE8(void *container, u32 category, u32 key, s32 *cursor, DhAttribute_004E24B8 **output, u32 flags);

/* dh_method_init: Load the DH group and any supplied keys from params into ctx. Prepare modular
 * arithmetic and return zero on success or nonzero on failure. */
s32 func_L39_004E24B8(DhContext_004E24B8 *ctx, void *params) {
    s32 cursor;
    DhAttribute_004E24B8 *attr;
    void *bnctx;
    DhParameters_004E24B8 *dh;
    s32 status = 1;

    bnctx = func_L39_004FC3C8();
    if (bnctx == 0) {
        return 1;
    }
    dh = ctx->dh;
    if (dh != 0) {
        func_L39_004E2450(ctx);
    }
    dh = func_L39_004BEED8(0x68);
    if (dh == 0) goto end;
    func_11D534(dh, 0, 0x68);
    ctx->dh = dh;
    func_L39_004FC370(&dh->p);
    func_L39_004FC370(&dh->g);
    func_L39_004FC370(&dh->pub);
    func_L39_004FC370(&dh->priv);
    /* Flag 1 marks the group, 2 the public value and 4 the private value. */
    dh->flags = 0;

    cursor = 0;
    func_L39_004E4AE8(params, 1, 2, &cursor, &attr, 4);
    dh->rng = attr != 0 ? attr->data : 0;
    func_L39_004E4AE8(params, 1, 3, &cursor, &attr, 4);
    dh->options = attr != 0 ? attr->data : 0;

    cursor = 0;
    func_L39_004E4AE8(params, 0x12, 1, &cursor, &attr, 4);
    if (attr == 0) goto end;
    func_L39_004FC780(attr->data, attr->len, &dh->p);
    if (dh->p.top <= 0 || ((dh->p.d[0] ^ 1) & 1)) goto end;
    func_L39_004E4AE8(params, 0x12, 2, &cursor, &attr, 4);
    if (attr == 0) goto end;
    func_L39_004FC780(attr->data, attr->len, &dh->g);
    dh->flags |= 1;
    func_L39_004FCCC8(0, &dh->mont);
    if (func_L39_004FCD58(dh->mont, &dh->p, 1, 0, bnctx) != 0) goto end;

    func_L39_004E4AE8(params, 0x12, 5, &cursor, &attr, 4);
    cursor = func_L39_004FC158(&dh->p);
    if (attr == 0) {
        dh->bits = cursor;
    } else {
        dh->bits = cursor < attr->len ? cursor : attr->len;
    }
    if (func_L39_004E4AE8(params, 0x12, 4, &cursor, &attr, 4) == 0) {
        func_L39_004FC780(attr->data, attr->len, &dh->priv);
        dh->flags |= 4;
    }
    if (func_L39_004E4AE8(params, 0x12, 3, &cursor, &attr, 4) == 0) {
        func_L39_004FC780(attr->data, attr->len, &dh->pub);
        dh->flags |= 2;
    }
    status = 0;
end:
    if (bnctx != 0) {
        func_L39_004FC448(bnctx);
    }
    return status;
}
/* localdecomp:end func_L39_004E24B8 */

/* localdecomp:start func_L39_004E27B8 */
extern void *func_L39_004FC3C8(void);
extern void func_L39_004FC448(void *);
extern s32 func_L39_004FFD58(void *, void *, s32, s32, s32);
extern s32 func_L39_004FCE30(void *, void *, void *, void *, void *, void *);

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
s32 func_L39_004E27B8(DhContext_004E27B8 *ctx, s32 cmd, void *unused, s32 mode) {
    void *bnctx;
    DhParameters_004E27B8 *dh;
    s32 status;

    if (cmd != 5) {
        return 2;
    }
    bnctx = func_L39_004FC3C8();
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
            func_L39_004FFD58(dh->priv, dh->rng, dh->bits, 1, 0);
        }
        status = func_L39_004FCE30(dh->mont, dh->pub, dh->g, dh->priv, 0, bnctx);
        if (status == 0) {
            dh->flags |= 6;
        }
    }
    if (bnctx != 0) {
        func_L39_004FC448(bnctx);
    }
    return status;
}
/* localdecomp:end func_L39_004E27B8 */

/* localdecomp:start func_L39_004E28B8 */
extern void *func_L39_004FC3C8(void);
extern void func_L39_004FC448(void *);
extern void func_L39_004FC370(void *);
extern void func_L39_004FC228(void *);
extern s32 func_L39_004FC158(void *);
extern void *func_L39_004FC780(u8 *, s32, void *);
extern s32 func_L39_004FCE30(void *, void *, void *, void *, void *, void *);
extern void func_11D534(void *, s32, s32);
extern s32 func_L39_004FC8C0(void *, u8 *);

typedef struct BigNumber_004E28B8 {
    u64 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNumber_004E28B8;

typedef struct DhParameters_004E28B8 {
    u8 pad0[4];
    u32 flags;
    s32 bits;
    BigNumber_004E28B8 p;
    BigNumber_004E28B8 g;
    BigNumber_004E28B8 pub;
    BigNumber_004E28B8 priv;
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
s32 func_L39_004E28B8(DhContext_004E28B8 *ctx, s32 cmd, u8 *buf, s32 *outlen, u32 bufsize, u8 *peer, s32 peerlen) {
    BigNumber_004E28B8 public_value;
    BigNumber_004E28B8 shared;
    void *bnctx;
    DhParameters_004E28B8 *dh;
    s32 status = 1;
    u32 width;
    s32 padding;

    if (cmd != 6) {
        return 2;
    }
    bnctx = func_L39_004FC3C8();
    if (bnctx == 0) {
        return 1;
    }
    func_L39_004FC370(&public_value);
    func_L39_004FC370(&shared);
    dh = ctx->dh;
    if ((dh->flags & 5) != 5) {
        status = 3;
    } else {
        width = (func_L39_004FC158(&dh->p) + 7) / 8;
        if (bufsize < width) {
            status = 4;
        } else {
            func_L39_004FC780(peer, peerlen, &public_value);
            /* BN_is_zero(&a) || BN_is_one(&a) */
            if ((public_value.top == 0 || (public_value.top == 1 && public_value.d[0] == 0)) || (public_value.top == 1 && public_value.d[0] == 1)) {
                status = 5;
            } else {
                status = func_L39_004FCE30(dh->mont, &shared, &public_value, &dh->priv, 0, bnctx);
                if (status == 0) {
                    padding = width - (func_L39_004FC158(&shared) + 7) / 8;
                    if (padding != 0) {
                        func_11D534(buf, 0, padding);
                    }
                    *outlen = func_L39_004FC8C0(&shared, buf + padding) + padding;
                }
            }
        }
    }
    if (bnctx != 0) {
        func_L39_004FC448(bnctx);
    }
    func_L39_004FC228(&public_value);
    func_L39_004FC228(&shared);
    return status;
}
/* localdecomp:end func_L39_004E28B8 */

/* localdecomp:start func_L39_004E2A98 */
extern s32 func_L39_004FC158(void *);
extern void func_11D534(void *, s32, s32);
extern s32 func_L39_004FC8C0(void *, u8 *);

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
s32 func_L39_004E2A98(DhContext_004E2A98 *ctx, s32 cmd, u8 *buf, s32 *outlen) {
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
    width = (func_L39_004FC158(dh->p) + 7) / 8;
    length = (func_L39_004FC158(dh->pub) + 7) / 8;
    padding = width - length;
    if (buf != 0) {
        if (padding != 0) {
            func_11D534(buf, 0, padding);
        }
        *outlen = func_L39_004FC8C0(dh->pub, buf + padding) + padding;
    } else {
        *outlen = length + padding;
    }
    return 0;
}
/* localdecomp:end func_L39_004E2A98 */

/* localdecomp:start func_L39_004E2B80 */
extern s32 func_L39_004FC158(void *);
extern void *func_L39_004BEED8(s32);
extern s32 func_L39_004FC8C0(void *, u8 *);
extern void func_L39_004E4578(void *, s32, s32, u8 *, s32, s32);
extern char D_L39_00477380[];

typedef struct EngineMethod_004E2B80 {
    u8 pad0[4];
    char *name;
} EngineMethod_004E2B80;

typedef struct Engine_004E2B80 {
    EngineMethod_004E2B80 *meth;
} Engine_004E2B80;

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
    struct Engine_004E2B80 *engine;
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
s32 func_L39_004E2B80(DhContext_004E2B80 *ctx, s32 cmd, s32 which, QueryResult_004E2B80 *out) {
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
        length = (func_L39_004FC158(number) + 7) / 8;
        bytes = func_L39_004BEED8(length);
        if (bytes == 0) {
            return 1;
        }
        func_L39_004FC8C0(number, bytes);
        func_L39_004E4578(out, 0x12, which, bytes, length, 0);
        out->kind = 2;
        out->flags |= 2;
        return 0;
    } else if (cmd == 0x102) {
        Engine_004E2B80 *engine;

        engine = dh->engine;
        if (engine == 0 || engine->meth == 0) {
            out->result = (s32)D_L39_00477380;
        } else {
            out->result = (s32)engine->meth->name;
        }
    } else if (cmd == 0x103) {
        out->result = (func_L39_004FC158(dh->p) + 7) / 8;
    }
    return 0;
}
/* localdecomp:end func_L39_004E2B80 */

/* localdecomp:start func_L39_004E2D18 */
/* dh_method_unsupported: Return method status 2 for an unsupported operation. */
s32 func_L39_004E2D18(void) {
    return 2;
}
/* localdecomp:end func_L39_004E2D18 */
