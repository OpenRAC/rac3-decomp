#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/debris_init.h"
#include "vu0.h"

typedef struct {
    f32 v[4];
} V4_003F5ED8;
typedef int u128_3F6DA0 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} V_003F6ED8;

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_003F7CE0 */
extern s32 moby_bangle_points(u8 *self, void *a, void *buf, s32 b);
extern void moby_bangle_sphere(void *, s32, void *);
extern void vec_to_moby_space(void *, void *, void *, s32);
extern void vec_scale(V_003F6ED8 *, V_003F6ED8 *, f32);

/* Sets up a debris moby's variables: velocity, spin quaternion, gravity (per second squared),
   lifetime in frames, bounce sound and mode. Also stores the pivot it turns about, in its own
   frame; modes 1 and 2 use bangle index and show only that one. */
void debris_init(u8 *moby, s32 mode, s32 index, vu0_q *velocity, vu0_q *spin, s32 sound, s32 life, f32 gravity) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 center;
    gravity *= 0.00040000002f;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) |= 0x100;
    *(vu0_q *)pvars = *velocity;
    *(vu0_q *)(pvars + 0x10) = *spin;
    *(f32 *)(pvars + 0x38) = 0.45f;
    *(f32 *)(pvars + 0x3C) = 0.040000003f;
    *(f32 *)(pvars + 0x40) = 0.5f;
    *(f32 *)(pvars + 0x44) = 0.015707964f;
    *(f32 *)(pvars + 0x48) = gravity;
    *(f32 *)(pvars + 0x4C) = 0.0025132743f;
    *(s16 *)(pvars + 0x34) = life;
    pvars[0x5E] = sound;
    pvars[0x5D] = mode;
    pvars[0x58] = 0;
    pvars[0x5C] = 0;
    *(s32 *)(pvars + 0x30) = 0;
    switch (mode) {
    case 2:
        *(s16 *)(pvars + 0x36) = index;
        *(u16 *)(moby + 0x7C) = (1 << index) | 0x8000;
        pvars[0x58] = moby_bangle_points(moby, pvars + 0x20, *(void **)(pvars + 0x30), index);
        vec_sub_ab(pvars + 0x20, pvars + 0x20, moby + 0x10);
        vec_to_moby_space(moby, pvars + 0x20, pvars + 0x20, 0);
        break;
    case 0:
    case 3:
        vec_scale((V_003F6ED8 *)(pvars + 0x20), (V_003F6ED8 *)moby, 0.0009765625f);
        *(f32 *)(pvars + 0x2C) = *(f32 *)(moby + 0xC) * 0.0009765625f;
        vec_sub_ab(pvars + 0x20, pvars + 0x20, moby + 0x10);
        vec_to_moby_space(moby, pvars + 0x20, pvars + 0x20, 0);
        break;
    case 1:
        *(s16 *)(pvars + 0x36) = index;
        *(u16 *)(moby + 0x7C) = (1 << index) | 0x8000;
        moby_bangle_sphere(moby, index, &center);
        vec_sub_ab(pvars + 0x20, &center, moby + 0x10);
        vec_to_moby_space(moby, pvars + 0x20, pvars + 0x20, 0);
        break;
    }
}
/* localdecomp:end func_L01_003F7CE0 */

/* localdecomp:start func_L01_003F7EE8 */
extern void moby_pvar_point_position(u8 *self, void *out);
extern s32 moby_collision_vertices(u8 *m, V_003F6ED8 *out, s32 max);
extern s32 moby_bangle_points(u8 *self, void *a, void *buf, s32 b);
extern s32 debris_tumble_step(u8 *self);
extern s32 debris_mode4_step_003F7EE8();
extern s32 debris_mode5_step_003F7EE8();
extern s32 debris_ball_step(u8 *self);
extern s32 timer_tick_short(void *a);

/* Updates a debris moby by its mode and returns 1 when it is done: it came to rest or timed out
   (the conditions differ by mode), or it left the 2..1021 world bounds. */
