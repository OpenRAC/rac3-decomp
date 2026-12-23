#include "common.h"

/* localdecomp:start func_L39_004D9CA0 */
typedef struct Asn1ObjectToTextView_004D9CA0 {
    /* 0x00 */ s32 pad0[3];
    /* 0x0C */ s32 len;
    /* 0x10 */ u8 *data;
} Asn1ObjectToTextView_004D9CA0;

extern s32 func_L39_004E0C88(Asn1ObjectToTextView_004D9CA0 *);
extern u8 *func_L39_004E0BC8(s32);
extern u8 *func_L39_004E0B10(s32);
extern long func_00130760(long, long);
extern s32 func_00120048(void *, void *, ...);
extern s32 func_00120884(void *);
extern void func_00120D28(void *, void *, s32);
extern u8 D_L39_00476188[];
extern u8 D_L39_00476190[];

/* asn1_object_to_text: Format the object name or dotted identifier in dst within capacity.
 * Return the text length. */
s32 func_L39_004D9CA0(u8 *dst, s32 capacity, Asn1ObjectToTextView_004D9CA0 *object) {
    u8 arc_text[0x30];
    s32 nid;
    s32 total;
    s32 i;
    s32 len;
    long component;
    u8 *cursor;

    if (capacity <= 0) {
        return 0;
    }
    if (object == 0 || object->data == 0) {
        *dst = 0;
        return 0;
    }
    nid = func_L39_004E0C88(object);
    if (nid == 0) {
        i = 0;
        len = object->len;
        cursor = object->data;
        component = 0;
        if (len > 0) {
            component = *cursor & 0x7F;
            if (*cursor & 0x80) {
                do {
                    i++;
                    component <<= 7;
                    if (i >= len) {
                        break;
                    }
                    component |= cursor[i] & 0x7F;
                } while (cursor[i] & 0x80);
            }
        }
        /* The first encoded value holds two arcs of the identifier, as 40 * first + second. */
        nid = func_00130760(component, 0x28);
        i++;
        if (nid > 2) {
            nid = 2;
        }
        func_00120048(arc_text, D_L39_00476188, nid, component - nid * 0x28);
        component = 0;
        nid = func_00120884(arc_text);
        func_00120D28(dst, arc_text, capacity);
        capacity -= nid;
        dst += nid;
        total = nid;
        if (i < len) {
            do {
                component |= cursor[i] & 0x7F;
                if ((cursor[i] & 0x80) == 0) {
                    func_00120048(arc_text, D_L39_00476190, component);
                    nid = func_00120884(arc_text);
                    if (capacity > 0) {
                        func_00120D28(dst, arc_text, capacity);
                    }
                    capacity -= nid;
                    dst += nid;
                    total += nid;
                    component = 0;
                }
                i++;
                component <<= 7;
            } while (i < len);
        }
    } else {
        u8 *name = func_L39_004E0BC8(nid);
        if (name == 0) {
            name = func_L39_004E0B10(nid);
        }
        func_00120D28(dst, name, capacity);
        total = func_00120884(name);
    }
    dst[capacity - 1] = 0;
    return total;
}
/* localdecomp:end func_L39_004D9CA0 */

/* localdecomp:start func_L39_004D9ED8 */
extern char D_L39_0046A330[];

/* bio_buffer_method: Return the method table for the buffering BIO filter. */
void *func_L39_004D9ED8(void) {
    return D_L39_0046A330;
}
/* localdecomp:end func_L39_004D9ED8 */

/* localdecomp:start func_L39_004D9EE8 */
typedef struct BioBufferNewView_004D9EE8 {
    /* 0x00 */ s32 input_size;
    /* 0x04 */ s32 output_size;
    /* 0x08 */ u8 *input;
    /* 0x0C */ s32 input_length;
    /* 0x10 */ s32 input_offset;
    /* 0x14 */ u8 *output;
    /* 0x18 */ s32 output_length;
    /* 0x1C */ s32 output_offset;
} BioBufferNewView_004D9EE8;

typedef struct BioBufferNewView2_004D9EE8 {
    /* 0x00 */ s32 pad0[3];
    /* 0x0C */ s32 initialized;
    /* 0x10 */ s32 shutdown;
    /* 0x14 */ s32 flags;
    /* 0x18 */ s32 pad18[2];
    /* 0x20 */ BioBufferNewView_004D9EE8 *data;
} BioBufferNewView2_004D9EE8;

extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);

/* bio_buffer_new: Allocate separate 1 KiB input and output buffers for bio. Return 1 on success
 * or zero. */
s32 func_L39_004D9EE8(BioBufferNewView2_004D9EE8 *bio) {
    BioBufferNewView_004D9EE8 *context;

    context = func_L39_004BEED8(0x20);
    if (context == 0) {
        return 0;
    }
    context->input = func_L39_004BEED8(0x400);
    if (context->input == 0) {
        func_L39_004BEF28(context);
        return 0;
    }
    context->output = func_L39_004BEED8(0x400);
    if (context->output == 0) {
        func_L39_004BEF28(context->input);
        func_L39_004BEF28(context);
        return 0;
    }
    context->input_length = 0;
    context->input_size = 0x400;
    context->output_size = 0x400;
    context->input_offset = 0;
    context->output_length = 0;
    context->output_offset = 0;
    bio->initialized = 1;
    bio->data = context;
    bio->flags = 0;
    return 1;
}
/* localdecomp:end func_L39_004D9EE8 */

/* localdecomp:start func_L39_004D9F90 */
extern void func_L39_004BEF28(void *);

typedef struct BioBufferFreeView_004D9F90 {
    u8 pad0[0x8];
    void *input;
    u8 padC[0x14 - 0xC];
    void *output;
} BioBufferFreeView_004D9F90;

typedef struct BioBufferFreeView2_004D9F90 {
    u8 pad0[0xC];
    s32 initialized;
    u8 pad10[0x14 - 0x10];
    s32 flags;
    u8 pad18[0x20 - 0x18];
    BioBufferFreeView_004D9F90 *data;
} BioBufferFreeView2_004D9F90;

/* bio_buffer_free: Release the input and output buffers of bio and clear its state. Return zero
 * for null or 1 otherwise. */
s32 func_L39_004D9F90(BioBufferFreeView2_004D9F90 *bio) {
    BioBufferFreeView_004D9F90 *context;

    if (bio == 0) {
        return 0;
    }
    context = bio->data;
    if (context->input != 0) {
        func_L39_004BEF28(context->input);
    }
    if (context->output != 0) {
        func_L39_004BEF28(context->output);
    }
    func_L39_004BEF28(bio->data);
    bio->data = 0;
    bio->initialized = 0;
    bio->flags = 0;
    return 1;
}
/* localdecomp:end func_L39_004D9F90 */

/* localdecomp:start func_L39_004DA008 */
/* OpenSSL's buffer_read (crypto/bio/bf_buff.c), BIO_f_buffer's read method */
typedef struct BufferReadView_004DA008 {
    /* 0x00 */ s32 ibuf_size;
    /* 0x04 */ s32 obuf_size;
    /* 0x08 */ u8 *ibuf;
    /* 0x0C */ s32 ibuf_len;
    /* 0x10 */ s32 ibuf_off;
} BufferReadView_004DA008;

typedef struct BufferReadView2_004DA008 {
    /* 0x00 */ s32 pad0[8];
    /* 0x20 */ BufferReadView_004DA008 *ptr;
    /* 0x24 */ s32 next_bio;
} BufferReadView2_004DA008;

extern void *func_0011D380(void *, void *, s32);
extern void func_L39_004BB428(BufferReadView2_004DA008 *);
extern s32 func_L39_004DAB90(s32, u8 *, s32);
extern void func_L39_004DB090(BufferReadView2_004DA008 *);

/* buffer_read: Read up to outl bytes into out, consuming buffered input before the next BIO.
 * Return the byte count or read status. */
