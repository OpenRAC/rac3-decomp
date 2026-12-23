#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005089B0 */
typedef struct AlgItemData {
    u8 pad0[0x10];
    void **data;
} AlgItemData;

typedef struct AlgItem {
    void *type;
    void *k1;
    s32 pad8;
    s32 k3;
    AlgItemData *sub;
} AlgItem;

extern u8 alg_software_object_type[];
extern u8 alg_matched_item_entry_id[];
extern s32 entry_list_append(void *, void *, void *);

/* alg_register_matching_item: Finds the first item of a null-terminated list with the given type, key and number, then looks at the table of the closing item (type `alg_software_object_type`); when the table has a value at that position it adds the item's entry to the context under `alg_matched_item_entry_id`. Returns 0 when there is no match or no value, else the result of the add.
 * Parameters: ctx the context, k1 the type, k2 the key, k3 the number, list the items. */
s32 alg_register_matching_item(void *ctx, void *want_type, void *want_key, s32 want_number, AlgItem **items) {
    s32 match_index = -1;
    s32 i;

    for (i = 0;; i++) {
        if (items[i] == 0) {
            return 0;
        }
        if (match_index == -1 && items[i]->type == want_type && items[i]->k1 == want_key && items[i]->k3 == want_number) {
            match_index = i;
        }
        if (items[i]->type == alg_software_object_type) {
            break;
        }
    }
    if (match_index == -1) {
        return 0;
    }
    if (items[i]->sub->data[match_index] == 0) {
        return 0;
    }
    return entry_list_append(ctx, alg_matched_item_entry_id, (u8 *)items[match_index]->sub->data + 0x14);
}
/* localdecomp:end func_L39_005089B0 */

/* localdecomp:start func_L39_00508A98 */
/* bit_length_of_bytes: Number of significant bits of a big-endian byte string: skips leading zero bytes, then counts the bits of the first non-zero byte plus 8 for each byte after it.
 * Parameters: buf the bytes, len their count. Returns the bit count (0 for all zeros). */
u32 bit_length_of_bytes(u8 *bytes, u32 len) {
    u32 top_bits;
    u32 mask;
    u32 byte;
    u32 idx;
    u32 result;

    for (idx = 0; idx < len && bytes[idx] == 0; idx++) {
    }
    result = 0;
    if (idx != len) {
        byte = bytes[idx++];
        mask = 0x80;
        for (top_bits = 8; (byte & mask) == 0; top_bits--) {
            mask >>= 1;
        }
        result = (len - idx) * 8 + top_bits;
    }
    return result;
}
/* localdecomp:end func_L39_00508A98 */
