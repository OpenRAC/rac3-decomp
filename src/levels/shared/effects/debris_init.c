#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/debris_init.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/shared_effects_records.h"
#include "structs/gameplay_types.h"
#include "structs/effects_types.h"


/* localdecomp:start func_L01_003F7CE0 */
extern s32 moby_bangle_points(struct Moby *self, void *a, void *buf, s32 b);
extern void moby_bangle_sphere(void *, s32, void *);
extern void vec_to_moby_space(void *, void *, void *, s32);
extern void vec_scale(Vec4f *, Vec4f *, f32);

/* Sets up a debris moby's variables: velocity, spin quaternion, gravity (per second squared),
   lifetime in frames, bounce sound and mode. Also stores the pivot it turns about, in its own
   frame; modes 1 and 2 use bangle index and show only that one. */
void debris_init(struct Moby *moby, s32 mode, s32 index, vu0_q *velocity, vu0_q *spin, s32 sound, s32 life, f32 gravity) {
    struct DebrisVars *pvars = moby->pvar;
    vu0_v4 center;
    gravity *= 0.00040000002f;
    moby->collision = 0;
    moby->mode_flags |= 0x100;
    *(vu0_q *)&pvars->unk_00 = *velocity;
    *(vu0_q *)&pvars->plane = *spin;
    pvars->unk_38 = 0.45f;
    pvars->unk_3C = 0.040000003f;
    pvars->unk_40 = 0.5f;
    pvars->unk_44 = 0.015707964f;
    pvars->gravity = gravity;
    pvars->unk_4C = 0.0025132743f;
    pvars->life = life;
    pvars->sound = sound;
    pvars->state = mode;
    pvars->vertex_count = 0;
    pvars->count = 0;
    pvars->points = 0;
    switch (mode) {
    case 2:
        pvars->bangle = index;
        moby->bangles = (1 << index) | 0x8000;
        pvars->vertex_count = moby_bangle_points(moby, &pvars->offset, pvars->points, index);
        vec_sub_ab(&pvars->offset, &pvars->offset, &moby->position);
        vec_to_moby_space(moby, &pvars->offset, &pvars->offset, 0);
        break;
    case 0:
    case 3:
        vec_scale(&pvars->offset, (Vec4f *)moby, 0.0009765625f);
        pvars->offset.w = moby->bsphere.w * 0.0009765625f;
        vec_sub_ab(&pvars->offset, &pvars->offset, &moby->position);
        vec_to_moby_space(moby, &pvars->offset, &pvars->offset, 0);
        break;
    case 1:
        pvars->bangle = index;
        moby->bangles = (1 << index) | 0x8000;
        moby_bangle_sphere(moby, index, &center);
        vec_sub_ab(&pvars->offset, &center, &moby->position);
        vec_to_moby_space(moby, &pvars->offset, &pvars->offset, 0);
        break;
    }
}
/* localdecomp:end func_L01_003F7CE0 */

/* localdecomp:start func_L01_003F7EE8 */
extern void moby_pvar_point_position(u8 *self, void *out);
extern s32 moby_collision_vertices(struct Moby *m, Vec4f *out, s32 max);
extern s32 debris_tumble_step(struct Moby *self);
extern s32 debris_mode4_step_003F7EE8();
extern s32 debris_mode5_step_003F7EE8();
extern s32 debris_ball_step(struct Moby *self);
extern s32 timer_tick_short(void *a);

/* Updates a debris moby by its mode and returns 1 when it is done: it came to rest or timed out
   (the conditions differ by mode), or it left the 2..1021 world bounds. */
