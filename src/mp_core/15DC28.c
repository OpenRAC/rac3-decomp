#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0015DC28 */
s32 func_0015DC28(const u8 *key) {
    u32 i;

    if (key) {
        for (i = 0; i < 64; i++) {
            if (key[i]) {
                return 0;
            }
        }
    }
    return 1;
}
/* localdecomp:end func_0015DC28 */

extern s32 func_001520D8(void *, unsigned long);
extern s32 func_001521C0(void *);

/* localdecomp:start func_0015DC68 */
DmeEntry *func_0015DC68(void) {
    DmeEntry *node = 0;

    func_001520D8(&node, sizeof(DmeEntry));
    if (node != 0) {
        node->prev = 0;
        node->next = 0;
        node->data = 0;
        node->primary = 0;
        node->secondary = 0;
        node->control = 0;
        node->address = 0;
    }
    return node;
}
/* localdecomp:end func_0015DC68 */

/* localdecomp:start func_0015DCD0 */
void func_0015DCD0(DmeEntry *resource) {
    if (resource == 0) {
        return;
    }
    if (resource->data) {
        func_001521C0(&resource->data);
    }
    if (resource->control) {
        func_001521C0(&resource->control);
    }
    if (resource->primary) {
        func_001521C0(&resource->primary);
    }
    if (resource->secondary) {
        func_001521C0(&resource->secondary);
    }
    func_001521C0(&resource);
}
/* localdecomp:end func_0015DCD0 */

/* localdecomp:start func_0015DD50 */
void func_0015DD50(DmeNode *list, DmeEntry *entry) {
    DmeEntry *tail;

    if (!list) {
        return;
    }
    entry->next = 0;
    if (list->head) {
        tail = list->tail;
        entry->prev = tail;
        tail->next = entry;
    } else {
        list->head = entry;
        entry->prev = 0;
    }
    list->tail = entry;
}
/* localdecomp:end func_0015DD50 */

/* localdecomp:start func_0015DD88 */
DmeEntry *func_0015DD88(DmeNode *list, u32 address) {
    DmeEntry *entry = 0;

    address &= 0x1FFFFFFF;
    if (list) {
        entry = list->head;
    }
    while (entry && entry->address != address) {
        entry = entry->next;
    }
    return entry;
}
/* localdecomp:end func_0015DD88 */

/* localdecomp:start func_0015DDC0 */
void func_0015DDC0(DmeNode *list, DmeEntry *entry) {
    if (list && entry) {
        if (entry->next) {
            entry->next->prev = entry->prev;
        } else {
            list->tail = entry->prev;
        }
        if (entry->prev) {
            entry->prev->next = entry->next;
        } else {
            list->head = entry->next;
        }
    }
}
/* localdecomp:end func_0015DDC0 */

extern u8 D_001BBB18[];

LINKER_REMNANT("asm/mp_core/remnants", func_0015DE10);

/* localdecomp:start func_0015DE18 */
u8 * func_0015DE18(void) {
    return D_001BBB18;
}
/* localdecomp:end func_0015DE18 */

extern void func_0015D310(DigestState *);
extern void func_0015D3D8(DigestState *, const void *, u32);
extern void func_0015D570(DigestState *, void *, u32);

/* localdecomp:start func_0015DE28 */
void func_0015DE28(const void *input, u32 inputSize, void *output, u32 outputSize) {
    DigestState context;

    func_0015D310(&context);
    func_0015D3D8(&context, input, inputSize);
    func_0015D570(&context, output, outputSize);
}
/* localdecomp:end func_0015DE28 */

/* localdecomp:start func_0015DE98 */
void func_0015DE98(const void *prefix, u32 prefixSize, const void *data, u32 dataSize, void *output, u32 outputSize) {
    DigestState ctx;

    func_0015D310(&ctx);
    if (prefix && prefixSize) {
        func_0015D3D8(&ctx, prefix, prefixSize);
    }
    func_0015D3D8(&ctx, data, dataSize);
    func_0015D570(&ctx, output, outputSize);
}
/* localdecomp:end func_0015DE98 */