s32 func_L01_003F7EE8(u8 *self) {
    f32 unused_out[4];
    u8 vertices[0x200];
    f32 tmp[4];
    u8 *pvars;
    s32 ret;
    f32 coordinate;

    ret = 0;
    pvars = *(u8 **)(self + 0x68);
    moby_pvar_point_position(self, unused_out);
    switch (pvars[0x5D]) {
    case 0:
    case 2:
        if (pvars[0x5D] == 0) {
            pvars[0x58] = moby_collision_vertices(self, (V_003F6ED8 *)vertices, 0x20);
        } else {
            moby_bangle_points(self, tmp, vertices, *(s16 *)(pvars + 0x36));
        }
        *(u8 **)(pvars + 0x30) = vertices;
        ret = debris_tumble_step(self);
        if (pvars[0x5C] != 0 || timer_tick_short(pvars + 0x34) != 0) {
            ret = 1;
        }
        *(u8 **)(pvars + 0x30) = 0;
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
        if (timer_tick_short(pvars + 0x34) != 0) {
            ret = 1;
        }
        break;
    }
    coordinate = *(f32 *)(self + 0x10);
    if (coordinate < 2.0f || coordinate > 1021.0f) {
        return 1;
    }
    coordinate = *(f32 *)(self + 0x14);
    if (coordinate < 2.0f || coordinate > 1021.0f) {
        return 1;
    }
    coordinate = *(f32 *)(self + 0x18);
    if (coordinate < 2.0f || coordinate > 1021.0f) {
        return 1;
    }
    return ret;
}
/* localdecomp:end func_L01_003F7EE8 */

/* localdecomp:start func_L01_003F8080 */
extern s32 velocity_bounce(f32 *v, f32 *a, f32 *b, f32 scale, f32 min);
extern void debris_tip_step(u8 *self);
extern void debris_fly_step(u8 *self);
extern s32 debris_vertex_collide(u8 *self);
extern void vec_set_length(void *a, void *b, f32 s);
extern void vec3_cross(void *out, void *m, void *v);
extern void spin_add_turn(u8 *self, void *a, void *b);
extern void gravity_direction(void *a, void *b, s32 c);

extern s32 moby_play_sound(s32 a, s32 b, u8 *c);
extern u32 debris_add_contact(u8 *self, s32 a, void *b);
extern void sound_slot_set_local_offset(s32 a, void *b);
extern u8 coll_hit_normal[];

/* One frame of a tumbling piece: moves it, and if a vertex hits something kicks its spin and
   bounces its velocity, recording the vertex as a resting contact once the bounce has died out.
   Returns 1 when three contacts hold it. */
