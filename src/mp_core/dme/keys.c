#include "common.h"
#include "structs/mp_dme_transport.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_get_key(s32 index, u8 *key);
/* --- end of declarations from other files --- */

extern KeyStore *dme_key_store;
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start dme_store_key */
/* dme_store_key: Copy key into the slot selected by index or clear it for null. Index -1
 * selects peer, 0x80000000 primary and other values secondary. */
void dme_store_key(s32 index, const void *key) {
    if (index == -1) {
        if (key) {
            func_0011D380(dme_key_store->peer, key, sizeof(dme_key_store->peer));
        } else {
            func_0011D534(dme_key_store->peer, 0, sizeof(dme_key_store->peer));
        }
    } else if (index == (s32)0x80000000) {
        if (key) {
            func_0011D380(dme_key_store->primary, key, sizeof(dme_key_store->primary));
        } else {
            func_0011D534(dme_key_store->primary, 0, sizeof(dme_key_store->primary));
        }
    } else {
        if (key) {
            func_0011D380(dme_key_store->secondary, key, sizeof(dme_key_store->secondary));
        } else {
            func_0011D534(dme_key_store->secondary, 0, sizeof(dme_key_store->secondary));
        }
    }
}
/* localdecomp:end dme_store_key */

/* localdecomp:start dme_key_empty */
/* dme_key_empty: Return 1 if key is null or all 16 words are zero and 0 otherwise. */
s32 dme_key_empty(const u32 *key) {
    u32 i;

    if (key) {
        for (i = 0; i < 16; i++) {
            if (*key++) {
                return 0;
            }
        }
    }
    return 1;
}
/* localdecomp:end dme_key_empty */

extern KeyStore *dme_key_store;
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_key_empty(const u32 *);

/* localdecomp:start dme_get_key */
/* dme_get_key: Copy the 64-byte key selected by index if key is supplied. Return zero on
 * success or -3 for an empty slot, clearing the output. */
s32 dme_get_key(s32 index, u8 *key) {
    s32 status = 0;

    if (index == (s32)0x80000000) {
        if (dme_key_empty(dme_key_store->primary)) {
            status = -3;
        }
        if (key) {
            func_0011D380(key, dme_key_store->primary, 64);
        }
    } else if (index == -1) {
        if (dme_key_empty(dme_key_store->peer)) {
            status = -3;
        }
        if (key) {
            func_0011D380(key, dme_key_store->peer, 64);
        }
    } else {
        if (dme_key_empty(dme_key_store->secondary)) {
            status = -3;
        }
        if (key) {
            func_0011D380(key, dme_key_store->secondary, 64);
        }
    }
    if (key && status) {
        func_0011D534(key, 0, 64);
    }
    return status;
}
/* localdecomp:end dme_get_key */

extern KeyStore *dme_key_store;

/* localdecomp:start dme_find_key_node */
/* dme_find_key_node: Walk the circular registry once. Return the node whose ID matches index or
 * null. */
DmeNode *dme_find_key_node(s32 index) {
    DmeNode *node = dme_key_store->head;

    if (node && node->id != index) {
        DmeNode *first = node;

        do {
            node = node->next;
            if (node == first) {
                node = 0;
            }
        } while (node && node->id != index);
    }
    return node;
}
/* localdecomp:end dme_find_key_node */
TEXT_FILL(1);
