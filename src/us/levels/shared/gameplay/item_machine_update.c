#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L02_0039DD50 */
typedef struct {
    s32 item_index;
    s32 alt_item_index;
    f32 progress;
    f32 helix_tighten;
    f32 angle;
    u8 pad14[3];
    u8 auto_start;
    u8 use_alt;
    u8 unk_19;
    u8 pad1A[2];
    s32 parent_index;
    f32 parent_offset[4];
} ItemMachineUpdateVars;

extern struct Moby *moby_array_base_l02_us;
extern s32 level_current_us;
extern u8 progress_flags_us[][16];
extern s32 level_chunk_is_current_at(void *);
extern void func_L02_0039E290_0039DD50(void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void item_machine_request_item(void *, s32);
extern void moby_restore_with_holder(void *);
extern void item_machine_set_item_state(s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_add_us(f32, f32);
extern void item_machine_spawn_ring_burst_us(void *);
extern void item_machine_pose_item(void *, s32, f32, f32, f32, f32, f32, f32, f32);
extern void draw_callback2_add(void *, void *);
extern void item_machine_draw_helix(u8 *);
extern s32 rand_below_us(s32);
extern void item_machine_spawn_helix_sparks_us(void *);
extern s32 moby_state_entered(void *);

/* Update function of a machine that produces one of two item mobys. It follows a parent moby if
   it has one, starts production on request or on its own, plays the build-up effects while
   growing the item into shape, and releases it. */
void item_machine_update_us(struct Moby *o) {
    ItemMachineUpdateVars *s;
    struct Moby *m;
    struct Moby *n;
    f32 tmp[4];
    f32 r;
    ItemMachineProducedVars *p;

    if (level_chunk_is_current_at((&o->position)) == 0) {
        return;
    }
    func_L02_0039E290_0039DD50(o);
    s = o->pvar;
    if (s->parent_index >= 0) {
        m = moby_array_base_l02_us;
        m = m + s->parent_index;
        vec_rotate_by_matrix_us(tmp, s->parent_offset, (&m->matrix));
        vec_add_ba((&o->position), tmp, (&m->position));
        o->mode_flags |= 0x100;
        o->matrix[0] = m->matrix[0];
        o->matrix[1] = m->matrix[1];
        o->matrix[2] = m->matrix[2];
    }
    switch (o->behavior) {
    case 1:
        if (s->auto_start != 0 && o->in_view == 0) {
            if (s->unk_19 == 0 || (progress_flags_us[level_current_us][o->mission] & 0x80) == 0) {
                item_machine_request_item(o, 0);
            }
        }
        break;
    case 2:
        if (o->anim_flags & 2) {
            m = &moby_array_base_l02_us[s->use_alt != 0 ? s->alt_item_index : s->item_index];
            moby_restore_with_holder(m);
            item_machine_set_item_state(s->use_alt != 0 ? s->alt_item_index : s->item_index, 2);
            *(vu0_q *)(&m->position) = *(vu0_q *)(&o->position);
            m->position.z += -1.1f;
            if (o->cur_seq != 2) {
                moby_anim_blend_us(o, 2, 0, 0);
            }
            moby_set_state(o, 2, 3);
        }
        break;
    case 3:
        if (o->anim_flags & 2) {
            if (o->cur_seq != 0) {
                moby_anim_blend_us(o, 0, 0, 0);
            }
            o->behavior = 1;
        }
        break;
    }
    switch (o->state) {
    case 1:
        break;
    case 2:
        r = angle_add_us(s->angle, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        s->angle = r;
        s->progress += 0.0250000004f;
        if (s->progress >= 1.0f) {
            s->progress = 1.0f;
        }
        if (s->progress > 0.5f) {
            s->helix_tighten += 0.0500000007f;
            if (s->helix_tighten >= 1.0f) {
                s->helix_tighten = 1.0f;
                item_machine_spawn_ring_burst_us(o);
                moby_set_state(o, 3, -1);
            }
        }
        item_machine_pose_item(o, s->use_alt != 0 ? s->alt_item_index : s->item_index, 1.0f, 0.1f, 1.0f, 3.0f, -0.55f, 3.0f, s->progress);
        draw_callback2_add(item_machine_draw_helix, o);
        if (rand_below_us(3) == 0) {
            item_machine_spawn_helix_sparks_us(o);
        }
        break;
    case 3:
        if (moby_state_entered(o) != 0) {
            s->progress = 0;
        }
        s->progress += 0.150000006f;
        if (s->progress >= 1.0f) {
            s->progress = 1.0f;
            moby_set_state(o, 4, -1);
        }
        item_machine_pose_item(o, s->use_alt != 0 ? s->alt_item_index : s->item_index, 0.1f, 2.0f, 3.0f, 0.5f, 3.0f, 3.0f, s->progress);
        break;
    case 4:
        if (moby_state_entered(o) != 0) {
            s->progress = 0;
        }
        s->progress += 0.0799999982f;
        if (s->progress >= 1.0f) {
            item_machine_set_item_state(s->use_alt != 0 ? s->alt_item_index : s->item_index, 0);
            s->progress = 1.0f;
            moby_set_state(o, 5, -1);
        }
        item_machine_pose_item(o, s->use_alt != 0 ? s->alt_item_index : s->item_index, 2.0f, 1.0f, 0.5f, 1.0f, 3.0f, 3.0f, s->progress);
        break;
    case 5:
        n = &moby_array_base_l02_us[s->use_alt != 0 ? s->alt_item_index : s->item_index];
        if (fabs_asm(n->position.z - o->position.z) < 0.1f) {
            p = n->pvar;
            if (s->parent_index < 0) {
                p->unk_DC = 2;
            } else {
                p->unk_DC = 0;
            }
            moby_set_state(o, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L02_0039DD50 */
