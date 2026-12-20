/* Near miss of func_0015ED18 (src/mp_core/15ED18.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 1 diff (tools/check.py --target mp_core).
   What differs: `beq` at 0015EEC0 (node->value == 0xFFFF, before the third cipher), ours
   `beql`, the same word as in func_0015EFC0: both execute the delay slot's hash load when
   the branch is taken; on fall-through the original executes it too (the func_0015DC28 call
   overwrites $v0), where this C's branch-likely form skips it.
   It is func_0015EFC0 for a node id and an address it looks up itself: address 0xFFFE means
   0xFFFF, which skips the entry lookup unless the node's value differs; with no entry for
   another address it returns 0. The empty first branch keeps that 0 in `header`, as the
   original returns it: an early `return header` lets GCC return a constant (5 words). */
#include "structs/mp_dme_item.h"

typedef struct { u32 words[16]; } DmeBlock64;

extern DmeNode *func_00151F58(s32);
extern DmeEntry *func_0015DD88(DmeNode *, u32);
extern s32 func_00151E00(const u32 *);
extern s32 func_0015DC28(const u8 *);
extern void func_0015DE28(const void *, u32, void *, u32);
extern void func_0015CEE8(void *, const u8 *, u32);
extern void func_0015CFD0(void *, u8 *, u32);
extern void func_0015D200(const void *, const void *, void *, u32);

/* Encrypt data for the node id and address and return its header (0: no cipher fits). */
u32 func_0015ED18(s32 id, u32 address, u8 *data, u32 size) {
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    DmeNode *node;
    DmeEntry *entry = 0;
    u32 header = 0;
    extern void func_0015F708(DmeBlock64 *, DmeBlock64 *);

    node = func_00151F58(id);
    hash = 0;
    if (size != 0 && data != 0) {
        func_0015DE28(data, size, &hash, 4);
        hash &= 0x1FFFFFFF;
    } else {
        size = 0;
    }
    if (node == 0) {
        return 0;
    }
    if (address == 0xFFFE) {
        address = 0xFFFF;
    }
    if (address != 0xFFFF || node->value != 0xFFFF) {
        entry = func_0015DD88(node, address);
    }
    if (entry == 0 && address != 0xFFFF) {
    } else if (entry != 0 && func_0015DC28(entry->control) == 0) {
        header = (hash & 0x1FFFFFFF) | 0x60000000;
        if (size != 0) {
            func_0015CEE8(entry->primary, entry->control, header);
            func_0015CFD0(entry->primary, data, size);
        }
    } else if (func_0015DC28(node->config) == 0
               && (address == 0xFFFF || node->value != 0xFFFF || entry == 0
                   || func_00151E00(entry->data) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0x20000000;
        if (size != 0) {
            func_0015CEE8(node->primary, node->config, header);
            func_0015CFD0(node->primary, data, size);
        }
    } else if (entry != 0 && func_00151E00(entry->data) == 0
               && (node->value == 0xFFFF || func_0015DC28(entry->control) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0xE0000000;
        if (size != 0) {
            func_0015D200(entry->data, data, data, size);
        }
    } else if (address != 0xFFFF && func_00151E00(node->first) == 0 && node->value != 0xFFFF
               && (node->id == -1 || !(node->id & 0x80000000))) {
        func_0015F708(&key, &unused);
        if (func_00151E00(key.words) == 0) {
            header = (hash & 0x1FFFFFFF) | 0x80000000;
            if (size != 0) {
                func_0015D200(&key, data, data, size);
            }
        }
    }
    return header;
}
