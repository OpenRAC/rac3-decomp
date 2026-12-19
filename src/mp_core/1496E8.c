#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { u8 bytes[4]; } Value;
typedef struct { s8 x; s8 y; } Pair;
typedef struct { u8 pad[0x30]; Value value; Pair pair; } Data;
typedef struct Node { u8 pad0[0x18]; Data *data; s32 size; u8 pad1[0xC]; struct Node *next; } Node;
typedef struct { u8 pad[0x2C]; Node *head; } Context;
typedef struct { u8 pad0[4]; Value value; u8 pad1[8]; } Output;
extern void *D_001A1B28;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00148460(void *, void *, s32);

/* localdecomp:start func_001496E8 */
s32 func_001496E8(void *arg0, void *arg1, void *context, void *info, void *result) {
    Context *ctx = context;
    Pair *pair = info;
    Output *out = result;
    Node *current;
    Data *data;
    s32 size;
    func_0011D534(out, 0, sizeof(Output));
    current = ctx->head;
    if (current) {
        out->value = current->data->value;
        *pair = current->data->pair;
        size = current->size;
        data = current->data;
        func_00148460(D_001A1B28, data, size);
        ctx->head = ctx->head->next;
    }
    return 0;
}
/* localdecomp:end func_001496E8 */
