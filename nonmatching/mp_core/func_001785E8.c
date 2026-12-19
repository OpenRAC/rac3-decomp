/* PAL mp_core near miss for src/mp_core/1785E8.c. With the file's flags (its SN placeholder
 * line) 209 differing words (tools/check.py); its code is ee-gcc 2.96's, and with
 * `@ee296 @newas -O2 -G0` 2 differing words: in the decode loop retail schedules
 * `addu $a2` (the output pointer) before the `lw $v0, 0x28` of the decode function pointer
 * that feeds the `jalr`; this C loads the pointer first. The line is left unchanged as the
 * function does not match. */
#include "common.h"

typedef struct {
    u8 pad00[8];
    s32 inFrame;
    s32 outFrame;
    u8 pad10[0x18];
    void (*decode)(void *, u8 *, u8 *);
    u8 pad2c[4];
    s32 inUsed;
    s32 outUsed;
    u32 *stats;
    void *state;
    u8 out[0x1E0];
    u8 in[0x800];
} Codec_1785E8;

extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D430(void *, const void *, u32);
extern void func_00175AD0(void);
extern u32 func_00175AF8(void);
extern void func_00175B20(u32 *stats, u32 count, u32 bytes);

s32 func_001785E8(Codec_1785E8 *c, u8 *in, s32 inLen, u8 *out, s32 outLen) {
    s32 total = 0;
    s32 n;
    s32 used;
    s32 done;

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
            done = 0;
            while (c->inUsed - done >= c->inFrame && c->outUsed + c->outFrame <= 0x1E0) {
                func_00175AD0();
                c->decode(c->state, c->in + done, c->out + c->outUsed);
                func_00175B20(c->stats, c->inFrame, func_00175AF8());
                c->outUsed += c->outFrame;
                done += c->inFrame;
            }
            if (done <= 0) {
                goto done;
            }
            c->inUsed -= done;
            if (c->inUsed > 0) {
                func_0011D430(c->in, c->in + done, c->inUsed);
            }
        }
    }
    done:
    return total;
}
