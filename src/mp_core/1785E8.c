#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00178960(void *binding, u8 *src, s32 srcLen, u8 *dst, s32 dstLen);
extern s32 func_001785E8(void *stream, u8 *in, s32 inLen, u8 *out, s32 outLen);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001785E8 */
typedef struct {
    u8 pad00[8];
    s32 inFrame;
    s32 outFrame;
    u8 pad10[0x18];
    s32 (*encode)(void *state, u8 *in, u8 *out);
    u8 pad2c[4];
    s32 inUsed;
    s32 outUsed;
    u32 *stats;
    void *state;
    u8 out[0x1E0];
    u8 in[0x800];
} Codec_1785E8;

extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void *func_0011D430(void *dst, const void *src, u32 size);
extern void func_00175AD0(void);
extern u32 func_00175AF8(void);
extern void func_00175B20(u32 *stats, u32 count, u32 bytes);

/* Encode complete frames and retain the unconsumed input and output for the next call. */
s32 func_001785E8(void *stream, u8 *in, s32 inLen, u8 *out, s32 outLen) {
    Codec_1785E8 *c = stream;
    s32 total = 0;
    s32 n;
    s32 consumed;

    if (c->inFrame == 0) {
        while (inLen > 0 || outLen > 0) {
            if (outLen <= 0) {
                n = 0x800 - c->inUsed;
                if (inLen < n) {
                    n = inLen;
                }
                if (n <= 0) {
                    goto done;
                }
                func_0011D380(c->in + c->inUsed, in, n);
                c->inUsed += n;
                break;
            } else {
                if (c->inUsed > 0) {
                    n = c->inUsed;
                    if (outLen < n) {
                        n = outLen;
                    }
                    func_0011D380(out, c->in, n);
                    c->inUsed -= n;
                    out += n;
                    outLen -= n;
                    total += n;
                    if (c->inUsed > 0) {
                        func_0011D430(c->in, c->in + n, c->inUsed);
                    }
                } else {
                    if (inLen <= 0) {
                        goto done;
                    }
                    n = outLen < inLen ? outLen : inLen;
                    func_0011D380(out, in, n);
                    in += n;
                    out += n;
                    outLen -= n;
                    inLen -= n;
                    total += n;
                }
            }
        }
        goto done;
    }
    if (outLen > 0x1E0) {
        outLen = 0x1E0;
    }
    while (inLen > 0 || outLen >= c->outFrame) {
        if (inLen > 0 && c->inUsed < 0x800) {
            n = 0x800 - c->inUsed;
            if (inLen < n) {
                n = inLen;
            }
            func_0011D380(c->in + c->inUsed, in, n);
            in += n;
            inLen -= n;
            c->inUsed += n;
        } else if (outLen >= c->outFrame && outLen < c->outUsed + c->outFrame) {
            n = c->outUsed;
            while (outLen < n) {
                n -= c->outFrame;
            }
            func_0011D380(out, c->out, n);
            out += n;
            outLen -= n;
            total += n;
            c->outUsed -= n;
            if (c->outUsed > 0) {
                func_0011D430(c->out, c->out + n, c->outUsed);
            }
        } else {
            consumed = 0;
            while (c->inUsed - consumed >= c->inFrame && c->outUsed + c->outFrame <= 0x1E0) {
                func_00175AD0();
                c->encode(c->state, c->in + consumed, c->out + c->outUsed);
                func_00175B20(c->stats, c->inFrame, func_00175AF8());
                c->outUsed += c->outFrame;
                consumed += c->inFrame;
            }
            if (consumed <= 0) {
                goto done;
            }
            c->inUsed -= consumed;
            if (c->inUsed > 0) {
                func_0011D430(c->in, c->in + consumed, c->inUsed);
            }
        }
    }
done:
    return total;
}
/* localdecomp:end func_001785E8 */

/* localdecomp:start func_00178960 */
/* The frame codec state as func_00178960 reads it: the frame sizes, the decode entry, the
   bytes waiting in each buffer, the stats and the 480-byte input / 2048-byte output buffers. */
typedef struct {
    u8 pad00[8];
    s32 outFrame;
    s32 inFrame;
    u8 pad10[0x1C];
    s32 (*decode)(void *state, u8 *in, u8 *out);
    s32 outFill;
    s32 inFill;
    u32 *stats;
    void *state;
    u8 inBuf[0x1E0];
    u8 outBuf[0x800];
} Codec_178960;

