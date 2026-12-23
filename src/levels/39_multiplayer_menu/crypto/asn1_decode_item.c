#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050F5B8 */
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

extern s32 asn1_item_is_streamed(Asn1DecodeItem *);
extern s32 ber_read_header(s32 *, s32 *, s32 *, BerContent *, s32, s32);
extern s32 ber_stream_grow(Asn1InputStream *, s32 *, s32 *, s32);
extern s32 asn1_path_append_index(s32, Asn1DecodeItem *, s32, s32, s32 *);
extern void ber_skip_element_tokens(u32 *, Asn1DecodeItem *);
extern s32 ber_indefinite_length_scan(s32 *, s32, s32);
extern void path_drop_first_component(s32 *);
extern s32 asn1_decode_chunked_string(s32 *, Asn1DecodeItem *, void **, s32, s32, Asn1InputStream *, s32, BerContent *, s32 *);
extern s32 lib_strlen(char *);
extern void *lib_malloc(s32);
extern void lib_strcpy(void *, char *);
extern u8 asn1_skip_slot_marker[];

/* asn1_decode_item: Core of the template driven BER decoder: decodes the item (and, for a
   constructed item, the items after it up to the closing 0x103 marker) from the input, checks
   tags, lengths and optional or missing parts, and stores each decoded value in the slot table
   or hands it to the item handler. Indefinite lengths, tagged and optional items and streamed
   input (through an object with a refill method) are all handled. Failures are reported through
   asn1_path_append_index so the error text names the item and index. Parameters: item the
   template item array, user passed to handlers, input the start of the data, in_len its size,
   stream an optional input stream, used_len receives the bytes used, slots the output slots per
   tag, err_name receives the failing item name. Returns 0 or an error code (0x800 and up). */
