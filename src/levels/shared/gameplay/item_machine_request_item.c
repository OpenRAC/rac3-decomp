#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/item_machine_request_item.h"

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
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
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

/* declared by functions of L02_003A0158.c, which this file was cut from */
extern void moby_anim_blend(ItemMachineMoby *, s32, s32, s32);
extern void moby_set_state(ItemMachineMoby *, s32, s32);

/* localdecomp:start func_L02_003A02D8 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_003A02D8;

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
    Vec_003A02D8 parent_offset;
} ItemMachineRequestVars;

typedef struct {
    u8 pad0[0xDC];
    s32 fDC;
    u8 padE0[0x100 - 0xE0];
    Vec_003A02D8 f100;
    u8 pad110[0x10];
    void *f120;
} ItemMachineRequestedItemVars;

typedef struct {
    u8 pad0[0x10];
    Vec_003A02D8 pos;
    u8 f20;
    u8 pad21[0x43 - 0x21];
    u8 f43;
    u8 pad44[0x68 - 0x44];
    void *vars;
    u8 pad6C[0x95 - 0x6C];
    u8 f95;
    u8 pad96[0x100 - 0x96];
} ItemMachineRequestMoby;

extern u8 hero_position[];
extern u8 camera_transform_florana[];
extern ItemMachineRequestMoby *moby_array;
extern f32 vec_distance_xy(void *, void *);
extern s32 crate_is_deactivated(void *);
extern void moby_anim_blend(ItemMachineMoby *, s32, s32, s32);
extern void moby_set_state(ItemMachineMoby *, s32, s32);

/* Returns the item moby the machine is set to produce, the normal or the alternative one. */
static __inline__ ItemMachineRequestMoby *target_003A02D8(ItemMachineRequestVars *pvars) {
    if (pvars->use_alt) {
        return moby_array + pvars->alt_item_index;
    }
    return moby_array + pvars->item_index;
}

/* Asks the machine to produce an item (the alternative one if bit 0 of the second argument is
   set). Returns 1 if it started, or 0 if something is within 3 units, the use limit is reached,
   the machine is busy or the item is not available. */
s32 item_machine_request_item(ItemMachineRequestMoby *moby, s32 use_alt) {
    ItemMachineRequestVars *pvars;
    ItemMachineRequestMoby *item;
    ItemMachineRequestedItemVars *item_pvars;

    if (vec_distance_xy(&moby->pos, hero_position) < 3.0f) {
        return 0;
    }
    if (vec_distance_xy(&moby->pos, camera_transform_florana) < 3.0f) {
        return 0;
    }
    pvars = moby->vars;
    if (pvars->max_uses == 0xFF || pvars->uses < pvars->max_uses) {
        pvars->use_alt = use_alt & 1;
        if (moby->f20 != 1) {
            return 0;
        }
        if (moby->f95 != 1) {
            return 0;
        }
        if (crate_is_deactivated(moby_array + pvars->item_index) != 0) {
            if (pvars->alt_item_index != -1) {
                if (crate_is_deactivated(moby_array + pvars->alt_item_index) == 0) {
                    return 0;
                }
            }
            item = target_003A02D8(pvars);
            item->pos = moby->pos;
            item_pvars = item->vars;
            item_pvars->fDC = 0;
            if (pvars->parent_index >= 0) {
                item_pvars->f120 = moby_array + pvars->parent_index;
                item_pvars->f100 = pvars->parent_offset;
            }
            pvars->progress = 0.0f;
            pvars->helix_tighten = 0.0f;
            if (moby->f43 != 1) {
                moby_anim_blend((ItemMachineMoby *)moby, 1, 0, 0);
            }
            moby_set_state((ItemMachineMoby *)moby, 1, 2);
            if (pvars->max_uses != 0xFF) {
                pvars->uses++;
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L02_003A02D8 */
