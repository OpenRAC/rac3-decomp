#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/levels/single/d_l04_0021c9a0.h"
#include "names/variants/levels/04_marcadia/weapons/beam_follower_update.h"
#include "vu0.h"

/* localdecomp:start func_L04_00366800 */
typedef int u128_t_366800 __attribute__((mode(TI)));
extern u8 camera_transform_marcadia[];
extern void beam_follower_init(u8 *, u8 *);
extern void beam_follower_find_target(u8 *, u8 *);
extern s32 moby_is_triggered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 vec_distance_squared(void *, void *);
extern s32 timer_tick(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 walker_frame_step(void *, void *, void *);
extern s32 walker_frame_move_to(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void matrix_to_angles(void *, void *);
extern void refractor_spinner_update(void *, void *, void *, s32, s32);
extern void moby_attachments_place(void *, void *);
extern void moby_ground_probe(void *);

/* Update of a walking carrier of a laser receiver: it sets itself up, then each frame picks its
   target point from the deflected beam, walks towards it or waits there, plays a sound when the
   receiver is first lit and keeps its parts in place. */
void beam_follower_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *receiver;
    vu0_v4 facing;

    switch (moby[0x20]) {
    case 0:
        beam_follower_init(moby, pvars);
        break;
    case 1:
        if (moby_is_triggered(*(u8 **)(pvars + 0x12C)) != 0) {
            if (*(s32 *)(pvars + 0x300) == 0) {
                moby_play_sound(0, 0, moby);
                *(s32 *)(pvars + 0x300) = 1;
            }
        } else {
            *(s32 *)(pvars + 0x300) = 0;
        }
        beam_follower_find_target(moby, pvars);
        *(s32 *)(*(u8 **)(pvars + 0x12C) + 0x98) = 0;
        if (vec_distance_squared(moby + 0x10, pvars + 0x2C0) < *(f32 *)(pvars + 0x64)) {
            if (timer_tick(pvars + 0x130) != 0) {
                *(u128_t_366800 *)&facing = *(u128_t_366800 *)(pvars + 0x2D0);
            } else {
                vec_sub_ab(&facing, pvars + 0x2C0, moby + 0x10);
            }
            vec_set_length(&facing, &facing, 1.0f);
            walker_frame_step(moby, pvars + 0x2C0, &facing);
            if (*(s32 *)(pvars + 0xCC) & 2) {
                if (moby[0x43] != 1) {
                    moby_anim_blend(moby, 1, 0, 10);
                }
            } else if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 10);
            }
        } else {
            walker_frame_move_to(moby, pvars + 0x2C0);
            *(s32 *)(pvars + 0x130) = 0x5A;
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 10);
            }
        }
        receiver = *(u8 **)(pvars + 0x12C);
        *(s32 *)(receiver + 0x98) = *(s32 *)(*(u8 **)(receiver + 0x24) + 0x10);
        matrix_to_angles(moby + 0xC0, moby + 0xF0);
        refractor_spinner_update(pvars + 0x134, pvars + 0x138, pvars + 0x140, 0, moby_is_triggered(*(u8 **)(pvars + 0x12C)));
        if (vec_distance_squared(moby + 0x10, pvars + 0x2E0) > 0.0001f || vec_distance_squared(moby + 0xF0, pvars + 0x2F0) > 3.0461742e-06f) {
            moby_attachments_place(moby, pvars + 0x180);
            *(u128_t_366800 *)(pvars + 0x2E0) = *(u128_t_366800 *)(moby + 0x10);
            *(u128_t_366800 *)(pvars + 0x2F0) = *(u128_t_366800 *)(moby + 0xF0);
        }
        break;
    }
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_transform_marcadia, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L04_00366800 */

/* localdecomp:start func_L04_00366AC8 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_366AC8;
typedef int u128_t_366AC8 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x30];
    f32 f30, f34, f38, f3C, f40;
    u8 pad44[0x18];
    s32 f5C;
    f32 f60, f64;
    s32 f68;
} BeamFollowerWalkParams;

extern u16 *moby_group_table[];
extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 16");
extern u8 *cuboid_table;
__asm__(".extern D_L04_001DFE80, 16");
extern u8 progress_flags[];
extern s32 moby_group_last_index;
__asm__(".extern D_001DFDD8_sda, 4");
extern s32 level_current;
__asm__(".extern D_001D545C_sda, 4");
extern f32 D_001DD7F4_sda;
__asm__(".extern D_001DD7F4_sda, 4");

extern void moby_point_position(void *, s32, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_attachments_place(void *, void *);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void refractor_spinner_init(void *, void *, void *, void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Sets up the beam follower: links the receiver and the other part from its moby group to it,
   sets its walker parameters and attachments, and, if its progress flag is already set, puts it
   straight at its final cuboid. */