s32 debris_moby_physics(struct Moby *self) {
    f32 unused_out[4];
    u8 vertices[0x200];
    f32 tmp[4];
    struct DebrisVars *pvars;
    s32 ret;
    f32 coordinate;

    ret = 0;
    pvars = self->pvar;
    moby_pvar_point_position((u8 *)self, unused_out);
    switch (pvars->state) {
    case 0:
    case 2:
        if (pvars->state == 0) {
            pvars->vertex_count = moby_collision_vertices(self, vertices, 0x20);
        } else {
            moby_bangle_points(self, tmp, vertices, pvars->bangle);
        }
        pvars->points = vertices;
        ret = debris_tumble_step(self);
        if (pvars->count != 0 || timer_tick_short(&pvars->life) != 0) {
            ret = 1;
        }
        pvars->points = 0;
        break;
    case 4:
        ret = debris_mode4_step_003F7EE8(self);
        break;
    case 5:
        ret = debris_mode5_step_003F7EE8(self);
        break;
    case 1:
    case 3:
        ret = debris_ball_step(self);
        if (timer_tick_short(&pvars->life) != 0) {
            ret = 1;
        }
        break;
    }
    coordinate = self->position.x;
    if (coordinate < 2.0f || coordinate > 1021.0f) {
        return 1;
    }
    coordinate = self->position.y;
    if (coordinate < 2.0f || coordinate > 1021.0f) {
        return 1;
    }
    coordinate = self->position.z;
    if (coordinate < 2.0f || coordinate > 1021.0f) {
        return 1;
    }
    return ret;
}
/* localdecomp:end func_L01_003F7EE8 */

/* localdecomp:start func_L01_003F8080 */
extern s32 velocity_bounce(struct DebrisVars *v, f32 *a, f32 *b, f32 scale, f32 min);
extern void debris_tip_step(struct Moby *self);
extern void debris_fly_step(struct Moby *self);
extern s32 debris_vertex_collide(struct Moby *self);
extern void vec_set_length(void *a, void *b, f32 s);
extern void vec3_cross(void *out, void *m, void *v);
extern void spin_add_turn(u8 *self, void *a, void *b);
extern void gravity_direction(void *a, void *b, s32 c);

extern s32 moby_play_sound(s32 a, s32 b, struct Moby *c);
extern u32 debris_add_contact(struct Moby *self, s32 a, void *b);
extern void sound_slot_set_local_offset(s32 a, void *b);
extern u8 coll_hit_normal[];

/* One frame of a tumbling piece: moves it, and if a vertex hits something kicks its spin and
   bounces its velocity, recording the vertex as a resting contact once the bounce has died out.
   Returns 1 when three contacts hold it. */
