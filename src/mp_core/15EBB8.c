#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0015EBB8 */
typedef struct KeyNode_0015EBB8 {
    u8 pad00[4];
    struct KeyNode_0015EBB8 *next;
    u8 pad08[8];
    s32 id;
} KeyNode_0015EBB8;
typedef struct {
    KeyNode_0015EBB8 *head;
} KeyList_0015EBB8;
extern KeyList_0015EBB8 *D_001A1DDC;
extern void func_0015EA88(s32);

void func_0015EBB8(s32 key) {
    KeyNode_0015EBB8 *node = D_001A1DDC->head;

    while (node != 0) {
        s32 id = node->id;
        if ((key == -1 && id == key) ||
            (key == (s32)0x80000000 && id == (id & 0x7FFFFFFF) + key) ||
            (key == 0 && id == (id & 0x7FFFFFFF))) {
            func_0015EA88(id);
            node = D_001A1DDC->head;
        } else {
            node = node->next;
            if (node == D_001A1DDC->head) {
                node = 0;
            }
        }
    }
}
/* localdecomp:end func_0015EBB8 */
