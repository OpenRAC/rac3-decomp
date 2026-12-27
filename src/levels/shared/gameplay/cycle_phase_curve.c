#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L03_0034B440 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_wrap_front(f32);

/* Evaluates a repeating curve: the phase (time mod period) / period, reversed when invert is 1,
   is passed through a shape (0 linear, 1 cosine ease, 2 quadratic ease, 3 to 5 other sine and
   quadratic curves) and then an output mapping (0 as is, 3 to -1..1, 1 and 2 through
   `angle_wrap_front` over a full or quarter turn). */
f32 cycle_phase_curve(s32 invert, s32 mode, s32 shape, f32 t, f32 period) {
    f32 phase;
    f32 shaped;
    f32 result;

    phase = (f32)((s32)t % (s32)period) / period;
    if (invert == 1) {
        phase = 1.0f - phase;
    }
    switch (shape) {
    case 0:
        shaped = phase;
        break;
    case 1:
        shaped = 0.5f - fast_cos(phase * 3.1415927f) * 0.5f;
        break;
    case 2:
        if (phase < 0.5f) {
            shaped = (phase + phase) * phase;
        } else {
            shaped = (phase + phase) * (2.0f - phase) - 1.0f;
        }
        break;
    case 3:
        if (phase < 0.5f) {
            shaped = fast_sin(phase * 3.1415927f) * 0.5f;
        } else {
            shaped = 1.0f - fast_sin((1.0f - phase) * 3.1415927f) * 0.5f;
        }
        break;
    case 4:
        if (phase < 0.5f) {
            shaped = (phase + phase) * (1.0f - phase);
        } else {
            shaped = (phase + phase) * (phase - 1.0f) + 1.0f;
        }
        break;
    case 5:
        shaped = (fast_cos(phase * 6.2831855f) + 1.0f) * 0.5f;
        break;
    }
    switch (mode) {
    case 0:
        result = shaped;
        break;
    case 3:
        result = (shaped + shaped) - 1.0f;
        break;
    case 1:
        result = angle_wrap_front(shaped * 6.2831855f);
        break;
    case 2:
        result = angle_wrap_front(shaped * 1.5707964f);
        break;
    }
    return result;
}
/* localdecomp:end func_L03_0034B440 */