void beam_follower_init(u8 *moby, u8 *pvars_bytes) {
    u16 *entry;
    u8 *part;
    V4_366AC8 point;
    u128_t_366AC8 cuboid_position;
    u8 *cuboid;
    u8 *rotation;
    s32 group;
    f32 top_speed;
    BeamFollowerWalkParams *state = (BeamFollowerWalkParams *)pvars_bytes;

    moby[0x30] = 0x20;
    *(u16 *)(moby + 0x32) = 0x20;
    *(V4_366AC8 *)(pvars_bytes + 0x2C0) = *(V4_366AC8 *)(moby + 0x10);
    entry = moby_group_table[*(s32 *)(pvars_bytes + 0x120)];

    for (;;) {
        group = *(s32 *)(pvars_bytes + 0x120);
        if ((u8)group == 0xFF) break;
        if (moby_group_last_index < group) break;
        if (entry == 0) break;
        if ((s16)entry[-1] < 0 && entry != moby_group_table[group]) break;
        part = moby_array + ((*entry & 0x7FFF) << 8);
        if (part == 0) break;
        *(u16 *)(part + 0x34) |= 0x41;
        if (*(s16 *)(part + 0xAA) == 0x1860) {
            *(u8 **)(pvars_bytes + 0x12C) = part;
            *(u8 **)(part + 0xB8) = moby;
            moby_point_position(moby, 0, &point);
            *(V4_366AC8 *)(part + 0x10) = point;
        } else if (*(s16 *)(part + 0xAA) == 0x11C1) {
            *(u8 **)(part + 0xB8) = moby;
            moby_point_position(moby, 1, &point);
            *(V4_366AC8 *)(part + 0x10) = point;
        }
        entry++;
    }

    rotation = moby + 0xF0;
    moby_build_attachment_transforms(moby, pvars_bytes + 0x180, 4, *(s32 *)(pvars_bytes + 0x120), -1, -1, 7, 0);

    state->f34 = 0.1f;
    state->f38 = 0.1f;
    state->f30 = 0.2f;
    state->f3C = 0.1f;
    state->f40 = 0.61086524f;
    state->f60 = 0.08726646f;
    state->f64 = 0.75f;
    state->f68 |= 4;
    state->f5C = 0;
    top_speed = D_001DD7F4_sda;
    top_speed *= 0.020000001f;
    *(u16 *)(moby + 0x34) |= 0x100;
    walker_set_params(moby, 0.0032000002f, top_speed, 0.0018849557f, 0.041887905f);
    *(s32 *)(pvars_bytes + 0x300) = 0;
    *(V4_366AC8 *)(pvars_bytes + 0x2E0) = *(V4_366AC8 *)(moby + 0x10);
    *(V4_366AC8 *)(pvars_bytes + 0x2F0) = *(V4_366AC8 *)(moby + 0xF0);
    refractor_spinner_init(moby, pvars_bytes + 0x134, pvars_bytes + 0x138, pvars_bytes + 0x140, 0);
    *(s32 *)(pvars_bytes + 0x130) = 0x5A;
    if (moby[0xB0] != 0xFF) {
        if ((progress_flags[moby[0xB0] + (level_current << 4)] & 0x80) != 0) {
            cuboid = cuboid_table + (*(s32 *)(pvars_bytes + 0x13C) << 7);
            cuboid_position = *(u128_t_366AC8 *)(cuboid + 0x30);
            *(u128_t_366AC8 *)(moby + 0x10) = cuboid_position;
            *(u128_t_366AC8 *)(pvars_bytes + 0x2C0) = cuboid_position;
            *(V4_366AC8 *)(moby + 0xF0) = *(V4_366AC8 *)(cuboid + 0x70);
            mat3_from_euler_vu0(moby + 0xC0, rotation);
            moby_attachments_place(moby, pvars_bytes + 0x180);
            *(V4_366AC8 *)(pvars_bytes + 0x2E0) = *(V4_366AC8 *)(moby + 0x10);
            *(V4_366AC8 *)(pvars_bytes + 0x2F0) = *(V4_366AC8 *)(moby + 0xF0);
            *(s32 *)(pvars_bytes + 0x300) = 1;
        }
    }
    moby_set_state(moby, 1, -1);
    moby_anim_blend(moby, 0, 0, 0);
}
/* localdecomp:end func_L04_00366AC8 */

