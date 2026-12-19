#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017B5F0(LobbyNode **, u32);
/* --- end of declarations from other files --- */

extern LobbyNode *func_0017B668(LobbyNode *, u32);
extern void func_0017B390(LobbyNode *);

/* localdecomp:start func_0017B5F0 */
void func_0017B5F0(LobbyNode **head, u32 id) {
    LobbyNode *node = func_0017B668(*head, id);

    if (node == 0) {
        return;
    }

    if (node == *head)
        *head = node == node->next ? 0 : node->next;

    node->prev->next = node->next;
    node->next->prev = node->prev;
    func_0017B390(node);
}
/* localdecomp:end func_0017B5F0 */