s32 func_L39_004DA008(BufferReadView2_004DA008 *bio, u8 *out, s32 outl) {
    s32 received, copied = 0;
    BufferReadView_004DA008 *ctx;

    if (out == 0) {
        return 0;
    }
    ctx = bio->ptr;

    if (ctx == 0 || bio->next_bio == 0) {
        return 0;
    }
    copied = 0;
    func_L39_004BB428(bio);

start:
    received = ctx->ibuf_len;
    if (received != 0) {
        if (received > outl) {
            received = outl;
        }
        func_0011D380(out, &ctx->ibuf[ctx->ibuf_off], received);
        ctx->ibuf_off += received;
        ctx->ibuf_len -= received;
        copied += received;
        if (outl == received) {
            return copied;
        }
        outl -= received;
        out += received;
    }

    if (outl > ctx->ibuf_size) {
        for (;;) {
            received = func_L39_004DAB90(bio->next_bio, out, outl);
            if (received <= 0) {
                func_L39_004DB090(bio);
                if (received < 0) {
                    return (copied > 0) ? copied : received;
                }
                if (received == 0) {
                    return copied;
                }
            }
            copied += received;
            if (outl == received) {
                return copied;
            }
            out += received;
            outl -= received;
        }
    }

    received = func_L39_004DAB90(bio->next_bio, ctx->ibuf, ctx->ibuf_size);
    if (received <= 0) {
        func_L39_004DB090(bio);
        if (received < 0) {
            return (copied > 0) ? copied : received;
        }
        if (received == 0) {
            return copied;
        }
    }
    ctx->ibuf_off = 0;
    ctx->ibuf_len = received;

    goto start;
}
/* localdecomp:end func_L39_004DA008 */

/* localdecomp:start func_L39_004DA180 */
typedef struct BufferWriteView_004DA180 {
    /* 0x00 */ s32 ibuf_size;
    /* 0x04 */ s32 obuf_size;
    /* 0x08 */ char *ibuf;
    /* 0x0C */ s32 ibuf_len;
    /* 0x10 */ s32 ibuf_off;
    /* 0x14 */ char *obuf;
    /* 0x18 */ s32 obuf_len;
    /* 0x1C */ s32 obuf_off;
} BufferWriteView_004DA180;

typedef struct BufferWriteView2_004DA180 {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ BufferWriteView_004DA180 *ptr;
    /* 0x24 */ void *next_bio;
} BufferWriteView2_004DA180;

extern void func_L39_004BB428(); /* declared in func_L39_004DA008 with its struct type */
extern s32 func_L39_004DACB0(void *, const char *, s32);
extern void func_L39_004DB090(); /* declared in func_L39_004DA008 with its struct type */
extern void *func_0011D380(void *, void *, s32);

/* OpenSSL 0.9.x crypto/bio/bf_buff.c, buffer_write */
/* buffer_write: Buffer inl bytes from in and flush full buffers to the next BIO. Return the
 * count accepted or write status. */
s32 func_L39_004DA180(BufferWriteView2_004DA180 *bio, const char *in, s32 inl) {
    s32 written;
    s32 copied = 0;
    BufferWriteView_004DA180 *ctx;

    if (in == 0 || inl <= 0) {
        return 0;
    }
    ctx = bio->ptr;
    if (ctx == 0 || bio->next_bio == 0) {
        return 0;
    }

    func_L39_004BB428(bio);
start:
    written = ctx->obuf_size - (ctx->obuf_len + ctx->obuf_off);
    if (written >= inl) {
        func_0011D380(&ctx->obuf[ctx->obuf_len], (void *)in, inl);
        ctx->obuf_len += inl;
        return copied + inl;
    }
    if (ctx->obuf_len != 0) {
        if (written > 0) {
            func_0011D380(&ctx->obuf[ctx->obuf_len], (void *)in, written);
            in += written;
            inl -= written;
            copied += written;
            ctx->obuf_len += written;
        }
        for (;;) {
            written = func_L39_004DACB0(bio->next_bio, &ctx->obuf[ctx->obuf_off], ctx->obuf_len);
            if (written <= 0) {
                func_L39_004DB090(bio);
                if (written < 0) {
                    return (copied > 0) ? copied : written;
                }
                if (written == 0) {
                    return copied;
                }
            }
            ctx->obuf_off += written;
            ctx->obuf_len -= written;
            if (ctx->obuf_len == 0) {
                break;
            }
        }
    }
    ctx->obuf_off = 0;

    while (inl >= ctx->obuf_size) {
        written = func_L39_004DACB0(bio->next_bio, in, inl);
        if (written <= 0) {
            func_L39_004DB090(bio);
            if (written < 0) {
                return (copied > 0) ? copied : written;
            }
            if (written == 0) {
                return copied;
            }
        }
        copied += written;
        in += written;
        inl -= written;
        if (inl == 0) {
            return copied;
        }
    }
    goto start;
}
/* localdecomp:end func_L39_004DA180 */

/* localdecomp:start func_L39_004DA368 */
typedef struct BufferCtrlView_004DA368 {
    /* 0x00 */ s32 ibuf_size;
    /* 0x04 */ s32 obuf_size;
    /* 0x08 */ char *ibuf;
    /* 0x0C */ s32 ibuf_len;
    /* 0x10 */ s32 ibuf_off;
    /* 0x14 */ char *obuf;
    /* 0x18 */ s32 obuf_len;
    /* 0x1C */ s32 obuf_off;
} BufferCtrlView_004DA368;

