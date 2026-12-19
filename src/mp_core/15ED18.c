#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0015ED18);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0015EFC0);
/* localdecomp:start func_0015F218 */
typedef struct { u32 words[16]; } DmeBlock64;

extern DmeNode *func_00151F58(s32);
extern DmeEntry *func_0015DD88(DmeNode *, u32);
extern s32 func_0015DC28(const u8 *);
extern void func_0015DE28(const void *, u32, void *, u32);
extern void func_0015CEE8(void *, const u8 *, u32);
extern void func_0015F690(u32 *, const u32 *);
extern u32 func_0015D278(const void *, const void *, const u8 *, u8 *, u32);
extern void func_0015D078(void *, u8 *, u32);

/* Decrypt data that arrived from address with the cipher its header names, then check the
   hash in the header: 0 when it matches, -1 for an unusable cipher, -2 for a wrong hash. */
s32 func_0015F218(s32 id, u32 address, u32 header, u8 *data, u32 size) {
    DmeBlock64 first;
    DmeBlock64 second;
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    DmeNode *node;
    DmeEntry *entry;
    u32 cipher;
    s32 status = 0;
    extern void func_0015F708(DmeBlock64 *, DmeBlock64 *);

    node = func_00151F58(id);
    hash = 0;
    if (!node) {
        return -1;
    }
    switch (header & 0xE0000000) {
    case 0xE0000000:
        func_0015D278(node->first, node->second, data, data, size);
        break;
    case 0x80000000:
        func_0015F708(&first, &second);
        func_0015D278(&first, &second, data, data, size);
        break;
    case 0x60000000:
        entry = func_0015DD88(node, address);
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
        func_0015DE28(data, size, &hash, 4);
        hash = (hash & 0x1FFFFFFF) | (header & 0xE0000000);
        if (header != hash) {
            cipher = header & 0xE0000000;
            if (cipher == 0xE0000000 || cipher == 0x80000000) {
                if (cipher == 0x80000000) {
                    func_0015F708(&key, &unused);
                    func_0015F690((u32 *)data, key.words);
                } else {
                    func_0015F690((u32 *)data, node->first);
                }
                func_0015DE28(data, size, &hash, 4);
                hash = (hash & 0x1FFFFFFF) | (header & 0xE0000000);
            }
        }
        if (header != hash) {
            status = -2;
        }
    }
    return status;
}
/* localdecomp:end func_0015F218 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0015F478);
