/* Near miss of func_0015B0A8 (src/mp_core/159460.c), flags @ee296 @eeas -O2 -G0 (the file's
   line): 91 diff (tools/check.py --target mp_core).
   What differs: one instruction. Before the search for `previous` among the node's children
   the original tests `sltu $v0, $s0, $v0` (result, known 0 there, against childCount) and
   then `beqz`; this C tests the count with `beqz` alone, as func_0015AD10 (matched, same
   file, same loop) also does. Everything after is one word earlier, so `@eeas`'s label
   padding differs too. Starting the loop from result, `index = i = 0`, the order and signedness
   of the locals give the same code.
   It is func_0015AD10's walk with the callbacks replaced by a free: it empties the stack,
   then visits the tree depth first and frees each node (func_0015B3D0) once all its children
   are done. The declarations below are the ones 159460.c already has. */
#include "common.h"
#include "structs/mp_dme_item.h"

extern const char D_001B8690[];
extern const char D_001B86C8[];
extern const char D_001B87E0[];
extern const char D_001B8AB0[];
extern const char D_001B8AD0[];
extern s32 func_0011E718(const char *format, ...);
extern s32 func_0015AA28(TreeContext *list, TreeNode *entry);
extern s32 func_0015AAD8(TreeContext *stack, TreeNode **out);
extern s32 func_0015B3D0(void *heap, void *node);

/* Frees every node of the context's tree. */
s32 func_0015B0A8(void *context) {
    TreeContext *ctx = context;
    TreeNode *node = 0;
    TreeNode *previous = 0;
    s32 result;
    u32 index;
    u32 i;

    result = func_0015AAD8(ctx, &node);
    if (result) {
        func_0011E718(D_001B8690, D_001B86C8, 0x454, D_001B87E0);
        return result;
    }
    while (node) {
        result = func_0015AAD8(ctx, &node);
        if (result) {
            func_0011E718(D_001B8690, D_001B86C8, 0x458, D_001B87E0);
            return result;
        }
    }
    if (!ctx->root) {
        return 0;
    }
    result = func_0015AA28(ctx, ctx->root);
    if (result) {
        func_0011E718(D_001B8690, D_001B86C8, 0x45E, D_001B87E0);
        return result;
    }
    do {
        result = func_0015AAD8(ctx, &node);
        if (result) {
            func_0011E718(D_001B8690, D_001B86C8, 0x462, D_001B87E0);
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
                func_0011E718(D_001B8690, D_001B86C8, 0x471, D_001B87E0);
                return result;
            }
            result = func_0015AA28(ctx, node->children[index]);
            if (result) {
                func_0011E718(D_001B8690, D_001B86C8, 0x473, D_001B87E0);
                return result;
            }
        } else if (index == node->childCount) {
            if (func_0015B3D0(ctx, node)) {
                func_0011E718(D_001B8690, D_001B86C8, 0x478, D_001B87E0);
            }
            previous = node;
        } else {
            if (D_001B8AB0) {
                func_0011E718(D_001B8690, D_001B86C8, 0x47D, D_001B8AD0);
            }
            return 0;
        }
    } while (node);
    return 0;
}
