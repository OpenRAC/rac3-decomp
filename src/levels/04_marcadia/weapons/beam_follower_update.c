#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/levels/single/d_l04_0021c9a0.h"
#include "names/variants/levels/04_marcadia/weapons/beam_follower_update.h"
#include "pvars/marcadia.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/marcadia_records.h"
#include "structs/weapons_types.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L04_00366800 */
extern u8 camera_transform_marcadia[];
extern void beam_follower_init(struct Moby *, struct BeamFollowerVars *);
extern void beam_follower_find_target(struct Moby *, struct BeamFollowerVars *);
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
void beam_follower_update(struct Moby *moby) {
    struct BeamFollowerVars *pvars = moby->pvar;
    struct Moby *receiver;
    vu0_v4 facing;

    switch (moby->state) {
    case 0:
        beam_follower_init(moby, pvars);
        break;
    case 1:
        if (moby_is_triggered(pvars->receiver) != 0) {
            if (pvars->unk_300 == 0) {
                moby_play_sound(0, 0, moby);
                pvars->unk_300 = 1;
            }
        } else {
            pvars->unk_300 = 0;
        }
        beam_follower_find_target(moby, pvars);
        ((struct Moby *)pvars->receiver)->collision = 0;
        if (vec_distance_squared(&moby->position, &pvars->goal) < pvars->walker.stop_distance) {
            if (timer_tick(&pvars->timer) != 0) {
                facing = pvars->facing;
            } else {
                vec_sub_ab(&facing, &pvars->goal, &moby->position);
            }
            vec_set_length(&facing, &facing, 1.0f);
            walker_frame_step(moby, &pvars->goal, &facing);
            if (pvars->walker.state & 2) {
                if (moby->cur_seq != 1) {
                    moby_anim_blend(moby, 1, 0, 10);
                }
            } else if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 10);
            }
        } else {
            walker_frame_move_to(moby, &pvars->goal);
            pvars->timer = 0x5A;
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 10);
            }
        }
        receiver = pvars->receiver;
        receiver->collision = receiver->pclass->collision;
        matrix_to_angles(moby->matrix, &moby->rotation);
        refractor_spinner_update(pvars->speed, pvars->angle, pvars->joint_mod, 0, moby_is_triggered(pvars->receiver));
        if (vec_distance_squared(&moby->position, &pvars->position) > 0.0001f || vec_distance_squared(&moby->rotation, &pvars->rotation) > (DEG_TO_RAD(0.1f) * DEG_TO_RAD(0.1f))) {
            moby_attachments_place(moby, pvars->links);
            pvars->position = moby->position;
            pvars->rotation = moby->rotation;
        }
        break;
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_marcadia, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L04_00366800 */

/* localdecomp:start func_L04_00366AC8 */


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
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void refractor_spinner_init(void *, void *, void *, void *, s32);

/* Sets up the beam follower: links the receiver and the other part from its moby group to it,
   sets its walker parameters and attachments, and, if its progress flag is already set, puts it
   straight at its final cuboid. */
void beam_follower_init(struct Moby *moby, struct BeamFollowerVars *pvars_bytes) {
    u16 *entry;
    struct Moby *part;
    vu0_v4 point;
    vu0_q cuboid_position;
    Cuboid *cuboid;
    u8 *rotation;
    s32 group;
    f32 top_speed;
    BeamFollowerWalkParams *state = (BeamFollowerWalkParams *)pvars_bytes;

    moby->update_dist = 0x20;
    moby->draw_dist = 0x20;
    *(vu0_v4 *)&pvars_bytes->goal = *(vu0_v4 *)&moby->position;
    entry = moby_group_table[pvars_bytes->group];

    for (;;) {
        group = pvars_bytes->group;
        if ((u8)group == 0xFF) break;
        if (moby_group_last_index < group) break;
        if (entry == 0) break;
        if ((s16)entry[-1] < 0 && entry != moby_group_table[group]) break;
        part = moby_array + ((*entry & 0x7FFF) << 8);
        if (part == 0) break;
        part->mode_flags |= 0x41;
        if (part->oclass == 0x1860) {
            pvars_bytes->receiver = part;
            part->parent = moby;
            moby_point_position(moby, 0, &point);
            *(vu0_v4 *)&part->position = point;
        } else if (part->oclass == 0x11C1) {
            part->parent = moby;
            moby_point_position(moby, 1, &point);
            *(vu0_v4 *)&part->position = point;
        }
        entry++;
    }

    rotation = &moby->rotation;
    moby_build_attachment_transforms(moby, pvars_bytes->links, 4, pvars_bytes->group, -1, -1, 7, 0);

    state->unk_34 = 0.1f;
    state->unk_38 = 0.1f;
    state->unk_30 = 0.2f;
    state->unk_3C = 0.1f;
    state->unk_40 = 0.61086524f;
    state->unk_60 = 0.08726646f;
    state->unk_64 = 0.75f;
    state->unk_68 |= 4;
    state->unk_5C = 0;
    top_speed = D_001DD7F4_sda;
    top_speed *= 0.020000001f;
    moby->mode_flags |= 0x100;
    walker_set_params(moby, 0.0032000002f, top_speed, 0.0018849557f, 0.041887905f);
    pvars_bytes->unk_300 = 0;
    *(vu0_v4 *)&pvars_bytes->position = *(vu0_v4 *)&moby->position;
    *(vu0_v4 *)&pvars_bytes->rotation = *(vu0_v4 *)&moby->rotation;
    refractor_spinner_init(moby, pvars_bytes->speed, pvars_bytes->angle, pvars_bytes->joint_mod, 0);
    pvars_bytes->timer = 0x5A;
    if (moby->mission != 0xFF) {
        if ((progress_flags[moby->mission + (level_current << 4)] & 0x80) != 0) {
            cuboid = cuboid_table + (pvars_bytes->cuboid_index2 << 7);
            cuboid_position = *(vu0_q *)&cuboid->position;
            *(vu0_q *)&moby->position = cuboid_position;
            *(vu0_q *)&pvars_bytes->goal = cuboid_position;
            *(vu0_v4 *)&moby->rotation = cuboid->angles;
            mat3_from_euler_vu0(moby->matrix, rotation);
            moby_attachments_place(moby, pvars_bytes->links);
            *(vu0_v4 *)&pvars_bytes->position = *(vu0_v4 *)&moby->position;
            *(vu0_v4 *)&pvars_bytes->rotation = *(vu0_v4 *)&moby->rotation;
            pvars_bytes->unk_300 = 1;
        }
    }
    moby_set_state(moby, 1, -1);
    moby_anim_blend(moby, 0, 0, 0);
}
/* localdecomp:end func_L04_00366AC8 */

