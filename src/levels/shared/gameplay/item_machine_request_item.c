#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/item_machine_request_item.h"
#include "structs/moby.h"
#include "vu0.h"


/* declared by functions of L02_003A0158.c, which this file was cut from */
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);

/* localdecomp:start func_L02_003A02D8 */

typedef struct {
    s32 item_index;
    s32 alt_item_index;
    f32 progress;
    f32 helix_tighten;
    u8 pad10[8];
    u8 use_alt;
    u8 pad19;
    u8 max_uses;
    u8 uses;
    s32 parent_index;
    vu0_v4 parent_offset;
} ItemMachineRequestVars;

typedef struct {
    u8 pad0[0xDC];
    s32 unk_DC;
    u8 padE0[0x100 - 0xE0];
    vu0_v4 parent_offset;
    u8 pad110[0x10];
    void *unk_120;
} ItemMachineRequestedItemVars;


extern u8 hero_position[];
extern u8 camera_transform_florana[];
extern struct Moby *moby_array;
extern f32 vec_distance_xy(void *, void *);
extern s32 crate_is_deactivated(void *);

/* Returns the item moby the machine is set to produce, the normal or the alternative one. */
static __inline__ struct Moby *target_003A02D8(ItemMachineRequestVars *pvars) {
    if (pvars->use_alt) {
        return moby_array + pvars->alt_item_index;
    }
    return moby_array + pvars->item_index;
}

/* Asks the machine to produce an item (the alternative one if bit 0 of the second argument is
   set). Returns 1 if it started, or 0 if something is within 3 units, the use limit is reached,
   the machine is busy or the item is not available. */
s32 item_machine_request_item(struct Moby *moby, s32 use_alt) {
    ItemMachineRequestVars *pvars;
    struct Moby *item;
    ItemMachineRequestedItemVars *item_pvars;

    if (vec_distance_xy(&moby->position, hero_position) < 3.0f) {
        return 0;
    }
    if (vec_distance_xy(&moby->position, camera_transform_florana) < 3.0f) {
        return 0;
    }
    pvars = moby->pvar;
    if (pvars->max_uses == 0xFF || pvars->uses < pvars->max_uses) {
        pvars->use_alt = use_alt & 1;
        if (moby->state != 1) {
            return 0;
        }
        if (moby->behavior != 1) {
            return 0;
        }
        if (crate_is_deactivated(moby_array + pvars->item_index) != 0) {
            if (pvars->alt_item_index != -1) {
                if (crate_is_deactivated(moby_array + pvars->alt_item_index) == 0) {
                    return 0;
                }
            }
            item = target_003A02D8(pvars);
            item->position = moby->position;
            item_pvars = item->pvar;
            item_pvars->unk_DC = 0;
            if (pvars->parent_index >= 0) {
                item_pvars->unk_120 = moby_array + pvars->parent_index;
                item_pvars->parent_offset = pvars->parent_offset;
            }
            pvars->progress = 0.0f;
            pvars->helix_tighten = 0.0f;
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 0);
            }
            moby_set_state(moby, 1, 2);
            if (pvars->max_uses != 0xFF) {
                pvars->uses++;
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L02_003A02D8 */
