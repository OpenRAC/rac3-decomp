#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0014A338();
/* --- end of declarations from other files --- */

typedef struct ObjState {
    s32 pad_00;
    s32 id;
    s32 pad_08;
    s32 pad_0c;
    s32 field_10;
    void *field_14;
    void *field_18;
    s32 field_1c;
    s32 field_20;
} ObjState;

typedef struct ObjNode {
    s32 pad_00[4];
    s32 id;
    s32 pad_14[5];
    ObjState *state;
    s32 pad_2c;
    struct ObjNode *next;
} ObjNode;

extern ObjNode *D_001A1B30;

/* localdecomp:start func_0014A338 */
s32 func_0014A338(ObjState *src) {
    ObjNode *node;

    node = D_001A1B30;
    while (node != 0) {
        if (node->id == src->id) {
            ObjState *dst = node->state;
            dst->field_10 = src->field_10;
            dst->field_14 = src->field_14;
            dst->field_18 = src->field_18;
            dst->field_1c = src->field_1c;
            dst->field_20 = src->field_20;
            node = 0;
        } else {
            node = node->next;
        }
    }
    return 0;
}
/* localdecomp:end func_0014A338 */
TEXT_FILL(1);