/* localdecomp:start func_L04_00366DC8 */
__asm__(".extern D_L04_001DFD9C, 16");
__asm__(".extern D_L04_001DFE80, 16");
extern u8 coll_result_normal[];
__asm__(".extern D_L04_001DD7F0, 4");
extern f32 beam_follower_max_target_dist;
extern s32 laser_gadget_is_deflecting(void *);
extern s32 laser_gadget_get_target_point(void *);
extern s32 laser_gadget_get_surface(void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec3_dot(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);


typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} BeamFollowerFindTargetVars;


/* Looks for a new place to walk to: while its laser emitter is on and the Refractor is
   deflecting that beam, casts a line from the Refractor along its facing, and takes the wall
   point it hits if that lies on the follower's own surface, inside its allowed cuboid and shape
   group and near enough. */
void beam_follower_find_target(struct Moby *moby, struct BeamFollowerVars *pvars) {
    vu0_v4 wall_point;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 surface;
    vu0_v4 beam_target;
    vu0_v4 surface_normal;
    struct Moby *emitter;
    u8 *goal_cuboid;
    u8 *contact;
    f32 height_off;
    vu0_q q1;
    vu0_q q2;

    emitter = ((pvars->moby_index << 8) + (s32)moby_array);
    if (((BeamFollowerFindTargetVars *)emitter->pvar)->unk_18 == 0)
        return;
    if (laser_gadget_is_deflecting(emitter) == 0)
        return;
    if (laser_gadget_get_target_point(&beam_target) == 0)
        return;
    if (laser_gadget_get_surface(&surface, &surface_normal) == 0)
        return;
    if (pvars->cuboid_index2 != -1) {
        goal_cuboid = cuboid_table + (pvars->cuboid_index2 << 7);
        if (moby_is_triggered(pvars->receiver) != 0) {
            if (vec_distance_squared(&moby->position, goal_cuboid + 0x30) < 1.6899998f)
                return;
        }
    } else {
        goal_cuboid = 0;
    }
    from = surface;
    vec_scale(&to.x, &surface_normal, 8.0f);
    vec_add_ab(&to, &to, &beam_target);
    if (coll_line(&from, &to, 2, moby, 0) == 0)
        return;
    contact = coll_result_normal;
    if (vec3_dot(contact, &moby->matrix[2]) < 0.2f)
        return;
    height_off = vec3_dot(contact - 0x20, &moby->matrix[2]);
    height_off = fabs_asm(height_off - vec3_dot(&moby->position, &moby->matrix[2]));
    if (1.5f < height_off)
        return;
    *(vu0_q *)&wall_point = ((vu0_q *)contact)[-2];
    if (pvars->cuboid_index != -1 && point_in_cuboid(&beam_target, pvars->cuboid_index, 0) == 0)
        return;
    if (pvars->zone != -1 && point_in_shape_group(&beam_target, pvars->zone) == 0)
        return;
    if (vec_distance_squared(&wall_point, &moby->position) > beam_follower_max_target_dist * beam_follower_max_target_dist)
        return;
    if (goal_cuboid != 0 && vec_distance_squared(&wall_point, goal_cuboid + 0x30) < 1.6899998f) {
        pvars->walker.stop_distance = 0.25f;
        *(vu0_q *)&pvars->goal = *(vu0_q *)&((Cuboid *)goal_cuboid)->position;
    } else {
        pvars->goal = wall_point;
        pvars->walker.stop_distance = 0.75f;
    }
    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(surface_normal));
    __asm__("vsub.xyz %0, $vf0, %1" : "=j"(q2) : "j"(q1));
    __asm__("sqc2 %1, %0" : "=m"(pvars->facing) : "j"(q2));
}
/* localdecomp:end func_L04_00366DC8 */

