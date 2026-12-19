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
extern DmeNode *func_00151F58(s32);
extern DmeEntry *func_0015DD88(DmeNode *, u32);
extern DmeEntry *func_0015DC68(void);
extern void func_0015DD50(DmeNode *, DmeEntry *);
extern s32 func_00151E00(const u32 *);
extern s32 func_0015E0A0(s32, u32, const void *);
extern s32 func_0015DC28(const u8 *);
extern s32 func_0015E448(s32, s32, const void *);
extern void *func_0011D380(void *, const void *, u32);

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
