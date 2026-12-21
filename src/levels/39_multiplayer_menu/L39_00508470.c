#include "common.h"

/* localdecomp:start func_L39_00508470 */
/* alg_call_init_if_unset: Calls the first function of a method record on an object, with the given argument, when the object exists and has no value at +0xC yet. Returns 0x212 for a null object, 0x20E when it is already set, else the function's result.
 * Parameters: arg0 the object, arg1 the method record, arg2 the argument. */
s32 func_L39_00508470(void *obj, s32 (**methods)(void *, s32), s32 arg) {
    if (obj == 0) {
        return 0x212;
    }
    if (*(s32 *)((u8 *)obj + 0xC) != 0) {
        return 0x20E;
    }
    return (*methods)(obj, arg);
}
/* localdecomp:end func_L39_00508470 */

/* localdecomp:start func_L39_005084A8 */
s32 func_L39_004F5F38(void);
s32 func_L39_004F5EA0(void *, void *, s32);

typedef struct {
    s32 unk0;
    s32 (*unk4)(void *, void *);
} S_005084A8;

/* alg_fetch_or_make_entry: Returns the cached entry for a method on an object, making it when absent: calls the method's constructor (+4) and stores the result as an entry of the object. Returns 0x212 for a null object, 0x211 when the object has no data at +0xC, 0 when the entry exists or was made, or the constructor's error.
 * Parameters: arg0 the object, arg1 receives the entry, arg2 the method record. */
s32 func_L39_005084A8(void *obj, s32 *out_entry, S_005084A8 *method) {
    s32 status;

    if (obj == 0) {
        return 0x212;
    }
    if (*(s32 *)((u8 *)obj + 0xC) == 0) {
        return 0x211;
    }
    if (func_L39_004F5F38() == 0) {
        return 0;
    }
    status = method->unk4(out_entry, obj);
    if (status != 0) {
        return status;
    }
    return func_L39_004F5EA0(obj, method, *out_entry);
}
/* localdecomp:end func_L39_005084A8 */

/* localdecomp:start func_L39_00508540 */
extern s32 func_L39_004F6060(void *, s32 **, s32);
extern u8 D_L39_0046E9C8[];

/* alg_register_pair: Adds a pool record with two words (arg1 and arg2) as the entry D_L39_0046E9C8 of the context. Returns 0 or an error code.
 * Parameters: arg0 the context, arg1 and arg2 the words. */
s32 func_L39_00508540(void *ctx, s32 first, s32 second)
{
    s32 *rec;
    s32 status;

    status = func_L39_004F6060(ctx, &rec, 8);
    if (status != 0) {
        return status;
    }
    rec[0] = first;
    rec[1] = second;
    return ((s32 (*)(void *, void *, s32 *))func_L39_004F5EA0)(ctx, D_L39_0046E9C8, rec);
}
/* localdecomp:end func_L39_00508540 */

/* localdecomp:start func_L39_005085B0 */
/* des_set_odd_parity: Gives each of 8 key bytes odd parity: counts the one bits in the top seven bits of each byte and sets or clears the lowest bit so the byte has an odd number of bits.
 * Parameter arg0 is the 8-byte key. */
void func_L39_005085B0(u8 *key) {
    u32 i;

    for (i = 0; i < 8; i++) {
        u8 *byte_ptr = key + i;
        u32 bits = 0;
        u32 bit = 0x80;
        u8 value = *byte_ptr;

        do {
            if (value & bit) {
                bits++;
            }
            bit >>= 1;
        } while (bit >= 2);
        if (bits & 1) {
            *byte_ptr &= 0xFE;
        } else {
            *byte_ptr |= 1;
        }
    }
}
/* localdecomp:end func_L39_005085B0 */

/* localdecomp:start func_L39_00508620 */
void func_L39_004F7510(void *, void *, s32);
s32 func_L39_004F7560(void *, void *, s32);
extern void func_L39_004F74E8(void *, s32, s32);

/* des_check_key_parity_status: Checks that a copy of an 8-byte DES key with odd parity applied equals the key itself, i.e. the key already has odd parity. Returns 0 when it does, 0x21E when not. The temporary copy is wiped.
 * Parameter arg0 is the key. */
s32 func_L39_00508620(void *key) {
    u8 fixed[8];
    s32 status;

    func_L39_004F7510(fixed, key, 8);
    func_L39_005085B0(fixed);
    if (func_L39_004F7560(fixed, key, 8) != 0) {
        status = 0x21E;
    } else {
        status = 0;
    }
    func_L39_004F74E8(fixed, 0, 8);
    return status;
}
/* localdecomp:end func_L39_00508620 */

LINKER_REMNANT("asm/levels", func_L39_00508688);

/* localdecomp:start func_L39_00508690 */
typedef struct { void *type; u8 pad4[0xC]; void *data; } Item_00508690;
typedef struct { u8 pad0[0x10]; s32 *data; } Inner_00508690;
typedef struct { u8 pad0[0x10]; Inner_00508690 *inner; } Ctx_00508690;
extern u8 D_L39_0046F010[];
/* alg_build_key_usage_table: Fills the table of a context from a null-terminated item list: marks the last two entries as -1, finds the item of type D_L39_0046F010 and copies the 1 marks of its table, skipping one position after each item of the given type, until a -1 ends it. Returns 0.
 * Parameters: ctx the context, n the table size, items the list, type the item type. */
s32 func_L39_00508690(Ctx_00508690 *ctx, s32 size, Item_00508690 **items, void *wanted_type) {
    s32 *table;
    s32 *marks;
    Item_00508690 *item;
    s32 i, j;

    table = ctx->inner->data;
    table[size - 1] = table[size - 2] = -1;
    i = 0;
    for (;;) {
        item = items[i];
        i++;
        if (item == 0) {
            return 0;
        }
        if (item->type == D_L39_0046F010) {
            i = 0;
            j = 0;
            marks = ((Inner_00508690 *)item->data)->data;
            goto test;
        }
    }
body:
    if (marks[i] == 1) {
        table[j] = marks[i];
    }
    i++;
    j++;
    if (items[i]->type == wanted_type) {
        j++;
    }
test:
    if (marks[i] != -1) {
        goto body;
    }
    return 0;
}
/* localdecomp:end func_L39_00508690 */
