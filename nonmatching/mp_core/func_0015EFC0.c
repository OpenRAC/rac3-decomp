/* Near miss of func_0015EFC0 (src/mp_core/15ED18.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 1 diff (tools/check.py --target mp_core).
   What differs: `beq` at 0015F118 (node->value == 0xFFFF, before the third cipher), ours `beql`.
   Both execute the delay slot's hash load when the branch is taken; on fall-through the
   original executes it too (the func_0015DC28 call overwrites $v0), where this C's
   branch-likely form skips it. Other forms of that test, the return type, early returns and
   the order of the locals give the same word or more (71 to 143).
   It is the sending side of func_0015F218 / func_0015F478 (same file): it picks the cipher
   (the entry's RC4 key 0x60000000, the node's 0x20000000, the entry's RSA key 0xE0000000 or
   the derived key 0x80000000), encrypts data in place and returns the header, the cipher in
   the top three bits and the low 29 bits of the data's hash; 0 when no cipher fits. The
   `node->id & 0x80000000` test keeps GCC from folding `id == -1 || id >= 0` into one
   compare, which the original does not do. */
#include "structs/mp_dme_item.h"

typedef struct { u32 words[16]; } DmeBlock64;

extern s32 func_00151E00(const u32 *);
extern s32 func_0015DC28(const u8 *);
extern void func_0015DE28(const void *, u32, void *, u32);
extern void func_0015CEE8(void *, const u8 *, u32);
extern void func_0015CFD0(void *, u8 *, u32);
extern void func_0015D200(const void *, const void *, void *, u32);

/* Encrypt data for node (and entry, when given) and return its header. */
u32 func_0015EFC0(DmeNode *node, DmeEntry *entry, u8 *data, u32 size) {
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    u32 header = 0;
    extern void func_0015F708(DmeBlock64 *, DmeBlock64 *);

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
    if (entry != 0 && func_0015DC28(entry->control) == 0) {
        header = (hash & 0x1FFFFFFF) | 0x60000000;
        if (size != 0) {
            func_0015CEE8(entry->primary, entry->control, header);
            func_0015CFD0(entry->primary, data, size);
        }
    } else if (func_0015DC28(node->config) == 0
               && (node->value != 0xFFFF || entry == 0 || func_00151E00(entry->data) != 0)) {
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
    } else if (entry->address != 0xFFFF && func_00151E00(node->first) == 0 && node->value != 0xFFFF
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