/* localdecomp:start func_L04_00366DC8 */
typedef int u128_t_366DC8 __attribute__((mode(TI)));
extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 16");
extern u8 *cuboid_table;
__asm__(".extern D_L04_001DFE80, 16");
extern u8 coll_result_normal[];
__asm__(".extern D_L04_001DD7F0, 4");
extern f32 beam_follower_max_target_dist;
extern s32 laser_gadget_is_deflecting(void *);
extern s32 laser_gadget_get_target_point(void *);
extern s32 laser_gadget_get_surface(void *, void *);
extern s32 moby_is_triggered(void *);
extern f32 vec_distance_squared(void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec3_dot(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);

/* Looks for a new place to walk to: while its laser emitter is on and the Refractor is
   deflecting that beam, casts a line from the Refractor along its facing, and takes the wall
   point it hits if that lies on the follower's own surface, inside its allowed cuboid and shape
   group and near enough. */
void beam_follower_find_target(u8 *moby, u8 *pvars) {
    vu0_v4 wall_point;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 surface;
    vu0_v4 beam_target;
    vu0_v4 surface_normal;
    u8 *emitter;
    u8 *goal_cuboid;
    u8 *contact;
    f32 height_off;
    vu0_q q1;
    vu0_q q2;

    emitter = (u8 *)((*(s32 *)(pvars + 0x124) << 8) + (s32)moby_array);
    if (*(s32 *)(*(u8 **)(emitter + 0x68) + 0x18) == 0)
        return;
    if (laser_gadget_is_deflecting(emitter) == 0)
        return;
    if (laser_gadget_get_target_point(&beam_target) == 0)
        return;
    if (laser_gadget_get_surface(&surface, &surface_normal) == 0)
        return;
    if (*(s32 *)(pvars + 0x13C) != -1) {
        goal_cuboid = cuboid_table + (*(s32 *)(pvars + 0x13C) << 7);
        if (moby_is_triggered(*(u8 **)(pvars + 0x12C)) != 0) {
            if (vec_distance_squared(moby + 0x10, goal_cuboid + 0x30) < 1.6899998f)
                return;
        }
    } else {
        goal_cuboid = 0;
    }
    *(u128_t_366DC8 *)&from = *(u128_t_366DC8 *)&surface;
    vec_scale(&to.x, &surface_normal, 8.0f);
    vec_add_ab(&to, &to, &beam_target);
    if (coll_line(&from, &to, 2, moby, 0) == 0)
        return;
    contact = coll_result_normal;
    if (vec3_dot(contact, moby + 0xE0) < 0.2f)
        return;
    height_off = vec3_dot(contact - 0x20, moby + 0xE0);
    height_off = fabs_asm(height_off - vec3_dot(moby + 0x10, moby + 0xE0));
    if (1.5f < height_off)
        return;
    *(u128_t_366DC8 *)&wall_point = *(u128_t_366DC8 *)(contact - 0x20);
    if (*(s32 *)(pvars + 0x128) != -1 && point_in_cuboid(&beam_target, *(s32 *)(pvars + 0x128), 0) == 0)
        return;
    if (*(s32 *)(pvars + 0x304) != -1 && point_in_shape_group(&beam_target, *(s32 *)(pvars + 0x304)) == 0)
        return;
    if (vec_distance_squared(&wall_point, moby + 0x10) > beam_follower_max_target_dist * beam_follower_max_target_dist)
        return;
    if (goal_cuboid != 0 && vec_distance_squared(&wall_point, goal_cuboid + 0x30) < 1.6899998f) {
        *(f32 *)(pvars + 0x64) = 0.25f;
        *(u128_t_366DC8 *)(pvars + 0x2C0) = *(u128_t_366DC8 *)(goal_cuboid + 0x30);
    } else {
        *(u128_t_366DC8 *)(pvars + 0x2C0) = *(u128_t_366DC8 *)&wall_point;
        *(f32 *)(pvars + 0x64) = 0.75f;
    }
    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(surface_normal));
    __asm__("vsub.xyz %0, $vf0, %1" : "=j"(q2) : "j"(q1));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(pvars + 0x2D0)) : "j"(q2));
}
/* localdecomp:end func_L04_00366DC8 */

