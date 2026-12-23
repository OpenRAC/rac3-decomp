#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050CEE0 */
typedef struct BerToken {
    u8 *unk0;
    u32 len;
    u32 flags;
    s32 unkC;
} BerToken;

extern u8 ber_constructed_marker[];
extern s32 ber_write_header(u8 *, u32 *, s32, u32, s32, s32, u32);
s32 ber_tokens_encoded_length(u32 *len, s32 *count, BerToken **nodes);

/* ber_tokens_encoded_length: Computes the DER length of a group of BER tokens: recursively for a constructed group (terminated by flag 0x103), or the sum of the piece lengths for a primitive one, plus the header size from `ber_write_header`. Lengths that wrap give 0x802.
 * Parameters: len receives the total length, count the number of tokens used, nodes the token pointer array. Returns 0 or 0x802. */
s32 ber_tokens_encoded_length(u32 *len, s32 *count, BerToken **nodes) {
    u32 sublen;
    s32 subcount;
    s32 i;
    s32 r;

    *len = 0;
    if (nodes[0]->unk0 == ber_constructed_marker) {
        i = 1;
        while (nodes[i]->flags != 0x103) {
            r = ber_tokens_encoded_length(&sublen, &subcount, &nodes[i]);
            if (r != 0) {
                return r;
            }
            *len += sublen;
            if (*len < sublen) {
                return 0x802;
            }
            i += subcount;
        }
        *count = i + 1;
    } else {
        i = 0;
        while (nodes[i]->flags & 0x800) {
            *len += nodes[i]->len;
            if (*len < nodes[i]->len) {
                return 0x802;
            }
            i++;
        }
        *len += nodes[i]->len;
        if (*len < nodes[i]->len) {
            return 0x802;
        }
        *count = i + 1;
        if ((nodes[i]->flags & 0x1FF) == 0x100) {
            return 0;
        }
    }
    ber_write_header(0, &sublen, 0, nodes[0]->flags, nodes[0]->unkC, 0, *len);
    *len += sublen;
    if (*len < sublen) {
        return 0x802;
    }
    return 0;
}
/* localdecomp:end func_L39_0050CEE0 */

/* localdecomp:start func_L39_0050D0C0 */
typedef struct S_0050D0C0 {
    u8 *unk0;
    u32 len;
    u32 flags;
    s32 unkC;
} S_0050D0C0;

extern u8 ber_constructed_marker[];
extern void mem_copy_checked(u8 *, u8 *, u32);
extern s32 mem_move_checked(void *, void *, s32);
extern s32 ber_measure_complete_elements(u32 *, void *, u32, u8 *, u32);
extern s32 ber_write_header(u8 *, u32 *, s32, u32, s32, s32, u32);
void ber_tokens_encode_backwards(u8 *buf, u32 *len, s32 size, s32 *count, S_0050D0C0 **nodes, s32 idx);

/* ber_tokens_encode_backwards: Writes the encoding of a group of BER tokens into the end of a buffer, working from the last token back: contents are copied to buf + size minus the length so far, and the headers are written with `ber_write_header`. Nested groups recurse, and a group marked as a set is re-sorted with `ber_measure_complete_elements` (its pieces are moved when that reports a shift).
 * Parameters: buf and size the output buffer, len receives the bytes written, count the tokens used, nodes the token array, idx the index of the last token. */
void ber_tokens_encode_backwards(u8 *buf, u32 *len, s32 size, s32 *count, S_0050D0C0 **nodes, s32 idx) {
    u32 sublen;
    s32 subcount;
    u32 extra;
    s32 i;

    *len = 0;
    extra = 0;
    if (nodes[idx]->flags == 0x103) {
        i = idx - 1;
        while (nodes[i]->unk0 != ber_constructed_marker) {
            ber_tokens_encode_backwards(buf, &sublen, size - *len, &subcount, nodes, i);
            if (nodes[idx]->unk0 == &ber_constructed_marker[1]) {
                ber_measure_complete_elements(&extra, (buf + size) - (*len + sublen), sublen, (buf + size) - *len, *len);
                if (extra != 0) {
                    mem_move_checked((buf + size) - (*len + sublen), (buf + size) - *len, extra);
                    ber_tokens_encode_backwards((buf + size) - (*len + sublen) + extra, &sublen, sublen, &subcount, nodes, i);
                }
            }
            *len += sublen;
            i -= subcount;
        }
        *count = idx - i + 1;
    } else {
        i = idx;
        mem_copy_checked((buf + size) - nodes[idx]->len, nodes[idx]->unk0, nodes[idx]->len);
        *len += nodes[idx]->len;
        while (i != 0 && (nodes[i - 1]->flags & 0x800)) {
            i--;
            mem_copy_checked((buf + size) - (*len + nodes[i]->len), nodes[i]->unk0, nodes[i]->len);
            *len += nodes[i]->len;
        }
        *count = idx - i + 1;
        if ((nodes[i]->flags & 0x1FF) == 0x100) {
            return;
        }
    }
    ber_write_header(0, &sublen, 0, nodes[i]->flags, nodes[i]->unkC, 0, *len);
    ber_write_header((buf + size) - (*len + sublen), &sublen, sublen, nodes[i]->flags, nodes[i]->unkC, 0, *len);
    *len += sublen;
}
/* localdecomp:end func_L39_0050D0C0 */
