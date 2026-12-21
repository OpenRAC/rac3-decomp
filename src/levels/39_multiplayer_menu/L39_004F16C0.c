#include "common.h"

/* localdecomp:start func_L39_004F16C0 */
typedef struct Key_004F16C0 { s32 len; s32 pad4; void *data; } Key_004F16C0;
typedef struct Item_004F16C0 { s32 pad0; void *object; Key_004F16C0 *value; s32 set_index; } Item_004F16C0;
typedef struct List_004F16C0 { s32 count; Item_004F16C0 **items; } List_004F16C0;
typedef struct X509NameCmpView_004F16C0 { s32 pad0; List_004F16C0 *list; } X509NameCmpView_004F16C0;

extern s32 func_0011D2EC(void *, void *, s32);
extern s32 func_L39_004E0E98(void *, void *);

/* x509_name_cmp: Compare the names by entry count, values and set indices, then object
 * identifiers. Return the signed ordering or zero if equal. */
s32 func_L39_004F16C0(X509NameCmpView_004F16C0 *left, X509NameCmpView_004F16C0 *right) {
    s32 i;
    s32 order;
    Item_004F16C0 *first;
    Item_004F16C0 *second;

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
        order = func_0011D2EC(first->value->data, second->value->data, first->value->len);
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
        order = func_L39_004E0E98(first->object, second->object);
        if (order != 0) {
            return order;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004F16C0 */
