#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/shared/weapons/laser_emitter_update.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_audio_records.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "pvars/shared_gameplay.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L04_0035A050 */
__asm__(".extern D_L04_001DD4E8, 4");
__asm__(".extern D_L04_001DD4EC, 4");
__asm__(".extern D_L04_001DD4F0, 4");
__asm__(".extern D_L04_001DD4F4, 4");
extern s32 level_current;
extern f32 laser_emitter_update_dist_margin;
extern s32 laser_emitter_update_dist_max;
extern f32 laser_emitter_draw_dist;
extern s32 laser_emitter_draw_dist_max;
extern s32 level_chunk_is_current_at(void *);
extern void laser_emitter_init(void *, void *);
extern void laser_emitter_trace(void *, void *);
extern void laser_emitter_draw(void);
extern void draw_callback_add(void *, void *);
/* Update of a laser emitter: sets the draw distance tunables for levels 11 and 19, and while its
   chunk is current runs the state 0 setup or the state 1 beam update and queues the beam draw. */
void laser_emitter_update(struct Moby *moby) {
    struct LaserEmitterVars *pvars = moby->pvar;
    if (level_current == 11 && laser_emitter_update_dist_margin != 255.0f) {
        laser_emitter_update_dist_margin = 255.0f;
        laser_emitter_draw_dist = 255.0f;
        laser_emitter_update_dist_max = 255;
        laser_emitter_draw_dist_max = 255;
    } else if (level_current == 19 && laser_emitter_update_dist_margin != 255.0f) {
        laser_emitter_update_dist_margin = 64.0f;
        laser_emitter_draw_dist = 64.0f;
        laser_emitter_update_dist_max = 64;
        laser_emitter_draw_dist_max = 64;
    }
    if (level_chunk_is_current_at(&moby->position)) {
        if (moby->state == 0) laser_emitter_init(moby, pvars);
        if (moby->state == 1) {
            laser_emitter_trace(moby, pvars);
            draw_callback_add(laser_emitter_draw, moby);
        }
    }
}
/* localdecomp:end func_L04_0035A050 */

/* localdecomp:start func_L04_0035A158 */
/* PROVISIONAL, VU0 j-constraint form (docs/wiki/Matching-Patterns.md, "VU0 j-form") */


typedef struct {
    s32 unk_00;
    u8 *moby;
    u8 *target;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    u8 pad24[4];
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 cuboid_index;
    u8 pad3C[4];
    u32 unk_40;
    u32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    LaserBeamSegment seg[4];
    LaserBeamHitState slot[4];
    vu0_v4 unk_150;
} LaserEmitterVars;

__asm__(".extern D_L04_001DFE80, 4");
extern u8 *cuboid_table;
extern u8 progress_flags[][16];
extern u8 D_001BBB18[][8];
extern u8 *laser_emitter_second_model_spawn(struct Moby *);
extern u8 *laser_emitter_model_spawn(struct Moby *);
extern void moby_sounds_stop(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void gravity_direction(void *, void *, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void laser_relay_shut_off(u8 *);
extern u8 *laser_relay_spawn(void *);
extern s32 moby_set_state(struct Moby *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
} LaserEmitterUpdateData;


/* Sets up a laser emitter: clears its beams and state, creates the emitter model, aims it at its
   target cuboid and, when its saved progress flag is set, starts it already switched with a
   redirect point. Then enters state 1. */
void laser_emitter_init(void *moby_ptr, void *pvars_ptr) {
    struct Moby *moby = moby_ptr;
    LaserEmitterVars *pvars = pvars_ptr;
    vu0_v4 forward;
    vu0_v4 up;
    vu0_v4 side;
    struct Moby *spawned;
    s32 i;
    s32 k;

    moby->update_dist = 0x20;
    moby->draw_dist = 0x20;
    pvars->unk_00 = 0;
    pvars->moby = 0;
    pvars->target = 0;
    pvars->unk_30 = 0;
    if (pvars->unk_14 >= 2) {
        pvars->unk_14 = 1;
    } else if (pvars->unk_14 < 0) {
        pvars->unk_14 = 0;
    }
    if (pvars->unk_0C != -1 || pvars->unk_10 != -1) {
        pvars->unk_18 = pvars->unk_14;
    } else {
        pvars->unk_18 = 1;
    }
    pvars->unk_2C = 0;
    for (i = 0; i < 4; i++) {
        pvars->seg[i].t = 0;
        pvars->seg[i].st = 0;
        pvars->slot[i].st = 0;
        pvars->slot[i].t = 0;
        pvars->slot[i].moby = 0;
        pvars->slot[i].time = 0;
    }
    pvars->unk_40 = 0xFFFFFFFF;
    pvars->unk_44 = 0xFFFFFFFF;
    spawned = 0;
    if (pvars->unk_20 != -1) {
        if (pvars->unk_20 != 0) {
            spawned = laser_emitter_second_model_spawn(moby);
        } else {
            spawned = laser_emitter_model_spawn(moby);
        }
    }
    moby->update_dist = 0xFE;
    if (level_current == 11) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
    }
    if (pvars->unk_48 != 0 && spawned != 0) {
        spawned->collision = 0;
        spawned->mode_flags = (spawned->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(spawned, 1);
    }
    k = pvars->unk_4C;
    if (k != -1) {
        LaserEmitterUpdateData *p = cuboid_table + (k << 7);
        moby->mode_flags |= 0x100;
        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(p->unk_30));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(moby->position));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(forward) : "j"(qr));
        }
        vec_set_length(&forward, &forward, 1.0f);
        gravity_direction(&moby->position, &up, 1);
        vec_set_length(&up, &up, 1.0f);
        vec3_cross(&side, &forward, &up);
        vec_set_length(&side, &side, 1.0f);
        moby->matrix[0] = forward;
        moby->matrix[1] = side;
        moby->matrix[2] = up;
    }
    if (pvars->unk_1C != 0) {
        if ((moby->mission != 0xFF && (progress_flags[level_current][moby->mission] & 0x80)) ||
            (pvars->unk_34 != -1 && D_001BBB18[level_current][pvars->unk_34])) {
            pvars->unk_18 = pvars->unk_14 ^ 1;
            pvars->unk_2C = 0;
            if (pvars->unk_1C != 0) {
                pvars->unk_0C = -1;
                pvars->unk_10 = -1;
            }
            if (pvars->cuboid_index != -1) {
                struct MiniturretVars *v = cuboid_table + (pvars->cuboid_index << 7);
                forward = v->forward;
                vec_scale(&up, v, level_current == 11 ? 80.0f : 40.0f);
                vec_add_ba(&up, &up, &forward);
                vec_sub_ab(&side, &up, &forward);
                vec_set_length(&side, &side, 1.0f);
                if (pvars->moby != 0) {
                    laser_relay_shut_off(pvars->moby);
                }
                spawned = laser_relay_spawn(&forward);
                pvars->moby = spawned;
                pvars->unk_150 = side;
                pvars->slot[0].st = 4;
            }
        }
    }
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L04_0035A158 */

