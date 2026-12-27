#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_0050CC00.c, which this file was cut from */
extern s32 typed_entry_list_append(void *, void *, void *, s32, void *);

/* localdecomp:start func_L39_0050CC90 */
typedef struct TypedEntry {
    /* 0x00 */ s32 value;
    /* 0x04 */ void *data;
    /* 0x08 */ void *type;
    /* 0x0C */ void *flag;
} TypedEntry;
typedef struct TypedEntryList {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u32 count;
    /* 0x08 */ u32 cap;
    /* 0x0C */ TypedEntry **arr;
} TypedEntryList;
extern void *lib_malloc(s32);
extern void mem_set_checked(void *, s32, s32);
extern void mem_copy_checked(void *, void *, s32);
extern void lib_free(void *);

/*
 * entry_list_append: Appends one entry (value, data, type, flag) to a growable array of entry
 * records, growing it in steps of 10 records (16 bytes each) when full. A type of 0x1F needs a
 * flag. Parameters: a0 the list (count at +4, capacity at +8, array), type, flag, a the value, b
 * the data. Returns 0, 0x804 for a bad type or 0x803 when out of memory.
 */
s32 typed_entry_list_append(void *list, void *type, void *flag, s32 value, void *data) {
    TypedEntryList *obj = list;
    u32 newcap;
    u32 bytes;
    TypedEntry **p;
    TypedEntry *q;

    if ((s32)type == 0x1F && flag == 0) {
        return 0x804;
    }
    if (obj->count >= obj->cap) {
        newcap = obj->cap + 10;
        bytes = newcap * 4;
        if (bytes < obj->cap * 4) {
            return 0x803;
        }
        p = lib_malloc(bytes);
        if (p == 0) {
            return 0x803;
        }
        mem_set_checked(p, 0, bytes);
        mem_copy_checked(p, obj->arr, obj->cap * 4);
        lib_free(obj->arr);
        obj->arr = p;
        while (obj->cap < newcap) {
            q = lib_malloc(0x10);
            obj->arr[obj->cap] = q;
            if (q == 0) {
                return 0x803;
            }
            obj->cap++;
        }
    }
    obj->arr[obj->count]->value = value;
    obj->arr[obj->count]->data = data;
    obj->arr[obj->count]->type = type;
    obj->arr[obj->count]->flag = flag;
    obj->count++;
    return 0;
}
/* localdecomp:end func_L39_0050CC90 */
