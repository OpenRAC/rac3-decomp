/* Near miss of func_0015F478 (src/mp_core/15ED18.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 9 diff (tools/check.py --target mp_core).
   What differs: retail stores hash = 0 after the `node == 0` test, below `sd $ra`, where this C
   puts it in that branch's delay slot (which also moves the switch tree by one word), and
   retail sets func_0015DE28's size argument (4) before the buffer address, the other order
   here. Setting hash before the test, in its declaration, or setting status after it is worse
   (21, 21, 49). It is func_0015F218 (matched, same file) for a node and entry the caller has
   already looked up; the RSA re-hash only happens for cipher 0xE0000000. The declarations
   below are the ones 15ED18.c already has. */
#include "structs/mp_dme_item.h"

typedef struct { u32 words[16]; } DmeBlock64;

extern s32 func_0015DC28(const u8 *);
extern void func_0015DE28(const void *, u32, void *, u32);
extern void func_0015CEE8(void *, const u8 *, u32);
extern void func_0015F690(u32 *, const u32 *);
extern u32 func_0015D278(const void *, const void *, const u8 *, u8 *, u32);
extern void func_0015D078(void *, u8 *, u32);

/* Decrypt like func_0015F218 for a node and entry the caller has already looked up. */
s32 func_0015F478(DmeNode *node, DmeEntry *entry, u32 header, u8 *data, u32 size) {
    DmeBlock64 first;
    DmeBlock64 second;
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    u32 cipher;
    s32 status = 0;
    extern void func_0015F708(DmeBlock64 *, DmeBlock64 *);

    if (!node) {
        return -1;
    }
    hash = 0;
    switch (header & 0xE0000000) {
    case 0xE0000000:
        func_0015D278(node->first, node->second, data, data, size);
        break;
    case 0x80000000:
        func_0015F708(&first, &second);
        func_0015D278(&first, &second, data, data, size);
        break;
    case 0x60000000:
        if (!entry || func_0015DC28(entry->control)) {
            status = -1;
            break;
        }
        func_0015CEE8(entry->secondary, entry->control, header);
        func_0015D078(entry->secondary, data, size);
        break;
    case 0x20000000:
        if (func_0015DC28(node->config)) {
            status = -1;
            break;
        }
        func_0015CEE8(node->secondary, node->config, header);
        func_0015D078(node->secondary, data, size);
        break;
    case 0x40000000:
        status = -1;
        break;
    case 0:
        break;
    default:
        status = -1;
        break;
    }
    if (size && !status) {
        cipher = header & 0xE0000000;
        func_0015DE28(data, size, &hash, 4);
        hash = (hash & 0x1FFFFFFF) | cipher;
        if (header != hash && cipher == 0xE0000000) {
            func_0015F690((u32 *)data, node->first);
            func_0015DE28(data, size, &hash, 4);
            hash = (hash & 0x1FFFFFFF) | cipher;
        }
        if (header != hash) {
            status = -2;
        }
    }
    return status;
}