s32 debris_tumble_step(struct Moby *self) {
    DebrisInitView a;
    DebrisInitView b;
    struct DebrisVars *pvars;
    u8 contact_count;
    s32 hit_vertex;
    s32 sound_handle;

    pvars = self->pvar;
    contact_count = pvars->count;
    if (contact_count >= 3) {
        return 1;
    }
    if (contact_count != 0) {
        debris_tip_step(self);
    } else {
        debris_fly_step(self);
    }
    /* below, a is the spin kick (normal x velocity) and b the up direction at the moby */
    hit_vertex = debris_vertex_collide(self);
    if (hit_vertex != -1) {
        sound_handle = -1;
        vec_set_length(coll_hit_normal, coll_hit_normal, 1.0f);
        vec3_cross(&a, coll_hit_normal, pvars);
        spin_add_turn((u8 *)self, &pvars->plane, &a);
        gravity_direction(&self->position, &b, 1);
        if (((s32 (*)(void *a, void *b, void *c, f32 d, f32 e))velocity_bounce)(pvars, coll_hit_normal, &b, pvars->unk_38, pvars->unk_3C) == 0) {
            if (pvars->sound != 255 && pvars->count == 0) {
                sound_handle = moby_play_sound(pvars->sound, 0, self);
            }
            debris_add_contact(self, hit_vertex, &b);
        } else if (pvars->sound != 255) {
            sound_handle = moby_play_sound(pvars->sound, 0, self);
        }
        if (sound_handle != -1) {
            sound_slot_set_local_offset(sound_handle, &pvars->offset);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003F8080 */

/* localdecomp:start func_L01_003F8208 */
#include "vu0.h"


extern void debris_ball_fly_step_003F8208(struct Moby *a0);
extern s32 debris_sphere_collide_003F8208(struct Moby *self);
extern void spin_add_turn_003F8208(struct Moby *self, void *a, void *b);
extern f32 vec3_dot(void *, f32 *);
extern f32 vec_length(void *);
extern void approach_float(f32 *, f32, f32);
extern void quaternion_from_axis_sine(u8 *a0, void *a1, f32 f12);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern s32 level_sound_play(s32, s32, s32);
extern void sound_slot_set_local_offset_003F8208(s32 a, void *b);
extern void vec_reflect_003F8208(void *, void *, void *);
extern u8 coll_hit_normal_003F8208[];

/* One frame of a piece that collides as a single sphere at its pivot. On floor it bounces with
   half its speed, or, once the bounce is small, rolls and slows; off anything steeper it
   reflects. Always returns 0. */
s32 debris_ball_step(struct Moby *self) {
    DebrisInitView spin_kick;
    DebrisInitView up;
    DebrisInitView impulse;
    DebrisInitView roll;
    f32 speed;
    struct DebrisVars *pvars;
    f32 into_speed;
    f32 bounce;
    s32 sound_handle;

    pvars = self->pvar;
    debris_ball_fly_step_003F8208(self);
    if (debris_sphere_collide_003F8208(self) != 0) {
        vec_set_length(coll_hit_normal_003F8208, coll_hit_normal_003F8208, 1.0f);
        vec3_cross(&spin_kick, coll_hit_normal_003F8208, pvars);
        spin_add_turn_003F8208(self, &pvars->plane, &spin_kick);
        gravity_direction(&self->position, &up, 1);
        if (vec3_dot(&up, coll_hit_normal_003F8208) > 0.7f) {
            into_speed = vec3_dot(pvars, coll_hit_normal_003F8208);
            bounce = into_speed * 0.5f;
            if (fabs_asm(bounce) < 0.040000003f) {
                bounce = 0.0f;
            }
            vec_set_length(&impulse, coll_hit_normal_003F8208, into_speed + bounce);
            vec_sub_ab(pvars, pvars, &impulse);
            if (bounce == 0.0f) {
                speed = vec_length(pvars);
                approach_float(&speed, 0.040000003f, 0.0028000001f);
                vec_set_length(pvars, pvars, speed);
                vec3_cross(&roll, pvars, coll_hit_normal_003F8208);
                quaternion_from_axis_sine(&roll, &roll, (vec_length(&roll) * -0.5f) / pvars->offset.w);
                quat_nlerp_shortest(&pvars->plane, &pvars->plane, &roll, 0.1f);
            }
            if (fabs_asm(into_speed) >= 0.040000003f) {
                if (pvars->sound != 255) {
                    sound_handle = moby_play_sound(pvars->sound, 0, self);
                } else {
                    sound_handle = level_sound_play(8, 0, (s32)self);
                }
                if (sound_handle != -1) {
                    sound_slot_set_local_offset_003F8208(sound_handle, &pvars->offset);
                }
            }
        } else {
            vec_reflect_003F8208(pvars, pvars, coll_hit_normal_003F8208);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003F8208 */

/* localdecomp:start func_L01_003F8470 */
/* Always returns 1: debris mode 4 ends at once. */
s32 debris_mode4_step(void) {
    return 1;
}
/* localdecomp:end func_L01_003F8470 */

/* localdecomp:start func_L01_003F8478 */
/* Always returns 1: debris mode 5 ends at once. */
s32 debris_mode5_step(void) {
    return 1;
}
/* localdecomp:end func_L01_003F8478 */

/* localdecomp:start func_L01_003F8480 */
extern void offset_down_gravity(void *, void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);

/* Free flight for a debris moby: adds gravity to its velocity, moves it, and applies its spin so
   that it turns about its pivot. */
void debris_fly_step(struct Moby *moby) {
    struct DebrisVars *pvars = moby->pvar;
    f32 scratch[24];
    offset_down_gravity(&moby->position, pvars, pvars, pvars->gravity);
    vec_add_ba(&moby->position, &moby->position, pvars);
    vec_rotate_by_matrix(scratch, &pvars->offset, moby->matrix);
    front_mat3_from_quat(&pvars->plane, scratch + 12);
    matrix_multiply(moby->matrix, scratch + 12, moby->matrix);
    vec_rotate_by_matrix(scratch + 4, &pvars->offset, moby->matrix);
    vec_sub_ba(scratch + 8, scratch + 4, scratch);
    vec_sub_ab(&moby->position, &moby->position, scratch + 8);
}
/* localdecomp:end func_L01_003F8480 */

/* localdecomp:start func_L01_003F8550 */

/* Same free flight step as `debris_fly_step`, used by the single-sphere debris: gravity,
   movement, and spin about the pivot. */
void debris_ball_fly_step(struct Moby *moby) {
    struct DebrisBallFlyStepVars *pvars = moby->pvar;
    f32 scratch[24];
    offset_down_gravity(&moby->position, pvars, pvars, pvars->distance);
    vec_add_ba(&moby->position, &moby->position, pvars);
    vec_rotate_by_matrix(scratch, &pvars->unk_20, moby->matrix);
    front_mat3_from_quat(pvars->unk_10, scratch + 12);
    matrix_multiply(moby->matrix, scratch + 12, moby->matrix);
    vec_rotate_by_matrix(scratch + 4, &pvars->unk_20, moby->matrix);
    vec_sub_ba(scratch + 8, scratch + 4, scratch);
    vec_sub_ab(&moby->position, &moby->position, scratch + 8);
}
/* localdecomp:end func_L01_003F8550 */

/* localdecomp:start func_L01_003F8620 */
#include "vu0.h"


extern void vec3_lerp(void *, void *, void *, f32);
extern void spin_add_turn_003F8620(struct Moby *self, void *a, void *b);
extern void vec_project_on_axis_003F8620(struct Moby *a0, u8 *a1, u8 *a2);

/* Tips a piece over its contact: gravity adds spin about the contact vertex (or, with two
   contacts, only about the edge between them), and the moby turns about that point. */
void debris_tip_step(struct Moby *moby) {
    struct DebrisVars *pvars = moby->pvar;
    f32 scratch[44];
    if (pvars->count >= 2) {
        vec3_lerp(scratch, (u8 *)pvars->points + pvars->indices_59 * 16, (u8 *)pvars->points + pvars->indices_5A * 16, 0.5f);
        vec_sub_ab(scratch + 16, (u8 *)pvars->points + pvars->indices_59 * 16, (u8 *)pvars->points + pvars->indices_5A * 16);
        vec_rotate_by_matrix(scratch + 16, scratch + 16, moby->matrix);
    } else {
        *(vu0_q *)scratch = ((vu0_q *)pvars->points)[pvars->indices_59];
    }
    vec_rotate_by_matrix(scratch + 4, scratch, moby->matrix);
    gravity_direction(&moby->position, scratch + 20, 1);
    vec_sub_ab(scratch + 24, scratch, &pvars->offset);
    vec_rotate_by_matrix(scratch + 24, scratch + 24, moby->matrix);
    vec_set_length(scratch + 24, scratch + 24, 1.0f);
    vec3_cross(scratch + 28, scratch + 24, scratch + 20);
    vec_set_length(scratch + 28, scratch + 28, pvars->unk_4C);
    spin_add_turn_003F8620(moby, &pvars->plane, scratch + 28);
    if (pvars->count >= 2) {
        vec_project_on_axis_003F8620(moby, &pvars->plane, (u8 *)(scratch + 16));
    }
    front_mat3_from_quat(&pvars->plane, scratch + 32);
    matrix_multiply(moby->matrix, scratch + 32, moby->matrix);
    vec_rotate_by_matrix(scratch + 8, scratch, moby->matrix);
    vec_sub_ba(scratch + 12, scratch + 8, scratch + 4);
    vec_sub_ab(&moby->position, &moby->position, scratch + 12);
}
/* localdecomp:end func_L01_003F8620 */

/* localdecomp:start func_L01_003F8820 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20[0xC];
    /* 0x2C */ f32 radius;
    /* 0x30 */ void *unk_30;
    /* 0x34 */ u8 pad_34[0x20];
    /* 0x54 */ u8 *parent;
    /* 0x58 */ u8 vertex_count;
    /* 0x59 */ u8 contacts[3];
    /* 0x5C */ u8 contact_count;
} DebrisContactVars;
extern s32 dma_packet_buffers_veldin[];
extern s32 dma_packet_cursor;
extern s32 dma_packet_buffer_size_veldin;
extern s32 dma_packet_buffer_index_veldin;
extern s32 coll_temp_buffer;
extern s32 level_current_veldin;
__asm__(".extern D_L01_001D545C, 16");
extern vu0_v4 coll_hit_point_l01[];
extern void packet_wait_flags(s32);
extern s32 coll_sphere_push(void *, s32, f32, u8 *);
extern s32 func_L01_003FE1E8(void *, void *, s32, s32);

/* Tests the piece's vertices against nearby collision, skipping those already in contact. On the
   first one through a surface, pushes the moby back out and returns its index; returns -1 when
   none hit, and forgets all contacts when nothing is near. */
s32 debris_vertex_collide(struct Moby *moby) {
    vu0_v4 pivot;
    vu0_v4 vertex;
    vu0_v4 past_hit;
    vu0_v4 push;
    DebrisContactVars *pvars = moby->pvar;
    s32 flags;
    s32 nearby;
    s32 i;
    s32 k;
    s32 found;
    f32 depth;

    vec_rotate_by_matrix(&pivot, pvars->unk_20, moby->matrix);
    vec_add_ab(&pivot, &pivot, &moby->position);
    coll_temp_buffer = dma_packet_buffers_veldin[dma_packet_buffer_index_veldin] + dma_packet_buffer_size_veldin - 0x8000;
    if (coll_temp_buffer < dma_packet_cursor) {
        packet_wait_flags(1);
        coll_temp_buffer = dma_packet_buffers_veldin[1 - dma_packet_buffer_index_veldin] + dma_packet_buffer_size_veldin - 0x8000;
    }
    switch (level_current_veldin) {
    case 0x2A:
    case 0x2D:
        flags = 0xB20;
        break;
    case 0x29:
        flags = 0xD20;
        break;
    default:
        flags = 0x20;
        break;
    }
    nearby = coll_sphere_push(&pivot, flags | 0x42, pvars->radius, pvars->parent);
    if (nearby != 0) {
        for (i = 0; i < pvars->vertex_count; i++) {
            found = 0;
            for (k = 0; k < pvars->contact_count; k++) {
                if (pvars->contacts[k] == i) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                vec_rotate_by_matrix(&vertex, pvars->unk_30 + i * 16, moby->matrix);
                vec_add_ab(&vertex, &vertex, &moby->position);
                if (func_L01_003FE1E8(&pivot, &vertex, nearby, 0)) {
                    vec_sub_ab(&past_hit, &vertex, &coll_hit_point_l01[0]);
                    vec_set_length(&coll_hit_point_l01[2], &coll_hit_point_l01[2], 1.0f);
                    depth = vec3_dot(&past_hit.x, &coll_hit_point_l01[2].x);
                    vec_set_length(&push, &coll_hit_point_l01[2], -depth);
                    vec_add_ab(&moby->position, &moby->position, &push);
                    return i;
                }
            }
        }
    } else {
        pvars->contact_count = 0;
    }
    return -1;
}
/* localdecomp:end func_L01_003F8820 */

/* localdecomp:start func_L01_003F8A90 */
#include "vu0.h"
extern vu0_v4 coll_resolved_position;

static __inline__ void gp_add_n_003F8A90(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_s *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_s *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_s *)d) : "j"(qr));
}

static __inline__ void gp_copy_003F8A90(void *d, void *s) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_s *)s));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_s *)d) : "j"(q));
}

