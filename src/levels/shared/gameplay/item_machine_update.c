#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/variants/levels/shared/gameplay/item_machine_update.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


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
    u8 unk_19;
    u8 pad1A[2];
    s32 parent_index;
    f32 parent_offset[4];
} ItemMachineUpdateVars;

extern struct Moby *moby_array;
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
void item_machine_update(struct Moby *moby) {
    ItemMachineUpdateVars *pvars;
    struct Moby *m;
    struct Moby *item;
    f32 offset[4];
    f32 angle;
    ItemMachineProducedVars *item_pvars;

    if (level_chunk_is_current_at((&moby->position)) == 0) {
        return;
    }
    item_machine_init_if_new(moby);
    pvars = moby->pvar;
    if (pvars->parent_index >= 0) {
        m = moby_array;
        m = m + pvars->parent_index;
        vec_rotate_by_matrix(offset, pvars->parent_offset, (&m->matrix));
        vec_add_ba((&moby->position), offset, (&m->position));
        moby->mode_flags |= 0x100;
        moby->matrix[0] = m->matrix[0];
        moby->matrix[1] = m->matrix[1];
        moby->matrix[2] = m->matrix[2];
    }
    switch (moby->behavior) {
    case 1:
        if (pvars->auto_start != 0 && moby->in_view == 0) {
            if (pvars->unk_19 == 0 || (progress_flags[level_current][moby->mission] & 0x80) == 0) {
                item_machine_request_item(moby, 0);
            }
        }
        break;
    case 2:
        if (moby->anim_flags & 2) {
            m = &moby_array[pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index];
            moby_restore_with_holder(m);
            item_machine_set_item_state(pvars->use_alt != 0 ? pvars->alt_item_index : pvars->item_index, 2);
            *(vu0_q *)(&m->position) = *(vu0_q *)(&moby->position);
            m->position.z += -1.1f;
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 0);
            }
            moby_set_state(moby, 2, 3);
        }
        break;
    case 3:
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            moby->behavior = 1;
        }
        break;
    }
    switch (moby->state) {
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
        if (fabs_asm(item->position.z - moby->position.z) < 0.1f) {
            item_pvars = item->pvar;
            if (pvars->parent_index < 0) {
                item_pvars->unk_DC = 2;
            } else {
                item_pvars->unk_DC = 0;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L02_0039FAF0 */
