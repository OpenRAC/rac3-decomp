#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/shared_effects_records.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_0039C418 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    u8 *object;
    u8 pad1c[0xc];
    f32 height;
} PickupFloorHit;
extern PickupFloorHit D_L01_001EAA80_0039C418;
extern f32 D_L01_001EAAA8_0039C418[];
/* Keeps a pickup resting on the ground: follows a moving platform it is on, finds the floor from
   0.5 above to 1 below, and falls with growing speed (at most 0.3 per frame) until it lands. Off
   the loaded level chunk it changes to state 5 instead. */
void nanotech_orbs_fall_us(struct Moby *object)
{
    extern s32 level_chunk_is_current_at(void *);
    extern void moby_set_state(void *, s32, s32);
    extern void moby_pin_apply(void *, void *, void *, void *, void *, void *);
    extern void offset_down_gravity_us(Vec4 *, Vec4 *, Vec4 *, f32);
    extern s32 coll_line_us(Vec4 *, s32 *, s32, s32, s32);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern s32 moby_moving_collision_us(void *);
    extern void moby_pin_set(void *, void *, void *, void *, void *, void *);
    Vec4 bottom, top, zero;
    struct Nanotech2Vars *state = object->pvar;
    Vec4 *position = (Vec4 *)&object->position;
    s32 collided = 0;
    f32 ground;
    if (!level_chunk_is_current_at(position)) {
        moby_set_state(object, 5, -1);
        return;
    }
    if (state->hit) {
        qzero(&zero);
        moby_pin_apply(object, state->hit, state->pin_position, &zero, position, &zero);
    }
    bottom = *position;
    offset_down_gravity_us(position, &bottom, &bottom, -0.5f);
    top = bottom;
    offset_down_gravity_us(position, &top, &top, 1.5f);
    if (coll_line_us(&bottom, (s32 *)&top, 2, (s32)object, 0)) {
        collided = 1;
        ground = D_L01_001EAAA8_0039C418[0];
    } else {
        ground = top.v[2];
    }
    if (collided && D_L01_001EAA80_0039C418.object) {
        if (moby_is_class_500_to_540_us(D_L01_001EAA80_0039C418.object)) {
            state->unk_10.x = ((struct NanotechOrbsFallObject *)D_L01_001EAA80_0039C418.object)->unk_10;
            object->position.x = state->unk_10.x;
            state->unk_10.y = ((struct NanotechOrbsFallObject *)D_L01_001EAA80_0039C418.object)->unk_14;
            object->position.y = state->unk_10.y;
            object->position.z = D_L01_001EAA80_0039C418.height;
            *(Vec4 *)&state->unk_10 = *(Vec4 *)&object->position;
            offset_down_gravity_us(&object->position, &state->unk_10, &state->unk_10, -0.5f);
        } else if (!state->hit && moby_moving_collision_us(D_L01_001EAA80_0039C418.object)) {
            void *hit = D_L01_001EAA80_0039C418.object;
            state->hit = hit;
            moby_pin_set(object, hit, &object->position, &object->rotation, state->pin_position, &zero);
        }
    }
    if (object->position.z <= ground) {
        object->position.z = ground;
        object->class_byte = 0;
        *(s32 *)&state->unk_40 = 0;
    } else {
        object->class_byte = 1;
        if (state->hit) state->unk_68 -= state->unk_40;
        else object->position.z -= state->unk_40;
        state->unk_40 += 0.0027222224f;
        state->unk_40 = state->unk_40 > 0.3f ? 0.3f : state->unk_40;
    }
}
/* localdecomp:end func_L01_0039C418 */
