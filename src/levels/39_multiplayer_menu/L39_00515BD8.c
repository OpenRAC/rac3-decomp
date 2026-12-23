#include "common.h"

/* localdecomp:start func_L39_00515BD8 */
extern void *func_L39_004F7590(s32);
extern void func_L39_004F74E8(void *, s32, s32);

/* Allocates an empty 12-byte item list record (count, capacity, items) and stores it in
   *list_out. Returns 0, or 0x258 when out of memory. Parameter list_out receives the record. */
s32 func_L39_00515BD8(void **list_out) {
    void *list;

    list = func_L39_004F7590(12);
    *list_out = list;
    if (list == 0) {
        return 0x258;
    }
    func_L39_004F74E8(list, 0, 12);
    return 0;
}
/* localdecomp:end func_L39_00515BD8 */

/* localdecomp:start func_L39_00515C28 */
extern void func_L39_00515C70(void *, s32);
extern void func_L39_004F7620(void *);

typedef struct {
    s32 count;
    s32 capacity;
    void *items;
} S_00515C28;

typedef struct {
    S_00515C28 *list;
} H_00515C28;

/* Frees every item of an item list, the item array and the record, and clears the owner's
   pointer. Parameter owner holds the list. Returns 0. */
s32 func_L39_00515C28(H_00515C28 *owner) {
    func_L39_00515C70(owner->list, 0);
    func_L39_004F7620(owner->list->items);
    func_L39_004F7620(owner->list);
    owner->list = 0;
    return 0;
}
/* localdecomp:end func_L39_00515C28 */

/* localdecomp:start func_L39_00515C70 */
typedef struct { void *data; s32 size; void (*destroy)(void *); } S_00515C70_E;
typedef struct { s32 count; s32 unk4; S_00515C70_E *items; } S_00515C70;
extern void func_L39_004F74E8(void *, s32, s32);
extern void func_L39_004F7620(void *);
/* Releases the items of a list: each item with data is released by its own destructor when it
   has one, otherwise cleared (when clear is not 0) and freed. The count is set to 0. Parameters:
   list_ptr the list, clear non-zero to zero the data before freeing. */
void func_L39_00515C70(void *list_ptr, s32 clear) {
    S_00515C70 *list = list_ptr;
    u32 remaining = list->count;
    S_00515C70_E *item = list->items;
    while (remaining-- > 0) {
        if (item->data != 0) {
            if (item->destroy != 0) {
                item->destroy(item->data);
            } else {
                if (clear != 0) {
                    func_L39_004F74E8(item->data, 0, item->size);
                }
                func_L39_004F7620(item->data);
            }
            item->data = 0;
        }
        item++;
    }
    list->count = 0;
}
/* localdecomp:end func_L39_00515C70 */

/* localdecomp:start func_L39_00515D28 */
extern void *func_L39_004F7590(s32);
extern s32 func_L39_00515E00(s32, s32, void *);
extern void func_L39_004F7620(void *);
/* item_alloc_register: Allocates b bytes, stores the pointer through c and registers the block with item_register. The block is freed when registering fails. Returns 0 or an error (0x100 when out of memory).
 * Parameters: a the list, b the size, c receives the block. */
s32 func_L39_00515D28(s32 list, s32 size, void **block_out) {
    void *block;
    s32 err;

    /* Out of memory returns 0x258. */
    block = func_L39_004F7590(size);
    *block_out = block;
    if (block == 0) {
        return 0x258;
    }
    err = func_L39_00515E00(list, size, block);
    if (err != 0) {
        func_L39_004F7620(*block_out);
    }
    return err;
}
/* localdecomp:end func_L39_00515D28 */

/* localdecomp:start func_L39_00515DA8 */
extern void func_L39_004F7510(void *, void *, s32);
/* item_alloc_copy_register: Allocates and registers a block of b bytes (item_alloc_register) and copies b bytes from c into it. Returns 0 or the error.
 * Parameters: a the list, b the size, c the source, d receives the block. */
s32 func_L39_00515DA8(s32 list, s32 size, s32 source, s32 *block_out) {
    s32 err = func_L39_00515D28(list, size, (void **)block_out);
    if (err != 0) { return err; }
    func_L39_004F7510((void *)block_out[0], (void *)source, size);
    return 0;
}
/* localdecomp:end func_L39_00515DA8 */

/* localdecomp:start func_L39_00515E00 */
/* func_L39_00515E18 is defined later in this file with a struct type of its own block (S_00515E18 *), which
 * cannot be named here: an old-style declaration stays compatible with that definition, and the call casts
 * to the full prototype. */
extern s32 func_L39_00515E18();

/* item_register: Adds an item (the block, its size and no destructor) to a list: forwards to func_L39_00515E18 with a destructor of 0.
 * Parameters: list the list, size the size, block the block. */
s32 func_L39_00515E00(s32 list, s32 size, void *block)
{
    return ((s32 (*)(s32, s32, void *, s32))func_L39_00515E18)(list, size, block, 0);
}
/* localdecomp:end func_L39_00515E00 */

/* localdecomp:start func_L39_00515E18 */
extern void *func_L39_004F7590(s32);
extern void func_L39_004F7510(void *, void *, s32);
extern void func_L39_004F7620(void *);

typedef struct { s32 count; u32 cap; u32 items; } S_00515E18;

/* Appends one three-word item (block, size, destructor) to a list, growing it by 10 items at a
   time when full. Returns 0, or 600 (0x258) when out of memory. Parameters: list the list, size
   the block size, block the block, destructor the release function or 0. */
s32 func_L39_00515E18(S_00515E18 *list, s32 size, s32 block, s32 destructor) {
    s32 count = list->count;
    s32 new_capacity = count + 10;
    s32 new_words = new_capacity * 3;
    if (list->cap < count + 1) {
        u32 new_items = (u32)func_L39_004F7590(new_words << 2);
        if (new_items == 0) {
            return 600;
        }
        func_L39_004F7510((void *)new_items, (void *)list->items, (list->count * 3) << 2);
        func_L39_004F7620((void *)list->items);
        list->items = new_items;
        list->cap = new_capacity;
        count = list->count;
    }
    *(s32 *)(((count * 3) << 2) + list->items) = block;
    *(s32 *)(((list->count * 3) << 2) + list->items + 4) = size;
    *(s32 *)(((list->count++ * 3) << 2) + list->items + 8) = destructor;
    return 0;
}
/* localdecomp:end func_L39_00515E18 */

LINKER_REMNANT("asm/levels", func_L39_00515F30);

/* localdecomp:start func_L39_00515F38 */
typedef struct {
    s32 key;
    s32 size;
    s32 destroy;
} E_00515F38;

typedef struct {
    u32 count;
    s32 capacity;
    E_00515F38 *items;
} S_00515F38;

/* Finds the item with a given key (its block pointer) in a list and returns it, or 0 when absent
   or when the key is 0. Parameters: list the list, key the key. */
E_00515F38 *func_L39_00515F38(S_00515F38 *list, s32 key) {
    u32 remaining;
    E_00515F38 *item;
    if (key == 0) return 0;
    remaining = list->count;
    item = list->items;
    while (remaining-- > 0) {
        if (item->key == key) return item;
        item++;
    }
    return 0;
}
/* localdecomp:end func_L39_00515F38 */