/* localdecomp:start func_L04_00367068 */
extern void sparking_breakable_destroy(void *);
extern void sparking_breakable_throw_sparks(struct Moby *);
extern s32 damage_queue_get(void *, s32, s32);

/* Update of a breakable object: any hit destroys it, after which it throws off sparks every so
   often. */
void sparking_breakable_update(struct Moby *moby) {
    struct SparkingBreakableVars *pvars = moby->pvar;

    switch (moby->state) {
    case 0:
        pvars->timer = 8;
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
    moby->hit = 0xFF;
}
/* localdecomp:end func_L04_00367068 */

/* localdecomp:start func_L04_00367150 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* Throws two sprays of particles from the broken object, one to each side, and waits 75 to 150
   frames before the next. */
void sparking_breakable_throw_sparks(struct Moby *moby_arg) {
    struct Moby *moby = moby_arg;
    vu0_v4 point;
    vu0_v4 velocity;
    s32 random;
    struct SparkingBreakableVars *timer;

    timer = moby->pvar;
    velocity = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
    point = (vu0_v4){0.0f, 0.0f, 5.0f, 0.0f};
    velocity.x = 0.040000003f;
    velocity.z = 0.040000003f;
    vec_rotate_by_matrix(&velocity, &velocity, moby->matrix);
    random = rand_int(3, 6);
    moby_particle_spray(moby, &point, 0.0f, &velocity, random, 0, 0, 0.040000003f, 0.5f, 15.0f, 1.0f);
    velocity.x = -0.040000003f;
    velocity.z = 0.048000004f;
    vec_rotate_by_matrix(&velocity, &velocity, moby->matrix);
    random = rand_int(3, 6);
    moby_particle_spray(moby, &point, 0.0f, &velocity, random, 1, 0, 0.040000003f, 0.5f, 15.0f, 1.0f);
    random = rand_int(0x5A, 0xB4);
    timer->timer = (random * 5 + 2) / 6;
}
/* localdecomp:end func_L04_00367150 */

/* localdecomp:start func_L04_003672E8 */
extern u8 zero_vector[8];
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_scaled_point_world(void *, f32 *, f32, f32, f32);
extern void blast_pieces_spawn(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);

/* Destroys the breakable object: throws debris, glints, smoke, sparks and blast pieces, spawns
   the wreck moby (class 0x1C77), turns off its own collision and drawing, plays a sound and
   drops bolts. */
void sparking_breakable_destroy(void *moby_arg) {
    struct Moby *moby = moby_arg;
    vu0_v4 point;
    vu0_v4 offset;
    vu0_v4 velocity;
    vu0_v4 rotation;
    struct Moby *wreck;

    crate_debris_spawn(moby, 0x3F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    wreck = moby_spawn_at_moby(moby, 0x1C77, 0);
    moby->collision = 0;
    moby->in_view = 0;
    moby->mode_flags |= 1;
    if (wreck != 0) {
        wreck->collision = wreck->pclass->collision;
    }
    *(vu0_q *)&point = 0;
    point.z = 1.0f;
    vec_scale(&offset.x, &point, 4.0f);
    vec_add_ab(&point, &offset, &moby->position);
    glint_pieces_spawn(moby, &point, 0.25f, 7, 1, zero_vector, 3.0f, 0.5f, 0.75f, 0x500092D6, 0, 0xB4);
    moby_play_sound(0, 0, moby);
    *(vu0_q *)&offset = 0;
    *(vu0_q *)&velocity = 0;
    offset.z = 18.0f;
    velocity.z = 0.14000001f;
    moby_particle_spray(moby, &offset, 0.1f, &velocity, 0x50, 3, 0, 0.18f, 1.0f, 20.0f, 1.0f);
    *(vu0_q *)&rotation = 0;
    moby_scaled_point_world(moby, &offset.x, 0.0f, 0.0f, 18.0f);
    blast_pieces_spawn(moby, &rotation, &offset, 10, 3, 5, -1, 0, 0, -1, 0, 0x1010001, 0.0f, 0.0f, 0.0f, 1.0f, 9.0f, 0.5f, 0.0f);
    bolts_drop_level(moby, 1, 0.0f);
}
/* localdecomp:end func_L04_003672E8 */
