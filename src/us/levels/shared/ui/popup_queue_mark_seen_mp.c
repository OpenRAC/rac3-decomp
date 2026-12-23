#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00599130 */
typedef struct {
    s32 value;
    s32 extra;
} PopupQueueEntryUs;

typedef struct {
    s32 field0;
    s32 field4;
    PopupQueueEntryUs slots[10];
    s32 read_index;
    s32 write_index;
} PopupQueueRingUs;

extern u32 hero_intended_velocity_us[];

/* Walks a ring buffer of ten slots from the write index to the read index and sets the bit in a
 * global bit array for each non-negative slot value. */
void popup_queue_mark_seen_mp_us(PopupQueueRingUs *ring) {
    s32 index = ring->write_index;
    while (index != ring->read_index) {
        u32 value = ring->slots[index].value;
        if ((s32)value >= 0) {
            hero_intended_velocity_us[value >> 2] |= 1u << (value & 0x1F);
        }
        index = (index + 1 == 10) ? 0 : index + 1;
    }
}
/* localdecomp:end func_L39_00599130 */
