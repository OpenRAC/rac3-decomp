#include "common.h"

/* localdecomp:start func_L39_0050F5B8 */
typedef struct {
    u8 *a;
    u32 b;
} P_0050F5B8;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    P_0050F5B8 pr;
    s32 f14;
    s32 f18;
    s32 f1C;
} A_0050F5B8;

typedef struct {
    s32 flags;
    s32 (*handler)(A_0050F5B8 *, void *);
    s32 f8;
    s32 tag;
    char *name;
} I_0050F5B8;

typedef struct O_0050F5B8 {
    s32 (**vt)(struct O_0050F5B8 *, s32 *, s32 *);
    u8 *f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} O_0050F5B8;

extern s32 func_L39_00510220(I_0050F5B8 *);
extern s32 func_L39_0050FDC8(s32 *, s32 *, s32 *, P_0050F5B8 *, s32, s32);
extern s32 func_L39_00510DB8(O_0050F5B8 *, s32 *, s32 *, s32);
extern s32 func_L39_0050D5B0(s32, I_0050F5B8 *, s32, s32, s32 *);
extern void func_L39_0050CE50(u32 *, I_0050F5B8 *);
extern s32 func_L39_0050D4C0(s32 *, s32, s32);
extern void func_L39_0050D780(s32 *);
extern s32 func_L39_00510008(s32 *, I_0050F5B8 *, void **, s32, s32, O_0050F5B8 *, s32, P_0050F5B8 *, s32 *);
extern s32 func_L39_004F7648(char *);
extern void *func_L39_004F7590(s32);
extern void func_L39_004F7660(void *, char *);
extern u8 D_L39_0046F400[];

/* asn1_decode_item: Core of the template driven BER decoder: decodes the item (and, for a
   constructed item, the items after it up to the closing 0x103 marker) from the input, checks
   tags, lengths and optional or missing parts, and stores each decoded value in the slot table
   or hands it to the item handler. Indefinite lengths, tagged and optional items and streamed
   input (through an object with a refill method) are all handled. Failures are reported through
   asn1_path_append_index so the error text names the item and index. Parameters: item the
   template item array, user passed to handlers, input the start of the data, in_len its size,
   stream an optional input stream, used_len receives the bytes used, slots the output slots per
   tag, err_name receives the failing item name. Returns 0 or an error code (0x800 and up). */
s32 func_L39_0050F5B8(I_0050F5B8 *item, s32 user, s32 input, s32 in_len, O_0050F5B8 *stream, s32 *used_len, void **slots, s32 *err_name)
{
    s32 flags;
    s32 header_len;
    s32 status;
    s32 tag_byte, ext_tag_bytes, inner_err_name, child_len, overhead_len, element_index;
    u32 group_len;
    P_0050F5B8 content;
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
    header_len = func_L39_00510220(item);
    overhead_len = 0;
    element_index = -1;
    if (stream && (input == 0 || (item->flags & 0x8800))) {
        status = (*stream->vt)(stream, &input, &in_len);
        if (status != 0)
            return func_L39_0050D5B0(status, item, inner_err_name, -1, err_name);
        if (func_L39_0050FDC8(used_len, &tag_byte, &ext_tag_bytes, &content, input, in_len) && (item->flags & 0x8000)) {
            status = func_L39_00510DB8(stream, &input, &in_len, *used_len);
            if (status != 0)
                return func_L39_0050D5B0(status, item, inner_err_name, -1, err_name);
        }
    }
    if (slots[item->tag] == D_L39_0046F400) {
        *used_len = 0;
        return 0;
    }
    status = func_L39_0050FDC8(used_len, &tag_byte, &ext_tag_bytes, &content, input, in_len);
    if (status != 0) {
        if (status == 0x800 && (flags & 0x800))
            return func_L39_0050D5B0(func_L39_00510008(used_len, item, slots, input, in_len, stream, tag_byte, &content, &inner_err_name), item, inner_err_name, -1, err_name);
        if (header_len == 0)
            return func_L39_0050D5B0(status, item, inner_err_name, -1, err_name);
    }
    if (*used_len == 0)
        overhead_len = ext_tag_bytes + 4;
    header_len = (s32)content.a - input;
    if ((flags & 0x1FF) != 0x102) {
        if (tag_byte != (flags & 0xFF)) {
            if ((flags & 0x4420) == 0x4420 && !(item[1].flags & 0x20) && tag_byte == (flags & 0xDF)) {
                status = func_L39_0050F5B8(&item[1], user, input, *used_len, stream, &child_len, slots, &inner_err_name);
                if (status != 0)
                    return func_L39_0050D5B0(status, item, inner_err_name, -1, err_name);
            } else {
                if (item->flags & 0x200) {
                    *used_len = 0;
                    return 0;
                }
                return func_L39_0050D5B0(0x807, item, inner_err_name, -1, err_name);
            }
        }
        if (tag_byte & 0x20) {
            func_L39_0050CE50(&group_len, item);
            for (i = 1; i < group_len; i++) {
                if (item[i].flags != 0x103 && slots[item[i].tag] != 0)
                    break;
            }
            if (i >= group_len) {
                if (*used_len == 0) {
                    status = func_L39_0050D4C0(used_len, input, in_len);
                    if (status != 0)
                        return func_L39_0050D5B0(status, item, inner_err_name, -1, err_name);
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
                    status = func_L39_0050F5B8(&item[child], user, (s32)content.a + i, rem, stream, &child_len, slots, &inner_err_name);
                    if (status != 0)
                        return func_L39_0050D5B0(status, item, inner_err_name, element_index, err_name);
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
                        func_L39_0050CE50(&group_len, &item[child]);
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
                    return func_L39_0050D5B0(0x806, item, inner_err_name, element_index, err_name);
                if (!single_child && !(flags & 0x400) && item[child].flags != 0x103) {
                    while (item[child].flags != 0x103) {
                        if (!(item[child].flags & 0x200) && slots[item[child].tag] != D_L39_0046F400) {
                            if (item[child].name != 0) {
                                inner_err_name = (s32)func_L39_004F7590(func_L39_004F7648(item[child].name) + 1);
                                if (inner_err_name != 0)
                                    func_L39_004F7660((void *)inner_err_name, item[child].name);
                            }
                            return func_L39_0050D5B0(0x805, item, inner_err_name, element_index, err_name);
                        }
                        func_L39_0050CE50(&group_len, &item[child]);
                        child += group_len;
                    }
                }
            }
        }
    } else {
        if (*used_len == 0) {
            status = func_L39_0050D4C0(used_len, input, in_len);
            if (status != 0)
                return func_L39_0050D5B0(status, item, inner_err_name, -1, err_name);
            content.b = *used_len - overhead_len;
        }
    }
    slot = (s32 *)slots[item->tag];
    if (slot != 0) {
        if (item->handler != 0) {
            A_0050F5B8 args;
            args.f0 = tag_byte;
            args.f4 = input + 1;
            args.f8 = user;
            args.f14 = input;
            args.f18 = *used_len;
            args.pr = content;
            args.f1C = 0;
            status = item->handler(&args, slot);
            inner_err_name = args.f1C;
            func_L39_0050D780(&inner_err_name);
            if (status != 0)
                return func_L39_0050D5B0(status, item, inner_err_name, element_index, err_name);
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