/* Collides the piece's pivot sphere (radius at pvar +0x2C) with the world, ignoring its parent.
   On a hit, moves the moby by the push-out and returns 1. */
s32 debris_sphere_collide(struct Moby *moby) {
    vu0_v4 pivot;
    vu0_v4 push;
    vu0_v4 moby_pos;
    vu0_v4 q;
    struct DebrisVars *pvars = moby->pvar;

    vec_rotate_by_matrix(&pivot, &pvars->offset, moby->matrix);
    gp_add_n_003F8A90(&pivot, &pivot, &moby->position);
    if (coll_sphere_push(&pivot, 2, pvars->offset.w, pvars->parent)) {
        vu0_q qo, qd, t, x, y;
        gp_copy_003F8A90(&q, &pivot);
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=&j"(qo), "=&j"(qd) : "m"(*(vu0_s *)&moby->position), "m"(coll_resolved_position));
        __asm__("sqc2 %1, %0" : "=m"(moby_pos) : "j"(qo));
        __asm__("lqc2 %1, %2\n\tvsub.xyz %0, %0, %1" : "+j"(qd), "=&j"(t) : "m"(q));
        __asm__("sqc2 %1, %0" : "=m"(push) : "j"(qd));
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=&j"(x), "=&j"(y) : "m"(push), "m"(moby_pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(y), "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(moby->position) : "j"(x));
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003F8A90 */

/* localdecomp:start func_L01_003F8B30 */
typedef struct {
    u8 gap0[0x10];
    u8 plane[0x10];
    u8 gap20[0x10];
    vu0_q *points;
    u8 gap34[0x25];
    u8 indices[3];
    u8 count;
} S_003F8B30;
extern void debris_prune_contacts(struct Moby *self, s32 i, void *dir);
extern void vec_project_on_axis(u8 *a0, u8 *a1, u8 *a2);

/* Records a vertex as a resting contact, drops contacts that no longer help hold the piece, and
   with more than one left limits the spin to the edge between the first two. Returns the contact
   count. */
u32 debris_add_contact(struct Moby *self, s32 vertex, void *up) {
    vu0_q edge;
    S_003F8B30 *pvars = self->pvar;
    pvars->indices[pvars->count] = vertex;
    pvars->count++;
    debris_prune_contacts(self, pvars->count - 1, up);
    if (pvars->count != 1) {
        vec_sub_ab(&edge, &pvars->points[pvars->indices[0]], &pvars->points[pvars->indices[1]]);
        vec_rotate_by_matrix(&edge, &edge, &self->matrix[0]);
        vec_project_on_axis(self, pvars->plane, (u8 *)&edge);
    }
    return pvars->count;
}
/* localdecomp:end func_L01_003F8B30 */

/* localdecomp:start func_L01_003F8BE0 */
typedef struct {
    u8 gap0[0x30];
    vu0_v4 *points;
    u8 gap34[0x25];
    u8 indices[3];
    u8 count;
} S_003F8BE0;

/* Prunes the contact list after a contact was added at slot new_slot, working in the plane
   across up: removes contacts on the new one's side of it, and if three are left drops one when
   the cross-product tests say it is not needed. */
void debris_prune_contacts(struct Moby *self, s32 new_slot, void *up) {
    vu0_v4 new_offset;
    vu0_v4 offsets[3];
    vu0_v4 along_up;
    vu0_v4 crosses[4];
    S_003F8BE0 *pvars = self->pvar;
    s32 i;

    vec_rotate_by_matrix(&new_offset, &pvars->points[pvars->indices[new_slot]], self->matrix);
    vec_set_length(&along_up, up, vec3_dot(up, (f32 *)&new_offset));
    vec_sub_ab(&new_offset, &new_offset, &along_up);
    for (i = 0; i < pvars->count; i++) {
        if (pvars->indices[i] == new_slot) {
            *(vu0_q *)&offsets[i] = *(vu0_q *)&new_offset;
        } else {
            vec_sub_ab(&offsets[i], &pvars->points[pvars->indices[i]], &pvars->points[pvars->indices[new_slot]]);
            vec_rotate_by_matrix(&offsets[i], &offsets[i], self->matrix);
            vec_set_length(&along_up, up, vec3_dot(up, (f32 *)&offsets[i]));
            vec_sub_ab(&offsets[i], &offsets[i], &along_up);
            if (vec3_dot(&offsets[i], (f32 *)&new_offset) > 0.0f) {
                pvars->indices[i] = pvars->indices[pvars->count - 1];
                pvars->count--;
            }
        }
    }
    if (pvars->count == 3) {
        vec3_cross(&crosses[0], &offsets[0], &offsets[2]);
        vec3_cross(&crosses[1], &offsets[1], &offsets[2]);
        vec3_cross(&crosses[2], &offsets[0], &offsets[1]);
        vec3_cross(&crosses[3], &offsets[1], &offsets[0]);
        if (vec3_dot(&crosses[0], (f32 *)&crosses[2]) < 0.0f) {
            pvars->indices[1] = pvars->indices[2];
            pvars->count--;
        } else if (vec3_dot(&crosses[1], (f32 *)&crosses[3]) < 0.0f) {
            pvars->indices[0] = pvars->indices[2];
            pvars->count--;
        }
    }
}
/* localdecomp:end func_L01_003F8BE0 */

/* localdecomp:start func_L01_003F8E78 */
extern f32 fast_sin(f32);
extern void quat_multiply(void *, void *, void *);

/* Adds a turn to the spin quaternion: half of the vector turn, capped at sin(0.9 degrees), and
   then limits the spin's vector part to sin(1.8 degrees). */
void spin_add_turn(u8 *self, void *spin, void *turn)
{
    vu0_q half_turn;
    f32 length;
    f32 turn_cap;
    f32 spin_cap;

    half_turn = *(vu0_q *)turn;
    length = vec_length(&half_turn) * 0.5f;
    turn_cap = fast_sin(0.015707964077591896f);
    spin_cap = fast_sin(0.03141592815518379f);
    if (turn_cap < length)
        length = turn_cap;
    quaternion_from_axis_sine((u8 *)&half_turn, &half_turn, length);
    quat_multiply(spin, spin, &half_turn);
    if (spin_cap < vec_length(spin))
        quaternion_from_axis_sine(spin, spin, spin_cap);
}
/* localdecomp:end func_L01_003F8E78 */

/* localdecomp:start func_L01_003F8F48 */
/* Replaces vec by its projection onto the direction of axis. */
void vec_project_on_axis(u8 *a0, u8 *vec, u8 *axis) {
    vu0_q unit_axis;
    ((void (*)(void *a0, u8 *vec, f32 f12))vec_set_length)(&unit_axis, axis, 1.0f);
    quaternion_from_axis_sine(vec, &unit_axis, ((f32 (*)(void *a0, u8 *vec))vec3_dot)(&unit_axis, vec));
}
/* localdecomp:end func_L01_003F8F48 */

/* localdecomp:start func_L01_003F8F98 */
extern void vec_reflect(struct DebrisVars *, struct DebrisVars *, f32 *);
/* Reflects the velocity v off the surface normal. On floor (dot of up and normal over 0.7) it
   also takes off loss times the speed, at least min_loss. Returns 0 once no speed is left. */
s32 velocity_bounce(struct DebrisVars *v, f32 *normal, f32 *up, f32 loss, f32 min_loss) {
    f32 speed;
    f32 drop;
    vec_reflect(v, v, normal);
    speed = vec_length(v);
    if (0.7f < vec3_dot(up, normal)) {
        drop = speed * loss;
        if (drop < min_loss) {
            drop = min_loss;
        }
        approach_float(&speed, 0.0f, drop);
        ((void (*)(f32 *, f32 *, f32))vec_set_length)(v, v, speed);
    }
    return speed != 0.0f;
}
/* localdecomp:end func_L01_003F8F98 */

/* localdecomp:start func_L01_003F9080 */
/* Copies up to max vertices of the moby class's collision data into out, scaled by the moby's
   scale over 1024, with w = 1. Returns the number written, 0 when the class has none. */
s32 moby_collision_vertices(struct Moby *moby, Vec4f *out, s32 max) {
    struct MobyCollisionVerticesCollision *collision;
    s16 *vertex;
    s32 count;
    s32 i;
    f32 scale;
    collision = moby->pclass->collision;
    if (collision == 0) {
        return 0;
    }
    count = collision->unk_0C / 8;
    vertex = (s16 *)((u8 *)collision + collision->unk_04 + 16);
    if (max < count) {
        count = max;
    }
    scale = moby->scale * 0.0009765625f;
    for (i = 0; i < count; i++) {
        out[i].x = vertex[0];
        out[i].y = vertex[1];
        out[i].z = vertex[2];
        vertex += 4;
        vec_scale(&out[i], &out[i], scale);
        out[i].w = 1.0f;
    }
    return count;
}
/* localdecomp:end func_L01_003F9080 */
