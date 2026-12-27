#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0045E420 */
typedef struct {
    u8 data[36];
} ClassInterfaceEntry;

extern u8 moby_class_slots_l01[];
extern s16 moby_class_slot_ids[];
extern u8 moby_class_interface_ids[];
extern u8 moby_class_shared_interface_ids[];
extern ClassInterfaceEntry class_interface_table[];

/* Returns the 36-byte interface entry of an object class, or 0 if the class has none; the slot
   it shares with another class chooses between two index tables. */
ClassInterfaceEntry *class_interface_get(s32 class_id) {
    u8 slot = moby_class_slots_l01[class_id];
    if (slot == 255) {
        return 0;
    }
    if (moby_class_slot_ids[slot] != class_id) {
        return &class_interface_table[moby_class_shared_interface_ids[slot]];
    }
    return &class_interface_table[moby_class_interface_ids[slot]];
}
/* localdecomp:end func_L01_0045E420 */

/* localdecomp:start func_L01_0045E4B0 */
typedef struct UpdateChainMoby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x28 - 0x21];
    struct UpdateChainMoby *next;
    u8 pad2C[0x34 - 0x2C];
    u16 mode_bits;
    u8 pad36[0x64 - 0x36];
    void (*update)(struct UpdateChainMoby *);
    u8 pad68[0x100 - 0x68];
} UpdateChainMoby;
extern struct Moby *moby_array;
extern UpdateChainMoby *moby_list_head;
extern struct Moby *target_mobys[];
extern void moby_anim_advance(UpdateChainMoby *);
extern void moby_update_bounds(UpdateChainMoby *);
/* Links the active mobys into a list through their next pointer, then for each advances its
   animation, runs its update routine and recomputes its bounds, unless a mode bit turns that
   step off. */
void moby_update_chain(void) {
    UpdateChainMoby *moby;
    UpdateChainMoby *previous;
    UpdateChainMoby *entry;

    target_mobys[0] = 0;
    moby_list_head = 0;
    previous = 0;
    for (entry = moby_array; entry->state != 255; entry++) {
        if ((entry->state & 0x80) || (entry->mode_bits & 2)) {
            continue;
        }
        if (previous != 0) {
            previous->next = entry;
        } else {
            moby_list_head = entry;
        }
        previous = entry;
    }
    if (previous != 0) {
        previous->next = 0;
    }
    for (moby = moby_list_head; moby != 0; moby = moby->next) {
        if (*(s8 *)&moby->state < 0) {
            continue;
        }
        if (!(moby->mode_bits & 0x40)) {
            moby_anim_advance(moby);
        }
        if (moby->update != 0 && !(moby->mode_bits & 2)) {
            moby->update(moby);
        }
        if (!(moby->mode_bits & 4)) {
            moby_update_bounds(moby);
        }
    }
}
/* localdecomp:end func_L01_0045E4B0 */
