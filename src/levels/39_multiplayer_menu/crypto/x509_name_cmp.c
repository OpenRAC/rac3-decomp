#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004F16C0 */
typedef struct X509NameValue {
    /* 0x00 */ s32 len;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ void *data;
} X509NameValue;
typedef struct X509NameEntry {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ void *object;
    /* 0x08 */ X509NameValue *value;
    /* 0x0C */ s32 set_index;
} X509NameEntry;
typedef struct X509NameEntryStack {
    /* 0x00 */ s32 count;
    /* 0x04 */ X509NameEntry **items;
} X509NameEntryStack;
typedef struct X509Name {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ X509NameEntryStack *list;
} X509Name;

extern s32 mp_memcmp(void *, void *, s32);
extern s32 obj_cmp_encoding(void *, void *);

/*
 * Compare the names by entry count, values and set indices, then object identifiers. Return the
 * signed ordering or zero if equal.
 */
s32 x509_name_cmp(X509Name *left, X509Name *right) {
    s32 i;
    s32 order;
    X509NameEntry *first;
    X509NameEntry *second;

    /* Both passes compare entries in reverse order, starting with the last name component. */
    if (left->list->count != right->list->count) {
        return left->list->count - right->list->count;
    }
    for (i = left->list->count - 1; i >= 0; i--) {
        first = left->list->items[i];
        second = right->list->items[i];
        order = first->value->len - second->value->len;
        if (order != 0) {
            return order;
        }
        order = mp_memcmp(first->value->data, second->value->data, first->value->len);
        if (order != 0) {
            return order;
        }
        order = first->set_index - second->set_index;
        if (order != 0) {
            return order;
        }
    }
    for (i = left->list->count - 1; i >= 0; i--) {
        first = left->list->items[i];
        second = right->list->items[i];
        order = obj_cmp_encoding(first->object, second->object);
        if (order != 0) {
            return order;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004F16C0 */
