#include "common.h"
#include "names/levels/level_39.h"
#include "structs/crypto_types.h"
#include "structs/ber_types.h"

extern s32 ber_read_header(s32 *, s32 *, s32 *, BerContent *, s32, s32);
extern void path_drop_first_component(s32 *);
extern s32 asn1_decode_chunked_string(s32 *, Asn1DecodeItem *, void **, s32, s32, Asn1InputStream *, s32, BerContent *, s32 *);

/* localdecomp:start func_L39_0050FDC8 */
/*
 * Reads a BER header at data: the tag byte (with high tag number extension bytes), then the length
 * (short form, or 0x81 to 0x84 followed by 1 to 4 length bytes, or 0x80 for indefinite length on
 * constructed items). It gives the total encoded length and the content start and size.
 * Parameters: total receives the total length, tag the first tag byte, pos the extra tag byte
 * count, out the content pointer and size, data the start, size the bytes available. Returns 0,
 * 0x800 when the data is too short, or 0x801 for a bad length form.
 */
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
            if (size < j + 2) {
                return 0x800;
            }
            c = buf[j + 1];
            *pos = j + 1;
        } while (c & 0x80);
    }
    i = *pos;
    if (size < i + 2) {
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
        if (size < i + 3) {
            return 0x800;
        }
        out->b = p[1];
        *total = out->b + *pos + 3;
        out->a = buf + i + 3;
    } else if (*p == 0x82) {
        if (size < i + 4) {
            return 0x800;
        }
        out->b = (p[1] << 8) | p[2];
        *total = out->b + *pos + 4;
        out->a = buf + i + 4;
    } else if (*p == 0x83) {
        if (size < i + 5) {
            return 0x800;
        }
        out->b = (p[1] << 16) | (p[2] << 8) | p[3];
        *total = out->b + *pos + 5;
        out->a = buf + i + 5;
    } else if (*p == 0x84) {
        if (size < i + 6) {
            return 0x800;
        }
        out->b = (p[1] << 24) | (p[2] << 16) | (p[3] << 8) | p[4];
        *total = out->b + *pos + 6;
        out->a = buf + i + 6;
    } else {
        return 0x801;
    }
    if (size < (u32)*total) {
        return 0x800;
    }
    return 0;
}
/* localdecomp:end func_L39_0050FDC8 */

/* localdecomp:start func_L39_00510008 */

/*
 * Decodes a string whose content arrives in several chunks through the input stream (a string
 * split over buffers): it calls the item handler for each chunk with the continuation flag 0x800
 * set, asks the stream for more data between calls, and fails with 0x804 when the total does not
 * match the expected length. A missing stream gives 0x808. Parameters: len in/out the content
 * length, h the item, tbl the output slots, pos and avail the input position and bytes, s the
 * stream, flags the tag byte, pin the content pointer, out receives the failing name.
 */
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
    avail = stream->unk_10 - stream->unk_14;
    if ((item->flags & 0x820) != 0x800 || slots[item->tag] == 0 || item->handler == 0) {
        return 0x804;
    }
    if (avail < (u32)*len) {
        *len = avail;
    }
    st.unk_00 = flags | 0x800;
    st.unk_04 = pos + 1;
    st.content.a = content->a;
    st.content.b = *len - ((s32)content->a - pos);
    st.pos = pos;
    st.unk_18 = *len;
    st.inner_err_name = 0;
    for (;;) {
        r = item->handler(&st, slots[item->tag]);
        if (r != 0) {
            if (st.inner_err_name != 0) {
                *out = st.inner_err_name;
                path_drop_first_component(out);
            }
            return r;
        }
        stream->unk_14 += *len;
        pos += *len;
        done += *len;
        err = (*stream->vt)(stream, &pos, &avail);
        if (err != 0) {
            return err;
        }
        rem = want - done;
        if (st.unk_00 & 0x800) {
            if (avail < rem) {
                *len = avail;
            } else {
                st.unk_00 &= ~0x800;
                *len = rem;
            }
            st.pos = pos;
            st.unk_18 = *len;
            st.content.a = (u8 *)pos;
            st.content.b = *len;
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
