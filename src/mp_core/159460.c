#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0015B0A8(void *);
extern s32 func_00159698(void *, const char *, u32);
extern s32 func_0015AD10(void *);
/* --- end of declarations from other files --- */

typedef struct XmlAllocation {
    void *ptr;
    u32 size;
} XmlAllocation;

typedef struct XmlHeap {
    XmlAllocation allocs[0x1000];
    u32 capacity;
    u32 used;
} XmlHeap;

extern const char D_001B8690[];
extern const char D_001B86C8[];
extern const char D_001B8768[];
extern const char D_001B87F8[];
extern const char D_001B8808[];
extern const char D_001B8838[];
extern s32 func_0011E718(const char *format, ...);
extern s32 func_00152150(void *out, unsigned long size);
extern s32 func_001521C0(void *slot);

/* localdecomp:start func_00159460 */
s32 func_00159460(XmlHeap *heap, void **out, u32 size)
{
    u32 i;
    s32 status;

    if (heap->capacity >= heap->used + size) {
        for (i = 0; i < 0x1000; i++) {
            if (heap->allocs[i].ptr == 0) {
                status = func_00152150(out, size);
                if (status) {
                    func_0011E718(D_001B8690, D_001B86C8, 410, D_001B8768);
                    return 2;
                }
                if (*out == 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 411, D_001B87F8);
                    return 2;
                }
                heap->allocs[i].ptr = *out;
                heap->allocs[i].size = size;
                heap->used += size;
                return status;
            }
        }
    }
    return 2;
}
/* localdecomp:end func_00159460 */
/* localdecomp:start func_001595A0 */
s32 func_001595A0(XmlHeap *heap, void **ptr)
{
    u32 i;

    for (i = 0; i < 0x1000; i++) {
        if (*ptr == heap->allocs[i].ptr) {
            func_001521C0(ptr);
            heap->used -= heap->allocs[i].size;
            *ptr = 0;
            heap->allocs[i].ptr = 0;
            heap->allocs[i].size = 0;
            break;
        }
    }
    if (*ptr) {
        if (D_001B8808) {
            func_0011E718(D_001B8690, D_001B86C8, 443, D_001B8838);
        }
        func_001521C0(ptr);
    }
    return 0;
}
/* localdecomp:end func_001595A0 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00159698);

extern char D_001B8750[];
extern char D_001B8A60[];
extern s32 func_0011E718(const char *, ...);
extern char D_001B8A70[];

/* localdecomp:start func_0015AA28 */
s32 func_0015AA28(TreeContext *list, TreeNode *entry) {
    if (list == 0) {
        func_0011E718(D_001B8690, D_001B86C8, 939, D_001B8750);
        return 3;
    }
    if (entry == 0) {
        func_0011E718(D_001B8690, D_001B86C8, 940, D_001B8A60);
        return 3;
    }
    if (list->count < 256) {
        list->entries[list->count] = entry;
        list->count++;
        return 0;
    }
    return 5;
}
/* localdecomp:end func_0015AA28 */

/* localdecomp:start func_0015AAD8 */
s32 func_0015AAD8(TreeContext *stack, TreeNode **out) {
    if (!out) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3C0, D_001B8A70);
        return 3;
    }
    *out = 0;
    if (!stack) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3C2, D_001B8750);
        return 3;
    }
    if (stack->count) {
        stack->count--;
        *out = stack->entries[stack->count];
        stack->entries[stack->count] = 0;
    }
    return 0;
}
/* localdecomp:end func_0015AAD8 */

/* localdecomp:start func_0015AB90 */
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern const char D_001B87E0[];
extern const char D_001B8A80[];
extern const char D_001B8A98[];

s32 func_0015AB90(void *heap, TreeNode *node, TreeNode *child) {
    TreeNode **children = 0;
    s32 status;

    if (!heap) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3D6, D_001B8750);
        return 3;
    }
    if (!node) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3D7, D_001B8A80);
        return 3;
    }
    if (!child) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3D8, D_001B8A98);
        return 3;
    }
    status = func_00159460(heap, (void **)&children, (node->childCount + 1) * 4);
    if (status) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3DD, D_001B87E0);
        return status;
    }
    func_0011D380(children, node->children, node->childCount * 4);
    children[node->childCount] = child;
    node->childCount++;
    if (func_001595A0(heap, (void **)&node->children)) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3E8, D_001B87E0);
    }
    node->children = children;
    return 0;
}
/* localdecomp:end func_0015AB90 */

extern s32 func_0015AAD8(TreeContext *, TreeNode **);
extern s32 func_0015AA28(TreeContext *, TreeNode *);
extern const char D_001B87E0[];
extern const char D_001B8AB0[];
extern const char D_001B8AD0[];

