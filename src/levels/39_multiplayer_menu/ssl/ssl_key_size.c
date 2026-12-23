#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004CBF70 */
extern s32 evp_pkey_size(s32 *);

/* ssl_key_size: Return the supported key size or zero for a missing or disabled key. */
s32 ssl_key_size(s32 *key) {
    if (key != 0) {
        if ((*key != 0x74) || (ssl_test_algorithms(2) != 0)) {
            return evp_pkey_size(key);
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004CBF70 */

/* localdecomp:start func_L39_004CBFC8 */
extern s32 evp_pkey_copy_parameters(s32, s32);

/* ssl_copy_key_parameters: Copy parameters from source to destination if the algorithm is
 * enabled. Return the copy result or zero. */
s32 ssl_copy_key_parameters(s32 destination, s32 source) {
    if (ssl_test_algorithms(2) != 0) {
        return evp_pkey_copy_parameters(destination, source);
    }
    return 0;
}
/* localdecomp:end func_L39_004CBFC8 */

/* localdecomp:start func_L39_004CC018 */
extern s32 EVP_PKEY_missing_parameters(void *);

/* ssl_missing_key_parameters: Return whether key lacks parameters or zero when the algorithm is
 * disabled. */
s32 ssl_missing_key_parameters(void *key) {
    if (ssl_test_algorithms(2) != 0) {
        return EVP_PKEY_missing_parameters(key);
    }
    return 0;
}
/* localdecomp:end func_L39_004CC018 */

/* localdecomp:start func_L39_004CC058 */
extern s32 evp_pkey_new(void *);

/* ssl_retain_key: Increment the reference count of key and return the result. */
s32 ssl_retain_key(void *key) {
    return evp_pkey_new(key);
}
/* localdecomp:end func_L39_004CC058 */

/* localdecomp:start func_L39_004CC078 */
extern void evp_pkey_up_ref(s32 *a);
/* ssl_release_key: Pass key to the registered key cleanup routine. */
void ssl_release_key(s32 *key) {
    evp_pkey_up_ref(key);
}
/* localdecomp:end func_L39_004CC078 */

LINKER_REMNANT("asm/levels", func_L39_004CC080);

/* localdecomp:start func_L39_004CC088 */
extern s32 evp_pkey_base_id(void *);

/* ssl_key_type: Return the algorithm type of key. */
s32 ssl_key_type(void *key) {
    return evp_pkey_base_id(key);
}
/* localdecomp:end func_L39_004CC088 */

/* localdecomp:start func_L39_004CC0A8 */
extern void evp_pkey_free(void);

/* ssl_cleanup_key_types: Run the registered key type cleanup hook. */
void ssl_cleanup_key_types(void) {
    evp_pkey_free();
}
/* localdecomp:end func_L39_004CC0A8 */

/* localdecomp:start func_L39_004CC0B0 */
extern s32 ssl_key_type(void *);

/* ssl_key_capabilities: Return the certificate capabilities derived from key, signature_type and
 * size. A missing key gives zero. */
s32 ssl_key_capabilities(void *signature_type, void *key) {
    s32 flags = 0;
    if (key == 0) {
        return 0;
    }
    switch (ssl_key_type(key)) {
    case 6: flags = 0x31; break;
    case 0x74: flags = 0x12; break;
    case 0x1C: flags = 0x44; break;
    }
    switch ((s32)signature_type) {
    case 6: flags |= 0x100; break;
    case 0x200: flags |= 0x200; break;
    }
    if (ssl_key_size(key) <= 0x200) {
        flags |= 0x1000;
    }
    return flags;
}
/* localdecomp:end func_L39_004CC0B0 */

/* localdecomp:start func_L39_004CC178 */
typedef struct SkSetCompareView_004CC178 {
    s32 count;
    s32 *items;
    s32 sorted;
    s32 capacity;
    s32 cmp;
} SkSetCompareView_004CC178;

/* sk_set_compare: Change the comparison function of stack and clear its sorted flag if the order
 * changed. */
void sk_set_compare(SkSetCompareView_004CC178 *stack, s32 compare) {
    if (stack->cmp != compare) {
        stack->sorted = 0;
    }
    stack->cmp = compare;
}
/* localdecomp:end func_L39_004CC178 */

/* localdecomp:start func_L39_004CC190 */
typedef struct SkStackRecord {
    s32 count;
    s32 *items;
    s32 sorted;
    s32 capacity;
    s32 cmp;
} SkStackRecord;

extern SkStackRecord *sk_new(s32);
extern void *crypto_realloc(void *, s32, s32);
extern void *mp_memcpy(void *, void *, s32);

/* sk_dup: Return a shallow copy of source with its own item array or null on failure. */
SkStackRecord *sk_dup(SkStackRecord *source) {
    SkStackRecord *copy;
    s32 *items;

    copy = sk_new(source->cmp);
    if (copy != 0) {
        items = crypto_realloc(copy->items, source->capacity * 4, 0);
        if (items != 0) {
            copy->items = items;
            copy->count = source->count;
            mp_memcpy(items, source->items, source->count * 4);
            copy->sorted = source->sorted;
            copy->capacity = source->capacity;
            copy->cmp = source->cmp;
            return copy;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004CC190 */

/* localdecomp:start func_L39_004CC228 */
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);

/* sk_new: Allocate a stack with 40 initial slots and the optional compare callback. Return null
 * on failure. */
SkStackRecord *sk_new(s32 compare) {
    SkStackRecord *stack;
    s32 i;

    stack = CRYPTO_malloc(sizeof(SkStackRecord));
    if (stack == 0) {
        return 0;
    }
    stack->items = CRYPTO_malloc(0x28 * 4);
    if (stack->items != 0) {
        for (i = 0; i < 0x28; i++) {
            stack->items[i] = 0;
        }
        stack->cmp = compare;
        stack->capacity = 0x28;
        stack->count = 0;
        stack->sorted = 0;
        return stack;
    }
    CRYPTO_free(stack);
    return 0;
}
/* localdecomp:end func_L39_004CC228 */

/* localdecomp:start func_L39_004CC2C8 */
typedef s32 (*Cmp_004CC2C8)(const void *, const void *);

typedef struct SkFindView_004CC2C8 {
    s32 count;
    s32 *items;
    s32 sorted;
    u8 padC[4];
    Cmp_004CC2C8 cmp;
} SkFindView_004CC2C8;

extern void mp_qsort(void *, s32, s32, Cmp_004CC2C8);
extern void *mp_bsearch(const void *, const void *, s32, s32, Cmp_004CC2C8);

/* sk_find: Find key in stack by identity or sorted comparison. Return its index or -1. */
s32 sk_find(SkFindView_004CC2C8 *stack, s32 key) {
    s32 i;
    s32 *match;
    Cmp_004CC2C8 compare = stack->cmp;

    if (compare == 0) {
        for (i = 0; i < stack->count; i++) {
            if (stack->items[i] == key) {
                return i;
            }
        }
        return -1;
    }
    if (stack->sorted == 0) {
        mp_qsort(stack->items, stack->count, 4, compare);
        stack->sorted = 1;
    }
    if (key == 0) {
        return -1;
    }
    match = mp_bsearch(&key, stack->items, stack->count, 4, compare);
    if (match == 0) {
        return -1;
    }
    for (i = match - stack->items; i > 0; i--) {
        if (stack->cmp(&stack->items[i - 1], &key) < 0) {
            break;
        }
    }
    return i;
}
/* localdecomp:end func_L39_004CC2C8 */

/* localdecomp:start func_L39_004CC3E0 */
extern s32 sk_insert(void *, void *, s32);

/* sk_push: Append item to stack and return the insertion result. */
s32 sk_push(s32 *stack, void *item) {
    return sk_insert(stack, item, *stack);
}
/* localdecomp:end func_L39_004CC3E0 */

LINKER_REMNANT("asm/levels", func_L39_004CC400);
