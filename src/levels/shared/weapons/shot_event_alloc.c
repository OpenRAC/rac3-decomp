#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/shot_event_alloc.h"

/* localdecomp:start func_L39_0066DF40 */
typedef struct Node0066B638 {
    u8 pad[32];
    struct Node0066B638 *prev;
    struct Node0066B638 *next;
} Node0066B638;

extern Node0066B638 *shot_event_free_list;
extern Node0066B638 *shot_event_active_list;
extern Node0066B638 *shot_event_active_list_b;

/* Moves the first record of the free list to the head of the active list and returns it. Returns
   0 when fewer than two records are free. */
Node0066B638 *shot_event_alloc(void) {
    Node0066B638 *shot = shot_event_free_list;
    Node0066B638 *active_head;
    if (shot != 0 && shot->next != 0) {
        shot_event_free_list = shot->next;
        active_head = shot_event_active_list;
        shot->next->prev = 0;
        shot->prev = 0;
        shot->next = active_head;
        if (active_head != 0) {
            active_head->prev = shot;
        }
        shot_event_active_list_b = shot;
        return shot;
    }
    return 0;
}
/* localdecomp:end func_L39_0066DF40 */

/* localdecomp:start func_L39_0066DF98 */
extern Node0066B638 *shot_event_free_list_b;

typedef struct ShotEventLink {
    u8 pad0[0x20];
    struct ShotEventLink *prev;
    struct ShotEventLink *next;
    s32 w28;
    s32 w2C;
    s32 w30;
} ShotEventLink;

/* Takes a shot event record off the active list, puts it back on the free list and returns the
   record that followed it. */
ShotEventLink *shot_event_free(ShotEventLink *shot) {
    ShotEventLink *next_shot = shot->next;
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
    if ((ShotEventLink *)shot_event_active_list_b == shot) {
        shot_event_active_list = (Node0066B638 *)shot->next;
    }
    {
        ShotEventLink *free_head = (ShotEventLink *)shot_event_free_list_b;
        free_head->prev = shot;
        shot->next = free_head;
        shot->prev = 0;
        shot_event_free_list_b = (Node0066B638 *)shot;
    }
    return next_shot;
}
/* localdecomp:end func_L39_0066DF98 */
