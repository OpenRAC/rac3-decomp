#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_0050F5B8.c, which this file was cut from */
typedef struct {
    u8 *a;
    u32 b;
} BerContent;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    BerContent pr;
    s32 f14;
    s32 f18;
    s32 f1C;
} Asn1HandlerArgs;
typedef struct {
    s32 flags;
    s32 (*handler)(Asn1HandlerArgs *, void *);
    s32 f8;
    s32 tag;
    char *name;
} Asn1DecodeItem;
typedef struct Asn1InputStream {
    s32 (**vt)(struct Asn1InputStream *, s32 *, s32 *);
    u8 *f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Asn1InputStream;
extern s32 ber_read_header(s32 *, s32 *, s32 *, BerContent *, s32, s32);
extern void path_drop_first_component(s32 *);
extern s32 asn1_decode_chunked_string(s32 *, Asn1DecodeItem *, void **, s32, s32, Asn1InputStream *, s32, BerContent *, s32 *);

/* localdecomp:start func_L39_0050FDC8 */
/* ber_read_header: Reads a BER header at data: the tag byte (with high tag number extension bytes), then the length (short form, or 0x81 to 0x84 followed by 1 to 4 length bytes, or 0x80 for indefinite length on constructed items). It gives the total encoded length and the content start and size.
 * Parameters: total receives the total length, tag the first tag byte, pos the extra tag byte count, out the content pointer and size, data the start, size the bytes available. Returns 0, 0x800 when the data is too short, or 0x801 for a bad length form. */
s32 ber_read_header(s32 *total, s32 *tag, s32 *pos, BerContent *out, s32 data, s32 size) {
    u8 *buf = (u8 *)data;
    u32 i;
    u32 j;
    u8 *p;
    u8 c;

    if (size == 0) {
        return 0x800;
    }
    *tag = buf[0];
    *pos = 0;
    if ((*tag & 0x1F) == 0x1F) {
        do {
            j = *pos;
            if ((u32)size < j + 2) {
                return 0x800;
            }
            c = buf[j + 1];
            *pos = j + 1;
        } while (c & 0x80);
    }
    i = *pos;
    if ((u32)size < i + 2) {
        return 0x800;
    }
    p = buf + i + 1;
    if ((s8)*p >= 0) {
        out->b = *p;
        *total = out->b + *pos + 2;
        out->a = buf + i + 2;
    } else if (*p == 0x80) {
        if (!(*tag & 0x20)) {
            return 0x801;
        }
        out->b = 0;
        out->a = buf + i + 2;
        *total = 0;
    } else if (*p == 0x81) {
        if ((u32)size < i + 3) {
            return 0x800;
        }
        out->b = p[1];
        *total = out->b + *pos + 3;
        out->a = buf + i + 3;
    } else if (*p == 0x82) {
        if ((u32)size < i + 4) {
            return 0x800;
        }
        out->b = (p[1] << 8) | p[2];
        *total = out->b + *pos + 4;
        out->a = buf + i + 4;
    } else if (*p == 0x83) {
        if ((u32)size < i + 5) {
            return 0x800;
        }
        out->b = (p[1] << 16) | (p[2] << 8) | p[3];
        *total = out->b + *pos + 5;
        out->a = buf + i + 5;
    } else if (*p == 0x84) {
        if ((u32)size < i + 6) {
            return 0x800;
        }
        out->b = (p[1] << 24) | (p[2] << 16) | (p[3] << 8) | p[4];
        *total = out->b + *pos + 6;
        out->a = buf + i + 6;
    } else {
        return 0x801;
    }
    if ((u32)size < (u32)*total) {
        return 0x800;
    }
    return 0;
}
/* localdecomp:end func_L39_0050FDC8 */

/* localdecomp:start func_L39_00510008 */
extern void path_drop_first_component(s32 *);

/* asn1_decode_chunked_string: Decodes a string whose content arrives in several chunks through the input stream (a string split over buffers): it calls the item handler for each chunk with the continuation flag 0x800 set, asks the stream for more data between calls, and fails with 0x804 when the total does not match the expected length. A missing stream gives 0x808.
 * Parameters: len in/out the content length, h the item, tbl the output slots, pos and avail the input position and bytes, s the stream, flags the tag byte, pin the content pointer, out receives the failing name. */
s32 asn1_decode_chunked_string(s32 *len, Asn1DecodeItem *item, void **slots, s32 pos, s32 avail, Asn1InputStream *stream, s32 flags,
                      BerContent *content, s32 *out) {
    Asn1HandlerArgs st;
    u32 want = *len;
    u32 done = 0;
    u32 rem;
    s32 r;
    s32 err;
    s32 ret;

    *out = 0;
    if (stream == 0) {
        return 0x808;
    }
    avail = stream->f10 - stream->f14;
    if ((item->flags & 0x820) != 0x800 || slots[item->tag] == 0 || item->handler == 0) {
        return 0x804;
    }
    if ((u32)avail < (u32)*len) {
        *len = avail;
    }
    st.f0 = flags | 0x800;
    st.f4 = pos + 1;
    st.pr.a = content->a;
    st.pr.b = *len - ((s32)content->a - pos);
    st.f14 = pos;
    st.f18 = *len;
    st.f1C = 0;
    for (;;) {
        r = item->handler(&st, slots[item->tag]);
        if (r != 0) {
            if (st.f1C != 0) {
                *out = st.f1C;
                path_drop_first_component(out);
            }
            return r;
        }
        stream->f14 += *len;
        pos += *len;
        done += *len;
        err = (*stream->vt)(stream, &pos, &avail);
        if (err != 0) {
            return err;
        }
        rem = want - done;
        if (st.f0 & 0x800) {
            if ((u32)avail < rem) {
                *len = avail;
            } else {
                st.f0 &= ~0x800;
                *len = rem;
            }
            st.f14 = pos;
            st.f18 = *len;
            st.pr.a = (u8 *)pos;
            st.pr.b = *len;
        } else {
            ret = 0x804;
            if (done == want) {
                *len = want;
                ret = 0;
            }
            return ret;
        }
    }
}
/* localdecomp:end func_L39_00510008 */