s32 debris_tumble_step(u8 *self) {
    V4_003F5ED8 a;
    V4_003F5ED8 b;
    u8 *pvars;
    u8 contact_count;
    s32 hit_vertex;
    s32 sound_handle;

    pvars = *(u8 **)(self + 104);
    contact_count = pvars[92];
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
        spin_add_turn(self, pvars + 16, &a);
        gravity_direction(self + 16, &b, 1);
        if (((s32 (*)(void *a, void *b, void *c, f32 d, f32 e))velocity_bounce)(pvars, coll_hit_normal, &b, *(f32 *)(pvars + 56), *(f32 *)(pvars + 60)) == 0) {
            if (pvars[94] != 255 && pvars[92] == 0) {
                sound_handle = moby_play_sound(pvars[94], 0, self);
            }
            debris_add_contact(self, hit_vertex, &b);
        } else if (pvars[94] != 255) {
            sound_handle = moby_play_sound(pvars[94], 0, self);
        }
        if (sound_handle != -1) {
            sound_slot_set_local_offset(sound_handle, pvars + 32);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003F8080 */

/* localdecomp:start func_L01_003F8208 */
#include "vu0.h"

typedef struct {
    f32 v[4];
} V4_003F5ED8_003F8208;

extern void debris_ball_fly_step_003F8208(u8 *a0);
extern s32 debris_sphere_collide_003F8208(u8 *self);
extern void vec_set_length(void *a, void *b, f32 s);
extern void vec3_cross(void *out, void *m, void *v);
extern void spin_add_turn_003F8208(u8 *self, void *a, void *b);
extern void gravity_direction(void *a, void *b, s32 c);
extern f32 vec3_dot(f32 *, f32 *);
extern f32 vec_length(f32 *);
extern void approach_float(f32 *, f32, f32);
extern void quaternion_from_axis_sine(u8 *a0, void *a1, f32 f12);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern s32 moby_play_sound(s32 a, s32 b, u8 *c);
extern s32 level_sound_play(s32, s32, s32);
extern void sound_slot_set_local_offset_003F8208(s32 a, void *b);
extern void vec_reflect_003F8208(void *, void *, void *);
extern u8 coll_hit_normal_003F8208[];

/* One frame of a piece that collides as a single sphere at its pivot. On floor it bounces with
   half its speed, or, once the bounce is small, rolls and slows; off anything steeper it
   reflects. Always returns 0. */
s32 debris_ball_step(u8 *self) {
    V4_003F5ED8_003F8208 spin_kick;
    V4_003F5ED8_003F8208 up;
    V4_003F5ED8_003F8208 impulse;
    V4_003F5ED8_003F8208 roll;
    f32 speed;
    u8 *pvars;
    f32 into_speed;
    f32 bounce;
    s32 sound_handle;

    pvars = *(u8 **)(self + 104);
    debris_ball_fly_step_003F8208(self);
    if (debris_sphere_collide_003F8208(self) != 0) {
        vec_set_length(coll_hit_normal_003F8208, coll_hit_normal_003F8208, 1.0f);
        vec3_cross(&spin_kick, coll_hit_normal_003F8208, pvars);
        spin_add_turn_003F8208(self, pvars + 16, &spin_kick);
        gravity_direction(self + 16, &up, 1);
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
                quaternion_from_axis_sine(&roll, &roll, (vec_length(&roll) * -0.5f) / *(f32 *)(pvars + 44));
                quat_nlerp_shortest(pvars + 16, pvars + 16, &roll, 0.1f);
            }
            if (fabs_asm(into_speed) >= 0.040000003f) {
                if (pvars[94] != 255) {
                    sound_handle = moby_play_sound(pvars[94], 0, self);
                } else {
                    sound_handle = level_sound_play(8, 0, (s32)self);
                }
                if (sound_handle != -1) {
                    sound_slot_set_local_offset_003F8208(sound_handle, pvars + 32);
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
void debris_fly_step(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    f32 scratch[24];
    offset_down_gravity(moby + 16, pvars, pvars, *(f32 *)(pvars + 72));
    vec_add_ba(moby + 16, moby + 16, pvars);
    vec_rotate_by_matrix(scratch, pvars + 32, moby + 192);
    front_mat3_from_quat(pvars + 16, scratch + 12);
    matrix_multiply(moby + 192, scratch + 12, moby + 192);
    vec_rotate_by_matrix(scratch + 4, pvars + 32, moby + 192);
    vec_sub_ba(scratch + 8, scratch + 4, scratch);
    vec_sub_ab(moby + 16, moby + 16, scratch + 8);
}
/* localdecomp:end func_L01_003F8480 */

/* localdecomp:start func_L01_003F8550 */
extern void offset_down_gravity(void *, void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);

/* Same free flight step as `debris_fly_step`, used by the single-sphere debris: gravity,
   movement, and spin about the pivot. */
void debris_ball_fly_step(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    f32 scratch[24];
    offset_down_gravity(moby + 16, pvars, pvars, *(f32 *)(pvars + 72));
    vec_add_ba(moby + 16, moby + 16, pvars);
    vec_rotate_by_matrix(scratch, pvars + 32, moby + 192);
    front_mat3_from_quat(pvars + 16, scratch + 12);
    matrix_multiply(moby + 192, scratch + 12, moby + 192);
    vec_rotate_by_matrix(scratch + 4, pvars + 32, moby + 192);
    vec_sub_ba(scratch + 8, scratch + 4, scratch);
    vec_sub_ab(moby + 16, moby + 16, scratch + 8);
}
/* localdecomp:end func_L01_003F8550 */

/* localdecomp:start func_L01_003F8620 */
#include "vu0.h"


extern void vec3_lerp(void *, void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void gravity_direction(void *a, void *b, s32 c);
extern void vec_set_length(void *a, void *b, f32 s);
extern void vec3_cross(void *out, void *m, void *v);
extern void spin_add_turn_003F8620(u8 *self, void *a, void *b);
extern void vec_project_on_axis_003F8620(u8 *a0, u8 *a1, u8 *a2);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);

/* Tips a piece over its contact: gravity adds spin about the contact vertex (or, with two
   contacts, only about the edge between them), and the moby turns about that point. */
void debris_tip_step(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    f32 scratch[44];
    if (pvars[0x5C] >= 2) {
        vec3_lerp(scratch, *(u8 **)(pvars + 0x30) + pvars[0x59] * 16, *(u8 **)(pvars + 0x30) + pvars[0x5A] * 16, 0.5f);
        vec_sub_ab(scratch + 16, *(u8 **)(pvars + 0x30) + pvars[0x59] * 16, *(u8 **)(pvars + 0x30) + pvars[0x5A] * 16);
        vec_rotate_by_matrix(scratch + 16, scratch + 16, moby + 192);
    } else {
        *(u128_t *)scratch = *(u128_t *)(*(u8 **)(pvars + 0x30) + pvars[0x59] * 16);
    }
    vec_rotate_by_matrix(scratch + 4, scratch, moby + 192);
    gravity_direction(moby + 16, scratch + 20, 1);
    vec_sub_ab(scratch + 24, scratch, pvars + 32);
    vec_rotate_by_matrix(scratch + 24, scratch + 24, moby + 192);
    vec_set_length(scratch + 24, scratch + 24, 1.0f);
    vec3_cross(scratch + 28, scratch + 24, scratch + 20);
    vec_set_length(scratch + 28, scratch + 28, *(f32 *)(pvars + 76));
    spin_add_turn_003F8620(moby, pvars + 16, scratch + 28);
    if (pvars[0x5C] >= 2) {
        vec_project_on_axis_003F8620(moby, pvars + 16, (u8 *)(scratch + 16));
    }
    front_mat3_from_quat(pvars + 16, scratch + 32);
    matrix_multiply(moby + 192, scratch + 32, moby + 192);
    vec_rotate_by_matrix(scratch + 8, scratch, moby + 192);
    vec_sub_ba(scratch + 12, scratch + 8, scratch + 4);
    vec_sub_ab(moby + 16, moby + 16, scratch + 12);
}
/* localdecomp:end func_L01_003F8620 */

/* localdecomp:start func_L01_003F8820 */
typedef struct {
    u8 pad0[0x2C];
    f32 radius;
    u8 pad30[0x24];
    u8 *parent;
    u8 vertex_count;
    u8 contacts[3];
    u8 contact_count;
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
s32 debris_vertex_collide(u8 *moby) {
    vu0_v4 pivot;
    vu0_v4 vertex;
    vu0_v4 past_hit;
    vu0_v4 push;
    DebrisContactVars *pvars = *(DebrisContactVars **)(moby + 0x68);
    s32 flags;
    s32 nearby;
    s32 i;
    s32 k;
    s32 found;
    f32 depth;

    vec_rotate_by_matrix(&pivot, (u8 *)pvars + 0x20, moby + 0xC0);
    vec_add_ab(&pivot, &pivot, moby + 0x10);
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
                vec_rotate_by_matrix(&vertex, *(u8 **)((u8 *)pvars + 0x30) + i * 16, moby + 0xC0);
                vec_add_ab(&vertex, &vertex, moby + 0x10);
                if (func_L01_003FE1E8(&pivot, &vertex, nearby, 0)) {
                    vec_sub_ab(&past_hit, &vertex, &coll_hit_point_l01[0]);
                    vec_set_length(&coll_hit_point_l01[2], &coll_hit_point_l01[2], 1.0f);
                    depth = vec3_dot(&past_hit.x, &coll_hit_point_l01[2].x);
                    vec_set_length(&push, &coll_hit_point_l01[2], -depth);
                    vec_add_ab(moby + 0x10, moby + 0x10, &push);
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
extern s32 coll_sphere_push(void *, s32, f32, u8 *);
extern vu0_v4 coll_resolved_position;
typedef struct { vu0_q q; } vu0_s_003F8A90;

static __inline__ void gp_add_n_003F8A90(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_s_003F8A90 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_s_003F8A90 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_s_003F8A90 *)d) : "j"(qr));
}

static __inline__ void gp_copy_003F8A90(void *d, void *s) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_s_003F8A90 *)s));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_s_003F8A90 *)d) : "j"(q));
}

