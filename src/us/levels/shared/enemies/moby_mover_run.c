#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "structs/sound.h"
#include "common.h"
#include "vu0.h"
#include "pvars/shared_gameplay.h"
extern u8 sound_slots_base_us[];
extern u8 *moby_array_base_veldin_us;
extern f32 vec_distance_squared(void *, void *);
#include "vu0.h"
#include "vu0.h"
extern void moby_mover_run_us(struct MobyMoverRunObject *, struct MoverVars *);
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
void moby_mover_run_us(struct MobyMoverRunObject *object, struct MoverVars *state) {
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
    moby = moby_array_base_veldin_us + (state->target_index << 8);
    if (state->move_x != 0.0f || state->move_y != 0.0f || state->move_z != 0.0f) {
        rotate = 1;
        if (state->turn_x == 0.0f && state->turn_y == 0.0f) {
            rotate = 0;
            if (state->turn_z != 0.0f) rotate = 1;
        }
        origin = (GatlingVec4 *)&state->start_position;
        vectors[2].q = origin->q;
        if (state->wanted) {
            vec_scale_us(&vectors[4], &state->axis_x, state->move_x);
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            vec_scale_us(&vectors[4], &state->axis_y, state->move_y);
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            vec_scale_us(&vectors[4], &state->axis_z, state->move_z);
            vec_add_ab(&vectors[2], &vectors[2], &vectors[4]);
        }
        position = (GatlingVec4 *)&object->position;
        vec_sub_ba(&vectors[4], &vectors[2], position);
        distance = vec_length_us(&vectors[4]);
        approach_eased_speed_us((f32 *)&state->speed, distance, state->speed_up * 0.000277777785f, state->slow_down * 0.000277777785f, state->max_speed * NTSC_FRAME_TIME);
        vec_set_length_us((u8 *)&vectors[4], &vectors[4], state->speed);
        vec_add_ab(position, position, &vectors[4]);
        if (rotate) {
            f32 length, fraction;
            vectors[4].f[0] = state->move_x;
            vectors[4].f[1] = state->move_y;
            vectors[4].f[2] = state->move_z;
            length = vec_length_us(&vectors[4]);
            fraction = vec_distance_us(position, origin) / length;
            object->rotation.x = angle_add_us(state->start_rotation.x, state->turn_x * fraction * DEG_TO_RAD(1.0f));
            object->rotation.y = angle_add_us(state->start_rotation.y, state->turn_y * fraction * DEG_TO_RAD(1.0f));
            object->rotation.z = angle_add_us(state->start_rotation.z, state->turn_z * fraction * DEG_TO_RAD(1.0f));
            mat3_from_euler_vu0_us(object->unk_C0, &object->rotation);
        }
    } else {
        rotate = 1;
        vectors[3].q = *(vu0_q *)&state->start_rotation;
        if (state->wanted) {
            vectors[3].f[0] += state->turn_x;
            vectors[3].f[1] += state->turn_y;
            vectors[3].f[2] += state->turn_z;
        }
    }
    changed = 0;
    if (rotate && vec_distance_squared(&vectors[1], &object->rotation) > (DEG_TO_RAD(0.01f) * DEG_TO_RAD(0.01f))) changed = 1;
    else if (vec_distance_squared(&vectors[0], &object->position) > 1.0000001111620804e-06f) changed = 1;
    if (changed) {
        if (moby->oclass == 0x1C28 && !state->unk_58) {
            s32 id = state->sound_slot;
            struct SoundSlot *entry;
            if (id == -1 || (entry = sound_slots_base_us + (id << 7), entry->owner != moby) || !entry->state) {
                state->sound_slot = moby_play_sound_us(0, 4, moby);
            }
        }
        moby->position = object->position;
        if (rotate) {
            moby->rotation = object->rotation;
            mat3_from_euler_vu0_us(moby->matrix, &moby->rotation);
        }
        moby_update_bounds_us(moby);
        if (*(unsigned long *)&state->unk_48 == 0) return;
        if (state->wanted) {
            if (state->unk_40 >= 0 && state->unk_48 && !sound_slot_active_for_moby(moby, state->unk_50)) {
                state->unk_50 = moby_play_sound_us(state->unk_40, 4, moby);
            }
            stop_003A8288(state->unk_54, moby);
            state->unk_54 = -1;
        } else {
            if (state->unk_44 >= 0 && state->unk_4C && !sound_slot_active_for_moby(moby, state->unk_54)) {
                state->unk_54 = moby_play_sound_us(state->unk_44, 4, moby);
            }
            stop_003A8288(state->unk_50, moby);
            state->unk_50 = -1;
        }
    } else {
        stop_003A8288(state->unk_54, moby);
        state->unk_54 = -1;
        stop_003A8288(state->unk_50, moby);
        state->unk_50 = -1;
        stop_003A8288(state->sound_slot, moby);
        state->sound_slot = -1;
    }
}
/* localdecomp:end func_L01_003A6B00 */
