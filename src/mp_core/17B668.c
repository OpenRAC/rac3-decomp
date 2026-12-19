#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern LobbyNode *func_0017B668(LobbyNode *first, u32 id);
extern LobbyNode *func_0017B668(LobbyNode *, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017B668 */
LobbyNode * func_0017B668(LobbyNode *first, u32 id) {
    LobbyNode *node = first;

    while (node && node->payload.params.id != id) {
        node = node->next;
        if (node == first) {
            node = 0;
        }
    }
    return node;
}
/* localdecomp:end func_0017B668 */
