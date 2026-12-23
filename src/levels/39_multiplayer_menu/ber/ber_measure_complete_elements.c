#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050D3D8 */
typedef struct BerElementContent {
    u8 *data;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} BerElementContent;

extern s32 ber_read_header(s32 *, s32 *, s32 *, void *, u8 *, s32);
extern s32 mem_compare_checked(void *, u8 *, u32);

/* ber_measure_complete_elements: Walks the BER elements of a block and reports how many bytes of it hold whole elements that fit in max bytes, comparing each element against dst with `mem_compare_checked`.
 * Parameters: outlen receives the byte count, dst the comparison data, max its size, data the block, size the block length. Returns 0 or the parse error. */
s32 ber_measure_complete_elements(u32 *outlen, void *dst, u32 max_len, u8 *data, u32 size) {
    BerElementContent buf;
    s32 len;
    s32 tag;
    s32 hdr;
    u32 off;
    s32 ret;

    for (off = 0; off < size; off += len) {
        ret = ber_read_header(&len, &tag, &hdr, &buf, data + off, size - off);
        if (ret != 0) return ret;
        ret = mem_compare_checked(dst, data + off, (u32)len > max_len ? max_len : len);
        if (ret < 0 || (ret == 0 && (u32)len > max_len)) {
            *outlen = off;
            return 0;
        }
    }
    *outlen = size;
    return 0;
}
/* localdecomp:end func_L39_0050D3D8 */

/* localdecomp:start func_L39_0050D4C0 */
typedef struct BerIndefiniteContent {
    u8 *data;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} BerIndefiniteContent;

extern s32 ber_read_header(s32 *, s32 *, s32 *, void *, u8 *, s32);
s32 ber_indefinite_length_scan(s32 *len, u8 *data, s32 max);

/* ber_indefinite_length_scan: Measures an element of indefinite length: after its header it recurses over the contained elements until the two zero bytes of the end marker, and returns the total length including the header and the marker.
 * Parameters: len receives the length, data the element, max the bytes available. Returns 0 or the parse error. */
s32 ber_indefinite_length_scan(s32 *len, u8 *data, s32 max_len) {
    BerIndefiniteContent buf;
    s32 tag;
    s32 hdr;
    s32 sub;
    s32 off;
    s32 h;
    s32 ret;

    ret = ber_read_header(len, &tag, &hdr, &buf, data, max_len);
    if (ret != 0) return ret;
    if (*len != 0) return ret;
    off = 0;
    h = hdr + 4;
    while (buf.data[off] != 0 || buf.data[off + 1] != 0) {
        ret = ber_indefinite_length_scan(&sub, buf.data + off, max_len - (off + h));
        if (ret != 0) return ret;
        off += sub;
    }
    *len = off + h;
    return 0;
}
/* localdecomp:end func_L39_0050D4C0 */
