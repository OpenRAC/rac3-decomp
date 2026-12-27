#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern struct CollResult coll_result_us;
#include "vu0.h"
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 zero_vector_us_l01[8];
#include "vu0.h"
#include "structs/aquatos_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_00371F48 */
#include "vu0.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *unk_10;
} HoloPulseUpdateInfo;

struct Moby_373368;
void holo_pulse_draw(struct Moby_373368 *);
/* Update for the Ultrashield's pulse. Its head speeds up every frame and stops at the first thing
   it meets; from frame 15 the tail catches up, the damage fades from frame 32, and at frame 38 it
   is removed. */
void holo_pulse_update_us(struct Moby *obj) {
    extern f32 rand_angle_us(void);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern f32 vec_distance_xy_us(void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern void draw_callback_add(void (*)(struct Moby_373368 *), struct Moby *);
    extern s32 moby_is_triggered(void *);
    extern void holo_pulse_hit_burst(void *, s32);
    extern void moby_set_triggered(void *, s32);
    extern void moby_remove_us(struct Moby *);
    extern void holo_pulse_expire_stub(void *);
    vu0_v4 old, velocity;
    u8 info[0x30];
    vu0_v4 back, acceleration;
    struct HoloPulseVars *state = obj->pvar;
    f32 power = state->damage;
    vu0_v4 *point;
    s32 hit;
    s32 rotation;
    state->unk_38 += 1.0f;
    if (state->unk_38 > 32.0f) power *= 1.0f - (state->unk_38 - 32.0f) / 6.0f;
    if (state->unk_38 > 2.0f) old = state->previous_pos_10;
    else old = state->previous_pos_0;
    rotation = (s32)rand_angle_us();
    particle_spawn_ember_us(&state->previous_pos_10, zero_vector_us_l01, 4, 96, 0xFF1010, rotation, 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (state->unk_38 < 15.0f) {
        state->unk_34 += 0.416666687f;
        vec_set_length_us(&state->previous_pos_10.x, &state->unk_20.x, state->unk_34);
        vec_set_length_us(&velocity, &state->unk_20.x, 0.0666666701f);
        damage_info_fill(info, obj, 0x10000, power, &velocity);
        ((HoloPulseUpdateInfo *)info)->unk_10 = obj;
        ((struct FireballDamage *)info)->oclass = obj->oclass;
        vec_add_ba(&state->previous_pos_10, state, &state->previous_pos_10);
        vec_set_length_us(&back, &state->unk_20.x, -0.416666687f);
        vec_add_ab(&back, &back, &state->previous_pos_10);
        hit = coll_line_us(&state->previous_pos_10, &old, 16, obj->parent, info);
        if (hit) {
            struct CollResult *collision = &coll_result_us;
            if (collision->moby == obj->parent) goto first_continue;
            {
                point = &collision->pos;
                state->previous_pos_10 = *point;
                if (!moby_is_triggered(obj)) {
                    holo_pulse_hit_burst(point, 20);
                    moby_set_triggered(obj, 1);
                }
                moby_remove_us(obj);
                return;
            }
        }
    first_continue:
        draw_callback_add(holo_pulse_draw, obj);
    } else if (state->unk_38 < 38.0f) {
        if (0.416666687f < vec_distance_xy_us(state, &state->previous_pos_10)) {
            state->unk_34 += 0.416666687f;
            vec_set_length_us(&state->previous_pos_10.x, &state->unk_20.x, state->unk_34);
            vec_set_length_us(&velocity, &state->unk_20.x, 0.0666666701f);
            damage_info_fill(info, obj, 0x10000, power, &velocity);
            ((struct FireballDamage *)info)->oclass = obj->oclass;
            vec_add_ba(&state->previous_pos_10, state, &state->previous_pos_10);
            vec_set_length_us(&back, &state->unk_20.x, -0.416666687f);
            vec_add_ab(&back, &back, &state->previous_pos_10);
            hit = coll_line_us(&state->previous_pos_10, &old, 16, obj, info);
            {
                struct Moby *other;
                if (hit) {
                    struct CollResult *collision = &coll_result_us;
                    other = collision->moby;
                    if (other != obj->parent && (other == 0 || other->oclass != 0x1625)) {
                        point = &collision->pos;
                        state->previous_pos_10 = *point;
                        if (!moby_is_triggered(obj)) {
                            holo_pulse_hit_burst(point, 20);
                            moby_set_triggered(obj, 1);
                        }
                        moby_remove_us(obj);
                        return;
                    }
                }
            }
            vec_set_length_us(&acceleration, &state->unk_20.x, 0.833333373f);
            vec_add_ab(state, state, &acceleration);
            draw_callback_add(holo_pulse_draw, obj);
        }
    } else {
        holo_pulse_expire_stub(&state->previous_pos_10);
        moby_remove_us(obj);
    }
}
/* localdecomp:end func_L01_00371F48 */
