#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/shared/weapons/laser_emitter_update.h"
#include "vu0.h"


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
void laser_emitter_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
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
    if (level_chunk_is_current_at(moby + 0x10)) {
        if (moby[0x20] == 0) laser_emitter_init(moby, pvars);
        if (moby[0x20] == 1) {
            laser_emitter_trace(moby, pvars);
            draw_callback_add(laser_emitter_draw, moby);
        }
    }
}
/* localdecomp:end func_L04_0035A050 */

/* localdecomp:start func_L04_0035A158 */
/* PROVISIONAL, VU0 j-constraint form (docs/wiki/Matching-Patterns.md, "VU0 j-form") */
typedef struct {
    vu0_v4 p0;
    vu0_v4 p1;
    s32 st;
    s32 t;
    u8 pad28[8];
} LaserBeamSegment;

typedef struct {
    s32 st;
    s32 t;
    u8 *moby;
    s32 time;
} LaserBeamHitState;

typedef struct {
    s32 w0;
    u8 *moby;
    u8 *target;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
    s32 w30;
    s32 w34;
    s32 w38;
    u8 pad3C[4];
    u32 w40;
    u32 w44;
    s32 w48;
    s32 w4C;
    LaserBeamSegment seg[4];
    LaserBeamHitState slot[4];
    vu0_v4 v150;
} LaserEmitterVars;

