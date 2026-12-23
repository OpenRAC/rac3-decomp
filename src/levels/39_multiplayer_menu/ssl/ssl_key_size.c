#include "common.h"

/* localdecomp:start func_L39_004CBF70 */
extern s32 func_L39_004E0ED0(s32 *);

/* ssl_key_size: Return the supported key size or zero for a missing or disabled key. */
s32 func_L39_004CBF70(s32 *key) {
    if (key != 0) {
        if ((*key != 0x74) || (func_L39_004C4F30(2) != 0)) {
            return func_L39_004E0ED0(key);
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004CBF70 */

/* localdecomp:start func_L39_004CBFC8 */
extern s32 func_L39_004E0F28(s32, s32);

/* ssl_copy_key_parameters: Copy parameters from source to destination if the algorithm is
 * enabled. Return the copy result or zero. */
s32 func_L39_004CBFC8(s32 destination, s32 source) {
    if (func_L39_004C4F30(2) != 0) {
        return func_L39_004E0F28(destination, source);
    }
    return 0;
}
/* localdecomp:end func_L39_004CBFC8 */

/* localdecomp:start func_L39_004CC018 */
extern s32 func_L39_004E1060(void *);

/* ssl_missing_key_parameters: Return whether key lacks parameters or zero when the algorithm is
 * disabled. */
s32 func_L39_004CC018(void *key) {
    if (func_L39_004C4F30(2) != 0) {
        return func_L39_004E1060(key);
    }
    return 0;
}
/* localdecomp:end func_L39_004CC018 */

/* localdecomp:start func_L39_004CC058 */
extern s32 func_L39_004E10B0(void *);

/* ssl_retain_key: Increment the reference count of key and return the result. */
s32 func_L39_004CC058(void *key) {
    return func_L39_004E10B0(key);
}
/* localdecomp:end func_L39_004CC058 */

/* localdecomp:start func_L39_004CC078 */
extern void func_L39_004E1110(s32 *a);
/* ssl_release_key: Pass key to the registered key cleanup routine. */
void func_L39_004CC078(s32 *key) {
    func_L39_004E1110(key);
}
/* localdecomp:end func_L39_004CC078 */

LINKER_REMNANT("asm/levels", func_L39_004CC080);

/* localdecomp:start func_L39_004CC088 */
extern s32 func_L39_004E1138(void *);

/* ssl_key_type: Return the algorithm type of key. */
s32 func_L39_004CC088(void *key) {
    return func_L39_004E1138(key);
}
/* localdecomp:end func_L39_004CC088 */

/* localdecomp:start func_L39_004CC0A8 */
extern void func_L39_004E1200(void);

/* ssl_cleanup_key_types: Run the registered key type cleanup hook. */
void func_L39_004CC0A8(void) {
    func_L39_004E1200();
}
/* localdecomp:end func_L39_004CC0A8 */

/* localdecomp:start func_L39_004CC0B0 */
extern s32 func_L39_004CC088(void *);

/* ssl_key_capabilities: Return the certificate capabilities derived from key, signature_type and
 * size. A missing key gives zero. */
s32 func_L39_004CC0B0(void *signature_type, void *key) {
    s32 flags = 0;
    if (key == 0) {
        return 0;
    }
    switch (func_L39_004CC088(key)) {
    case 6: flags = 0x31; break;
    case 0x74: flags = 0x12; break;
    case 0x1C: flags = 0x44; break;
    }
    switch ((s32)signature_type) {
    case 6: flags |= 0x100; break;
    case 0x200: flags |= 0x200; break;
    }
    if (func_L39_004CBF70(key) <= 0x200) {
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
void func_L39_004CC178(SkSetCompareView_004CC178 *stack, s32 compare) {
    if (stack->cmp != compare) {
        stack->sorted = 0;
    }
    stack->cmp = compare;
}
/* localdecomp:end func_L39_004CC178 */

/* localdecomp:start func_L39_004CC190 */
typedef struct SkDupView_004CC190 {
    s32 count;
    s32 *items;
    s32 sorted;
    s32 capacity;
    s32 cmp;
} SkDupView_004CC190;

extern SkDupView_004CC190 *func_L39_004CC228(s32);
extern void *func_L39_004BEF00(void *, s32, s32);
extern void *func_0011D380(void *, void *, s32);

/* sk_dup: Return a shallow copy of source with its own item array or null on failure. */
SkDupView_004CC190 *func_L39_004CC190(SkDupView_004CC190 *source) {
    SkDupView_004CC190 *copy;
    s32 *items;

    copy = func_L39_004CC228(source->cmp);
    if (copy != 0) {
        items = func_L39_004BEF00(copy->items, source->capacity * 4, 0);
        if (items != 0) {
            copy->items = items;
            copy->count = source->count;
            func_0011D380(items, source->items, source->count * 4);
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
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);

/* sk_new: Allocate a stack with 40 initial slots and the optional compare callback. Return null
 * on failure. */
SkDupView_004CC190 *func_L39_004CC228(s32 compare) {
    SkDupView_004CC190 *stack;
    s32 i;

    stack = func_L39_004BEED8(sizeof(SkDupView_004CC190));
    if (stack == 0) {
        return 0;
    }
    stack->items = func_L39_004BEED8(0x28 * 4);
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
    func_L39_004BEF28(stack);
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

extern void func_0011E788(void *, s32, s32, Cmp_004CC2C8);
extern void *func_00118FF0(const void *, const void *, s32, s32, Cmp_004CC2C8);

/* sk_find: Find key in stack by identity or sorted comparison. Return its index or -1. */
s32 func_L39_004CC2C8(SkFindView_004CC2C8 *stack, s32 key) {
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
        func_0011E788(stack->items, stack->count, 4, compare);
        stack->sorted = 1;
    }
    if (key == 0) {
        return -1;
    }
    match = func_00118FF0(&key, stack->items, stack->count, 4, compare);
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
extern s32 func_L39_004EEEF0(void *, void *, s32);

/* sk_push: Append item to stack and return the insertion result. */
s32 func_L39_004CC3E0(s32 *stack, void *item) {
    return func_L39_004EEEF0(stack, item, *stack);
}
/* localdecomp:end func_L39_004CC3E0 */

LINKER_REMNANT("asm/levels", func_L39_004CC400);
