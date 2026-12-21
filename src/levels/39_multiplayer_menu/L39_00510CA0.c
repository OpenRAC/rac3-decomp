#include "common.h"

/* localdecomp:start func_L39_00510CA0 */
typedef struct S_00510CA0_Src S_00510CA0_Src;
typedef struct {
    s32 (*fn0)(S_00510CA0_Src *);
    s32 (*read)(S_00510CA0_Src *, u8 *, s32 *, s32);
} S_00510CA0_Vt;
struct S_00510CA0_Src {
    S_00510CA0_Vt *vt;
};
typedef struct {
    s32 unk0;
    u8 *buf;
    s32 eof;
    u32 cap;
    u32 fill;
    s32 unk14;
    S_00510CA0_Src *src;
} S_00510CA0;
extern u8 *func_L39_004F7590(s32);
extern s32 func_L39_004F7538(void *, void *, s32);

/* ber_stream_refill: Refills the read buffer of an input stream: the unread bytes are moved to the front and the rest is read from the source. The buffer is allocated at first (0x7D00 bytes). A short read marks the end of input.
 * Parameters: p the stream, pos in/out the read position, len receives the bytes now in the buffer. Returns 0, 0x803 when out of memory, or the read error. */
s32 func_L39_00510CA0(S_00510CA0 *p, u8 **pos, s32 *len) {
    s32 n;
    s32 r;

    if (p->buf == 0) {
        p->buf = func_L39_004F7590(0x7D00);
        if (p->buf == 0) {
            return 0x803;
        }
        *pos = p->buf + 0x7D00;
        p->cap = p->fill = 0x7D00;
        p->unk14 = 0;
    }
    if (*pos != p->buf) {
        p->fill -= *pos - p->buf;
        func_L39_004F7538(p->buf, *pos, p->fill);
        p->unk14 = 0;
        if (p->eof == 0) {
            r = p->src->vt->read(p->src, p->buf + p->fill, &n, p->cap - p->fill);
            if (r != 0) {
                return r;
            }
            p->fill += n;
            if (p->fill < p->cap) {
                p->eof = 1;
            }
        }
    }
    *pos = p->buf;
    *len = p->fill;
    return 0;
}
/* localdecomp:end func_L39_00510CA0 */

/* localdecomp:start func_L39_00510DB8 */
/* best 28 diff: tail matches; retail computes grow+0x32 in the prologue (before beqz grow), sets v0=0x803
   before beqz p, loads buf/len args in other order. Tried size temp (58), nested if (54), ret var (42). */
typedef struct S_00510DB8_Src S_00510DB8_Src;
typedef struct {
    s32 fn0;
    s32 (*fn4)(S_00510DB8_Src *, u8 *, s32 *, s32);
} S_00510DB8_Vt;
struct S_00510DB8_Src {
    S_00510DB8_Vt *vt;
};
typedef struct {
    s32 unk0;
    u8 *buf;
    s32 eof;
    s32 cap;
    s32 len;
    s32 pos;
    S_00510DB8_Src *src;
} S_00510DB8;


extern void func_L39_004F7510(void *, void *, s32);
extern void func_L39_004F7620(void *);

/* ber_stream_grow: Grows the read buffer of an input stream to hold grow more bytes (plus 0x32), keeps the bytes already read and reads more from the source. Nothing is done when grow is 0.
 * Parameters: s the stream, outBuf and outLen receive the new buffer and its length, grow the extra size. Returns 0, 0x803 when out of memory, or the read error. */
s32 func_L39_00510DB8(S_00510DB8 *s, u8 **outBuf, s32 *outLen, s32 grow) {
    u8 *p;
    s32 got;
    s32 ret;

    if (grow == 0) {
        return 0;
    }
    s->cap = grow + 0x32;
    p = func_L39_004F7590(grow + 0x32);
    if (p == 0) {
        return 0x803;
    }
    func_L39_004F7510(p, s->buf, s->len);
    func_L39_004F7620(s->buf);
    s->buf = p;
    if (s->eof == 0) {
        ret = s->src->vt->fn4(s->src, p + s->len, &got, s->cap - s->len);
        if (ret != 0) {
            return ret;
        }
        s->len += got;
        if ((u32)s->len < (u32)s->cap) {
            s->eof = 1;
        }
    }
    *outBuf = s->buf;
    s->pos = 0;
    *outLen = s->len;
    return 0;
}
/* localdecomp:end func_L39_00510DB8 */

/* localdecomp:start func_L39_00510EB0 */
typedef struct S_00510EB0 { s32 cap; s32 n; long *d; } S_00510EB0;
/* bn_swap_words: Swaps the contents (data pointer, capacity and length) of two big number records. Always returns 0.
 * Parameters: arg0 and arg1 the two records. */
s32 func_L39_00510EB0(S_00510EB0 *a, S_00510EB0 *b) {
    S_00510EB0 t;

    t.d = a->d;
    a->d = b->d;
    t.cap = a->cap;
    a->cap = b->cap;
    t.n = a->n;
    a->n = b->n;
    b->d = t.d;
    b->cap = t.cap;
    b->n = t.n;
    return 0;
}
/* localdecomp:end func_L39_00510EB0 */
