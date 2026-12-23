#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004CA568 */
typedef struct CipherOrderNode {
    u8 pad0[0xC];
    struct CipherOrderNode *next;
    struct CipherOrderNode *prev;
} CipherOrderNode;

/* from rac4-decomp's func_L00_00506368 */
/* ssl_move_cipher_to_tail: Move node to the end of the preference list, updating head and tail. */
void ssl_move_cipher_to_tail(CipherOrderNode **head, CipherOrderNode *node, CipherOrderNode **tail) {
    CipherOrderNode *prev;
    CipherOrderNode *next;
    if (node != *tail) {
        if (node == *head) {
            *head = node->next;
        }
        prev = node->prev;
        if (prev != 0) {
            prev->next = node->next;
        }
        next = node->next;
        if (next != 0) {
            next->prev = node->prev;
        }
        (*tail)->next = node;
        node->prev = *tail;
        node->next = 0;
        *tail = node;
    }
}
/* localdecomp:end func_L39_004CA568 */