s32 asn1_decode_item(Asn1DecodeItem *item, s32 user, s32 input, s32 in_len, Asn1InputStream *stream, s32 *used_len, void **slots, s32 *err_name)
{
    s32 flags;
    s32 header_len;
    s32 status;
    s32 tag_byte, ext_tag_bytes, inner_err_name, child_len, overhead_len, element_index;
    u32 group_len;
    BerContent content;
    s32 single_child;
    s32 child;
    u32 consumed;
    s32 len;
    u32 i;
    s32 *slot;

    *err_name = 0;
    flags = item->flags & ~0x200;
    inner_err_name = 0;
    /* Until the header is read this holds whether the items are streamed; afterwards it is the
       header length. */
    header_len = asn1_item_is_streamed(item);
    overhead_len = 0;
    element_index = -1;
    if (stream && (input == 0 || (item->flags & 0x8800))) {
        status = (*stream->vt)(stream, &input, &in_len);
        if (status != 0)
            return asn1_path_append_index(status, item, inner_err_name, -1, err_name);
        if (ber_read_header(used_len, &tag_byte, &ext_tag_bytes, &content, input, in_len) && (item->flags & 0x8000)) {
            status = ber_stream_grow(stream, &input, &in_len, *used_len);
            if (status != 0)
                return asn1_path_append_index(status, item, inner_err_name, -1, err_name);
        }
    }
    if (slots[item->tag] == asn1_skip_slot_marker) {
        *used_len = 0;
        return 0;
    }
    status = ber_read_header(used_len, &tag_byte, &ext_tag_bytes, &content, input, in_len);
    if (status != 0) {
        if (status == 0x800 && (flags & 0x800))
            return asn1_path_append_index(asn1_decode_chunked_string(used_len, item, slots, input, in_len, stream, tag_byte, &content, &inner_err_name), item, inner_err_name, -1, err_name);
        if (header_len == 0)
            return asn1_path_append_index(status, item, inner_err_name, -1, err_name);
    }
    if (*used_len == 0)
        overhead_len = ext_tag_bytes + 4;
    header_len = (s32)content.a - input;
    if ((flags & 0x1FF) != 0x102) {
        if (tag_byte != (flags & 0xFF)) {
            if ((flags & 0x4420) == 0x4420 && !(item[1].flags & 0x20) && tag_byte == (flags & 0xDF)) {
                status = asn1_decode_item(&item[1], user, input, *used_len, stream, &child_len, slots, &inner_err_name);
                if (status != 0)
                    return asn1_path_append_index(status, item, inner_err_name, -1, err_name);
            } else {
                if (item->flags & 0x200) {
                    *used_len = 0;
                    return 0;
                }
                return asn1_path_append_index(0x807, item, inner_err_name, -1, err_name);
            }
        }
        if (tag_byte & 0x20) {
            ber_skip_element_tokens(&group_len, item);
            for (i = 1; i < group_len; i++) {
                if (item[i].flags != 0x103 && slots[item[i].tag] != 0)
                    break;
            }
            if (i >= group_len) {
                if (*used_len == 0) {
                    status = ber_indefinite_length_scan(used_len, input, in_len);
                    if (status != 0)
                        return asn1_path_append_index(status, item, inner_err_name, -1, err_name);
                    content.b = *used_len - overhead_len;
                }
            } else {
                if (*used_len == 0)
                    content.b = in_len - overhead_len;
                single_child = (flags & 0xC0) && !(flags & 0x1000);
                if (stream) {
                    content.a = stream->f4;
                    stream->f14 += header_len;
                    i = stream->f14;
                } else
                    i = 0;
                consumed = 0;
                child = 1;
                while (single_child || (((flags & 0x400) ? (element_index++, 1) : item[child].flags != 0x103) && (*used_len == 0 ? (content.a[i] != 0 || content.a[i + 1] != 0) : consumed < content.b))) {
                    s32 rem = stream ? stream->f10 - stream->f14 : content.b - i;
                    status = asn1_decode_item(&item[child], user, (s32)content.a + i, rem, stream, &child_len, slots, &inner_err_name);
                    if (status != 0)
                        return asn1_path_append_index(status, item, inner_err_name, element_index, err_name);
                    len = child_len;
                    if (stream) {
                        content.a = stream->f4;
                        i = stream->f14;
                    } else
                        i += len;
                    consumed += len;
                    if (single_child)
                        break;
                    if (!(flags & 0x400)) {
                        ber_skip_element_tokens(&group_len, &item[child]);
                        child += group_len;
                    }
                }
                if (*used_len == 0) {
                    if (stream) {
                        overhead_len = 2;
                        stream->f14 += overhead_len;
                    }
                    content.b = i;
                    *used_len = i + overhead_len;
                } else if (consumed != content.b)
                    return asn1_path_append_index(0x806, item, inner_err_name, element_index, err_name);
                if (!single_child && !(flags & 0x400) && item[child].flags != 0x103) {
                    while (item[child].flags != 0x103) {
                        if (!(item[child].flags & 0x200) && slots[item[child].tag] != asn1_skip_slot_marker) {
                            if (item[child].name != 0) {
                                inner_err_name = (s32)lib_malloc(lib_strlen(item[child].name) + 1);
                                if (inner_err_name != 0)
                                    lib_strcpy((void *)inner_err_name, item[child].name);
                            }
                            return asn1_path_append_index(0x805, item, inner_err_name, element_index, err_name);
                        }
                        ber_skip_element_tokens(&group_len, &item[child]);
                        child += group_len;
                    }
                }
            }
        }
    } else {
        if (*used_len == 0) {
            status = ber_indefinite_length_scan(used_len, input, in_len);
            if (status != 0)
                return asn1_path_append_index(status, item, inner_err_name, -1, err_name);
            content.b = *used_len - overhead_len;
        }
    }
    slot = (s32 *)slots[item->tag];
    if (slot != 0) {
        if (item->handler != 0) {
            Asn1HandlerArgs args;
            args.f0 = tag_byte;
            args.f4 = input + 1;
            args.f8 = user;
            args.f14 = input;
            args.f18 = *used_len;
            args.pr = content;
            args.f1C = 0;
            status = item->handler(&args, slot);
            inner_err_name = args.f1C;
            path_drop_first_component(&inner_err_name);
            if (status != 0)
                return asn1_path_append_index(status, item, inner_err_name, element_index, err_name);
            if (stream && (!(item->flags & 0x20) || item[1].flags == 0x103))
                stream->f14 += *used_len;
        } else {
            *slot = input;
            ((s32 *)slots[item->tag])[1] = *used_len;
            if (stream)
                stream->f14 += *used_len;
        }
    }
    if (item->flags & 0x8000) {
        input += *used_len;
        status = (*stream->vt)(stream, &input, &in_len);
        if (status != 0)
            return status;
    }
    return 0;
}
/* localdecomp:end func_L39_0050F5B8 */
