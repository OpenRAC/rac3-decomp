#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_00301710 */
extern struct CollResult coll_result_us;
extern f32 D_L01_001EAAA8[];
/* Makes a freed nanotech holder fall: rides a moving platform it has landed on, finds the ground
   with a collision line, and accelerates downward until it rests there. Outside the current level
   chunk it is put in state 5. */
void nanotech_holder_fall_us(struct Moby *object)
{
    extern s32 level_chunk_is_current_at(void *);
    extern void moby_set_state(void *, s32, s32);
    extern void moby_pin_apply(void *, void *, void *, void *, void *, void *);
    extern void offset_down_gravity_us(GatlingVec4 *, GatlingVec4 *, GatlingVec4 *, f32);
    extern s32 coll_line_us(GatlingVec4 *, s32 *, s32, s32, s32);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern s32 moby_moving_collision_us(void *);
    extern void moby_pin_set(void *, void *, void *, void *, void *, void *);
    GatlingVec4 bottom, top, zero;
    struct NanotechVars *state = object->pvar;
    GatlingVec4 *position = (GatlingVec4 *)&object->position;
    s32 collided = 0;
    f32 ground;
    if (!level_chunk_is_current_at(position)) {
        moby_set_state(object, 5, -1);
        return;
    }
    if (state->platform) {
        qzero(&zero);
        moby_pin_apply(object, state->platform, state->pin_position, &zero, position, &zero);
    }
    bottom = *position;
    offset_down_gravity_us(position, &bottom, &bottom, -0.5f);
    top = bottom;
    offset_down_gravity_us(position, &top, &top, 1.5f);
    if (coll_line_us(&bottom, (s32 *)&top, 2, (s32)object, 0)) {
        collided = 1;
        ground = D_L01_001EAAA8[0];
    } else {
        ground = top.f[2];
    }
    if (collided && (u8 *)coll_result_us.moby) {
        if (moby_is_class_500_to_540_us(coll_result_us.moby)) {
            state->anchor.x = ((struct NanotechHolderFallObject *)coll_result_us.moby)->anchor_x;
            object->position.x = state->anchor.x;
            state->anchor.y = ((struct NanotechHolderFallObject *)coll_result_us.moby)->anchor_y;
            object->position.y = state->anchor.y;
            object->position.z = coll_result_us.pos.z;
            *(GatlingVec4 *)&state->anchor = *(GatlingVec4 *)&object->position;
            offset_down_gravity_us(&object->position, &state->anchor, &state->anchor, -0.5f);
        } else if (!state->platform && moby_moving_collision_us((u8 *)coll_result_us.moby)) {
            void *hit = (u8 *)coll_result_us.moby;
            state->platform = hit;
            moby_pin_set(object, hit, &object->position, &object->rotation, state->pin_position, &zero);
        }
    }
    if (object->position.z <= ground) {
        object->position.z = ground;
        object->class_byte = 0;
        *(s32 *)&state->unk_50 = 0;
    } else {
        object->class_byte = 1;
        if ((void *)(void *)state->platform) state->unk_78 -= state->unk_50;
        else object->position.z -= state->unk_50;
        state->unk_50 += 0.00272222236f;
        state->unk_50 = state->unk_50 > 0.3f ? 0.3f : state->unk_50;
    }
}
/* localdecomp:end func_L01_00301710 */
