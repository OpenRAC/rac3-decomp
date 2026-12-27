#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/crypto/asn1_encode_item.h"

/* localdecomp:start func_L39_005103A0 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} Asn1EncodeToken;
typedef struct {
    s32 unk_00;
    u32 depth;
    s32 unk_08;
    Asn1EncodeToken **frames;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} Asn1EncodeCtx;
typedef struct Asn1EncodeItem {
    u32 flags;
    s32 unk_04;
    s32 (*cb)(Asn1EncodeCtx *, s32, s32, void *);
    s32 tag;
    s32 unk_10;
} Asn1EncodeItem;
extern u8 ber_constructed_marker[];

/*
 * Core of the template driven encoder: walks the item array and writes each item into the context,
 * producing the sequence of values and closing markers (0x103) that the length pass and the writer
 * turn into bytes. It handles optional items, SEQUENCE and SET groups, repeated items (flag 0x400)
 * with their callbacks, tagged items, and plain values taken from the slot table. Errors name the
 * failing item through asn1_path_append_index. Parameters: ctx the encoder context, item the
 * template array, args the value slots per tag, out receives the failing item name. Returns 0 or
 * an error.
 */
s32 asn1_encode_item(Asn1EncodeCtx *ctx, Asn1EncodeItem *item, void **input_len, s32 *err_name) {
    extern s32 ber_begin_constructed_005103A0(Asn1EncodeCtx *, s32, Asn1EncodeItem *);
    extern s32 typed_entry_list_append_005103A0(Asn1EncodeCtx *, s32, s32, void *, s32);
    extern void ber_skip_element_tokens_005103A0(u32 *, Asn1EncodeItem *);
    extern s32 asn1_path_append_index(s32, Asn1EncodeItem *, s32, s32, s32 *);
    extern void path_drop_first_component(s32 *);
    extern s32 ber_end_indefinite(Asn1EncodeCtx *);
    extern s32 ber_flush_pending(Asn1EncodeCtx *);
    s32 st;
    u32 skip;
    u32 depth;
    s32 count;
    s32 rc;
    u32 flags;
    s32 num;
    s32 type;
    s32 i;
    u32 d;
    s32 *v;

    *err_name = 0;
    count = -1;
    depth = ctx->depth;
    st = 0;
    do {
        flags = item->flags & ~0x200;
        if (item->cb != 0) {
            num = item->flags & 0x1FF;
            rc = item->cb(ctx, num, 0, input_len[item->tag]);
            if (rc != 0) {
                st = ctx->unk_18;
                path_drop_first_component(&st);
                return asn1_path_append_index(rc, item, st, -1, err_name);
            }
            if (depth < ctx->depth) {
                if (ctx->frames[ctx->depth - 1]->unk_08 != 0x103) {
                    goto done;
                }
                ctx->depth--;
                rc = ber_begin_constructed_005103A0(ctx, num, item);
                if (rc != 0) {
                    return asn1_path_append_index(rc, item, st, -1, err_name);
                }
                rc = typed_entry_list_append_005103A0(ctx, 0x103, 0, 0, 0);
                if (rc != 0) {
                    return asn1_path_append_index(rc, item, st, -1, err_name);
                }
                break;
            }
        } else {
            v = input_len[item->tag];
            if (v != 0) {
                rc = typed_entry_list_append_005103A0(ctx, 0x100, 0, (void *)v[0], v[1]);
                if (rc != 0) {
                    return asn1_path_append_index(rc, item, st, -1, err_name);
                }
                break;
            }
        }
        if (!(flags & 0x20)) {
            if (item->flags & 0x200) {
                return 0;
            }
            return asn1_path_append_index(0x809, item, st, -1, err_name);
        }
        if ((flags & 0xC0) && !(flags & 0x1000)) {
            rc = ber_begin_constructed_005103A0(ctx, flags & 0x1FF, item);
            if (rc != 0) {
                return asn1_path_append_index(rc, item, st, -1, err_name);
            }
            rc = asn1_encode_item(ctx, item + 1, input_len, &st);
            if (rc != 0) {
                return asn1_path_append_index(rc, item, st, -1, err_name);
            }
            rc = typed_entry_list_append_005103A0(ctx, 0x103, 0, 0, 0);
            if (rc != 0) {
                return asn1_path_append_index(rc, item, st, -1, err_name);
            }
            break;
        }
        if (item[1].flags == 0x103) {
            if (item->flags & 0x200) {
                return 0;
            }
            return asn1_path_append_index(0x809, item, st, -1, err_name);
        }
        if (flags & 0x400) {
            if (item->cb == 0) {
                return asn1_path_append_index(0x804, item, st, -1, err_name);
            }
            type = flags & 0x1FF;
            rc = ber_begin_constructed_005103A0(ctx, type, item);
            if (rc != 0) {
                return asn1_path_append_index(rc, item, st, -1, err_name);
            }
            do {
                rc = asn1_encode_item(ctx, item + 1, input_len, &st);
                count++;
                if (rc != 0) {
                    return asn1_path_append_index(rc, item, st, count, err_name);
                }
                d = ctx->depth;
                rc = item->cb(ctx, type, 0, input_len[item->tag]);
                if (rc != 0) {
                    st = ctx->unk_18;
                    path_drop_first_component(&st);
                    return asn1_path_append_index(rc, item, st, count, err_name);
                }
            } while (!(d < ctx->depth) || ctx->frames[ctx->depth - 1]->unk_08 != 0x103);
            ctx->frames[ctx->depth - 1]->unk_00 = (flags == 0x431 || (flags & 0x3020) == 0x3020) ? (s32)(ber_constructed_marker + 1) : 0;
            break;
        }
        if (flags - 0x30 < 2 || (flags & 0x1000)) {
            rc = ber_begin_constructed_005103A0(ctx, flags & 0x1FF, item);
            if (rc != 0) {
                return asn1_path_append_index(rc, item, st, -1, err_name);
            }
            for (i = 1; item[i].flags != 0x103; i += skip) {
                rc = asn1_encode_item(ctx, &item[i], input_len, &st);
                if (rc != 0) {
                    return asn1_path_append_index(rc, item, st, -1, err_name);
                }
                ber_skip_element_tokens_005103A0(&skip, &item[i]);
            }
            rc = typed_entry_list_append_005103A0(ctx, 0x103, 0, (flags == 0x31 || (flags & 0x3020) == 0x3020) ? ber_constructed_marker + 1 : 0, 0);
            if (rc != 0) {
                return asn1_path_append_index(rc, item, st, -1, err_name);
            }
            break;
        }
    } while (0);
done:
    if (depth == 0) {
        if (ctx->depth != 0 && ctx->frames[ctx->depth - 1]->unk_08 == 0x103) {
            rc = ber_end_indefinite(ctx);
            if (rc != 0) {
                return asn1_path_append_index(rc, item, st, -1, err_name);
            }
        }
        rc = ber_flush_pending(ctx);
        if (rc != 0) {
            return asn1_path_append_index(rc, item, st, -1, err_name);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_005103A0 */

/* localdecomp:start func_L39_005108A0 */
extern void mem_copy_checked(void *, void *, s32);

/*
 * Writes (or only measures, when out is 0) a BER header: the tag byte, any extra tag bytes, and
 * the length in the short or the 0x81 to 0x84 long form, then the data bytes when given.
 * Parameters: out the buffer or 0, outLen receives the total size, cap the buffer size, tag the
 * tag byte, tagBytes extra tag bytes, data the content or 0, len its length. Returns 0 or 0x802
 * when the buffer is too small.
 */
s32 ber_write_header(s8 *out, s32 *outLen, u32 cap, s32 tag, u8 *tagBytes, void *data, u32 len) {
    s32 n;
    s32 l;
    s32 hi;

    hi = tag & 0x1F;
    n = 0;
    if (hi == 0x1F) {
        while (tagBytes[n] & 0x80) {
            n++;
        }
        n++;
    }
    if (len < 0x80) {
        l = 1;
    } else if (len < 0x100) {
        l = 2;
    } else if (len <= 0xFFFF) {
        l = 3;
    } else if (len <= 0xFFFFFF) {
        l = 4;
    } else {
        l = 5;
    }
    *outLen = n + l + 1;
    if (data != 0) {
        *outLen += len;
    }
    if (out == 0) {
        return 0;
    }
    if (cap < *outLen) {
        return 0x802;
    }
    *out++ = tag;
    if (hi == 0x1F) {
        mem_copy_checked(out, tagBytes, n);
        out += n;
    }
    if (len < 0x80) {
        *out++ = len;
    } else if (len < 0x100) {
        *out++ = 0x81;
        *out++ = len;
    } else if (len <= 0xFFFF) {
        *out++ = 0x82;
        *out++ = len >> 8;
        *out++ = len;
    } else if (len <= 0xFFFFFF) {
        *out++ = 0x83;
        *out++ = len >> 16;
        *out++ = len >> 8;
        *out++ = len;
    } else {
        *out++ = 0x84;
        *out++ = len >> 24;
        *out++ = len >> 16;
        *out++ = len >> 8;
        *out++ = len;
    }
    if (data != 0) {
        mem_copy_checked(out, data, len);
    }
    return 0;
}
/* localdecomp:end func_L39_005108A0 */

/* localdecomp:start func_L39_00510A78 */
typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 pad[4];
} S_00510A78_Ent;
typedef struct S_00510A78_Obj S_00510A78_Obj;
typedef struct {
    s32 (*fn0)(S_00510A78_Obj *, s8 *, s32);
} S_00510A78_Vt;
struct S_00510A78_Obj {
    S_00510A78_Vt *vt;
    s32 pad[6];
    S_00510A78_Obj *unk_1C;
};
typedef struct {
    /* 0x00 */ u32 n;
    /* 0x04 */ s32 pad[3];
} S_00510A78_Res;

extern void ber_skip_element_tokens(S_00510A78_Res *, S_00510A78_Ent *);
extern void typed_entry_list_append(S_00510A78_Obj *, s32, s32, u8 *, s32);
/*
 * Starts a constructed value in the output: when the group contains an item flagged 0x4000 it
 * writes the tag and the indefinite length marker (0x80) straight to the sink, otherwise it adds a
 * normal entry with the encoded length to be filled in later. Parameters: arg0 the writer, arg1
 * the tag, arg2 the template item.
 */
void ber_begin_constructed(S_00510A78_Obj *writer, s32 tag, S_00510A78_Ent *item) {
    s8 buf[2];
    S_00510A78_Res res;
    u32 i;

    ber_skip_element_tokens(&res, item);
    for (i = 0; i < res.n; i++) {
        if (item[i].flags & 0x4000) {
            break;
        }
    }
    if (i < res.n) {
        buf[0] = tag;
        buf[1] = 0x80;
        writer->unk_1C->vt->fn0(writer->unk_1C, buf, 2);
    } else {
        typed_entry_list_append(writer, tag, 0, ber_constructed_marker, 0);
    }
}
/* localdecomp:end func_L39_00510A78 */