__asm__(".extern D_L04_001DFE80, 4");
extern u8 *cuboid_table;
extern s32 level_current;
extern u8 progress_flags[][16];
extern u8 D_001BBB18[][8];
extern u8 *laser_emitter_second_model_spawn(u8 *);
extern u8 *laser_emitter_model_spawn(u8 *);
extern void moby_sounds_stop(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void gravity_direction(void *, void *, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void laser_relay_shut_off(u8 *);
extern u8 *laser_relay_spawn(void *);
extern s32 moby_set_state(u8 *, s32, s32);

/* Sets up a laser emitter: clears its beams and state, creates the emitter model, aims it at its
   target cuboid and, when its saved progress flag is set, starts it already switched with a
   redirect point. Then enters state 1. */
void laser_emitter_init(void *moby_ptr, void *pvars_ptr) {
    u8 *moby = moby_ptr;
    LaserEmitterVars *pvars = pvars_ptr;
    vu0_v4 forward;
    vu0_v4 up;
    vu0_v4 side;
    u8 *spawned;
    s32 i;
    s32 k;

    moby[0x30] = 0x20;
    *(s16 *)(moby + 0x32) = 0x20;
    pvars->w0 = 0;
    pvars->moby = 0;
    pvars->target = 0;
    pvars->w30 = 0;
    if (pvars->w14 >= 2) {
        pvars->w14 = 1;
    } else if (pvars->w14 < 0) {
        pvars->w14 = 0;
    }
    if (pvars->wC != -1 || pvars->w10 != -1) {
        pvars->w18 = pvars->w14;
    } else {
        pvars->w18 = 1;
    }
    pvars->w2C = 0;
    for (i = 0; i < 4; i++) {
        pvars->seg[i].t = 0;
        pvars->seg[i].st = 0;
        pvars->slot[i].st = 0;
        pvars->slot[i].t = 0;
        pvars->slot[i].moby = 0;
        pvars->slot[i].time = 0;
    }
    pvars->w40 = 0xFFFFFFFF;
    pvars->w44 = 0xFFFFFFFF;
    spawned = 0;
    if (pvars->w20 != -1) {
        if (pvars->w20 != 0) {
            spawned = laser_emitter_second_model_spawn(moby);
        } else {
            spawned = laser_emitter_model_spawn(moby);
        }
    }
    moby[0x30] = 0xFE;
    if (level_current == 11) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
    }
    if (pvars->w48 != 0 && spawned != 0) {
        *(s32 *)(spawned + 0x98) = 0;
        *(u16 *)(spawned + 0x34) = (*(u16 *)(spawned + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(spawned, 1);
    }
    k = pvars->w4C;
    if (k != -1) {
        u8 *p = cuboid_table + (k << 7);
        *(u16 *)(moby + 0x34) |= 0x100;
        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(p + 0x30)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(moby + 0x10)));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(forward) : "j"(qr));
        }
        vec_set_length(&forward, &forward, 1.0f);
        gravity_direction(moby + 0x10, &up, 1);
        vec_set_length(&up, &up, 1.0f);
        vec3_cross(&side, &forward, &up);
        vec_set_length(&side, &side, 1.0f);
        *(vu0_q *)(moby + 0xC0) = *(vu0_q *)&forward;
        *(vu0_q *)(moby + 0xD0) = *(vu0_q *)&side;
        *(vu0_q *)(moby + 0xE0) = *(vu0_q *)&up;
    }
    if (pvars->w1C != 0) {
        if ((moby[0xB0] != 0xFF && (progress_flags[level_current][moby[0xB0]] & 0x80)) ||
            (pvars->w34 != -1 && D_001BBB18[level_current][pvars->w34])) {
            pvars->w18 = pvars->w14 ^ 1;
            pvars->w2C = 0;
            if (pvars->w1C != 0) {
                pvars->wC = -1;
                pvars->w10 = -1;
            }
            if (pvars->w38 != -1) {
                u8 *v = cuboid_table + (pvars->w38 << 7);
                *(vu0_q *)&forward = *(vu0_q *)(v + 0x30);
                vec_scale(&up, v, level_current == 11 ? 80.0f : 40.0f);
                vec_add_ba(&up, &up, &forward);
                vec_sub_ab(&side, &up, &forward);
                vec_set_length(&side, &side, 1.0f);
                if (pvars->moby != 0) {
                    laser_relay_shut_off(pvars->moby);
                }
                spawned = laser_relay_spawn(&forward);
                pvars->moby = spawned;
                *(vu0_q *)&pvars->v150 = *(vu0_q *)&side;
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
void laser_beam_switch_off(s32 *beam, s32 *hit) {
    if (beam[8] == 1) {
        s32 frame = frame_counter_0035A4F8;
        beam[8] = 2;
        beam[9] = frame;
        hit[0] = 0;
        hit[2] = 0;
        hit[3] = 0;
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
u8 *laser_emitter_linked_receiver(u8 *moby, u8 *other) {
    u8 *pvars = *(u8 **)(moby + 104);
    if ((*(s32 *)(pvars + 36) != -1 && other == moby_array + (*(s32 *)(pvars + 36) << 8)) ||
        (*(s32 *)(pvars + 40) != -1 && other == moby_array + (*(s32 *)(pvars + 40) << 8))) {
        return other;
    }
    return 0;
}
/* localdecomp:end func_L04_0035A568 */

/* localdecomp:start func_L04_0035A5B8 */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;
extern u8 coll_hit_position[];
extern s32 coll_line(void *, Vec4 *, s32, s32, s32);
extern void segment_closest_point(Vec4 *, void *, void *, void *);
extern float vec_distance_squared(void *, Vec4 *);
/* Returns 1 when point b is within 0.4 units of the segment from a to pos, with the segment cut
   short where a collision line between them hits. */
s32 laser_path_reaches(void *from, Vec4 *to, void *target) {
    Vec4 closest;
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
s32 coll_ignore_list_add(u8 **list, s32 *count, u8 *moby) {
    if (*count >= 15) {
        return 0;
    }
    list[*count] = moby;
    (*count)++;
    *(s32 *)(moby + 152) = 0;
    return 1;
}
/* localdecomp:end func_L04_0035A660 */

/* localdecomp:start func_L04_0035A6A0 */
/* Gives every moby in the list its class's collision back and empties the list. */
void coll_ignore_list_restore(u8 **list, s32 *count) {
    s32 i;
    for (i = 0; i < *count; i++) {
        u8 *moby = list[i];
        *(s32 *)(moby + 152) = *(s32 *)(*(u8 **)(moby + 36) + 16);
    }
    *count = 0;
}
/* localdecomp:end func_L04_0035A6A0 */