/* localdecomp:start func_L04_00367068 */
extern void sparking_breakable_destroy(void *);
extern void sparking_breakable_throw_sparks(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 timer_tick(void *);

/* Update of a breakable object: any hit destroys it, after which it throws off sparks every so
   often. */
void sparking_breakable_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        *(s32 *)pvars = 8;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        sparking_breakable_destroy(moby);
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (timer_tick(pvars) != 0) {
            sparking_breakable_throw_sparks(moby);
        }
        break;
    }
    *(u8 *)(moby + 0xA8) = 0xFF;
}
/* localdecomp:end func_L04_00367068 */

/* localdecomp:start func_L04_00367150 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_367150;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* Throws two sprays of particles from the broken object, one to each side, and waits 75 to 150
   frames before the next. */
void sparking_breakable_throw_sparks(void *moby_arg) {
    u8 *moby = (u8 *)moby_arg;
    V4_367150 point;
    V4_367150 velocity;
    s32 random;
    s32 *timer;

    timer = *(s32 **)(moby + 0x68);
    velocity = (V4_367150){0.0f, 0.0f, 0.0f, 0.0f};
    point = (V4_367150){0.0f, 0.0f, 5.0f, 0.0f};
    velocity.x = 0.040000003f;
    velocity.z = 0.040000003f;
    vec_rotate_by_matrix(&velocity, &velocity, moby + 0xC0);
    random = rand_int(3, 6);
    moby_particle_spray(moby, &point, 0.0f, &velocity, random, 0, 0, 0.040000003f, 0.5f, 15.0f, 1.0f);
    velocity.x = -0.040000003f;
    velocity.z = 0.048000004f;
    vec_rotate_by_matrix(&velocity, &velocity, moby + 0xC0);
    random = rand_int(3, 6);
    moby_particle_spray(moby, &point, 0.0f, &velocity, random, 1, 0, 0.040000003f, 0.5f, 15.0f, 1.0f);
    random = rand_int(0x5A, 0xB4);
    *timer = (random * 5 + 2) / 6;
}
/* localdecomp:end func_L04_00367150 */

/* localdecomp:start func_L04_003672E8 */
typedef int u128_t_3672E8 __attribute__((mode(TI)));
extern u8 zero_vector[8];
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale(f32 *, void *, f32);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void moby_scaled_point_world(void *, f32 *, f32, f32, f32);
extern void blast_pieces_spawn(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);

/* Destroys the breakable object: throws debris, glints, smoke, sparks and blast pieces, spawns
   the wreck moby (class 0x1C77), turns off its own collision and drawing, plays a sound and
   drops bolts. */
void sparking_breakable_destroy(void *moby_arg) {
    u8 *moby = moby_arg;
    vu0_v4 point;
    vu0_v4 offset;
    vu0_v4 velocity;
    vu0_v4 rotation;
    u8 *wreck;

    func_L01_00451FE0(moby, 0x3F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    wreck = moby_spawn_at_moby(moby, 0x1C77, 0);
    *(s32 *)(moby + 0x98) = 0;
    moby[0x31] = 0;
    *(u16 *)(moby + 0x34) |= 1;
    if (wreck != 0) {
        *(s32 *)(wreck + 0x98) = *(s32 *)(*(u8 **)(wreck + 0x24) + 0x10);
    }
    *(u128_t_3672E8 *)&point = 0;
    point.z = 1.0f;
    vec_scale(&offset.x, &point, 4.0f);
    vec_add_ab(&point, &offset, moby + 0x10);
    glint_pieces_spawn(moby, &point, 0.25f, 7, 1, zero_vector, 3.0f, 0.5f, 0.75f, 0x500092D6, 0, 0xB4);
    moby_play_sound(0, 0, moby);
    *(u128_t_3672E8 *)&offset = 0;
    *(u128_t_3672E8 *)&velocity = 0;
    offset.z = 18.0f;
    velocity.z = 0.14000001f;
    moby_particle_spray(moby, &offset, 0.1f, &velocity, 0x50, 3, 0, 0.18f, 1.0f, 20.0f, 1.0f);
    *(u128_t_3672E8 *)&rotation = 0;
    moby_scaled_point_world(moby, &offset.x, 0.0f, 0.0f, 18.0f);
    blast_pieces_spawn(moby, &rotation, &offset, 10, 3, 5, -1, 0, 0, -1, 0, 0x1010001, 0.0f, 0.0f, 0.0f, 1.0f, 9.0f, 0.5f, 0.0f);
    func_L01_00451E78(moby, 1, 0.0f);
}
/* localdecomp:end func_L04_003672E8 */
