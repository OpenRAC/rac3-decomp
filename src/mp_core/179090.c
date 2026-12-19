#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_00179090(void *, s32);
/* --- end of declarations from other files --- */

typedef struct Node_179090 {
    u8 pad00[4];
    struct Node_179090 *next;
    u8 pad08[4];
    s32 key;
} Node_179090;

/* localdecomp:start func_00179090 */
void *func_00179090(void *head, s32 key) {
    Node_179090 *node = head;

    while (node != 0) {
        if (node->key == key) {
            break;
        }
        node = node->next;
        if (node == head) {
            node = 0;
            break;
        }
    }
    return node;
}
/* localdecomp:end func_00179090 */
