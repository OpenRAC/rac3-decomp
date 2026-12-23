#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/popup_queue_mark_seen_mp.h"

typedef struct PopupQueueEntry {
    s32 value;
    s32 extra;
} PopupQueueEntry;
typedef struct PopupQueueRing {
    s32 f00;
    s32 f04;
    PopupQueueEntry entries[10];
    s32 head;
    s32 tail;
} PopupQueueRing;

/* localdecomp:start func_L39_0059A400 */
extern u32 mp_seen_movies[];

/* Sets the bit in the bit set `mp_seen_movies` for every id still waiting in the queue, probably marking
   those messages as seen. */
void popup_queue_mark_seen_mp(PopupQueueRing *queue)
{
    s32 index = queue->tail;

    while (index != queue->head) {
        u32 id = queue->entries[index].value;

        if ((s32)id >= 0) {
            mp_seen_movies[id >> 2] |= 1u << (id & 0x1F);
        }

        index = (index + 1 == 10) ? 0 : index + 1;
    }
}
/* localdecomp:end func_L39_0059A400 */