/* localdecomp:start func_L04_0035A4F8 */
__asm__(".extern D_L04_001DF940_0035A4F8, 4");
extern s32 frame_counter_0035A4F8;

/* Turns off a beam that was on: its state becomes 2 (fading), stamped with the current frame,
   and the matching hit record is cleared. */
void laser_beam_switch_off(struct LaserBeam *beam, struct LaserHit *hit) {
    if (beam->unk_20 == 1) {
        s32 frame = frame_counter_0035A4F8;
        beam->unk_20 = 2;
        beam->frame = frame;
        hit->hit = 0;
        hit->unk_08 = 0;
        hit->unk_0C = 0;
    }
}
/* localdecomp:end func_L04_0035A4F8 */

/* localdecomp:start func_L04_0035A528 */
extern s32 frame_counter;

/* Marks a beam on (state 1) for this frame. A beam that was off records the frame it came on,
   one that was fading gets 0; the hit record is stamped with the current frame. */
void laser_beam_switch_on(s32 *beam, s32 *hit) {
    if (beam[8] != 1) {
        if (beam[8] == 2) {
            beam[9] = 0;
        } else {
            beam[9] = frame_counter;
        }
        beam[8] = 1;
    }
    hit[1] = frame_counter;
}
/* localdecomp:end func_L04_0035A528 */

/* localdecomp:start func_L04_0035A568 */
extern u8 *moby_array;
/* Returns a1 when it is one of the two mobys whose indices are at pvar +0x24 and +0x28 of a0,
   else 0. */
u8 *laser_emitter_linked_receiver(struct Moby *moby, u8 *other) {
    struct LaserEmitterVars *pvars = moby->pvar;
    if ((pvars->unk_24 != -1 && other == moby_array + (pvars->unk_24 << 8)) ||
        (pvars->cuboid_index2 != -1 && other == moby_array + (pvars->cuboid_index2 << 8))) {
        return other;
    }
    return 0;
}
/* localdecomp:end func_L04_0035A568 */

/* localdecomp:start func_L04_0035A5B8 */
extern u8 coll_hit_position[];
extern s32 coll_line(void *, vu0_v4 *, s32, s32, s32);
extern void segment_closest_point(vu0_v4 *, void *, void *, void *);
extern float vec_distance_squared(void *, vu0_v4 *);
/* Returns 1 when point b is within 0.4 units of the segment from a to pos, with the segment cut
   short where a collision line between them hits. */
s32 laser_path_reaches(void *from, vu0_v4 *to, void *target) {
    vu0_v4 closest;
    if (coll_line(from, to, 2, 0, 0)) {
        segment_closest_point(&closest, from, coll_hit_position, target);
    } else {
        closest = *to;
    }
    if (vec_distance_squared(target, &closest) > 0.16000001f) return 0;
    return 1;
}
/* localdecomp:end func_L04_0035A5B8 */

/* localdecomp:start func_L04_0035A660 */
/* Appends a moby to a list of at most 15 and turns its collision off; returns 0 when the list is
   full. */
s32 coll_ignore_list_add(u8 **list, s32 *count, struct Moby *moby) {
    if (*count >= 15) {
        return 0;
    }
    list[*count] = moby;
    (*count)++;
    moby->collision = 0;
    return 1;
}
/* localdecomp:end func_L04_0035A660 */

/* localdecomp:start func_L04_0035A6A0 */
/* Gives every moby in the list its class's collision back and empties the list. */
void coll_ignore_list_restore(u8 **list, s32 *count) {
    s32 i;
    for (i = 0; i < *count; i++) {
        struct Moby *moby = list[i];
        moby->collision = moby->pclass->collision;
    }
    *count = 0;
}
/* localdecomp:end func_L04_0035A6A0 */
