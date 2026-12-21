#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start rt_key_bytes_empty */
/* rt_key_bytes_empty: Return 1 for a null key or 64 zero bytes, otherwise zero. */
s32 rt_key_bytes_empty(const u8 *key) {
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
/* localdecomp:end rt_key_bytes_empty */

extern s32 dme_heap_alloc(void *, unsigned long);
extern s32 dme_heap_free(void *);

/* localdecomp:start rt_alloc_key_entry */
/* rt_alloc_key_entry: Allocate a client key entry and clear its links and storage pointers.
 * Return the entry or null. */
DmeEntry *rt_alloc_key_entry(void) {
    DmeEntry *entry = 0;

    dme_heap_alloc(&entry, sizeof(DmeEntry));
    if (entry != 0) {
        entry->prev = 0;
        entry->next = 0;
        entry->data = 0;
        entry->primary = 0;
        entry->secondary = 0;
        entry->control = 0;
        entry->address = 0;
    }
    return entry;
}
/* localdecomp:end rt_alloc_key_entry */

/* localdecomp:start rt_free_key_entry */
/* rt_free_key_entry: Free the data, control block and cipher state owned by entry, then release
 * it. */
void rt_free_key_entry(DmeEntry *entry) {
    if (entry == 0) {
        return;
    }
    if (entry->data) {
        dme_heap_free(&entry->data);
    }
    if (entry->control) {
        dme_heap_free(&entry->control);
    }
    if (entry->primary) {
        dme_heap_free(&entry->primary);
    }
    if (entry->secondary) {
        dme_heap_free(&entry->secondary);
    }
    dme_heap_free(&entry);
}
/* localdecomp:end rt_free_key_entry */

/* localdecomp:start rt_append_key_entry */
/* rt_append_key_entry: Append entry to list, maintaining the head, tail and previous link. */
void rt_append_key_entry(DmeNode *list, DmeEntry *entry) {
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
/* localdecomp:end rt_append_key_entry */

/* localdecomp:start rt_find_key_entry */
/* rt_find_key_entry: Mask address to 29 bits and return its entry in list or null. */
DmeEntry *rt_find_key_entry(DmeNode *list, u32 address) {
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
/* localdecomp:end rt_find_key_entry */

/* localdecomp:start rt_unlink_key_entry */
/* rt_unlink_key_entry: Unlink entry from list and repair both endpoints without freeing its
 * storage. */
void rt_unlink_key_entry(DmeNode *list, DmeEntry *entry) {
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
/* localdecomp:end rt_unlink_key_entry */

extern u8 rt_client_static_data[];

LINKER_REMNANT("asm/mp_core/remnants", func_0015DE10);

/* localdecomp:start func_0015DE18 */
/* rt_client_descriptor: Return the static data pointer exposed by client operation 4. */
u8 * func_0015DE18(void) {
    return rt_client_static_data;
}
/* localdecomp:end func_0015DE18 */

extern void rt_sha1_init(DigestState *);
extern void rt_sha1_update(DigestState *, const void *, u32);
extern void rt_sha1_final(DigestState *, void *, u32);

/* localdecomp:start rt_sha1 */
/* rt_sha1: Hash inputSize bytes from input. Write a truncated or zero-extended digest of
 * outputSize bytes to output. */
void rt_sha1(const void *input, u32 inputSize, void *output, u32 outputSize) {
    DigestState context;

    rt_sha1_init(&context);
    rt_sha1_update(&context, input, inputSize);
    rt_sha1_final(&context, output, outputSize);
}
/* localdecomp:end rt_sha1 */

/* localdecomp:start rt_sha1_prefixed */
/* rt_sha1_prefixed: Hash prefixSize optional prefix bytes followed by dataSize bytes of data.
 * Write outputSize digest bytes to output. */
void rt_sha1_prefixed(const void *prefix, u32 prefixSize, const void *data, u32 dataSize, void *output, u32 outputSize) {
    DigestState ctx;

    rt_sha1_init(&ctx);
    if (prefix && prefixSize) {
        rt_sha1_update(&ctx, prefix, prefixSize);
    }
    rt_sha1_update(&ctx, data, dataSize);
    rt_sha1_final(&ctx, output, outputSize);
}
/* localdecomp:end rt_sha1_prefixed */

extern KeyStore *dme_key_store;
extern DmeNode *dme_find_key_node(s32);
extern void *func_0011D534(void *, s32, u32);
extern s32 rt_set_context_blocks(s32, const void *);
extern s32 rt_set_entry_key(s32, u32, const void *);

/* localdecomp:start rt_create_key_context */
/* rt_create_key_context: Register id and value in the circular list and load its initial key
 * blocks from the store and context. Return zero for success or an existing ID, -1 on
 * allocation failure. */
s32 rt_create_key_context(s32 id, s32 value, void *context) {
    DmeNode *entry;
    u32 *primaryBlocks;

    entry = dme_find_key_node(id);
    if (entry != 0) {
        return 0;
    }

    dme_heap_alloc(&entry, sizeof(DmeNode));
    func_0011D534(entry, 0, sizeof(DmeNode));
    if (entry == 0) {
        return -1;
    }

    entry->id = id;
    entry->value = value;
    entry->state = 0;
    if (dme_key_store->head != 0) {
        entry->prev = dme_key_store->head->prev;
        entry->prev->next = entry;
    } else {
        dme_key_store->head = entry;
    }
    dme_key_store->head->prev = entry;
    entry->next = dme_key_store->head;

    if (id == -1) {
        rt_set_context_blocks(-1, dme_key_store->peer);
    } else {
        primaryBlocks = dme_key_store->primary;
        if (id < 0) {
            rt_set_context_blocks(id, primaryBlocks);
        }
        else
            rt_set_context_blocks(id, dme_key_store->secondary);
    }

    if (value != 0xFFFF && id != -1) {
        rt_set_entry_key(id, 0xFFFF, context);
    }
    return 0;
}
/* localdecomp:end rt_create_key_context */

/* localdecomp:start rt_set_context_client */
/* rt_set_context_client: Set the local client value on the context identified by index if it
 * exists. */
void rt_set_context_client(s32 index, s32 value) {
    DmeNode *entry = dme_find_key_node(index);

    if (entry) {
        entry->value = value;
    }
}
/* localdecomp:end rt_set_context_client */

extern DmeEntry *rt_find_key_entry(DmeNode *, u32);
extern s32 dme_key_empty(const u32 *);
extern DmeEntry *rt_alloc_key_entry(void);
extern void rt_append_key_entry(DmeNode *, DmeEntry *);
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start rt_set_entry_key */
/* rt_set_entry_key: Copy the 64-byte key from src into the entry for id and address, or clear
 * it for empty input. Return zero or -1 if id is absent. */
s32 rt_set_entry_key(s32 id, u32 address, const void *src) {
    DmeNode *table;
    DmeEntry *entry;

    table = dme_find_key_node(id);
    if (!table) {
        return -1;
    }

    entry = rt_find_key_entry(table, address);
    if (dme_key_empty(src)) {
        if (entry && entry->data) {
            func_0011D534(entry->data, 0, 0x40);
        }
    } else {
        if (!entry) {
            entry = rt_alloc_key_entry();
            entry->address = address;
            rt_append_key_entry(table, entry);
        }
        if (!entry->data) {
            dme_heap_alloc(&entry->data, 0x40);
        }
        func_0011D380(entry->data, src, 0x40);
    }
    return 0;
}
/* localdecomp:end rt_set_entry_key */

/* localdecomp:start rt_get_entry_key */
/* rt_get_entry_key: Copy the key at index in context id to out. Return zero on success or clear
 * the supplied output and return -1 when missing. */
s32 rt_get_entry_key(s32 id, s32 index, void *out) {
    DmeNode *context;
    DmeEntry *entry;

    context = dme_find_key_node(id);
    if (context != 0) {
        entry = rt_find_key_entry(context, index);
        if (entry != 0) {
            if (dme_key_empty(entry->data) == 0) {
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
/* localdecomp:end rt_get_entry_key */

typedef struct {
    u32 first[16];
    u32 second[16];
} ContextKeyPair;

extern s32 rt_key_bytes_empty(const u8 *);
extern void rt_cipher_init(void *, const void *);

/* localdecomp:start rt_set_context_blocks */
/* rt_set_context_blocks: Install both 64-byte blocks on context id or clear the pair if either
 * input is empty. Return zero or -1 for a missing context. */
s32 rt_set_context_blocks(s32 id, const void *blocks) {
    const ContextKeyPair *data = blocks;
    DmeNode *entry = dme_find_key_node(id);

    if (!entry) {
        return -1;
    }

    if (dme_key_empty(data->first) || dme_key_empty(data->second)) {
        if (entry->first) {
            func_0011D534(entry->first, 0, 0x40);
        }
        if (entry->second) {
            func_0011D534(entry->second, 0, 0x40);
        }
    } else {
        if (!entry->first) {
            dme_heap_alloc(&entry->first, 0x40);
        }
        if (!entry->second) {
            dme_heap_alloc(&entry->second, 0x40);
        }
        func_0011D380(entry->first, data->first, 0x40);
        func_0011D380(entry->second, data->second, 0x40);
    }
    return 0;
}
/* localdecomp:end rt_set_context_blocks */

/* localdecomp:start rt_set_context_cipher */
/* rt_set_context_cipher: Store mode and config on context id and initialize its send and
 * receive states. Return zero or -1 if context or configuration is absent. */
s32 rt_set_context_cipher(s32 id, s32 mode, const void *config) {
    DmeNode *state;

    state = dme_find_key_node(id);
    if (state == 0) {
        return -1;
    }
    if (rt_key_bytes_empty(config) != 0) {
        return -1;
    }

    if (state->config == 0) {
        dme_heap_alloc(&state->config, 0x40);
    }
    if (state->primary == 0) {
        dme_heap_alloc(&state->primary, 0x10C);
    }
    if (state->secondary == 0) {
        dme_heap_alloc(&state->secondary, 0x10C);
    }

    state->state = mode;
    func_0011D380(state->config, config, 0x40);
    rt_cipher_init(state->primary, config);
    rt_cipher_init(state->secondary, config);
    return 0;
}
/* localdecomp:end rt_set_context_cipher */

/* localdecomp:start rt_get_context_cipher */
typedef struct {
    u8 pad00[0x2C];
    u8 *key;
} ContextKeyView;

/* rt_get_context_cipher: Copy the configured key for id into out. Return zero or clear the
 * supplied output and return -1 when unavailable. */
s32 rt_get_context_cipher(s32 id, s32 unusedIndex, u8 *out) {
    ContextKeyView *entry = (ContextKeyView *)dme_find_key_node(id);

    if (out != 0) {
        if (entry != 0 && rt_key_bytes_empty(entry->key) == 0) {
            func_0011D380(out, entry->key, 0x40);
            return 0;
        }
        func_0011D534(out, 0, 0x40);
    }
    return -1;
}
/* localdecomp:end rt_get_context_cipher */

/* localdecomp:start rt_set_entry_cipher */
/* rt_set_entry_cipher: Find or create the address entry under handle and seed both directions
 * from source. Return zero or -1 for a missing handle or empty source. */
s32 rt_set_entry_cipher(s32 handle, s32 address, const void *source) {
    DmeEntry *entry;
    DmeNode *context;

    context = dme_find_key_node(handle);
    if (context == 0) {
        return -1;
    }
    if (rt_key_bytes_empty(source) != 0) {
        return -1;
    }

    entry = rt_find_key_entry(context, address);
    if (entry == 0) {
        entry = rt_alloc_key_entry();
        entry->address = address;
        rt_append_key_entry(context, entry);
    }
    if (entry->control == 0) {
        dme_heap_alloc(&entry->control, 0x40);
    }
    if (entry->primary == 0) {
        dme_heap_alloc(&entry->primary, 0x10C);
    }
    if (entry->secondary == 0) {
        dme_heap_alloc(&entry->secondary, 0x10C);
    }

    func_0011D380(entry->control, source, 0x40);
    rt_cipher_init(entry->primary, source);
    rt_cipher_init(entry->secondary, source);
    return 0;
}
/* localdecomp:end rt_set_entry_cipher */

/* localdecomp:start rt_get_entry_cipher */
typedef struct {
    u8 pad00[0x18];
    u8 *data;
} EntryKeyView;

/* rt_get_entry_cipher: Return zero and copy the address entry's control key for id to out if
 * available. Return -1 on failure. */
s32 rt_get_entry_cipher(s32 id, u32 address, u8 *out) {
    DmeNode *table = dme_find_key_node(id);
    EntryKeyView *entry;

    if (table == 0) {
        return -1;
    }
    if (out == 0) {
        return -1;
    }
    entry = (EntryKeyView *)rt_find_key_entry(table, address);
    if (entry == 0 || rt_key_bytes_empty(entry->data) != 0) {
        func_0011D534(out, 0, 0x40);
        return -1;
    }
    func_0011D380(out, entry->data, 0x40);
    return 0;
}
/* localdecomp:end rt_get_entry_cipher */

/* localdecomp:start rt_compare_entry_key */
/* rt_compare_entry_key: Compare value with the stored key at contextId and address from the
 * high byte down. Return -1, 0 or 1. */
s32 rt_compare_entry_key(const u8 *contextId, const u8 *address, const u8 *value) {
    u8 stored[64];
    s32 i;

    if (rt_key_bytes_empty(value)) {
        return -1;
    }
    if (rt_get_entry_cipher((s32)contextId, (u32)address, stored)) {
        return 1;
    }

    i = 63;
    do {
        if (value[i] > stored[i]) {
            return 1;
        }
        if (value[i] < stored[i]) {
            return -1;
        }
    } while (i-- > 0);
    return 0;
}
/* localdecomp:end rt_compare_entry_key */

/* localdecomp:start rt_reset_entry_cipher */
/* rt_reset_entry_cipher: Clear control and primary state for index under id. The final
 * secondary state check follows the original PAL condition. */
void rt_reset_entry_cipher(s32 id, s32 index) {
    DmeNode *context;
    DmeEntry *buffers;

    context = dme_find_key_node(id);
    if (!context) {
        return;
    }
    buffers = rt_find_key_entry(context, index);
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
/* localdecomp:end rt_reset_entry_cipher */

/* localdecomp:start rt_copy_key_entry */
extern s32 rt_set_entry_cipher(s32, s32, const void *);

/* rt_copy_key_entry: Copy key data and stream state from srcId and srcAddress into dstId and
 * dstAddress. Return zero or -1 if a source or context is missing. */
s32 rt_copy_key_entry(s32 srcId, u32 srcAddress, s32 dstId, u32 dstAddress) {
    DmeNode *list;
    DmeEntry *src;
    DmeEntry *dst;

    list = dme_find_key_node(srcId);
    if (list == 0) {
        return -1;
    }
    src = rt_find_key_entry(list, srcAddress);
    if (src == 0) {
        return -1;
    }
    list = dme_find_key_node(dstId);
    if (list == 0) {
        return -1;
    }
    dst = rt_find_key_entry(list, dstAddress);
    if (dst == 0) {
        dst = rt_alloc_key_entry();
        dst->address = dstAddress;
        rt_append_key_entry(list, dst);
    }
    if (dme_key_empty(src->data) == 0) {
        rt_set_entry_key(dstId, dstAddress, src->data);
    }
    if (rt_key_bytes_empty(src->control) != 0) {
        return 0;
    }
    rt_set_entry_cipher(dstId, dstAddress, src->control);
    func_0011D380(dst->primary, src->primary, 0x10C);
    func_0011D380(dst->secondary, src->secondary, 0x10C);
    return 0;
}
/* localdecomp:end rt_copy_key_entry */

extern void rt_sha1(const void *, u32, void *, u32);
extern u32 rt_transform_blocks(const void *, const void *, const u8 *, u8 *, u32);
extern void rt_public_transform(const void *, const void *, void *, u32);

/* localdecomp:start rt_make_key_check */
/* rt_make_key_check: Build the key check for id and index in buffer using modulus and exponent.
 * Return zero or -1 if required state is absent. */
s32 rt_make_key_check(s32 id, s32 index, const void *modulus, const void *exponent, void *buffer) {
    DmeNode *context;
    DmeEntry *entry;

    if (!buffer)
        goto failure;
    if (dme_key_empty(modulus)) {
        return -1;
    }
    if (dme_key_empty(exponent))
        goto failure;
    context = dme_find_key_node(id);
    if (context == 0) {
        return -1;
    }
    entry = rt_find_key_entry(context, index);
    if (entry == 0) {
        return -1;
    }
    if (rt_key_bytes_empty(entry->control)) {
failure:
        return -1;
    }
    rt_sha1(entry->control, 4, buffer, 64);
    rt_transform_blocks(modulus, exponent, buffer, buffer, 64);
    return 0;
}
/* localdecomp:end rt_make_key_check */

/* localdecomp:start rt_verify_key_check */
/* rt_verify_key_check: Compare the transformed source with the expected check for handle and
 * index using modulus. Return zero on a match or -1 otherwise. */
s32 rt_verify_key_check(s32 handle, s32 index, void *modulus, const void *source) {
    u32 expected[16];
    u32 actual[16];
    DmeNode *table;
    DmeEntry *entry;
    u32 i;

    if (!source)
        goto failure;
    if (dme_key_empty(modulus)) {
        return -1;
    }
    table = dme_find_key_node(handle);
    if (!table) {
        return -1;
    }
    entry = rt_find_key_entry(table, index);
    if (!entry) {
        return -1;
    }
    if (rt_key_bytes_empty(entry->control)) {
failure:
        return -1;
    }

    rt_sha1(entry->control, 4, expected, sizeof(expected));
    rt_public_transform(modulus, source, actual, sizeof(actual));
    for (i = 0; i < 16; ++i) {
        if (expected[i] != actual[i])
            goto failure;
    }
    return 0;
}
/* localdecomp:end rt_verify_key_check */

extern void rt_unlink_key_entry(DmeNode *, DmeEntry *);
extern void rt_free_key_entry(DmeEntry *);

/* localdecomp:start rt_remove_key_entry */
/* rt_remove_key_entry: Unlink and release the entry identified by key under context. */
void rt_remove_key_entry(s32 context, s32 key) {
    DmeNode *container;
    DmeEntry *entry;

    container = dme_find_key_node(context);
    entry = rt_find_key_entry(container, key);
    if (entry != 0) {
        rt_unlink_key_entry(container, entry);
        rt_free_key_entry(entry);
    }
}
/* localdecomp:end rt_remove_key_entry */

/* localdecomp:start rt_remove_key_context */
/* rt_remove_key_context: Release all entries and state for id and repair the circular registry
 * head. */
void rt_remove_key_context(s32 id) {
    DmeNode *entry;
    DmeEntry *child;

    entry = dme_find_key_node(id);
    if (!entry) {
        return;
    }

    child = entry->tail;
    while (child) {
        rt_unlink_key_entry(entry, child);
        rt_free_key_entry(child);
        child = entry->tail;
    }

    if (entry->second) {
        dme_heap_free(&entry->second);
    }
    if (entry->first) {
        dme_heap_free(&entry->first);
    }
    if (entry->config) {
        dme_heap_free(&entry->config);
    }
    if (entry->primary) {
        dme_heap_free(&entry->primary);
    }
    if (entry->secondary) {
        dme_heap_free(&entry->secondary);
    }

    if (dme_key_store->head == entry)
        dme_key_store->head = entry->next;
    entry->next->prev = entry->prev;
    entry->prev->next = entry->next;
    if (dme_key_store->head == entry)
        dme_key_store->head = 0;
    dme_heap_free(&entry);
}
/* localdecomp:end rt_remove_key_context */

/* localdecomp:start rt_clear_key_group */
extern void rt_remove_key_context(s32);

/* rt_clear_key_group: Remove matching contexts from the registry. selector chooses the peer,
 * negative IDs or nonnegative IDs. */
void rt_clear_key_group(s32 selector) {
    DmeNode *node = dme_key_store->head;

    while (node != 0) {
        s32 id = node->id;
        if ((selector == -1 && id == selector) ||
            (selector == (s32)0x80000000 && id == (id & 0x7FFFFFFF) + selector) ||
            (selector == 0 && id == (id & 0x7FFFFFFF))) {
            rt_remove_key_context(id);
            node = dme_key_store->head;
        } else {
            node = node->next;
            if (node == dme_key_store->head) {
                node = 0;
            }
        }
    }
}
/* localdecomp:end rt_clear_key_group */

extern u8 rt_key_generator_ready;
extern void dme_seed_random(u32 seed);

/* localdecomp:start rt_init_key_generator */
/* rt_init_key_generator: Seed the shared random generator once before generating client key
 * words. */
void rt_init_key_generator(void) {
    if (!rt_key_generator_ready) {
        rt_key_generator_ready = 1;
        dme_seed_random(0x35D2325);
    }
}
/* localdecomp:end rt_init_key_generator */

extern void rt_init_key_generator(void);
extern s32 dme_random_word(void);

/* localdecomp:start rt_fill_key_words */
/* rt_fill_key_words: Fill values with sixteen successive words from the initialized generator. */
void rt_fill_key_words(s32 *values) {
    u8 i;

    rt_init_key_generator();
    for (i = 0; i < 16; i++) {
        values[i] = dme_random_word();
    }
}
/* localdecomp:end rt_fill_key_words */

/* localdecomp:start rt_encode_packet */
typedef struct { u32 words[16]; } DmeBlock64;

extern void rt_cipher_init_packet(void *, const u8 *, u32);
extern void rt_cipher_encode(void *, u8 *, u32);

/* rt_encode_packet: Select the outgoing state by id and address. Encrypt size bytes of data in
 * place and return the mode and digest header or zero if no cipher fits. */
u32 rt_encode_packet(s32 id, u32 address, u8 *data, u32 size) {
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    DmeNode *node;
    DmeEntry *entry = 0;
    u32 header = 0;
    extern void rt_get_default_blocks(DmeBlock64 *, DmeBlock64 *);

    node = dme_find_key_node(id);
    hash = 0;
    if (size != 0 && data != 0) {
        rt_sha1(data, size, &hash, 4);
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
        entry = rt_find_key_entry(node, address);
    }
    if (entry == 0 && address != 0xFFFF) {
        /* No entry for a specific address. The header stays zero. */
    } else if (entry != 0 && rt_key_bytes_empty(entry->control) == 0) {
        header = (hash & 0x1FFFFFFF) | 0x60000000;
        if (size != 0) {
            rt_cipher_init_packet(entry->primary, entry->control, header);
            rt_cipher_encode(entry->primary, data, size);
        }
    } else if (rt_key_bytes_empty(node->config) == 0
               && (address == 0xFFFF || node->value != 0xFFFF || entry == 0
                   || dme_key_empty(entry->data) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0x20000000;
        if (size != 0) {
            rt_cipher_init_packet(node->primary, node->config, header);
            rt_cipher_encode(node->primary, data, size);
        }
    } else if (entry != 0 && dme_key_empty(entry->data) == 0
               && (node->value == 0xFFFF || rt_key_bytes_empty(entry->control) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0xE0000000;
        if (size != 0) {
            rt_public_transform(entry->data, data, data, size);
        }
    } else if (address != 0xFFFF && dme_key_empty(node->first) == 0 && node->value != 0xFFFF
               && (node->id == -1 || !(node->id & 0x80000000))) {
        rt_get_default_blocks(&key, &unused);
        if (dme_key_empty(key.words) == 0) {
            header = (hash & 0x1FFFFFFF) | 0x80000000;
            if (size != 0) {
                rt_public_transform(&key, data, data, size);
            }
        }
    }
    return header;
}
/* localdecomp:end rt_encode_packet */
/* localdecomp:start rt_encode_entry_packet */
/* rt_encode_entry_packet: Use node and entry to transform size bytes of data in place and
 * return the mode and digest header or zero. */
u32 rt_encode_entry_packet(DmeNode *node, DmeEntry *entry, u8 *data, u32 size) {
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    u32 header = 0;
    extern void rt_get_default_blocks(DmeBlock64 *, DmeBlock64 *);

    hash = 0;
    if (size != 0 && data != 0) {
        rt_sha1(data, size, &hash, 4);
        hash &= 0x1FFFFFFF;
    } else {
        size = 0;
    }
    if (node == 0) {
        return 0;
    }
    if (entry != 0 && rt_key_bytes_empty(entry->control) == 0) {
        header = (hash & 0x1FFFFFFF) | 0x60000000;
        if (size != 0) {
            rt_cipher_init_packet(entry->primary, entry->control, header);
            rt_cipher_encode(entry->primary, data, size);
        }
    } else if (rt_key_bytes_empty(node->config) == 0
               && (node->value != 0xFFFF || entry == 0 || dme_key_empty(entry->data) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0x20000000;
        if (size != 0) {
            rt_cipher_init_packet(node->primary, node->config, header);
            rt_cipher_encode(node->primary, data, size);
        }
    } else if (entry != 0 && dme_key_empty(entry->data) == 0
               && (node->value == 0xFFFF || rt_key_bytes_empty(entry->control) != 0)) {
        header = (hash & 0x1FFFFFFF) | 0xE0000000;
        if (size != 0) {
            rt_public_transform(entry->data, data, data, size);
        }
    } else if (entry->address != 0xFFFF && dme_key_empty(node->first) == 0 && node->value != 0xFFFF
               && (node->id == -1 || !(node->id & 0x80000000))) {
        rt_get_default_blocks(&key, &unused);
        if (dme_key_empty(key.words) == 0) {
            header = (hash & 0x1FFFFFFF) | 0x80000000;
            if (size != 0) {
                rt_public_transform(&key, data, data, size);
            }
        }
    }
    return header;
}
/* localdecomp:end rt_encode_entry_packet */
/* localdecomp:start rt_decode_packet */
extern void rt_add_block(u32 *, const u32 *);
extern void rt_cipher_decode(void *, u8 *, u32);

/* rt_decode_packet: Use id, address and header to decrypt size bytes of data in place. Return
 * zero on success, -1 for unavailable state or mode, or -2 on digest mismatch. */
s32 rt_decode_packet(s32 id, u32 address, u32 header, u8 *data, u32 size) {
    DmeBlock64 first;
    DmeBlock64 second;
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    DmeNode *node;
    DmeEntry *entry;
    u32 cipher;
    s32 status = 0;
    extern void rt_get_default_blocks(DmeBlock64 *, DmeBlock64 *);

    node = dme_find_key_node(id);
    hash = 0;
    if (!node) {
        return -1;
    }
    switch (header & 0xE0000000) {
    case 0xE0000000:
        rt_transform_blocks(node->first, node->second, data, data, size);
        break;
    case 0x80000000:
        rt_get_default_blocks(&first, &second);
        rt_transform_blocks(&first, &second, data, data, size);
        break;
    case 0x60000000:
        entry = rt_find_key_entry(node, address);
        if (!entry || rt_key_bytes_empty(entry->control)) {
            status = -1;
            break;
        }
        rt_cipher_init_packet(entry->secondary, entry->control, header);
        rt_cipher_decode(entry->secondary, data, size);
        break;
    case 0x20000000:
        if (rt_key_bytes_empty(node->config)) {
            status = -1;
            break;
        }
        rt_cipher_init_packet(node->secondary, node->config, header);
        rt_cipher_decode(node->secondary, data, size);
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
        rt_sha1(data, size, &hash, 4);
        hash = (hash & 0x1FFFFFFF) | (header & 0xE0000000);
        if (header != hash) {
            cipher = header & 0xE0000000;
            if (cipher == 0xE0000000 || cipher == 0x80000000) {
                if (cipher == 0x80000000) {
                    rt_get_default_blocks(&key, &unused);
                    rt_add_block((u32 *)data, key.words);
                } else {
                    rt_add_block((u32 *)data, node->first);
                }
                rt_sha1(data, size, &hash, 4);
                hash = (hash & 0x1FFFFFFF) | (header & 0xE0000000);
            }
        }
        if (header != hash) {
            status = -2;
        }
    }
    return status;
}
/* localdecomp:end rt_decode_packet */
/* localdecomp:start rt_decode_entry_packet */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 9 diffs: scheduling only: retail puts `sd $ra` before the node test
 * and fills its delay slot with the hash = 0 store from the fall-through (one word earlier
 * target); this C puts `sd $ra` in the slot. And retail sets the second func_0015DE28 call's
 * buffer address before its size argument, the other order here. Hash = 0 before the test,
 * a barrier, the hash code in func_0015F218's shape: 8 to 21.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (9 diffs) */
/* rt_decode_entry_packet: Decrypt size bytes of data using the supplied node, entry and header.
 * The caller has already done the lookup used by func_0015F218. Return zero on success, -1 on
 * setup failure or -2 on digest mismatch. */
s32 rt_decode_entry_packet(DmeNode *node, DmeEntry *entry, u32 header, u8 *data, u32 size) {
    DmeBlock64 first;
    DmeBlock64 second;
    DmeBlock64 key;
    DmeBlock64 unused;
    u32 hash;
    u32 cipher;
    s32 status = 0;
    extern void rt_get_default_blocks(DmeBlock64 *, DmeBlock64 *);

    if (!node) {
        return -1;
    }
    hash = 0;
    switch (header & 0xE0000000) {
    case 0xE0000000:
        rt_transform_blocks(node->first, node->second, data, data, size);
        break;
    case 0x80000000:
        rt_get_default_blocks(&first, &second);
        rt_transform_blocks(&first, &second, data, data, size);
        break;
    case 0x60000000:
        if (!entry || rt_key_bytes_empty(entry->control)) {
            status = -1;
            break;
        }
        rt_cipher_init_packet(entry->secondary, entry->control, header);
        rt_cipher_decode(entry->secondary, data, size);
        break;
    case 0x20000000:
        if (rt_key_bytes_empty(node->config)) {
            status = -1;
            break;
        }
        rt_cipher_init_packet(node->secondary, node->config, header);
        rt_cipher_decode(node->secondary, data, size);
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
        rt_sha1(data, size, &hash, 4);
        hash = (hash & 0x1FFFFFFF) | cipher;
        if (header != hash && cipher == 0xE0000000) {
            rt_add_block((u32 *)data, node->first);
            rt_sha1(data, size, &hash, 4);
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
    ".globl rt_decode_entry_packet\n"
    ".ent rt_decode_entry_packet\n"
    "rt_decode_entry_packet:\n"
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
    "	jal rt_transform_blocks\n"
    "	lw $5, 0x20($17)\n"
    "	b .L0015F5D4\n"
    "	nop\n"
    ".L0015F538:\n"
    "	addiu $16, $sp, 0x40\n"
    "	daddu $4, $sp, $0\n"
    "	jal rt_get_default_blocks\n"
    "	daddu $5, $16, $0\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $6, $18, $0\n"
    "	daddu $7, $18, $0\n"
    "	jal rt_transform_blocks\n"
    "	daddu $8, $20, $0\n"
    "	b .L0015F5D4\n"
    "	nop\n"
    ".L0015F568:\n"
    "	beql $16, $0, .L0015F5D4\n"
    "	addiu $22, $0, -0x1\n"
    "	jal rt_key_bytes_empty\n"
    "	lw $4, 0x18($16)\n"
    "	bnel $2, $0, .L0015F5D4\n"
    "	addiu $22, $0, -0x1\n"
    "	lw $4, 0x14($16)\n"
    "	daddu $6, $21, $0\n"
    "	jal rt_cipher_init_packet\n"
    "	lw $5, 0x18($16)\n"
    "	b .L0015F5BC\n"
    "	lw $4, 0x14($16)\n"
    ".L0015F598:\n"
    "	jal rt_key_bytes_empty\n"
    "	lw $4, 0x2C($17)\n"
    "	bnel $2, $0, .L0015F5D4\n"
    "	addiu $22, $0, -0x1\n"
    "	lw $4, 0x28($17)\n"
    "	daddu $6, $21, $0\n"
    "	jal rt_cipher_init_packet\n"
    "	lw $5, 0x2C($17)\n"
    "	lw $4, 0x28($17)\n"
    ".L0015F5BC:\n"
    "	daddu $5, $18, $0\n"
    "	jal rt_cipher_decode\n"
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
    "	jal rt_sha1\n"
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
    "	jal rt_add_block\n"
    "	daddu $4, $18, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $20, $0\n"
    "	addiu $6, $sp, 0x100\n"
    "	jal rt_sha1\n"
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
    ".end rt_decode_entry_packet\n"
);
#endif
/* localdecomp:end rt_decode_entry_packet */
