#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "structs/sound.h"
#include "common.h"
#include "vu0.h"
extern u8 sound_slots_base_us[];
extern u8 *moby_array_base_veldin_us;
extern f32 vec_distance_squared(void *, void *);
#include "vu0.h"
#include "vu0.h"
extern void moby_mover_run_us(struct MobyMoverRunObject *, struct Moby *);
#include "vu0.h"
#include "structs/hero.h"
#include "structs/enemies_types.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_003A6B00 */
/* Stops the sound in slot id if it is still the one playing on this moby; -1 means none. */
static __inline__ void stop_003A8288(s32 id, struct Moby *moby) {
    extern void sound_stop_us(int);
    if (id != -1) {
        struct SoundSlot *entry = sound_slots_base_us + (id << 7);
        if (entry->owner == moby && entry->state) sound_stop_us(id);
    }
}
/* Run state of a mover: eases its target moby toward the start or end pose (translation along
   three axes and rotation in degrees), moves it only when the pose changed, and starts or stops
   the movement sounds. */
void moby_mover_run_us(struct MobyMoverRunObject *object, struct Moby *state) {
    extern s32 moby_mover_update_activation(struct Moby *o, MobyMoverVars *p);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 vec_length_us(void *);
    extern void approach_eased_speed_us(f32 *, f32, f32, f32, f32);
    extern void vec_set_length_us(u8 *, GatlingVec4 *, f32);
    extern f32 vec_distance_us(void *, void *);
    extern f32 angle_add_us(f32, f32);
    extern void mat3_from_euler_vu0_us(void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_update_bounds_us(void *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    GatlingVec4 vectors[5];
    struct Moby *moby;
    GatlingVec4 *origin, *position;
    s32 rotate, changed;
    f32 distance;
    vectors[0].q = *(vu0_q *)&object->position;
    vectors[1].q = *(vu0_q *)&object->rotation;
    moby_mover_update_activation((struct Moby *)object, (MobyMoverVars *)state);
    moby = moby_array_base_veldin_us + (*(s32 *)&state->bsphere.z << 8);
    if (state->position.x != 0.0f || state->position.y != 0.0f || state->position.z != 0.0f) {
        rotate = 1;
        if (*(f32 *)&state->next == 0.0f && state->scale == 0.0f) {
            rotate = 0;
            if (*(f32 *)&state->update_dist != 0.0f) rotate = 1;
        }
        origin = (GatlingVec4 *)&state->height_min;
        vectors[2].q = origin->q;
        if (state->pvar) {
            vec_scale_us(&vectors[4], &state->guber, state->position.x);
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            vec_scale_us(&vectors[4], &state->free_until, state->position.y);
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            vec_scale_us(&vectors[4], &state->mission, state->position.z);
            vec_add_ab(&vectors[2], &vectors[2], &vectors[4]);
        }
        position = (GatlingVec4 *)&object->position;
        vec_sub_ba(&vectors[4], &vectors[2], position);
        distance = vec_length_us(&vectors[4]);
        approach_eased_speed_us((f32 *)&state->anim_flags, distance, *(f32 *)&state->state * 0.000277777785f, *(f32 *)&state->pclass * 0.000277777785f, state->position.w * 0.0166666675f);
        vec_set_length_us((u8 *)&vectors[4], &vectors[4], *(f32 *)&state->anim_flags);
        vec_add_ab(position, position, &vectors[4]);
        if (rotate) {
            f32 length, fraction;
            vectors[4].f[0] = state->position.x;
            vectors[4].f[1] = state->position.y;
            vectors[4].f[2] = state->position.z;
            length = vec_length_us(&vectors[4]);
            fraction = vec_distance_us(position, origin) / length;
            object->rotation.x = angle_add_us(state->bsphere_class.x, *(f32 *)&state->next * fraction * 0.01745329238474369f);
            object->rotation.y = angle_add_us(state->bsphere_class.y, state->scale * fraction * 0.01745329238474369f);
            object->rotation.z = angle_add_us(state->bsphere_class.z, *(f32 *)&state->update_dist * fraction * 0.01745329238474369f);
            mat3_from_euler_vu0_us(object->unk_C0, &object->rotation);
        }
    } else {
        rotate = 1;
        vectors[3].q = *(vu0_q *)&state->bsphere_class;
        if ((s32)state->pvar) {
            vectors[3].f[0] += *(f32 *)&state->next;
            vectors[3].f[1] += state->scale;
            vectors[3].f[2] += *(f32 *)&state->update_dist;
        }
    }
    changed = 0;
    if (rotate && vec_distance_squared(&vectors[1], &object->rotation) > 3.0461741573617473e-08f) changed = 1;
    else if (vec_distance_squared(&vectors[0], &object->position) > 1.0000001111620804e-06f) changed = 1;
    if (changed) {
        if (moby->oclass == 0x1C28 && !(s32)state->prev_keyframe) {
            s32 id = *(s32 *)&state->matrix[1].x;
            struct SoundSlot *entry;
            if (id == -1 || (entry = sound_slots_base_us + (id << 7), entry->owner != moby) || !entry->state) {
                *(s32 *)&state->matrix[1].x = moby_play_sound_us(0, 4, moby);
            }
        }
        moby->position = object->position;
        if (rotate) {
            moby->rotation = object->rotation;
            mat3_from_euler_vu0_us(moby->matrix, &moby->rotation);
        }
        moby_update_bounds_us(moby);
        if (*(unsigned long *)&state->anim_speed == 0) return;
        if ((s32)state->pvar) {
            if (*(s32 *)&state->prev_key >= 0 && *(s32 *)&state->anim_speed && !sound_slot_active_for_moby(moby, (s32)state->anim_layer)) {
                *(s32 *)&state->anim_layer = moby_play_sound_us(*(s32 *)&state->prev_key, 4, moby);
            }
            stop_003A8288((s32)state->first_joint_layer, moby);
            *(s32 *)&state->first_joint_layer = -1;
        } else {
            if (*(s32 *)&state->anim_time >= 0 && *(s32 *)&state->anim_step && !sound_slot_active_for_moby(moby, (s32)state->first_joint_layer)) {
                *(s32 *)&state->first_joint_layer = moby_play_sound_us(*(s32 *)&state->anim_time, 4, moby);
            }
            stop_003A8288((s32)state->anim_layer, moby);
            *(s32 *)&state->anim_layer = -1;
        }
    } else {
        stop_003A8288((s32)state->first_joint_layer, moby);
        *(s32 *)&state->first_joint_layer = -1;
        stop_003A8288((s32)state->anim_layer, moby);
        *(s32 *)&state->anim_layer = -1;
        stop_003A8288(*(s32 *)&state->matrix[1].x, moby);
        *(s32 *)&state->matrix[1].x = -1;
    }
}
/* localdecomp:end func_L01_003A6B00 */
