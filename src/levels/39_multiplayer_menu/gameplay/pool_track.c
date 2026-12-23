#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004F4E58.c, which this file was cut from */
typedef struct CryptoHandle { u8 pad[0x30]; s32 *a; struct CryptoHandle *b; } CryptoHandle;

/* declared by functions of L39_004F5DA0.c, which this file was cut from */
extern void mem_clear_12(void *);
extern void mem_set_checked(void *, s32, s32);

/* declared by functions of L39_004F5F38.c, which this file was cut from */
extern void lib_free(void *);
extern void *lib_malloc(void *n);
extern void mem_copy_checked(void *dst, const void *src, u32 n);
extern s32 pool_track(void *, void *, void *, s32);

/* localdecomp:start func_L39_004F6198 */
typedef struct PoolEntry {
    s32 ptr;
    s32 size;
    s32 free_fn;
} PoolEntry;
typedef struct PoolList {
    u32 count;
    u32 cap;
    PoolEntry *data;
} PoolList;
extern void *lib_malloc(void *n);
extern void mem_copy_checked(void *dst, const void *src, u32 n);
extern void lib_free(void *);

/* pool_track: Appends ptr record (ptr, size, free_fn) to ptr growable list: when it is full, the capacity grows by 10 entries (12 bytes each) and the old entries are copied over.
 * Parameters: arg is the list (count, capacity, array), ptr, size, free_fn the entry fields. Returns 0, or 0x206 when the allocation fails. */
s32 pool_track(void *list_raw, void *ptr, void *size, s32 free_fn)
{
    PoolList *list = list_raw;
    PoolEntry *new_data;
    u32 new_cap;
    u32 used;

    used = list->count;
    if (list->cap < used + 1) {
        new_cap = used + 10;
        new_data = lib_malloc((void *)(new_cap * sizeof(PoolEntry)));
        if (new_data == 0) {
            return 0x206;
        }
        mem_copy_checked(new_data, list->data, list->count * sizeof(PoolEntry));
        lib_free(list->data);
        list->data = new_data;
        list->cap = new_cap;
        used = list->count;
    }
    list->data[used].ptr = (s32)ptr;
    list->data[list->count].size = (s32)size;
    list->data[list->count++].free_fn = free_fn;
    return 0;
}
/* localdecomp:end func_L39_004F6198 */