extern void func_00175B40(u32 *stats, u32 count, u32 bytes);

s32 func_00178960(void *binding, u8 *src, s32 srcLen, u8 *dst, s32 dstLen) {
    Codec_178960 *ctx = binding;
    s32 total = 0;
    s32 outFrame = ctx->outFrame;
    s32 inFrame = ctx->inFrame;
    s32 n;

    if (outFrame == 0) {
        outFrame = 0x800;
        while (srcLen > 0 || dstLen > 0) {
            if (dstLen <= 0) {
                n = outFrame - ctx->outFill;
                if (srcLen < n) {
                    n = srcLen;
                }
                if (n > 0) {
                    func_0011D380(ctx->outBuf + ctx->outFill, src, n);
                    ctx->outFill += n;
                }
                break;
            }
            if (ctx->outFill > 0) {
                n = ctx->outFill;
                if (dstLen < n) {
                    n = dstLen;
                }
                func_0011D380(dst, ctx->outBuf, n);
                ctx->outFill -= n;
                dst += n;
                total += n;
                dstLen -= n;
                if (ctx->outFill > 0) {
                    func_0011D430(ctx->outBuf, ctx->outBuf + n, ctx->outFill);
                }
            } else {
                if (srcLen <= 0) {
                    return total;
                }
                n = dstLen < srcLen ? dstLen : srcLen;
                func_0011D380(dst, src, n);
                dst += n;
                src += n;
                dstLen -= n;
                srcLen -= n;
                total += n;
            }
        }
        return total;
    }
    if (dstLen > 0 && ctx->outFill > 0) {
        n = ctx->outFill;
        if (dstLen < n) {
            n = dstLen;
        }
        func_0011D380(dst, ctx->outBuf, n);
        dst += n;
        dstLen -= n;
        ctx->outFill -= n;
        total += n;
        if (ctx->outFill > 0) {
            func_0011D430(ctx->outBuf, ctx->outBuf + total, ctx->outFill);
        }
    }
    while (ctx->inFill >= inFrame) {
        if (dstLen >= outFrame) {
            func_00175AD0();
            ctx->decode(ctx->state, ctx->inBuf, dst);
            dst += outFrame;
            dstLen -= outFrame;
            n = func_00175AF8();
            total += outFrame;
            func_00175B40(ctx->stats, outFrame, n);
            ctx->inFill -= inFrame;
            if (ctx->inFill > 0) {
                func_0011D430(ctx->inBuf, ctx->inBuf + inFrame, ctx->inFill);
            }
        } else {
            if (ctx->outFill + outFrame > 0x800) {
                break;
            }
            func_00175AD0();
            ctx->decode(ctx->state, ctx->inBuf, ctx->outBuf + ctx->outFill);
            func_00175B40(ctx->stats, outFrame, func_00175AF8());
            ctx->outFill += outFrame;
            ctx->inFill -= inFrame;
            if (ctx->inFill > 0) {
                func_0011D430(ctx->inBuf, ctx->inBuf + inFrame, ctx->inFill);
            }
        }
    }
    while (srcLen > 0) {
        if (dstLen >= outFrame) {
            srcLen -= inFrame;
            func_00175AD0();
            ctx->decode(ctx->state, src, dst);
            dst += outFrame;
            dstLen -= outFrame;
            func_00175B40(ctx->stats, outFrame, func_00175AF8());
            src += inFrame;
            total += outFrame;
        } else {
            if (ctx->outFill + outFrame <= 0x800) {
                srcLen -= inFrame;
                func_00175AD0();
                ctx->decode(ctx->state, src, ctx->outBuf + ctx->outFill);
                src += inFrame;
                func_00175B40(ctx->stats, outFrame, func_00175AF8());
                ctx->outFill += outFrame;
            } else {
                if (ctx->inFill + inFrame > 0x1E0) {
                    break;
                }
                if (srcLen < inFrame) {
                    break;
                }
                srcLen -= inFrame;
                func_0011D380(ctx->inBuf + ctx->inFill, src, inFrame);
                src += inFrame;
                ctx->inFill += inFrame;
            }
        }
    }
    return total;
}
/* localdecomp:end func_00178960 */