/* Collides the piece's pivot sphere (radius at pvar +0x2C) with the world, ignoring its parent.
   On a hit, moves the moby by the push-out and returns 1. */
s32 debris_sphere_collide(u8 *moby) {
    vu0_v4 pivot;
    vu0_v4 push;
    vu0_v4 moby_pos;
    vu0_v4 q;
    u8 *pvars = *(u8 **)(moby + 0x68);

    vec_rotate_by_matrix(&pivot, pvars + 0x20, moby + 0xC0);
    gp_add_n_003F8A90(&pivot, &pivot, moby + 0x10);
    if (coll_sphere_push(&pivot, 2, *(f32 *)(pvars + 0x2C), *(u8 **)(pvars + 0x54))) {
        vu0_q qo, qd, t, x, y;
        gp_copy_003F8A90(&q, &pivot);
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=&j"(qo), "=&j"(qd) : "m"(*(vu0_s_003F8A90 *)(moby + 0x10)), "m"(coll_resolved_position));
        __asm__("sqc2 %1, %0" : "=m"(moby_pos) : "j"(qo));
        __asm__("lqc2 %1, %2\n\tvsub.xyz %0, %0, %1" : "+j"(qd), "=&j"(t) : "m"(q));
        __asm__("sqc2 %1, %0" : "=m"(push) : "j"(qd));
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=&j"(x), "=&j"(y) : "m"(push), "m"(moby_pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(y), "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(moby + 0x10)) : "j"(x));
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
extern void debris_prune_contacts(u8 *self, s32 i, void *dir);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_project_on_axis(u8 *a0, u8 *a1, u8 *a2);

