#include "common.h"

/* declared by functions of L39_004F4E58.c, which this file was cut from */
typedef struct S_004F4FD8 { u8 pad[0x30]; s32 *a; struct S_004F4FD8 *b; } S_004F4FD8;

/* declared by functions of L39_004F5DA0.c, which this file was cut from */
extern void func_L39_004F5F80(void *);
extern void func_L39_004F74E8(void *, s32, s32);

/* localdecomp:start func_L39_004F5F38 */
typedef struct E_004F5F38 { s32 key; s32 value; } E_004F5F38;
typedef struct T_004F5F38 { u8 pad[0xC]; u32 count; E_004F5F38 *entries; } T_004F5F38;

/* entry_list_find: Looks up key in a crypto context's entry list and stores the matching value in *out.
 * Parameters: t is the context, out receives the value, key the key. Returns 0, or 0x217 when the key is not found. */
s32 func_L39_004F5F38(T_004F5F38 *ctx, s32 *out, s32 key) {
    u32 index;

    for (index = 0; index < ctx->count; index++) {
        if (ctx->entries[index].key == key) {
            *out = ctx->entries[index].value;
            return 0;
        }
    }
    return 0x217;
}
/* localdecomp:end func_L39_004F5F38 */

/* localdecomp:start func_L39_004F5F80 */
extern void func_L39_004F74E8(void *, s32, s32);

/* mem_clear_12: Zeroes 0xC bytes at p (the head of a crypto context). */
void func_L39_004F5F80(void *dst) {
    func_L39_004F74E8(dst, 0, 0xC);
}
/* localdecomp:end func_L39_004F5F80 */

/* localdecomp:start func_L39_004F5FA0 */
extern void func_L39_004F5FC8(void *);
extern void func_L39_004F7620(void *);

/* pool_destroy: Frees every tracked allocation of a context's pool (func_L39_004F5FC8) and then the pool's entry array at +8.
 * Parameter p is the pool. */
void func_L39_004F5FA0(u8 *pool) {
    func_L39_004F5FC8(pool);
    func_L39_004F7620(*(void **)(pool + 8));
}
/* localdecomp:end func_L39_004F5FA0 */

/* localdecomp:start func_L39_004F5FC8 */
typedef struct E_004F5FC8 { void *ptr; void *arg; void (*free_fn)(void *); } E_004F5FC8;
typedef struct S_004F5FC8 { s32 n; s32 pad; E_004F5FC8 *e; } S_004F5FC8;
extern void func_L39_004F7620(void *);

/* pool_free_all: Walks a pool's tracked allocations and releases each: through its own free callback when it has one, otherwise by wiping the stated number of bytes and freeing it. The count is then reset to 0.
 * Parameter arg is the pool (count at +0, entry array at +8; each entry holds pointer, size or argument and callback). */
void func_L39_004F5FC8(void *pool) {
    S_004F5FC8 *list = pool;
    u32 remaining = list->n;
    E_004F5FC8 *entry = list->e;

    while (remaining-- > 0) {
        if (entry->ptr != 0) {
            if (entry->free_fn != 0) {
                entry->free_fn(entry->ptr);
            } else {
                func_L39_004F74E8(entry->ptr, 0, (s32)entry->arg);
                func_L39_004F7620(entry->ptr);
            }
            entry->ptr = 0;
        }
        entry++;
    }
    list->n = 0;
}
/* localdecomp:end func_L39_004F5FC8 */

/* localdecomp:start func_L39_004F6060 */
/* written here: allocate *a1 = alloc(a2); on failure 0x206, else the sibling call to 004F6130 */
extern void *func_L39_004F7590(void *n);
extern s32 func_L39_004F6130(void *a0, void **a1, void *a2);

/* pool_alloc: Allocates a buffer of a2 bytes (func_L39_004F7590) and tracks it in the pool a0 (func_L39_004F6130). Stores the pointer in *a1.
 * Returns 0x206 when the allocation fails, otherwise the result of func_L39_004F6130. */
s32 func_L39_004F6060(void *pool, void **out, void *size)
{
    void *buf = func_L39_004F7590(size);
    *out = buf;
    if (buf == 0) {
        return 0x206;
    }
    return func_L39_004F6130(pool, out, size);
}
/* localdecomp:end func_L39_004F6060 */

/* localdecomp:start func_L39_004F60D8 */
extern void func_L39_004F7510(void *dst, const void *src, u32 n);

/* pool_alloc_copy: Allocates a tracked buffer of d bytes in pool a and copies d bytes from c into it; the new pointer goes in *b.
 * Returns 0 or the allocation error. */
s32 func_L39_004F60D8(void *pool, s32 *out, void *src, void *size) {
    s32 err = func_L39_004F6060(pool, (void **)out, size);
    if (err != 0) {
        return err;
    }
    func_L39_004F7510((void *)*out, src, (u32)size);
    return 0;
}
/* localdecomp:end func_L39_004F60D8 */

/* localdecomp:start func_L39_004F6130 */
extern s32 func_L39_004F6198(void *, void *, void *, s32);
extern void func_L39_004F7620(void *);

/* pool_track_or_free: Adds the buffer *a1 (a2 bytes) to the pool a0 through func_L39_004F6198. When that fails, the buffer is wiped, freed and *a1 set to 0.
 * Returns 0 or the error code. */
s32 func_L39_004F6130(void *pool, void **buf_ptr, void *size)
{
    s32 err = func_L39_004F6198(pool, *buf_ptr, size, 0);
    if (err == 0) {
        return err;
    }
    func_L39_004F74E8(*buf_ptr, 0, (s32)size);
    func_L39_004F7620(*buf_ptr);
    *buf_ptr = 0;
    return err;
}
/* localdecomp:end func_L39_004F6130 */
