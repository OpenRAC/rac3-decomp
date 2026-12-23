#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004F4E58.c, which this file was cut from */
typedef struct S_004F4FD8 { u8 pad[0x30]; s32 *a; struct S_004F4FD8 *b; } S_004F4FD8;

/* declared by functions of L39_004F5DA0.c, which this file was cut from */
extern void mem_clear_12(void *);
extern void mem_set_checked(void *, s32, s32);

/* localdecomp:start func_L39_004F5F38 */
typedef struct CryptoEntry { s32 key; s32 value; } CryptoEntry;
typedef struct CryptoEntryList { u8 pad[0xC]; u32 count; CryptoEntry *entries; } CryptoEntryList;

/* entry_list_find: Looks up key in a crypto context's entry list and stores the matching value in *out.
 * Parameters: t is the context, out receives the value, key the key. Returns 0, or 0x217 when the key is not found. */
s32 entry_list_find(CryptoEntryList *ctx, s32 *out, s32 key) {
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
extern void mem_set_checked(void *, s32, s32);

/* mem_clear_12: Zeroes 0xC bytes at p (the head of a crypto context). */
void mem_clear_12(void *dst) {
    mem_set_checked(dst, 0, 0xC);
}
/* localdecomp:end func_L39_004F5F80 */

/* localdecomp:start func_L39_004F5FA0 */
extern void pool_free_all(void *);
extern void lib_free(void *);

/* pool_destroy: Frees every tracked allocation of a context's pool (`pool_free_all`) and then the pool's entry array at +8.
 * Parameter p is the pool. */
void pool_destroy(u8 *pool) {
    pool_free_all(pool);
    lib_free(*(void **)(pool + 8));
}
/* localdecomp:end func_L39_004F5FA0 */

/* localdecomp:start func_L39_004F5FC8 */
typedef struct CryptoPoolAllocation { void *ptr; void *arg; void (*free_fn)(void *); } CryptoPoolAllocation;
typedef struct CryptoPool { s32 n; s32 pad; CryptoPoolAllocation *e; } CryptoPool;
extern void lib_free(void *);

/* pool_free_all: Walks a pool's tracked allocations and releases each: through its own free callback when it has one, otherwise by wiping the stated number of bytes and freeing it. The count is then reset to 0.
 * Parameter arg is the pool (count at +0, entry array at +8; each entry holds pointer, size or argument and callback). */
void pool_free_all(void *pool) {
    CryptoPool *list = pool;
    u32 remaining = list->n;
    CryptoPoolAllocation *entry = list->e;

    while (remaining-- > 0) {
        if (entry->ptr != 0) {
            if (entry->free_fn != 0) {
                entry->free_fn(entry->ptr);
            } else {
                mem_set_checked(entry->ptr, 0, (s32)entry->arg);
                lib_free(entry->ptr);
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
extern void *lib_malloc(void *n);
extern s32 pool_track_or_free(void *a0, void **a1, void *a2);

/* pool_alloc: Allocates a buffer of a2 bytes (`lib_malloc`) and tracks it in the pool a0 (`pool_track_or_free`). Stores the pointer in *a1.
 * Returns 0x206 when the allocation fails, otherwise the result of `pool_track_or_free`. */
s32 pool_alloc(void *pool, void **out, void *size)
{
    void *buf = lib_malloc(size);
    *out = buf;
    if (buf == 0) {
        return 0x206;
    }
    return pool_track_or_free(pool, out, size);
}
/* localdecomp:end func_L39_004F6060 */

/* localdecomp:start func_L39_004F60D8 */
extern void mem_copy_checked(void *dst, const void *src, u32 n);

/* pool_alloc_copy: Allocates a tracked buffer of d bytes in pool a and copies d bytes from c into it; the new pointer goes in *b.
 * Returns 0 or the allocation error. */
s32 pool_alloc_copy(void *pool, s32 *out, void *src, void *size) {
    s32 err = pool_alloc(pool, (void **)out, size);
    if (err != 0) {
        return err;
    }
    mem_copy_checked((void *)*out, src, (u32)size);
    return 0;
}
/* localdecomp:end func_L39_004F60D8 */

/* localdecomp:start func_L39_004F6130 */
extern s32 pool_track(void *, void *, void *, s32);
extern void lib_free(void *);

/* pool_track_or_free: Adds the buffer *a1 (a2 bytes) to the pool a0 through `pool_track`. When that fails, the buffer is wiped, freed and *a1 set to 0.
 * Returns 0 or the error code. */
s32 pool_track_or_free(void *pool, void **buf_ptr, void *size)
{
    s32 err = pool_track(pool, *buf_ptr, size, 0);
    if (err == 0) {
        return err;
    }
    mem_set_checked(*buf_ptr, 0, (s32)size);
    lib_free(*buf_ptr);
    *buf_ptr = 0;
    return err;
}
/* localdecomp:end func_L39_004F6130 */