extern KeyStore *D_001A1DDC;
extern DmeNode *func_00151F58(s32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0015E218(s32, const void *);
extern s32 func_0015E0A0(s32, u32, const void *);

/* localdecomp:start func_0015DF38 */
s32 func_0015DF38(s32 id, s32 value, void *context) {
    DmeNode *entry;
    u32 *negative;

    entry = func_00151F58(id);
    if (entry != 0) {
        return 0;
    }

    func_001520D8(&entry, sizeof(DmeNode));
    func_0011D534(entry, 0, sizeof(DmeNode));
    if (entry == 0) {
        return -1;
    }

    entry->id = id;
    entry->value = value;
    entry->state = 0;
    if (D_001A1DDC->head != 0) {
        entry->prev = D_001A1DDC->head->prev;
        entry->prev->next = entry;
    } else {
        D_001A1DDC->head = entry;
    }
    D_001A1DDC->head->prev = entry;
    entry->next = D_001A1DDC->head;

    if (id == -1) {
        func_0015E218(-1, D_001A1DDC->peer);
    } else {
        negative = D_001A1DDC->primary;
        if (id < 0) {
            func_0015E218(id, negative);
        }
        else
            func_0015E218(id, D_001A1DDC->secondary);
    }

    if (value != 0xFFFF && id != -1) {
        func_0015E0A0(id, 0xFFFF, context);
    }
    return 0;
}
/* localdecomp:end func_0015DF38 */

/* localdecomp:start func_0015E070 */
void func_0015E070(s32 index, s32 value) {
    DmeNode *entry = func_00151F58(index);

    if (entry) {
        entry->value = value;
    }
}
/* localdecomp:end func_0015E070 */

extern DmeEntry *func_0015DD88(DmeNode *, u32);
extern s32 func_00151E00(const u32 *);
extern DmeEntry *func_0015DC68(void);
extern void func_0015DD50(DmeNode *, DmeEntry *);
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start func_0015E0A0 */
s32 func_0015E0A0(s32 id, u32 key, const void *src) {
    DmeNode *table;
    DmeEntry *entry;

    table = func_00151F58(id);
    if (!table) {
        return -1;
    }

    entry = func_0015DD88(table, key);
    if (func_00151E00(src)) {
        if (entry && entry->data) {
            func_0011D534(entry->data, 0, 0x40);
        }
    } else {
        if (!entry) {
            entry = func_0015DC68();
            entry->address = key;
            func_0015DD50(table, entry);
        }
        if (!entry->data) {
            func_001520D8(&entry->data, 0x40);
        }
        func_0011D380(entry->data, src, 0x40);
    }
    return 0;
}
/* localdecomp:end func_0015E0A0 */

/* localdecomp:start func_0015E188 */
s32 func_0015E188(s32 id, s32 index, void *out) {
    DmeNode *context;
    DmeEntry *entry;

    context = func_00151F58(id);
    if (context != 0) {
        entry = func_0015DD88(context, index);
        if (entry != 0) {
            if (func_00151E00(entry->data) == 0) {
                func_0011D380(out, entry->data, 0x40);
                return 0;
            }
        }
    }
    if (out != 0) {
        func_0011D534(out, 0, 0x40);
    }
    return -1;
}
/* localdecomp:end func_0015E188 */

typedef struct {
    u32 first[16];
    u32 second[16];
} BlockPair;

extern s32 func_0015DC28(const u8 *);
extern void func_0015CE58(void *, const void *);

/* localdecomp:start func_0015E218 */
s32 func_0015E218(s32 id, const void *blocks) {
    const BlockPair *data = blocks;
    DmeNode *entry = func_00151F58(id);

    if (!entry) {
        return -1;
    }

    if (func_00151E00(data->first) || func_00151E00(data->second)) {
        if (entry->first) {
            func_0011D534(entry->first, 0, 0x40);
        }
        if (entry->second) {
            func_0011D534(entry->second, 0, 0x40);
        }
    } else {
        if (!entry->first) {
            func_001520D8(&entry->first, 0x40);
        }
        if (!entry->second) {
            func_001520D8(&entry->second, 0x40);
        }
        func_0011D380(entry->first, data->first, 0x40);
        func_0011D380(entry->second, data->second, 0x40);
    }
    return 0;
}
/* localdecomp:end func_0015E218 */

/* localdecomp:start func_0015E300 */
s32 func_0015E300(s32 id, s32 value, const void *config) {
    DmeNode *state;

    state = func_00151F58(id);
    if (state == 0) {
        return -1;
    }
    if (func_0015DC28(config) != 0) {
        return -1;
    }

    if (state->config == 0) {
        func_001520D8(&state->config, 0x40);
    }
    if (state->primary == 0) {
        func_001520D8(&state->primary, 0x10C);
    }
    if (state->secondary == 0) {
        func_001520D8(&state->secondary, 0x10C);
    }

    state->state = value;
    func_0011D380(state->config, config, 0x40);
    func_0015CE58(state->primary, config);
    func_0015CE58(state->secondary, config);
    return 0;
}
/* localdecomp:end func_0015E300 */

/* localdecomp:start func_0015E3D0 */
typedef struct {
    u8 pad00[0x2C];
    u8 *key;
} Entry_0015E3D0;

s32 func_0015E3D0(s32 first, s32 second, u8 *out) {
    Entry_0015E3D0 *entry = (Entry_0015E3D0 *)func_00151F58(first);

    if (out != 0) {
        if (entry != 0 && func_0015DC28(entry->key) == 0) {
            func_0011D380(out, entry->key, 0x40);
            return 0;
        }
        func_0011D534(out, 0, 0x40);
    }
    return -1;
}
/* localdecomp:end func_0015E3D0 */

/* localdecomp:start func_0015E448 */
s32 func_0015E448(s32 handle, s32 id, const void *source) {
    DmeEntry *entry;
    DmeNode *context;

    context = func_00151F58(handle);
    if (context == 0) {
        return -1;
    }
    if (func_0015DC28(source) != 0) {
        return -1;
    }

    entry = func_0015DD88(context, id);
    if (entry == 0) {
        entry = func_0015DC68();
        entry->address = id;
        func_0015DD50(context, entry);
    }
    if (entry->control == 0) {
        func_001520D8(&entry->control, 0x40);
    }
    if (entry->primary == 0) {
        func_001520D8(&entry->primary, 0x10C);
    }
    if (entry->secondary == 0) {
        func_001520D8(&entry->secondary, 0x10C);
    }

    func_0011D380(entry->control, source, 0x40);
    func_0015CE58(entry->primary, source);
    func_0015CE58(entry->secondary, source);
    return 0;
}
/* localdecomp:end func_0015E448 */

/* localdecomp:start func_0015E550 */
typedef struct {
    u8 pad00[0x18];
    u8 *data;
} Entry_0015E550;

s32 func_0015E550(s32 id, u32 key, u8 *out) {
    DmeNode *table = func_00151F58(id);
    Entry_0015E550 *entry;

    if (table == 0) {
        return -1;
    }
    if (out == 0) {
        return -1;
    }
    entry = (Entry_0015E550 *)func_0015DD88(table, key);
    if (entry == 0 || func_0015DC28(entry->data) != 0) {
        func_0011D534(out, 0, 0x40);
        return -1;
    }
    func_0011D380(out, entry->data, 0x40);
    return 0;
}
/* localdecomp:end func_0015E550 */

/* localdecomp:start func_0015E5E0 */
s32 func_0015E5E0(const u8 *a, const u8 *b, const u8 *value) {
    u8 buffer[64];
    s32 i;

    if (func_0015DC28(value)) {
        return -1;
    }
    if (func_0015E550((s32)a, (u32)b, buffer)) {
        return 1;
    }

    i = 63;
    do {
        if (value[i] > buffer[i]) {
            return 1;
        }
        if (value[i] < buffer[i]) {
            return -1;
        }
    } while (i-- > 0);
    return 0;
}
/* localdecomp:end func_0015E5E0 */

/* localdecomp:start func_0015E688 */
void func_0015E688(s32 id, s32 index) {
    DmeNode *context;
    DmeEntry *buffers;

    context = func_00151F58(id);
    if (!context) {
        return;
    }
    buffers = func_0015DD88(context, index);
    if (!buffers) {
        return;
    }
    if (buffers->control) {
        func_0011D534(buffers->control, 0, 0x40);
    }
    if (buffers->primary) {
        func_0011D534(buffers->primary, 0, 0x10C);
    }
    /* PAL 0015E6EC skips the final clear when the pointer is nonzero. */
    if (!buffers->secondary) {
        func_0011D534(buffers->secondary, 0, 0x10C);
    }
}
/* localdecomp:end func_0015E688 */

/* localdecomp:start func_0015E718 */
extern s32 func_0015E448(s32, s32, const void *);

s32 func_0015E718(s32 srcId, u32 srcAddress, s32 dstId, u32 dstAddress) {
    DmeNode *list;
    DmeEntry *src;
    DmeEntry *dst;

    list = func_00151F58(srcId);
    if (list == 0) {
        return -1;
    }
    src = func_0015DD88(list, srcAddress);
    if (src == 0) {
        return -1;
    }
    list = func_00151F58(dstId);
    if (list == 0) {
        return -1;
    }
    dst = func_0015DD88(list, dstAddress);
    if (dst == 0) {
        dst = func_0015DC68();
        dst->address = dstAddress;
        func_0015DD50(list, dst);
    }
    if (func_00151E00(src->data) == 0) {
        func_0015E0A0(dstId, dstAddress, src->data);
    }
    if (func_0015DC28(src->control) != 0) {
        return 0;
    }
    func_0015E448(dstId, dstAddress, src->control);
    func_0011D380(dst->primary, src->primary, 0x10C);
    func_0011D380(dst->secondary, src->secondary, 0x10C);
    return 0;
}
/* localdecomp:end func_0015E718 */

extern void func_0015DE28(const void *, u32, void *, u32);
extern u32 func_0015D278(const void *, const void *, const u8 *, u8 *, u32);
extern void func_0015D200(const void *, const void *, void *, u32);

/* localdecomp:start func_0015E830 */
s32 func_0015E830(s32 id, s32 index, const void *first, const void *second, void *buffer) {
    DmeNode *context;
    DmeEntry *entry;

    if (!buffer)
        goto failure;
    if (func_00151E00(first)) {
        return -1;
    }
    if (func_00151E00(second))
        goto failure;
    context = func_00151F58(id);
    if (context == 0) {
        return -1;
    }
    entry = func_0015DD88(context, index);
    if (entry == 0) {
        return -1;
    }
    if (func_0015DC28(entry->control)) {
failure:
        return -1;
    }
    func_0015DE28(entry->control, 4, buffer, 64);
    func_0015D278(first, second, buffer, buffer, 64);
    return 0;
}
/* localdecomp:end func_0015E830 */

/* localdecomp:start func_0015E920 */
s32 func_0015E920(s32 handle, s32 index, void *context, const void *source) {
    u32 expected[16];
    u32 actual[16];
    DmeNode *table;
    DmeEntry *entry;
    u32 i;

    if (!source)
        goto failure;
    if (func_00151E00(context)) {
        return -1;
    }
    table = func_00151F58(handle);
    if (!table) {
        return -1;
    }
    entry = func_0015DD88(table, index);
    if (!entry) {
        return -1;
    }
    if (func_0015DC28(entry->control)) {
failure:
        return -1;
    }

    func_0015DE28(entry->control, 4, expected, sizeof(expected));
    func_0015D200(context, source, actual, sizeof(actual));
    for (i = 0; i < 16; ++i) {
        if (expected[i] != actual[i])
            goto failure;
    }
    return 0;
}
/* localdecomp:end func_0015E920 */

extern void func_0015DDC0(DmeNode *, DmeEntry *);
extern void func_0015DCD0(DmeEntry *);

/* localdecomp:start func_0015EA18 */
void func_0015EA18(s32 context, s32 key) {
    DmeNode *container;
    DmeEntry *entry;

    container = func_00151F58(context);
    entry = func_0015DD88(container, key);
    if (entry != 0) {
        func_0015DDC0(container, entry);
        func_0015DCD0(entry);
    }
}
/* localdecomp:end func_0015EA18 */

/* localdecomp:start func_0015EA88 */
void func_0015EA88(s32 id) {
    DmeNode *entry;
    DmeEntry *child;

    entry = func_00151F58(id);
    if (!entry) {
        return;
    }

    child = entry->tail;
    while (child) {
        func_0015DDC0(entry, child);
        func_0015DCD0(child);
        child = entry->tail;
    }

    if (entry->second) {
        func_001521C0(&entry->second);
    }
    if (entry->first) {
        func_001521C0(&entry->first);
    }
    if (entry->config) {
        func_001521C0(&entry->config);
    }
    if (entry->primary) {
        func_001521C0(&entry->primary);
    }
    if (entry->secondary) {
        func_001521C0(&entry->secondary);
    }

    if (D_001A1DDC->head == entry)
        D_001A1DDC->head = entry->next;
    entry->next->prev = entry->prev;
    entry->prev->next = entry->next;
    if (D_001A1DDC->head == entry)
        D_001A1DDC->head = 0;
    func_001521C0(&entry);
}
/* localdecomp:end func_0015EA88 */

/* localdecomp:start func_0015EBB8 */
extern void func_0015EA88(s32);

void func_0015EBB8(s32 key) {
    DmeNode *node = D_001A1DDC->head;

    while (node != 0) {
        s32 id = node->id;
        if ((key == -1 && id == key) ||
            (key == (s32)0x80000000 && id == (id & 0x7FFFFFFF) + key) ||
            (key == 0 && id == (id & 0x7FFFFFFF))) {
            func_0015EA88(id);
            node = D_001A1DDC->head;
        } else {
            node = node->next;
            if (node == D_001A1DDC->head) {
                node = 0;
            }
        }
    }
}
/* localdecomp:end func_0015EBB8 */

extern u8 D_001A2A48;
extern void func_00152820(u32 seed);

/* localdecomp:start func_0015EC80 */
void func_0015EC80(void) {
    if (!D_001A2A48) {
        D_001A2A48 = 1;
        func_00152820(0x35D2325);
    }
}
/* localdecomp:end func_0015EC80 */

extern void func_0015EC80(void);
extern s32 func_00152768(void);

/* localdecomp:start func_0015ECC0 */
void func_0015ECC0(s32 *values) {
    u8 i;

    func_0015EC80();
    for (i = 0; i < 16; i++) {
        values[i] = func_00152768();
    }
}
/* localdecomp:end func_0015ECC0 */

/* localdecomp:start func_0015ED18 */
typedef struct { u32 words[16]; } DmeBlock64;

extern void func_0015CEE8(void *, const u8 *, u32);
extern void func_0015CFD0(void *, u8 *, u32);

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
        /* No entry for a specific address. The header stays zero. */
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
/* localdecomp:end func_0015ED18 */
/* localdecomp:start func_0015EFC0 */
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
/* localdecomp:end func_0015EFC0 */
/* localdecomp:start func_0015F218 */
extern void func_0015F690(u32 *, const u32 *);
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
/* localdecomp:start func_0015F478 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 9 diffs: scheduling only: retail puts `sd $ra` before the node test
 * and fills its delay slot with the hash = 0 store from the fall-through (one word earlier
 * target); this C puts `sd $ra` in the slot. And retail sets the second func_0015DE28 call's
 * buffer address before its size argument, the other order here. Hash = 0 before the test,
 * a barrier, the hash code in func_0015F218's shape: 8 to 21.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (9 diffs) */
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
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_0015F478\n"
    ".ent func_0015F478\n"
    "func_0015F478:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x150\n"
    "	addiu $2, $0, -0x1\n"
    "	sd $17, 0x118($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $16, 0x110($sp)\n"
    "	daddu $16, $5, $0\n"
    "	sd $18, 0x120($sp)\n"
    "	daddu $18, $7, $0\n"
    "	sd $20, 0x130($sp)\n"
    "	daddu $20, $8, $0\n"
    "	sd $21, 0x138($sp)\n"
    "	daddu $21, $6, $0\n"
    "	sd $22, 0x140($sp)\n"
    "	daddu $22, $0, $0\n"
    "	sd $19, 0x128($sp)\n"
    "	sd $31, 0x148($sp)\n"
    "	beqz $17, .L0015F664\n"
    "	sw $0, 0x100($sp)\n"
    "	lui $4, (0xE0000000 >> 16)\n"
    "	lui $2, (0x40000000 >> 16)\n"
    "	and $3, $21, $4\n"
    "	beq $3, $2, .L0015F5D0\n"
    "	sltu $2, $2, $3\n"
    "	bnez $2, .L0015F4F8\n"
    "	lui $2, (0x80000000 >> 16)\n"
    "	beqz $3, .L0015F5D4\n"
    "	lui $2, (0x20000000 >> 16)\n"
    "	beq $3, $2, .L0015F598\n"
    "	nop\n"
    "	b .L0015F5D4\n"
    "	addiu $22, $0, -0x1\n"
    "	nop\n"
    ".L0015F4F8:\n"
    "	beq $3, $2, .L0015F538\n"
    "	sltu $2, $2, $3\n"
    "	bnez $2, .L0015F518\n"
    "	lui $2, (0x60000000 >> 16)\n"
    "	beq $3, $2, .L0015F568\n"
    "	nop\n"
    "	b .L0015F5D4\n"
    "	addiu $22, $0, -0x1\n"
    ".L0015F518:\n"
    "	bnel $3, $4, .L0015F5D4\n"
    "	addiu $22, $0, -0x1\n"
    "	lw $4, 0x1C($17)\n"
    "	daddu $6, $18, $0\n"
    "	jal func_0015D278\n"
    "	lw $5, 0x20($17)\n"
    "	b .L0015F5D4\n"
    "	nop\n"
    ".L0015F538:\n"
    "	addiu $16, $sp, 0x40\n"
    "	daddu $4, $sp, $0\n"
    "	jal func_0015F708\n"
    "	daddu $5, $16, $0\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $6, $18, $0\n"
    "	daddu $7, $18, $0\n"
    "	jal func_0015D278\n"
    "	daddu $8, $20, $0\n"
    "	b .L0015F5D4\n"
    "	nop\n"
    ".L0015F568:\n"
    "	beql $16, $0, .L0015F5D4\n"
    "	addiu $22, $0, -0x1\n"
    "	jal func_0015DC28\n"
    "	lw $4, 0x18($16)\n"
    "	bnel $2, $0, .L0015F5D4\n"
    "	addiu $22, $0, -0x1\n"
    "	lw $4, 0x14($16)\n"
    "	daddu $6, $21, $0\n"
    "	jal func_0015CEE8\n"
    "	lw $5, 0x18($16)\n"
    "	b .L0015F5BC\n"
    "	lw $4, 0x14($16)\n"
    ".L0015F598:\n"
    "	jal func_0015DC28\n"
    "	lw $4, 0x2C($17)\n"
    "	bnel $2, $0, .L0015F5D4\n"
    "	addiu $22, $0, -0x1\n"
    "	lw $4, 0x28($17)\n"
    "	daddu $6, $21, $0\n"
    "	jal func_0015CEE8\n"
    "	lw $5, 0x2C($17)\n"
    "	lw $4, 0x28($17)\n"
    ".L0015F5BC:\n"
    "	daddu $5, $18, $0\n"
    "	jal func_0015D078\n"
    "	daddu $6, $20, $0\n"
    "	b .L0015F5D4\n"
    "	nop\n"
    ".L0015F5D0:\n"
    "	addiu $22, $0, -0x1\n"
    ".L0015F5D4:\n"
    "	beqz $20, .L0015F664\n"
    "	daddu $2, $22, $0\n"
    "	bnez $22, .L0015F668\n"
    "	ld $16, 0x110($sp)\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $20, $0\n"
    "	addiu $6, $sp, 0x100\n"
    "	jal func_0015DE28\n"
    "	addiu $7, $0, 0x4\n"
    "	lui $3, (0xE0000000 >> 16)\n"
    "	lw $2, 0x100($sp)\n"
    "	lui $19, (0x1FFFFFFF >> 16)\n"
    "	ori $19, $19, (0x1FFFFFFF & 0xFFFF)\n"
    "	and $16, $21, $3\n"
    "	and $2, $2, $19\n"
    "	or $2, $2, $16\n"
    "	beq $21, $2, .L0015F654\n"
    "	sw $2, 0x100($sp)\n"
    "	bnel $16, $3, .L0015F658\n"
    "	xor $3, $21, $2\n"
    "	lw $5, 0x1C($17)\n"
    "	jal func_0015F690\n"
    "	daddu $4, $18, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $20, $0\n"
    "	addiu $6, $sp, 0x100\n"
    "	jal func_0015DE28\n"
    "	addiu $7, $0, 0x4\n"
    "	lw $2, 0x100($sp)\n"
    "	and $2, $2, $19\n"
    "	or $2, $2, $16\n"
    "	sw $2, 0x100($sp)\n"
    ".L0015F654:\n"
    "	xor $3, $21, $2\n"
    ".L0015F658:\n"
    "	addiu $2, $0, -0x2\n"
    "	movn $22, $2, $3\n"
    "	daddu $2, $22, $0\n"
    ".L0015F664:\n"
    "	ld $16, 0x110($sp)\n"
    ".L0015F668:\n"
    "	ld $17, 0x118($sp)\n"
    "	ld $18, 0x120($sp)\n"
    "	ld $19, 0x128($sp)\n"
    "	ld $20, 0x130($sp)\n"
    "	ld $21, 0x138($sp)\n"
    "	ld $22, 0x140($sp)\n"
    "	ld $31, 0x148($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x150\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_0015F478\n"
);
#endif
/* localdecomp:end func_0015F478 */
