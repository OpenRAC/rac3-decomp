#include "common.h"

/* localdecomp:start func_L39_004CA568 */
typedef struct CipherOrderNode_004CA568 {
    u8 pad0[0xC];
    struct CipherOrderNode_004CA568 *next;
    struct CipherOrderNode_004CA568 *prev;
} CipherOrderNode_004CA568;

/* from rac4-decomp's func_L00_00506368 */
/* ssl_move_cipher_to_tail: Move node to the end of the preference list, updating head and tail. */
void func_L39_004CA568(CipherOrderNode_004CA568 **head, CipherOrderNode_004CA568 *node, CipherOrderNode_004CA568 **tail) {
    CipherOrderNode_004CA568 *prev;
    CipherOrderNode_004CA568 *next;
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
