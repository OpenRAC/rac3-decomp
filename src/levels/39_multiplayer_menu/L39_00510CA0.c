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

/* Refills the read buffer of an input stream: the unread bytes are moved to the front and the
   rest is read from the source. The buffer is allocated at first (0x7D00 bytes). A short read
   marks the end of input. Parameters: stream the stream, pos in/out the read position, len
   receives the bytes now in the buffer. Returns 0, 0x803 when out of memory, or the read error. */
s32 func_L39_00510CA0(S_00510CA0 *stream, u8 **pos, s32 *len) {
    s32 bytes_read;
    s32 status;

    if (stream->buf == 0) {
        stream->buf = func_L39_004F7590(0x7D00);
        if (stream->buf == 0) {
            return 0x803;
        }
        *pos = stream->buf + 0x7D00;
        stream->cap = stream->fill = 0x7D00;
        stream->unk14 = 0;
    }
    if (*pos != stream->buf) {
        stream->fill -= *pos - stream->buf;
        func_L39_004F7538(stream->buf, *pos, stream->fill);
        stream->unk14 = 0;
        if (stream->eof == 0) {
            status = stream->src->vt->read(stream->src, stream->buf + stream->fill, &bytes_read, stream->cap - stream->fill);
            if (status != 0) {
                return status;
            }
            stream->fill += bytes_read;
            if (stream->fill < stream->cap) {
                stream->eof = 1;
            }
        }
    }
    *pos = stream->buf;
    *len = stream->fill;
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

/* Grows the read buffer of an input stream to hold grow more bytes (plus 0x32), keeps the bytes
   already read and reads more from the source. Nothing is done when grow is 0. Parameters:
   stream the stream, outBuf and outLen receive the new buffer and its length, grow the extra
   size. Returns 0, 0x803 when out of memory, or the read error. */
s32 func_L39_00510DB8(S_00510DB8 *stream, u8 **outBuf, s32 *outLen, s32 grow) {
    u8 *new_buf;
    s32 bytes_read;
    s32 status;

    if (grow == 0) {
        return 0;
    }
    stream->cap = grow + 0x32;
    new_buf = func_L39_004F7590(grow + 0x32);
    if (new_buf == 0) {
        return 0x803;
    }
    func_L39_004F7510(new_buf, stream->buf, stream->len);
    func_L39_004F7620(stream->buf);
    stream->buf = new_buf;
    if (stream->eof == 0) {
        status = stream->src->vt->fn4(stream->src, new_buf + stream->len, &bytes_read, stream->cap - stream->len);
        if (status != 0) {
            return status;
        }
        stream->len += bytes_read;
        if ((u32)stream->len < (u32)stream->cap) {
            stream->eof = 1;
        }
    }
    *outBuf = stream->buf;
    stream->pos = 0;
    *outLen = stream->len;
    return 0;
}
/* localdecomp:end func_L39_00510DB8 */

/* localdecomp:start func_L39_00510EB0 */
typedef struct S_00510EB0 { s32 cap; s32 n; long *d; } S_00510EB0;
/* Swaps the contents (data pointer, capacity and length) of two big number records. Always
   returns 0. Parameters: a and b the two records. */
s32 func_L39_00510EB0(S_00510EB0 *a, S_00510EB0 *b) {
    S_00510EB0 tmp;

    tmp.d = a->d;
    a->d = b->d;
    tmp.cap = a->cap;
    a->cap = b->cap;
    tmp.n = a->n;
    a->n = b->n;
    b->d = tmp.d;
    b->cap = tmp.cap;
    b->n = tmp.n;
    return 0;
}
/* localdecomp:end func_L39_00510EB0 */
