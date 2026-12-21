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

/* asn1_decode_item: Core of the template driven BER decoder: decodes the item p (and, for a constructed item, the items after it up to the closing 0x103 marker) from the input, checks tags, lengths and optional or missing parts, and stores each decoded value in the output table or hands it to the item handler. Indefinite lengths, tagged and optional items and streamed input (through an object with a refill method) are all handled. Failures are reported through asn1_path_append_index so the error text names the item and index.
 * Parameters: p the template item array, a1 the user argument for handlers, a2 the input start, a3 its size, obj an optional input stream, plen receives the bytes used, table the output slots per tag, err receives the failing item name.
 * Returns 0 or an error code (0x800 and up). */
s32 func_L39_0050F5B8(I_0050F5B8 *item, s32 user, s32 in_pos, s32 in_len, O_0050F5B8 *obj, s32 *used_len, void **slots, s32 *err_name)
{
    s32 flags;
    s32 cnt;
    s32 rc;
    s32 l48, l4c, l50, l54, l6c, l70;
    u32 l58;
    P_0050F5B8 pr;
    s32 s12;
    s32 s19;
    u32 s23;
    s32 len;
    u32 i;
    s32 *ent;

    *err_name = 0;
    flags = item->flags & ~0x200;
    l50 = 0;
    cnt = func_L39_00510220(item);
    l6c = 0;
    l70 = -1;
    if (obj && (in_pos == 0 || (item->flags & 0x8800))) {
        rc = (*obj->vt)(obj, &in_pos, &in_len);
        if (rc != 0)
            return func_L39_0050D5B0(rc, item, l50, -1, err_name);
        if (func_L39_0050FDC8(used_len, &l48, &l4c, &pr, in_pos, in_len) && (item->flags & 0x8000)) {
            rc = func_L39_00510DB8(obj, &in_pos, &in_len, *used_len);
            if (rc != 0)
                return func_L39_0050D5B0(rc, item, l50, -1, err_name);
        }
    }
    if (slots[item->tag] == D_L39_0046F400) {
        *used_len = 0;
        return 0;
    }
    rc = func_L39_0050FDC8(used_len, &l48, &l4c, &pr, in_pos, in_len);
    if (rc != 0) {
        if (rc == 0x800 && (flags & 0x800))
            return func_L39_0050D5B0(func_L39_00510008(used_len, item, slots, in_pos, in_len, obj, l48, &pr, &l50), item, l50, -1, err_name);
        if (cnt == 0)
            return func_L39_0050D5B0(rc, item, l50, -1, err_name);
    }
    if (*used_len == 0)
        l6c = l4c + 4;
    cnt = (s32)pr.a - in_pos;
    if ((flags & 0x1FF) != 0x102) {
        if (l48 != (flags & 0xFF)) {
            if ((flags & 0x4420) == 0x4420 && !(item[1].flags & 0x20) && l48 == (flags & 0xDF)) {
                rc = func_L39_0050F5B8(&item[1], user, in_pos, *used_len, obj, &l54, slots, &l50);
                if (rc != 0)
                    return func_L39_0050D5B0(rc, item, l50, -1, err_name);
            } else {
                if (item->flags & 0x200) {
                    *used_len = 0;
                    return 0;
                }
                return func_L39_0050D5B0(0x807, item, l50, -1, err_name);
            }
        }
        if (l48 & 0x20) {
            func_L39_0050CE50(&l58, item);
            for (i = 1; i < l58; i++) {
                if (item[i].flags != 0x103 && slots[item[i].tag] != 0)
                    break;
            }
            if (i >= l58) {
                if (*used_len == 0) {
                    rc = func_L39_0050D4C0(used_len, in_pos, in_len);
                    if (rc != 0)
                        return func_L39_0050D5B0(rc, item, l50, -1, err_name);
                    pr.b = *used_len - l6c;
                }
            } else {
                if (*used_len == 0)
                    pr.b = in_len - l6c;
                s12 = (flags & 0xC0) && !(flags & 0x1000);
                if (obj) {
                    pr.a = obj->f4;
                    obj->f14 += cnt;
                    i = obj->f14;
                } else
                    i = 0;
                s23 = 0;
                s19 = 1;
                while (s12 || (((flags & 0x400) ? (l70++, 1) : item[s19].flags != 0x103) && (*used_len == 0 ? (pr.a[i] != 0 || pr.a[i + 1] != 0) : s23 < pr.b))) {
                    s32 rem = obj ? obj->f10 - obj->f14 : pr.b - i;
                    rc = func_L39_0050F5B8(&item[s19], user, (s32)pr.a + i, rem, obj, &l54, slots, &l50);
                    if (rc != 0)
                        return func_L39_0050D5B0(rc, item, l50, l70, err_name);
                    len = l54;
                    if (obj) {
                        pr.a = obj->f4;
                        i = obj->f14;
                    } else
                        i += len;
                    s23 += len;
                    if (s12)
                        break;
                    if (!(flags & 0x400)) {
                        func_L39_0050CE50(&l58, &item[s19]);
                        s19 += l58;
                    }
                }
                if (*used_len == 0) {
                    if (obj) {
                        l6c = 2;
                        obj->f14 += l6c;
                    }
                    pr.b = i;
                    *used_len = i + l6c;
                } else if (s23 != pr.b)
                    return func_L39_0050D5B0(0x806, item, l50, l70, err_name);
                if (!s12 && !(flags & 0x400) && item[s19].flags != 0x103) {
                    while (item[s19].flags != 0x103) {
                        if (!(item[s19].flags & 0x200) && slots[item[s19].tag] != D_L39_0046F400) {
                            if (item[s19].name != 0) {
                                l50 = (s32)func_L39_004F7590(func_L39_004F7648(item[s19].name) + 1);
                                if (l50 != 0)
                                    func_L39_004F7660((void *)l50, item[s19].name);
                            }
                            return func_L39_0050D5B0(0x805, item, l50, l70, err_name);
                        }
                        func_L39_0050CE50(&l58, &item[s19]);
                        s19 += l58;
                    }
                }
            }
        }
    } else {
        if (*used_len == 0) {
            rc = func_L39_0050D4C0(used_len, in_pos, in_len);
            if (rc != 0)
                return func_L39_0050D5B0(rc, item, l50, -1, err_name);
            pr.b = *used_len - l6c;
        }
    }
    ent = (s32 *)slots[item->tag];
    if (ent != 0) {
        if (item->handler != 0) {
            A_0050F5B8 args;
            args.f0 = l48;
            args.f4 = in_pos + 1;
            args.f8 = user;
            args.f14 = in_pos;
            args.f18 = *used_len;
            args.pr = pr;
            args.f1C = 0;
            rc = item->handler(&args, ent);
            l50 = args.f1C;
            func_L39_0050D780(&l50);
            if (rc != 0)
                return func_L39_0050D5B0(rc, item, l50, l70, err_name);
            if (obj && (!(item->flags & 0x20) || item[1].flags == 0x103))
                obj->f14 += *used_len;
        } else {
            *ent = in_pos;
            ((s32 *)slots[item->tag])[1] = *used_len;
            if (obj)
                obj->f14 += *used_len;
        }
    }
    if (item->flags & 0x8000) {
        in_pos += *used_len;
        rc = (*obj->vt)(obj, &in_pos, &in_len);
        if (rc != 0)
            return rc;
    }
    return 0;
}
/* localdecomp:end func_L39_0050F5B8 */
