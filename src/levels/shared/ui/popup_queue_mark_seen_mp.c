#include "common.h"

typedef struct Slot_0059A400 {
    s32 value;
    s32 extra;
} Slot_0059A400;
typedef struct Ring_0059A400 {
    s32 f00;
    s32 f04;
    Slot_0059A400 entries[10];
    s32 head;
    s32 tail;
} Ring_0059A400;

/* localdecomp:start func_L39_0059A400 */
extern u32 D_1A4B50[];

/* Sets the bit in the bit set D_1A4B50 for every id still waiting in the queue, probably marking
   those messages as seen. */
void func_L39_0059A400(Ring_0059A400 *queue)
{
    s32 index = queue->tail;

    while (index != queue->head) {
        u32 id = queue->entries[index].value;

        if ((s32)id >= 0) {
            D_1A4B50[id >> 2] |= 1u << (id & 0x1F);
        }

        index = (index + 1 == 10) ? 0 : index + 1;
    }
}
/* localdecomp:end func_L39_0059A400 */
