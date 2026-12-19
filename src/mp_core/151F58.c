#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern KeyStore *D_001A1DDC;

/* localdecomp:start func_00151F58 */
DmeNode *func_00151F58(s32 index) {
    DmeNode *node = D_001A1DDC->head;

    if (node && node->id != index) {
        DmeNode *first = node;

        do {
            node = node->next;
            if (node == first) {
                node = 0;
            }
        } while (node && node->id != index);
    }
    return node;
}
/* localdecomp:end func_00151F58 */
TEXT_FILL(1);