/* localdecomp:start func_L03_0034B6C0 */
extern s32 level_chunk_is_current_at(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_class_bangles(void *, u16 *, s32 *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 enemy_take_hit_from_pvars(void *, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
void container_release_contents(struct Moby *arg0);
extern void moby_remove(void *);
long vec3_nearly_equal(f32 *a, f32 *b);
extern f32 rand_range(f32, f32);
extern u8 moby_class_slot_table[];
extern struct ContainerCollLineResult container_coll_line_result;
extern struct GameCameraPosition game_camera_position;

/* Updates a breakable container that stands on the ground or on a moby below it. When its hit
   points (pvars +0x30) run out it throws debris, releases its contents and is removed; if its
   support goes away it falls to the ground. */
void container_update(struct Moby *moby) {
    vu0_v4 bottom, top;
    u16 bangle_mask;
    s32 bangle_count;
    struct ContainerVars *pvars;
    s32 i;
    s32 j;
    s32 *content_ids;
    vu0_v4 *line_end;
    u16 old_bangles;
    f32 ground_height;

    if (!level_chunk_is_current_at(&moby->position)) return;
    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->mode_flags |= 0x100;
        pvars->unk_152 = 0;
        for (i = 0; i < 2; i++) {
            if ((&pvars->first_class)[i] != -1) (pvars->unk_152)++;
        }
        content_ids = &pvars->first_class;
        for (j = 0; j < 2; j++) {
            if (moby_class_slot_table[content_ids[j]] == 255) pvars->unk_152 = 0;
        }
        moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        moby_class_bangles(moby, &bangle_mask, &bangle_count);
        bottom = moby->position;
        top = moby->position;
        top.z += 0.5f;
        bottom.z -= 1.0f;
        moby->bangles = bangle_mask;
        line_end = &bottom;
        if (coll_line(&top, line_end, 0, moby, 0)) {
            if (container_coll_line_result.hit) {
                struct Moby *other;
                pvars->unk_152 = 0;
                other = (struct Moby *)container_coll_line_result.hit;
                pvars->unk_15C = other;
                moby->rotation = other->position;
            }
        }
        /* Bit 0x80 of pvars +0x152 marks it as resting; the low bits count its contents. */
        pvars->unk_152 |= 0x80;
        if (pvars->damage.health <= 0.0f) pvars->damage.health = 30.0f;
        if (pvars->damage.max_health <= 0) pvars->damage.health = 30.0f;
        moby_set_state(moby, 1, -1);
    /* State 0 runs on into this case. */
    case 1:
        old_bangles = moby->bangles;
        if (enemy_take_hit_from_pvars(moby, 0, 0, 0)) pvars->damage.hit_delay = pvars->unk_150;
        if (old_bangles != moby->bangles && !moby->class_byte) {
            moby_play_sound(0, 0, moby);
            moby->class_byte = 17;
        }
        if (moby->class_byte) moby->class_byte--;
        if (pvars->damage.health <= 0.0f) {
            vu0_v4 *p = &bottom;
            *(vu0_q *)p = *(vu0_q *)&moby->matrix[2];
            vec_set_length(p, p, 0.0400000028f);
            crate_debris_spawn(moby, 65535, p, 255, 180, 0, 0, 35, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
            moby_play_sound(0, 0, moby);
            container_release_contents(moby);
            moby_remove(moby);
            return;
        }
        if (pvars->unk_15C) {
            struct Moby *other = pvars->unk_15C;
            if (other->state == 254 || ((u8 *)pvars->unk_15C)[0x20] == 253) {
                pvars->unk_15C = 0;
                pvars->unk_152 &= 0xFF7F;
            }
        }
        if ((pvars->unk_15C == 0 || vec3_nearly_equal((f32 *)((u8 *)pvars->unk_15C + 0x10), (f32 *)(&moby->rotation))) && (pvars->unk_152 & 0x80)) return;
        pvars->unk_152 &= 0xFF7F;
        ground_height = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        if (ground_height < moby->position.z) {
            moby->position.z -= 0.0980000123f;
            if (moby->position.z < ground_height) {
                game_camera_position.unk_20 = rand_range(0.0f, 0.25f);
                game_camera_position.unk_28 = 17;
                game_camera_position.unk_2C = 0;
                moby->position.z = ground_height;
                pvars->unk_152 |= 0x80;
            }
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L03_0034B6C0 */

/* localdecomp:start func_L03_0034BAF0 */

extern struct Moby *moby_spawn(s32 a, s32 b);
extern void moby_update_bounds(struct Moby *m);

/*
 * Spawns a moby of the given class at the source's position, rotation and tint, remembering the
 * source. Returns 0 when the class is 0, not loaded, or no moby is free.
 */
struct Moby *moby_l03_spawn_at_moby(struct MobySpawnAtSource *source, s32 class_id) {
    struct Moby *moby;

    if (moby_class_slot_table[class_id] == 255) {
        return 0;
    }
    if (class_id == 0) {
        return 0;
    }
    moby = moby_spawn(class_id, 128);
    if (moby != 0) {
        moby->position = source->position;
        moby->rotation = source->rotation;
        moby->light = source->light;
        moby->update_dist = source->update_dist;
        moby->draw_dist = source->update_dist;
        moby->parent = source;
        moby->in_view = 1;
        if (moby->pclass != 0) {
            moby_update_bounds(moby);
        }
        return moby;
    }
    return 0;
}
/* localdecomp:end func_L03_0034BAF0 */

/* localdecomp:start func_L03_0034BBA0 */
extern s32 rand_below(s32);
struct Moby *moby_l03_spawn_at_moby(struct MobySpawnAtSource *a0, s32 a1);

/* from rac4-decomp's func_L01_004BE460, renamed, constants adapted */
void container_release_contents(struct Moby *moby) {
    struct ContainerVars *pvars = moby->pvar;
    u16 flags;
    s32 first_class;
    s32 second_class;
    flags = pvars->unk_152 & 0xFF7F;
    pvars->unk_152 = flags;
    if (flags == 0)
        return;
    first_class = pvars->first_class;
    second_class = pvars->second_class;
    if (first_class != -1 && second_class != -1) {
        switch (rand_below(3)) {
        case 0:
            moby_l03_spawn_at_moby(moby, pvars->first_class);
            break;
        case 2:
            moby_l03_spawn_at_moby(moby, pvars->first_class);
        case 1:
            moby_l03_spawn_at_moby(moby, pvars->second_class);
            break;
        }
    } else if (first_class != -1 && first_class != second_class) {
        moby_l03_spawn_at_moby(moby, first_class);
    } else if (second_class != -1) {
        moby_l03_spawn_at_moby(moby, second_class);
    }
}
/* localdecomp:end func_L03_0034BBA0 */

/* localdecomp:start func_L03_0034BC80 */
extern s32 float_within(f32, f32, f32);

/* Returns 1 when the x, y and z of two vectors are each equal to within 0.001, otherwise 0. */
long vec3_nearly_equal(f32 *a, f32 *b) {
    long equal = 0;
    if (float_within(a[0], b[0], 0.001f) && float_within(a[1], b[1], 0.001f)) {
        s32 t = float_within(a[2], b[2], 0.001f) != 0;
        equal = t;
    }
    return equal;
}
/* localdecomp:end func_L03_0034BC80 */
