#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0014A1E8();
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

/* localdecomp:start func_0014A1E8 */
s32 func_0014A1E8(DiscoveryNode *update) {
    DiscoveryNode *node = D_001A1B30;

    while (node) {
        if (node->id == update->id) {
            node->value = update->value;
            node->status = update->status;
            node = 0;
        } else {
            node = node->next;
        }
    }
    return 0;
}
/* localdecomp:end func_0014A1E8 */
