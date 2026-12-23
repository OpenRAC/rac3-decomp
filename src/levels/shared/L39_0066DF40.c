#include "common.h"

/* localdecomp:start func_L39_0066DF40 */
typedef struct Node0066B638 {
    u8 pad[32];
    struct Node0066B638 *prev;
    struct Node0066B638 *next;
} Node0066B638;

extern Node0066B638 *D_L39_0024CF78;
extern Node0066B638 *D_L39_0024CF7C;
extern Node0066B638 *D_L39_0024CF7C_b;

/* Moves the first record of the free list to the head of the active list and returns it. Returns
   0 when fewer than two records are free. */
Node0066B638 *func_L39_0066DF40(void) {
    Node0066B638 *shot = D_L39_0024CF78;
    Node0066B638 *active_head;
    if (shot != 0 && shot->next != 0) {
        D_L39_0024CF78 = shot->next;
        active_head = D_L39_0024CF7C;
        shot->next->prev = 0;
        shot->prev = 0;
        shot->next = active_head;
        if (active_head != 0) {
            active_head->prev = shot;
        }
        D_L39_0024CF7C_b = shot;
        return shot;
    }
    return 0;
}
/* localdecomp:end func_L39_0066DF40 */

/* localdecomp:start func_L39_0066DF98 */
extern Node0066B638 *D_L39_0024CF78_b;

typedef struct S_0066DF98 {
    u8 pad0[0x20];
    struct S_0066DF98 *prev;
    struct S_0066DF98 *next;
    s32 w28;
    s32 w2C;
    s32 w30;
} S_0066DF98;

/* Takes a shot event record off the active list, puts it back on the free list and returns the
   record that followed it. */
S_0066DF98 *func_L39_0066DF98(S_0066DF98 *shot) {
    S_0066DF98 *next_shot = shot->next;
    if (shot->w28 != 0) {
        shot->w28 = 0;
    }
    shot->w2C = 0;
    shot->w30 = 0;
    if (shot->prev != 0) {
        shot->prev->next = shot->next;
    }
    if (shot->next != 0) {
        shot->next->prev = shot->prev;
    }
    if ((S_0066DF98 *)D_L39_0024CF7C_b == shot) {
        D_L39_0024CF7C = (Node0066B638 *)shot->next;
    }
    {
        S_0066DF98 *free_head = (S_0066DF98 *)D_L39_0024CF78_b;
        free_head->prev = shot;
        shot->next = free_head;
        shot->prev = 0;
        D_L39_0024CF78_b = (Node0066B638 *)shot;
    }
    return next_shot;
}
/* localdecomp:end func_L39_0066DF98 */
