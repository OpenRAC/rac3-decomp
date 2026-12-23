#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/variants/levels/shared/gameplay/item_machine_init.h"

typedef struct {
    u8 pad0[16];
    s32 unk10;
} ItemMachineItemClass;
typedef struct {
    u8 pad0[220];
    s32 unkDC;
} ItemMachineItemVars;
typedef struct {
    u8 pad0[36];
    ItemMachineItemClass *unk24;
    u8 pad28[52 - 40];
    u16 unk34;
    u8 pad36[104 - 54];
    ItemMachineItemVars *pVars;
    u8 pad6C[152 - 108];
    s32 unk98;
    u8 pad9C[256 - 156];
} ItemMachineItemMoby;

typedef struct {
    s32 item_index;
    s32 alt_item_index;
    s32 progress;
    s32 helix_tighten;
    s32 helix_angle;
} ItemMachineVars;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} ItemMachineClass;
typedef struct {
    u8 pad0[0x36];
    s16 f36;
    u8 pad38[0x100 - 0x38];
} M_003A0200;
typedef struct {
    u8 pad0[0x24];
    ItemMachineClass *f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x43 - 0x30];
    u8 f43;
    u8 pad44[0x68 - 0x44];
    ItemMachineVars *f68;
} ItemMachineMoby;

/* localdecomp:start func_L02_003A0158 */



extern ItemMachineItemMoby *moby_array[];
extern void crate_deactivate(ItemMachineItemMoby *);

/* Changes the state of an item moby of the machine: mode 0 brings it into play, mode 2 puts it
   away, and mode 1 calls `crate_deactivate` on it first and then puts it away. */
void item_machine_set_item_state(s32 item_index, s32 mode) {
    ItemMachineItemMoby *item = &moby_array[0][item_index];

    switch (mode) {
    case 0:
        item->unk34 &= ~0x100;
        item->unk98 = item->unk24->unk10;
        item->pVars->unkDC = 8;
        break;
    case 1:
        /* Falls through to case 2. */
        crate_deactivate(item);
    case 2:
        item->unk34 |= 0x100;
        item->unk98 = 0;
        item->pVars->unkDC = 2;
        break;
    }
}
/* localdecomp:end func_L02_003A0158 */

/* localdecomp:start func_L02_003A0200 */
extern ItemMachineItemMoby *moby_array[];
extern void item_machine_set_item_state(s32, s32);
extern void moby_anim_blend(ItemMachineMoby *, s32, s32, s32);
extern void moby_set_state(ItemMachineMoby *, s32, s32);

/* Initializes the item machine: resets its effect values, scales it from its class, puts away
   both item mobys, rewinds the animation and enters state 1. */
void item_machine_init(ItemMachineMoby *moby) {
    ItemMachineItemMoby *mobys = moby_array[0];
    ItemMachineVars *pvars = moby->f68;
    s32 alt_index;

    pvars->progress = 0;
    pvars->helix_tighten = 0;
    pvars->helix_angle = 0;
    moby->f2C = moby->f24->f24 * 2.5f;
    *(s16 *)((u8 *)mobys + (pvars->item_index << 8) + 0x36) = 0x7F80;
    item_machine_set_item_state(pvars->item_index, 1);
    alt_index = pvars->alt_item_index;
    if (alt_index != -1) {
        extern ItemMachineItemMoby *moby_array_g;
        *(s16 *)((u8 *)moby_array_g + (alt_index << 8) + 0x36) = 0x7F80;
        item_machine_set_item_state(pvars->alt_item_index, 1);
    }
    if (moby->f43 != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    moby_set_state(moby, 1, 1);
}
/* localdecomp:end func_L02_003A0200 */
