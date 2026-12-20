#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017B898();
/* --- end of declarations from other files --- */

/* A node of the resource's circular lists. */
typedef struct Node_17B898 {
    struct Node_17B898 *next;
    struct Node_17B898 *prev;
    u32 pad08;
    void *data;
} Node_17B898;

typedef struct {
    u32 pad00[2];
    s32 count08;
    s32 count0C;
    Node_17B898 *list10;
    Node_17B898 *list14;
    s32 count18;
    s32 count1C;
    s32 field20;
    Node_17B898 *list24;
    Node_17B898 *list28;
    void *field2C;
} Resource_17B898;

extern void func_00178538(void *);
extern void func_0017C538(void *);
extern s32 func_001521C0(void *);

/* localdecomp:start func_0017B898 */
/* Frees a resource: releases field2C, empties its four lists (the data of the first two through
 * func_0017C538, of the last two through func_00178538), freeing each node, then the resource
 * itself. The second and fourth lists count their node down after unlinking it, the others in
 * between: retail's loads differ. */
void func_0017B898(Resource_17B898 *resource) {
    Node_17B898 *node;
    Node_17B898 *other;

    if (resource->field2C != 0) {
        func_00178538(resource->field2C);
        resource->field2C = 0;
        resource->field20 = 0;
    }
    while ((node = resource->list14) != 0) {
        node->prev->next = node->next;
        resource->count0C--;
        node->next->prev = node->prev;
        resource->list14 = resource->list14->prev;
        if (resource->list14 == node) {
            resource->list14 = 0;
        }
        func_0017C538(node->data);
        func_001521C0(&node);
    }
    while ((node = resource->list10) != 0) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        resource->count08--;
        resource->list10 = resource->list10->prev;
        if (resource->list10 == node) {
            resource->list10 = 0;
        }
        func_0017C538(node->data);
        func_001521C0(&node);
    }
    while ((other = resource->list28) != 0) {
        other->prev->next = other->next;
        resource->count1C--;
        other->next->prev = other->prev;
        resource->list28 = resource->list28->prev;
        if (resource->list28 == other) {
            resource->list28 = 0;
        }
        func_00178538(other->data);
        func_001521C0(&other);
    }
    while ((other = resource->list24) != 0) {
        other->prev->next = other->next;
        other->next->prev = other->prev;
        resource->count18--;
        resource->list24 = resource->list24->prev;
        if (resource->list24 == other) {
            resource->list24 = 0;
        }
        func_00178538(other->data);
        func_001521C0(&other);
    }
    func_001521C0(&resource);
}
/* localdecomp:end func_0017B898 */
