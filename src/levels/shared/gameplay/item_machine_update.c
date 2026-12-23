#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/variants/levels/shared/gameplay/item_machine_update.h"
#include "vu0.h"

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

/* localdecomp:start func_L02_0039FAF0 */
typedef struct {
    s32 item_index;
    s32 alt_item_index;
    f32 progress;
    f32 helix_tighten;
    f32 helix_angle;
    u8 pad14[3];
    u8 auto_start;
    u8 use_alt;
    u8 b19;
    u8 pad1A[2];
    s32 parent_index;
    f32 parent_offset[4];
} ItemMachineUpdateVars;
typedef struct ItemMachineUpdateMoby ItemMachineUpdateMoby;
struct ItemMachineUpdateMoby {
    u8 pad0[0x10];
    f32 pos[4];
    u8 b20;
    u8 pad21[0x31 - 0x21];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x43 - 0x36];
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 b60;
    u8 pad61[7];
    ItemMachineUpdateVars *p68;
    u8 pad6C[0x95 - 0x6C];
    u8 b95;
    u8 pad96[0xB0 - 0x96];
    u8 bB0;
    u8 padB1[0xC0 - 0xB1];
    vu0_q m[3];
    u8 padF0[0x100 - 0xF0];
};
typedef struct {
    u8 pad0[0xDC];
    s32 wDC;
} ItemMachineProducedVars;

extern ItemMachineUpdateMoby *moby_array;
extern s32 level_current;
extern u8 progress_flags[][16];
extern s32 level_chunk_is_current_at(void *);
extern void item_machine_init_if_new(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void item_machine_request_item(void *, s32);
extern void moby_restore_with_holder(void *);
extern void item_machine_set_item_state(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern void item_machine_spawn_ring_burst(void *);
extern void item_machine_pose_item(void *, s32, f32, f32, f32, f32, f32, f32, f32);
extern void draw_callback2_add(void *, void *);
extern void item_machine_draw_helix(u8 *);
extern s32 rand_below(s32);
extern void item_machine_spawn_helix_sparks(void *);
extern s32 moby_state_entered(void *);

/* Update function of a machine that produces one of two item mobys. It follows a parent moby if
   it has one, starts production on request or on its own, plays the build-up effects while
   growing the item into shape, and releases it. */
void item_machine_update(ItemMachineUpdateMoby *moby) {
    ItemMachineUpdateVars *pvars;
    ItemMachineUpdateMoby *m;
    ItemMachineUpdateMoby *item;
    f32 offset[4];
    f32 angle;
    ItemMachineProducedVars *item_pvars;

    if (level_chunk_is_current_at(moby->pos) == 0) {
        return;
    }
    item_machine_init_if_new(moby);
    pvars = moby->p68;
    if (pvars->parent_index >= 0) {
        m = moby_array;
        m = m + pvars->parent_index;
        vec_rotate_by_matrix(offset, pvars->parent_offset, m->m);
        vec_add_ba(moby->pos, offset, m->pos);
        moby->h34 |= 0x100;
        moby->m[0] = m->m[0];
        moby->m[1] = m->m[1];
        moby->m[2] = m->m[2];
    }
    switch (moby->b95) {
    case 1:
        if (pvars->auto_start != 0 && moby->b31 == 0) {
            if (pvars->b19 == 0 || (progress_flags[level_current][moby->bB0] & 0x80) == 0) {
                item_machine_request_item(moby, 0);
            }
        }
        break;
    case 2:
        if (moby->b60 & 2) {
            m = &moby_array[pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index];
            moby_restore_with_holder(m);
            item_machine_set_item_state(pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index, 2);
            *(vu0_q *)m->pos = *(vu0_q *)moby->pos;
            m->pos[2] += -1.1f;
            if (moby->b43 != 2) {
                moby_anim_blend(moby, 2, 0, 0);
            }
            moby_set_state(moby, 2, 3);
        }
        break;
    case 3:
        if (moby->b60 & 2) {
            if (moby->b43 != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            moby->b95 = 1;
        }
        break;
    }
    switch (moby->b20) {
    case 1:
        break;
    case 2:
        angle = angle_add(pvars->helix_angle, 0.0628318563f);
        pvars->helix_angle = angle;
        pvars->progress += 0.030000001f;
        if (pvars->progress >= 1.0f) {
            pvars->progress = 1.0f;
        }
        if (pvars->progress > 0.5f) {
            pvars->helix_tighten += 0.060000002f;
            if (pvars->helix_tighten >= 1.0f) {
                pvars->helix_tighten = 1.0f;
                item_machine_spawn_ring_burst(moby);
                moby_set_state(moby, 3, -1);
            }
        }
        item_machine_pose_item(moby, pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index, 1.0f, 0.1f, 1.0f, 3.0f, -0.55f, 3.0f, pvars->progress);
        draw_callback2_add(item_machine_draw_helix, moby);
        if (rand_below(3) == 0) {
            item_machine_spawn_helix_sparks(moby);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            pvars->progress = 0;
        }
        pvars->progress += 0.18f;
        if (pvars->progress >= 1.0f) {
            pvars->progress = 1.0f;
            moby_set_state(moby, 4, -1);
        }
        item_machine_pose_item(moby, pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index, 0.1f, 2.0f, 3.0f, 0.5f, 3.0f, 3.0f, pvars->progress);
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            pvars->progress = 0;
        }
        pvars->progress += 0.096f;
        if (pvars->progress >= 1.0f) {
            item_machine_set_item_state(pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index, 0);
            pvars->progress = 1.0f;
            moby_set_state(moby, 5, -1);
        }
        item_machine_pose_item(moby, pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index, 2.0f, 1.0f, 0.5f, 1.0f, 3.0f, 3.0f, pvars->progress);
        break;
    case 5:
        item = &moby_array[pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index];
        if (fabs_asm(item->pos[2] - moby->pos[2]) < 0.1f) {
            item_pvars = (ItemMachineProducedVars *)item->p68;
            if (pvars->parent_index < 0) {
                item_pvars->wDC = 2;
            } else {
                item_pvars->wDC = 0;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L02_0039FAF0 */
