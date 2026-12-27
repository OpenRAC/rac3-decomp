#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/shot_event_alloc.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L39_0066DF40 */

extern struct ShotEventActiveList *shot_event_free_list;
extern struct ShotEventActiveList *shot_event_active_list;
extern struct ShotEventActiveList *shot_event_active_list_b;

/* Moves the first record of the free list to the head of the active list and returns it. Returns
   0 when fewer than two records are free. */
struct ShotEventActiveList *shot_event_alloc(void) {
    struct ShotEventActiveList *shot = shot_event_free_list;
    struct ShotEventActiveList *active_head;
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
extern struct ShotEventActiveList *shot_event_free_list_b;


/* Takes a shot event record off the active list, puts it back on the free list and returns the
   record that followed it. */
struct ShotEventActiveList *shot_event_free(struct ShotEventActiveList *shot) {
    struct ShotEventActiveList *next_shot = shot->next;
    if (*(s32 *)&shot->unk_28 != 0) {
        *(s32 *)&shot->unk_28 = 0;
    }
    shot->unk_2C = 0;
    shot->unk_30 = 0;
    if (shot->prev != 0) {
        ((struct ShotEventActiveList *)shot->prev)->next = shot->next;
    }
    if (shot->next != 0) {
        shot->next->prev = shot->prev;
    }
    if ((struct ShotEventActiveList *)shot_event_active_list_b == shot) {
        shot_event_active_list = (struct ShotEventActiveList *)shot->next;
    }
    {
        struct ShotEventActiveList *free_head = (struct ShotEventActiveList *)shot_event_free_list_b;
        free_head->prev = shot;
        shot->next = free_head;
        shot->prev = 0;
        shot_event_free_list_b = (struct ShotEventActiveList *)shot;
    }
    return next_shot;
}
/* localdecomp:end func_L39_0066DF98 */