typedef struct BufferCtrlView2_004DA368 {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ BufferCtrlView_004DA368 *ptr;
    /* 0x24 */ void *next_bio;
} BufferCtrlView2_004DA368;

extern void func_L39_004BB428(); /* declared in func_L39_004DA008 with its struct type */
extern s32 func_L39_004DACB0(void *, const char *, s32);
extern void func_L39_004DB090(); /* declared in func_L39_004DA008 with its struct type */
extern void *func_0011D380(void *, void *, s32);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern long func_L39_004DAE48(void *, s32, long, void *);
extern s32 func_L39_004DAE28(void *, s32, s32, s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* OpenSSL 0.9.x crypto/bio/bf_buff.c, buffer_ctrl */
/* buffer_ctrl: Apply cmd with num and ptr to the filter buffers of bio or forward it. Return the
 * control result. */
long func_L39_004DA368(BufferCtrlView2_004DA368 *bio, s32 cmd, long num, void *ptr) {
    void *dbio;
    BufferCtrlView_004DA368 *ctx;
    long ret = 1;
    char *input_buf;
    char *output_buf;
    s32 written;
    s32 i;
    s32 *which_buffer;
    s32 input_size;
    s32 output_size;

    ctx = bio->ptr;

    switch (cmd) {
    /* Reset. */
    case 1:
        ctx->ibuf_off = 0;
        ctx->ibuf_len = 0;
        ctx->obuf_off = 0;
        ctx->obuf_len = 0;
        ret = func_L39_004DAE48(bio->next_bio, cmd, num, ptr);
        break;
    case 3:
        ret = ctx->obuf_len;
        break;
    /* Count the lines waiting in the input buffer. */
    case 0x74:
        ret = 0;
        input_buf = ctx->ibuf;
        for (i = ctx->ibuf_off; i < ctx->ibuf_len; i++) {
            if (input_buf[i] == '\n') {
                ret++;
            }
        }
        break;
    case 13:
        ret = ctx->obuf_len;
        if (ret == 0) {
            ret = func_L39_004DAE48(bio->next_bio, cmd, num, ptr);
        }
        break;
    case 10:
        ret = ctx->ibuf_len;
        if (ret == 0) {
            ret = func_L39_004DAE48(bio->next_bio, cmd, num, ptr);
        }
        break;
    /* Load the input buffer with num bytes from ptr. */
    case 0x7A:
        if (num > ctx->ibuf_size) {
            input_buf = func_L39_004BEED8((s32)num);
            if (input_buf == 0) {
                goto malloc_error;
            }
            if (ctx->ibuf != 0) {
                func_L39_004BEF28(ctx->ibuf);
            }
            ctx->ibuf = input_buf;
        }
        ctx->ibuf_off = 0;
        ctx->ibuf_len = (s32)num;
        func_0011D380(ctx->ibuf, ptr, (s32)num);
        ret = 1;
        break;
    /* Resize the buffers: ptr picks input (0) or output, and a null ptr means both. */
    case 0x75:
        if (ptr != 0) {
            which_buffer = (s32 *)ptr;
            if (*which_buffer == 0) {
                input_size = (s32)num;
                output_size = ctx->obuf_size;
            } else {
                input_size = ctx->ibuf_size;
                output_size = (s32)num;
            }
        } else {
            input_size = (s32)num;
            output_size = (s32)num;
        }
        input_buf = ctx->ibuf;
        output_buf = ctx->obuf;
        if (input_size > 0x400 && input_size != ctx->ibuf_size) {
            input_buf = func_L39_004BEED8((s32)num);
            if (input_buf == 0) {
                goto malloc_error;
            }
        }
        if (output_size > 0x400 && output_size != ctx->obuf_size) {
            output_buf = func_L39_004BEED8((s32)num);
            if (output_buf == 0) {
                if (input_buf != ctx->ibuf) {
                    func_L39_004BEF28(input_buf);
                }
                goto malloc_error;
            }
        }
        if (ctx->ibuf != input_buf) {
            func_L39_004BEF28(ctx->ibuf);
            ctx->ibuf = input_buf;
            ctx->ibuf_off = 0;
            ctx->ibuf_len = 0;
            ctx->ibuf_size = input_size;
        }
        if (ctx->obuf != output_buf) {
            func_L39_004BEF28(ctx->obuf);
            ctx->obuf = output_buf;
            ctx->obuf_off = 0;
            ctx->obuf_len = 0;
            ctx->obuf_size = output_size;
        }
        break;
    case 0x65:
        func_L39_004BB428(bio);
        ret = func_L39_004DAE48(bio->next_bio, cmd, num, ptr);
        func_L39_004DB090(bio);
        break;
    /* Flush the buffered output to the next BIO. */
    case 11:
        if (ctx->obuf_len > 0) {
            for (;;) {
                func_L39_004BB428(bio);
                if (ctx->obuf_len > ctx->obuf_off) {
                    written = func_L39_004DACB0(bio->next_bio, &ctx->obuf[ctx->obuf_off], ctx->obuf_len - ctx->obuf_off);
                    func_L39_004DB090(bio);
                    if (written <= 0) {
                        return written;
                    }
                    ctx->obuf_off += written;
                } else {
                    ctx->obuf_len = 0;
                    ctx->obuf_off = 0;
                    ret = 1;
                    break;
                }
            }
        }
        ret = func_L39_004DAE48(bio->next_bio, cmd, num, ptr);
        break;
    /* Give the duplicate BIO the same buffer sizes. */
    case 12:
        dbio = ptr;
        if (!func_L39_004DAE28(dbio, 0x75, ctx->ibuf_size, 0) ||
            !func_L39_004DAE28(dbio, 0x75, ctx->obuf_size, 1)) {
            ret = 0;
        }
        break;
    default:
        ret = func_L39_004DAE48(bio->next_bio, cmd, num, ptr);
        break;
    }
    return ret;
malloc_error:
    func_L39_004BC6C8(0x20, 0x6B, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004DA368 */

/* localdecomp:start func_L39_004DA7B0 */
typedef struct BufferGetsView_004DA7B0 {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ char *buf;
    /* 0x0C */ s32 len;
    /* 0x10 */ s32 off;
} BufferGetsView_004DA7B0;

typedef struct BufferGetsView2_004DA7B0 {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ BufferGetsView_004DA7B0 *b;
    /* 0x24 */ void *next;
} BufferGetsView2_004DA7B0;

extern void func_L39_004BB428(); /* declared in func_L39_004DA008 with its struct type */
extern s32 func_L39_004DAB90(); /* declared in func_L39_004DA008 as (s32, u8 *, s32) */
extern void func_L39_004DB090(); /* declared in func_L39_004DA008 with its struct type */

/* OpenSSL 0.9.x crypto/bio/bf_buff.c, buffer_gets */
/* buffer_gets: Read a line from filter into out within size. Return the copied count or the next
 * BIO's status. */
s32 func_L39_004DA7B0(BufferGetsView2_004DA7B0 *filter, char *out, s32 size) {
    BufferGetsView_004DA7B0 *bio = filter->b;
    s32 total = 0;
    s32 space_left = size - 1;
    s32 found;
    s32 i;

    char *line_start;

    func_L39_004BB428(filter);
    for (;;) {
        if (bio->len > 0) {
            line_start = &bio->buf[bio->off];
            found = 0;
            for (i = 0; i < bio->len && i < space_left; i++) {
                *(out++) = line_start[i];
                if (line_start[i] == '\n') {
                    found = 1;
                    i++;
                    break;
                }
            }
            total += i;
            space_left -= i;
            bio->len -= i;
            bio->off += i;
            if (found || i == space_left) {
                *out = 0;
                return total;
            }
        } else {
            i = func_L39_004DAB90(filter->next, bio->buf, bio->size);
            if (i <= 0) {
                func_L39_004DB090(filter);
                if (i < 0) {
                    return (total > 0) ? total : i;
                }
                if (i == 0) {
                    return total;
                }
            }
            bio->len = i;
            bio->off = 0;
        }
    }
}
/* localdecomp:end func_L39_004DA7B0 */

/* localdecomp:start func_L39_004DA920 */
extern s32 func_L39_004DACB0(void *, const char *, s32);

/* bio_buffer_puts: Pass text without its terminator to the buffering BIO and return the write
 * result. */
s32 func_L39_004DA920(void *bio, const char *text) {
    return func_L39_004DACB0(bio, text, func_00120884(text));
}
/* localdecomp:end func_L39_004DA920 */