/* Records a vertex as a resting contact, drops contacts that no longer help hold the piece, and
   with more than one left limits the spin to the edge between the first two. Returns the contact
   count. */
u32 debris_add_contact(u8 *self, s32 vertex, void *up) {
    vu0_q edge;
    S_003F8B30 *pvars = *(S_003F8B30 **)(self + 0x68);
    pvars->indices[pvars->count] = vertex;
    pvars->count++;
    debris_prune_contacts(self, pvars->count - 1, up);
    if (pvars->count != 1) {
        vec_sub_ab(&edge, &pvars->points[pvars->indices[0]], &pvars->points[pvars->indices[1]]);
        vec_rotate_by_matrix(&edge, &edge, self + 0xC0);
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
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec3_dot(f32 *, f32 *);
extern void vec_set_length(void *a, void *b, f32 s);
extern void vec3_cross(void *out, void *m, void *v);

/* Prunes the contact list after a contact was added at slot new_slot, working in the plane
   across up: removes contacts on the new one's side of it, and if three are left drops one when
   the cross-product tests say it is not needed. */
void debris_prune_contacts(u8 *self, s32 new_slot, void *up) {
    vu0_v4 new_offset;
    vu0_v4 offsets[3];
    vu0_v4 along_up;
    vu0_v4 crosses[4];
    S_003F8BE0 *pvars = *(S_003F8BE0 **)(self + 0x68);
    s32 i;

    vec_rotate_by_matrix(&new_offset, &pvars->points[pvars->indices[new_slot]], self + 0xC0);
    vec_set_length(&along_up, up, vec3_dot((f32 *)up, (f32 *)&new_offset));
    vec_sub_ab(&new_offset, &new_offset, &along_up);
    for (i = 0; i < pvars->count; i++) {
        if (pvars->indices[i] == new_slot) {
            *(vu0_q *)&offsets[i] = *(vu0_q *)&new_offset;
        } else {
            vec_sub_ab(&offsets[i], &pvars->points[pvars->indices[i]], &pvars->points[pvars->indices[new_slot]]);
            vec_rotate_by_matrix(&offsets[i], &offsets[i], self + 0xC0);
            vec_set_length(&along_up, up, vec3_dot((f32 *)up, (f32 *)&offsets[i]));
            vec_sub_ab(&offsets[i], &offsets[i], &along_up);
            if (vec3_dot((f32 *)&offsets[i], (f32 *)&new_offset) > 0.0f) {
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
        if (vec3_dot((f32 *)&crosses[0], (f32 *)&crosses[2]) < 0.0f) {
            pvars->indices[1] = pvars->indices[2];
            pvars->count--;
        } else if (vec3_dot((f32 *)&crosses[1], (f32 *)&crosses[3]) < 0.0f) {
            pvars->indices[0] = pvars->indices[2];
            pvars->count--;
        }
    }
}
/* localdecomp:end func_L01_003F8BE0 */

/* localdecomp:start func_L01_003F8E78 */
extern f32 vec_length(f32 *);
extern void quaternion_from_axis_sine(u8 *a0, void *a1, f32 f12);
extern f32 fast_sin(f32);
extern void quat_multiply(void *, void *, void *);

/* Adds a turn to the spin quaternion: half of the vector turn, capped at sin(0.9 degrees), and
   then limits the spin's vector part to sin(1.8 degrees). */
void spin_add_turn(u8 *self, void *spin, void *turn)
{
    u128_t half_turn;
    f32 length;
    f32 turn_cap;
    f32 spin_cap;

    half_turn = *(u128_t *)turn;
    length = vec_length((f32 *)&half_turn) * 0.5f;
    turn_cap = fast_sin(0.015707964077591896f);
    spin_cap = fast_sin(0.03141592815518379f);
    if (turn_cap < length)
        length = turn_cap;
    quaternion_from_axis_sine((u8 *)&half_turn, &half_turn, length);
    quat_multiply(spin, spin, &half_turn);
    if (spin_cap < vec_length((f32 *)spin))
        quaternion_from_axis_sine(spin, spin, spin_cap);
}
/* localdecomp:end func_L01_003F8E78 */

/* localdecomp:start func_L01_003F8F48 */
extern f32 vec3_dot(f32 *, f32 *);
extern void vec_set_length(void *a, void *b, f32 s);
extern void quaternion_from_axis_sine(u8 *a0, void *a1, f32 f12);
/* Replaces vec by its projection onto the direction of axis. */
void vec_project_on_axis(u8 *a0, u8 *vec, u8 *axis) {
    u128_3F6DA0 unit_axis;
    ((void (*)(void *a0, u8 *vec, f32 f12))vec_set_length)(&unit_axis, axis, 1.0f);
    quaternion_from_axis_sine(vec, &unit_axis, ((f32 (*)(void *a0, u8 *vec))vec3_dot)(&unit_axis, vec));
}
/* localdecomp:end func_L01_003F8F48 */

/* localdecomp:start func_L01_003F8F98 */
extern void vec_set_length(void *a, void *b, f32 s);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern f32 vec_length(f32 *);
extern f32 vec3_dot(f32 *, f32 *);
extern void approach_float(f32 *, f32, f32);
/* Reflects the velocity v off the surface normal. On floor (dot of up and normal over 0.7) it
   also takes off loss times the speed, at least min_loss. Returns 0 once no speed is left. */
s32 velocity_bounce(f32 *v, f32 *normal, f32 *up, f32 loss, f32 min_loss) {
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
extern void vec_scale(V_003F6ED8 *, V_003F6ED8 *, f32);
/* Copies up to max vertices of the moby class's collision data into out, scaled by the moby's
   scale over 1024, with w = 1. Returns the number written, 0 when the class has none. */
s32 moby_collision_vertices(u8 *moby, V_003F6ED8 *out, s32 max) {
    u8 *collision;
    s16 *vertex;
    s32 count;
    s32 i;
    f32 scale;
    collision = *(u8 **)(*(u8 **)(moby + 36) + 16);
    if (collision == 0) {
        return 0;
    }
    count = *(s32 *)(collision + 12) / 8;
    vertex = (s16 *)(collision + *(s32 *)(collision + 4) + 16);
    if (max < count) {
        count = max;
    }
    scale = *(f32 *)(moby + 44) * 0.0009765625f;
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