/* localdecomp:start func_0015AD10 */
s32 func_0015AD10(void *context) {
    TreeContext *ctx = context;
    TreeNode *node = 0;
    TreeNode *previous = 0;
    s32 result;
    u32 index;
    u32 i;

    result = func_0015AAD8(ctx, &node);
    if (result) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3FB, D_001B87E0);
        return result;
    }
    while (node) {
        result = func_0015AAD8(ctx, &node);
        if (result) {
            func_0011E718(D_001B8690, D_001B86C8, 0x3FF, D_001B87E0);
            return result;
        }
    }
    if (!ctx->root) {
        return 0;
    }
    if (ctx->onEnter)
        ctx->onEnter(ctx->root->id, ctx->root->name, ctx->userData);
    result = func_0015AA28(ctx, ctx->root);
    if (result) {
        func_0011E718(D_001B8690, D_001B86C8, 0x40B, D_001B87E0);
        return result;
    }
    do {
        result = func_0015AAD8(ctx, &node);
        if (result) {
            func_0011E718(D_001B8690, D_001B86C8, 0x40F, D_001B87E0);
            return result;
        }
        if (!node)
            break;
        index = 0;
        for (i = 0; i < node->childCount; i++) {
            if (previous == node->children[i]) {
                index = i + 1;
                break;
            }
        }
        if (index < node->childCount) {
            result = func_0015AA28(ctx, node);
            if (result) {
                func_0011E718(D_001B8690, D_001B86C8, 0x41E, D_001B87E0);
                return result;
            }
            if (node->children[index]->type == 1 && ctx->onEnter) {
                ctx->onEnter(node->children[index]->id, node->children[index]->name, ctx->userData);
            } else if (node->children[index]->type == 2 && ctx->onValue) {
                ctx->onValue(node->children[index]->id, node->children[index]->value, ctx->userData);
            }
            result = func_0015AA28(ctx, node->children[index]);
            if (result) {
                func_0011E718(D_001B8690, D_001B86C8, 0x42E, D_001B87E0);
                return result;
            }
        } else if (index == node->childCount) {
            if (node->type == 1 && ctx->onLeave)
                ctx->onLeave(node->id, ctx->userData);
            previous = node;
        } else {
            if (D_001B8AB0) {
                func_0011E718(D_001B8690, D_001B86C8, 0x43E, D_001B8AD0);
            }
            return 0;
        }
    } while (node);
    return 0;
}
/* localdecomp:end func_0015AD10 */

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0015B0A8);


/* localdecomp:start func_0015B378 */
s32 func_0015B378(void *session, u32 *result) {
    if (!result) {
        func_0011E718(D_001B8690, D_001B86C8, 1167, D_001B8A70);
        return 2;
    }
    *result = 0;
    return func_00159460(session, (void **)result, 276);
}
/* localdecomp:end func_0015B378 */

typedef struct XmlNode {
    s32 type;
    char *name;
    u32 length;
    char *attributes[64];
    char *text;
} XmlNode;

typedef struct XmlTextParser {
    u8 pad0000[0x8414];
    char text[0x800];
    u32 textLength;
} XmlTextParser;

extern void *func_0011D380(void *dst, const void *src, u32 size);

/* localdecomp:start func_0015B3D0 */
s32 func_0015B3D0(void *heap, XmlNode *node) {
    u32 i;

    if (node != 0) {
        if (node->name) {
            func_001595A0(heap, (void **)&node->name);
        }
        for (i = 0; i < 64; i++) {
            if (node->attributes[i]) {
                func_001595A0(heap, (void **)&node->attributes[i]);
            }
        }
        if (node->text) {
            func_001595A0(heap, (void **)&node->text);
        }
        func_001595A0(heap, (void **)&node);
    }
    return 0;
}
/* localdecomp:end func_0015B3D0 */
/* localdecomp:start func_0015B480 */
s32 func_0015B480(XmlTextParser *parser, XmlNode *node)
{
    s32 status;

    status = func_00159460((XmlHeap *)parser, (void **)&node->name, parser->textLength + 1);
    if (status) {
        func_0011E718(D_001B8690, D_001B86C8, 1218, D_001B87E0);
        return status;
    }
    node->length = parser->textLength;
    node->type = 2;
    func_0011D380(node->name, parser->text, parser->textLength);
    parser->text[0] = 0;
    parser->textLength = 0;
    return 0;
}
/* localdecomp:end func_0015B480 */
/* localdecomp:start func_0015B560 */
s32 func_0015B560(XmlTextParser *parser, XmlNode *node)
{
    s32 status;

    status = func_00159460((XmlHeap *)parser, (void **)&node->name, parser->textLength + 1);
    if (status) {
        func_0011E718(D_001B8690, D_001B86C8, 1240, D_001B87E0);
        return status;
    }
    node->length = parser->textLength;
    node->type = 1;
    func_0011D380(node->name, parser->text, parser->textLength);
    parser->text[0] = 0;
    parser->textLength = 0;
    return 0;
}
/* localdecomp:end func_0015B560 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0015B640);
