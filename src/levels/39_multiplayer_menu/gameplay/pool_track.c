#include "common.h"

/* declared by functions of L39_004F4E58.c, which this file was cut from */
typedef struct S_004F4FD8 { u8 pad[0x30]; s32 *a; struct S_004F4FD8 *b; } S_004F4FD8;

/* declared by functions of L39_004F5DA0.c, which this file was cut from */
extern void func_L39_004F5F80(void *);
extern void func_L39_004F74E8(void *, s32, s32);

/* declared by functions of L39_004F5F38.c, which this file was cut from */
extern void func_L39_004F7620(void *);
extern void *func_L39_004F7590(void *n);
extern void func_L39_004F7510(void *dst, const void *src, u32 n);
extern s32 func_L39_004F6198(void *, void *, void *, s32);

/* localdecomp:start func_L39_004F6198 */
typedef struct E_004F6198 {
    s32 ptr;
    s32 size;
    s32 free_fn;
} E_004F6198;
typedef struct V_004F6198 {
    u32 count;
    u32 cap;
    E_004F6198 *data;
} V_004F6198;
extern void *func_L39_004F7590(void *n);
extern void func_L39_004F7510(void *dst, const void *src, u32 n);
extern void func_L39_004F7620(void *);

/* pool_track: Appends ptr record (ptr, size, free_fn) to ptr growable list: when it is full, the capacity grows by 10 entries (12 bytes each) and the old entries are copied over.
 * Parameters: arg is the list (count, capacity, array), ptr, size, free_fn the entry fields. Returns 0, or 0x206 when the allocation fails. */
s32 func_L39_004F6198(void *list_raw, void *ptr, void *size, s32 free_fn)
{
    V_004F6198 *list = list_raw;
    E_004F6198 *new_data;
    u32 new_cap;
    u32 used;

    used = list->count;
    if (list->cap < used + 1) {
        new_cap = used + 10;
        new_data = func_L39_004F7590((void *)(new_cap * sizeof(E_004F6198)));
        if (new_data == 0) {
            return 0x206;
        }
        func_L39_004F7510(new_data, list->data, list->count * sizeof(E_004F6198));
        func_L39_004F7620(list->data);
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
