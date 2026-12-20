#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0014A230();
/* --- end of declarations from other files --- */

typedef struct DiscoveryNode {
    u32 field00;
    s32 field04;
    s32 status;
    s32 ready;
    u32 id;
    s32 value;
    u8 pad18[0x18];
    struct DiscoveryNode *next;
} DiscoveryNode;

extern DiscoveryNode *D_001A1B30;

/* localdecomp:start func_0014A230 */
s32 func_0014A230(DiscoveryNode *update) {
    DiscoveryNode *node = D_001A1B30;

    while (node) {
        if (node->id == update->field04) {
            node->status = update->status;
            if (!node->status) {
                node->ready = 1;
            }
            node = 0;
        } else {
            node = node->next;
        }
    }
    return 0;
}
/* localdecomp:end func_0014A230 */
