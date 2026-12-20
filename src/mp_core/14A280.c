#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0014A280();
/* --- end of declarations from other files --- */

typedef struct PendingNode {
    u32 field00;
    s32 field04;
    u8 pad08[8];
    s32 id;
    s32 field14;
    void *field18;
    s32 field1C;
    u8 pad20[0xC];
    struct PendingNode *link;
    struct PendingNode *next;
} PendingNode;

extern PendingNode *D_001A1B30;
extern void *D_001A1B28;
extern s32 func_00148460(void *, void *, s32);

/* localdecomp:start func_0014A280 */
s32 func_0014A280(PendingNode *item)
{
    PendingNode *node = D_001A1B30;
    PendingNode *p;
    s32 found = 0;

    item->link = 0;
    while (node) {
        if (node->id == item->field04) {
            if (!node->link) {
                node->link = item;
            } else {
                p = node->link;
                while (p) {
                    if (!p->link) {
                        p->link = item;
                        break;
                    }
                    p = p->link;
                }
            }
            found = 1;
            node = 0;
        } else {
            node = node->next;
        }
    }
    if (!found) {
        func_00148460(D_001A1B28, item->field18, item->field1C);
    }
    return 0;
}
/* localdecomp:end func_0014A280 */
