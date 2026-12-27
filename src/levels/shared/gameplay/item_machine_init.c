#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/variants/levels/shared/gameplay/item_machine_init.h"
#include "structs/moby.h"

typedef struct {
    u8 pad0[16];
    s32 collision;
} ItemMachineItemClass;
typedef struct {
    u8 pad0[220];
    s32 unk_DC;
} ItemMachineItemVars;

typedef struct {
    s32 item_index;
    s32 alt_item_index;
    s32 progress;
    s32 helix_tighten;
    s32 helix_angle;
} ItemMachineVars;
typedef struct {
    u8 pad0[0x24];
    f32 unk_24;
} ItemMachineClass;

/* localdecomp:start func_L02_003A0158 */


extern struct Moby *moby_array[];
extern void crate_deactivate(struct Moby *);

/* Changes the state of an item moby of the machine: mode 0 brings it into play, mode 2 puts it
   away, and mode 1 calls `crate_deactivate` on it first and then puts it away. */
void item_machine_set_item_state(s32 item_index, s32 mode) {
    struct Moby *item = &moby_array[0][item_index];

    switch (mode) {
    case 0:
        item->mode_flags &= ~0x100;
        item->collision = ((ItemMachineItemClass *)item->pclass)->collision;
        ((ItemMachineItemVars *)item->pvar)->unk_DC = 8;
        break;
    case 1:
        /* Falls through to case 2. */
        crate_deactivate(item);
    case 2:
        item->mode_flags |= 0x100;
        item->collision = 0;
        ((ItemMachineItemVars *)item->pvar)->unk_DC = 2;
        break;
    }
}
/* localdecomp:end func_L02_003A0158 */

/* localdecomp:start func_L02_003A0200 */
extern void item_machine_set_item_state(s32, s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);


/* Initializes the item machine: resets its effect values, scales it from its class, puts away
   both item mobys, rewinds the animation and enters state 1. */
void item_machine_init(struct Moby *moby) {
    struct Moby *mobys = moby_array[0];
    ItemMachineVars *pvars = moby->pvar;
    s32 alt_index;

    pvars->progress = 0;
    pvars->helix_tighten = 0;
    pvars->helix_angle = 0;
    moby->scale = ((ItemMachineClass *)moby->pclass)->unk_24 * 2.5f;
    *(s16 *)&((struct Moby *)((u8 *)mobys + (pvars->item_index << 8)))->occlusion = 0x7F80;
    item_machine_set_item_state(pvars->item_index, 1);
    alt_index = pvars->alt_item_index;
    if (alt_index != -1) {
        extern struct Moby *moby_array_g;
        *(s16 *)&((struct Moby *)((u8 *)moby_array_g + (alt_index << 8)))->occlusion = 0x7F80;
        item_machine_set_item_state(pvars->alt_item_index, 1);
    }
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    moby_set_state(moby, 1, 1);
}
/* localdecomp:end func_L02_003A0200 */
