#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/variants/levels/shared/weapons/miniturret_turret_update.h"
#include "pvars/shared_gameplay.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_0032B408 */
typedef struct {
    /* 0x00 */ vu0_v4 start;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ vu0_v4 vel;
    /* 0x30 */ void *target;
    /* 0x34 */ void *ignore;
    /* 0x38 */ s32 ignore_count;
    /* 0x3C */ f32 radius;
    /* 0x40 */ f32 bounce_keep;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 material;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
} ThrownTurretSweep;
extern s32 miniturret_next_platform_slot;
__asm__(".extern D_L01_001DCE4C, 4");
extern f32 miniturret_gravity;
__asm__(".extern D_L01_001DCE30, 4");
extern f32 miniturret_bounce_keep;
__asm__(".extern D_L01_001DCE38, 4");
extern s32 water_tiles;
__asm__(".extern D_L01_001E1090, 4");
extern s32 water_tile_count;
extern u8 *carry_platform;
extern s32 hero_state[];
extern vu0_v4 hero_position;
extern struct MiniturretList miniturret_list_0032B408;
extern u8 *miniturret_platform_mobys[];
extern Vec3f miniturret_platform_offsets[];
extern void gravity_up(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec_scale(void *, void *, f32);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_gravity_0032B408(void *, f32, void *);
extern s32 shot_bounce_resolve(void *, s32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern s32 material_class(s32);
extern void water_grid_disturb(void *, s32, u32, f32, f32, f32, f32);
extern void *fx_ring_spawn_level(void *, s32, f32, f32);
extern s32 moby_list_add(void *, void *);
extern void miniturret_list_pick_nearest(void);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
extern void projectile_curve_release(s32);
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void miniturret_target_find(struct Moby *);
extern void miniturret_target_aim(struct Moby *);
extern void miniturret_turret_fire(struct Moby *);
extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
extern void miniturret_turret_sink(struct Moby *);
extern void miniturret_sink_bubbles(struct Moby *);
extern void small_blast_spawn(void *, void *, s32, f32, f32);
extern void joint_layer_free(s32);
extern s32 joint_layer_alloc(void *, s32);
extern void moby_list_remove(void *, s32);
extern void moby_remove(void *);
extern void miniturret_turn_step(void *);
extern s32 timer_tick_seconds(void *);
extern s32 timer_tick(void *);
extern void miniturret_shot_hit(void *);
extern void miniturret_joint_collision_check(struct Moby *);
extern void miniturret_ride_moby(struct Moby *);
extern f32 vec_distance_squared(void *, void *);
extern void miniturret_turret_expire(u8 *);
extern void miniturret_turret_draw();
extern void draw_callback_add(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Copies x, y and z of a vector into a three-float slot. */
static __inline__ void set_v3_0032B408(Vec3f *dst, vu0_v4 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Loads a three-float slot into a vector with w set to 0. */
static __inline__ void get_v3_0032B408(vu0_v4 *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 0.0f;
}

/* Update of the Miniturret turret. State 1 flies the thrown turret until it lands (7 sinks in
   liquid, 8 destroys it); 2 deploys, 3 looks for a target, 4 aims and fires, 5 folds up, 6 waits
   to be one of the active turrets, 8 blows it up and 9 removes it once no shots are left in
   flight. */
void miniturret_turret_update(struct Moby *moby) {
    vu0_v4 old_position;
    SweepIgnoreClasses ignored_classes;
    vu0_v4 world_up;
    vu0_v4 barrel_axis;
    vu0_v4 tilt_quat;
    vu0_v4 tilt_axis;
    vu0_v4 tilt_matrix[3];
    ThrownTurretSweep sweep;
    vu0_v4 platform_offset;
    vu0_v4 platform_inverse[4];
    struct MiniturretVars *vars;
    s32 sweep_result;
    s32 n;
    f32 half_angle;
    struct MiniturretTurretHit *hit;
    s32 class_id;
    f32 half;
    s32 one;
    s32 two;
    u8 *pos;
    s32 surface_class;

    vars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->state = 1;
        /* Each turret takes the next of 100 slots that remember the moving platform it stands
           on. */
        n = miniturret_next_platform_slot;
        vars->unk_6C = n;
        miniturret_next_platform_slot = (n + 1) % 100;
        moby->collision = 0;
    case 1:
        pos = &moby->position;
        gravity_up(pos, &world_up);
        half = 0.5f;
        vec_set_length(&barrel_axis, &moby->matrix[2], 1.0f);
        one = 1;
        vec3_cross(&tilt_axis, &barrel_axis, &world_up);
        two = 2;
        half_angle = vec3_dot(&barrel_axis, &world_up) * half;
        vec_scale(&tilt_quat, &tilt_axis, fast_sin(half_angle));
        tilt_quat.w = fast_cos(half_angle);
        front_mat3_from_quat(&tilt_quat, tilt_matrix);
        matrix_multiply(&moby->matrix[0], tilt_matrix, &moby->matrix[0]);
        old_position = moby->position;
        vec_add_ab(&moby->position, &moby->position, vars);
        projectile_curve_update(vars->curve, vars, 0);
        projectile_gravity_0032B408(pos, miniturret_gravity * 0.00040000002f, vars);
        ignored_classes.unk_00 = 0;
        ignored_classes.unk_04 = 0xC5A;
        sweep.start = old_position;
        sweep.pos = moby->position;
        sweep.vel = vars->velocity;
        sweep.target = moby;
        sweep.ignore = &ignored_classes;
        sweep.ignore_count = two;
        sweep.radius = 0.1f;
        sweep.bounce_keep = miniturret_bounce_keep;
        sweep.unk_44 = 0.5555556f;
        sweep.unk_48 = 0;
        sweep.unk_4C = 0;
        sweep.unk_58 = one;
        sweep.unk_50 = one;
        sweep.unk_5C = 0.074f;
        sweep_result = shot_bounce_resolve(&sweep, -1);
        moby->position = sweep.pos;
        vars->velocity = sweep.vel;
        if (hero_ground_carry_check()) {
            vec_copy_unless_flag(pos, pos);
        }
        if (sweep_result == two) {
            if (sweep.target != 0) {
                class_id = ((struct Moby *)sweep.target)->oclass;
                if (class_id == 0xCB || class_id == 0x1366 || class_id == 0x1367) {
                    goto bounce;
                }
            }
            qzero(vars);
            hit = sweep.target;
            vars->hit = hit;
            if (hit != 0) {
                vars->unk_74 = hit->unk_10;
                vars->unk_78 = hit->unk_14;
                vars->unk_7C = hit->unk_18;
            }
            surface_class = material_class(sweep.material);
            if (surface_class == sweep_result) {
                vars->velocity.z = -0.030000001f;
                moby->state = 7;
                if (sweep.material == 0) {
                    u8 *splash_ring;
                    water_grid_disturb((void *)water_tiles, water_tile_count, 1, moby->position.x, moby->position.y, half, -0.35f);
                    splash_ring = fx_ring_spawn_level(pos, 3, 2.0f, 1.025f);
                    if (splash_ring != 0) {
                        splash_ring[0x23] = 0x70;
                    }
                }
            } else if (surface_class == one) {
                moby->state = 8;
            } else {
                vars->unk_4E = moby_list_add(&miniturret_list_0032B408, moby);
                miniturret_list_pick_nearest();
                if (miniturret_list_0032B408.unk_100[(s8)vars->unk_4E] != 0) {
                    moby->state = sweep_result;
                    moby_play_sound(1, 0, moby);
                    moby_anim_blend_flags(moby, 1, 0, 0, 0);
                } else {
                    moby->state = 6;
                }
            }
            projectile_curve_release(vars->curve);
            miniturret_platform_mobys[vars->unk_6C] = carry_platform;
            if (carry_platform != 0) {
                vec_sub_ab(&platform_offset, &moby->position, carry_platform + 0x10);
                matrix_transpose_rotation(platform_inverse, miniturret_platform_mobys[vars->unk_6C] + 0xC0);
                vec4_transform(&platform_offset, &platform_offset, platform_inverse);
                set_v3_0032B408(&miniturret_platform_offsets[vars->unk_6C], &platform_offset);
            }
            moby->collision = moby->pclass->collision;
        }
        break;
    bounce:
        vec_scale(vars, vars, 1.1f);
        break;
    case 2:
        if (6.0f <= moby_anim_frame_number(moby)) {
            moby_anim_blend_flags(moby, 2, 0, 0, 0);
            moby->state = 3;
        }
        break;
    case 3:
        miniturret_target_find(moby);
        goto tail34;
    case 4:
        miniturret_target_aim(moby);
        miniturret_turret_fire(moby);
    tail34:
        hit = (struct MiniturretTurretHit *)vars->hit;
        if (hit != 0) {
            if (hit->unk_20 == 0xFE) {
                goto reset;
            }
            if (hit->unk_20 == 0xFD) {
            reset:
                moby->collision = 0;
                vars->curve = projectile_curve_acquire(moby, 0, 1.0f, 1.0f, 1.0f);
                moby->state = 1;
                vars->hit = 0;
            }
        }
        break;
    case 5:
        if (moby_anim_frame_number(moby) <= 1.21f) {
            moby_anim_blend_flags(moby, 0, 0, 0, 0);
            moby->state = 6;
            moby->anim_speed = 1.0f;
        }
        break;
    case 6:
        if (miniturret_list_0032B408.unk_100[(s8)vars->unk_4E] != 0) {
            moby->state = 2;
            moby_play_sound(1, 0, moby);
            moby_anim_blend_flags(moby, 1, 0, 0, 0);
            vars->unk_48 = joint_layer_alloc(moby, 0);
        }
        break;
    case 7:
        miniturret_turret_sink(moby);
        miniturret_sink_bubbles(moby);
        break;
    case 8:
        moby_play_sound(3, 0, moby);
        small_blast_spawn(moby, &moby->position, -1, 0.5f, 13.0f);
        moby->state = 9;
        moby->mode_flags |= 0x41;
        break;
    case 9:
        if ((s16)vars->timer2 == 0) {
            if (vars->unk_48 != -1) {
                joint_layer_free(vars->unk_48);
            }
            if ((s8)vars->unk_4E != -1) {
                moby_list_remove(&miniturret_list_0032B408, (s8)vars->unk_4E);
            }
            moby_remove(moby);
            return;
        }
        break;
    }
    if (moby->state >= 2) {
        if (miniturret_platform_mobys[vars->unk_6C] != 0) {
            /* Ride the platform: rebuild the world position from the offset saved at landing. */
            get_v3_0032B408(&world_up, &miniturret_platform_offsets[vars->unk_6C]);
            vec_rotate_by_matrix(&world_up, &world_up, miniturret_platform_mobys[vars->unk_6C] + 0xC0);
            vec_add_ab(&moby->position, miniturret_platform_mobys[vars->unk_6C] + 0x10, &world_up);
        }
    }
    if ((u8)(moby->state - 3) < 2) {
        miniturret_turn_step(moby);
    }
    timer_tick_seconds(&vars->timer);
    if (timer_tick(vars->unk_40) != 0 || hero_state[0] == 0x74) {
        if (moby->state != 9) {
            moby->state = 8;
        }
    }
    miniturret_shot_hit(moby);
    if ((u8)(moby->state - 3) < 2) {
        miniturret_joint_collision_check(moby);
        if (miniturret_list_0032B408.unk_100[(s8)vars->unk_4E] == 0) {
            moby_anim_blend_flags(moby, 1, 9, 0, 0);
            moby->anim_speed = -1.0f;
            moby->state = 5;
            joint_layer_free(vars->unk_48);
            vars->unk_48 = -1;
            vars->unk_4C = 1;
            vars->unk_50 = 0;
            vars->unk_44 = 0;
            vars->target_68 = 0;
            vars->forward = vars->forward2;
            vars->unk_20 = vars->forward2;
        }
    }
    if (moby->state < 8) {
        if (vars->hit != 0) {
            miniturret_ride_moby(moby);
        }
    }
    if (900.0f < vec_distance_squared(&moby->position, &hero_position)) {
        miniturret_turret_expire(moby);
    }
    draw_callback_add(miniturret_turret_draw, moby);
}
/* localdecomp:end func_L01_0032B408 */

/* localdecomp:start func_L01_0032BCB0 */

__asm__(".extern D_L01_001DCE30, 4");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern struct MiniturretList miniturret_list;
extern void projectile_gravity(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Moves a Miniturret sinking in liquid with a tenth of the normal gravity and switches to state
   8 when it hits something. On level 0x1C it instead rejoins the turret list and deploys or
   waits there. */
void miniturret_turret_sink(struct Moby *moby) {
    f32 old_position[4] __attribute__((aligned(16)));
    struct MiniturretVars *vars;

    *(vu0_q *)old_position = *(vu0_q *)&moby->position;
    vars = moby->pvar;
    vec_add_ab(&moby->position, &moby->position, vars);
    projectile_gravity(&moby->position, vars, miniturret_gravity * 0.00040000002f * 0.1f);
    if (coll_line(old_position, &moby->position, 0x10, moby, 0) != 0) {
        moby->state = 8;
        if (level_current == 0x1C) {
            vars->unk_4E = moby_list_add(&miniturret_list, moby);
            miniturret_list_pick_nearest();
            if (miniturret_list.unk_100[(s8)vars->unk_4E] != 0) {
                moby->state = 2;
                moby_play_sound(1, 0, moby);
                moby_anim_blend_flags(moby, 1, 0, 0, 0);
            } else {
                moby->state = 6;
            }
        }
    }
}
/* localdecomp:end func_L01_0032BCB0 */

/* localdecomp:start func_L01_0032BDD8 */
extern s32 rand_below(s32);
extern f32 surface_height_at(void *, void *);
extern f32 rand_range(f32, f32);
extern s32 particle_spawn_bubble(void *, void *, f32, f32, s32);

/* Spawns a bubble at a sinking Miniturret, on about one call in four. */
void miniturret_sink_bubbles(struct Moby *moby) {
    f32 velocity[4];
    f32 surface_height;
    struct MiniturretVars *vars = moby->pvar;

    if (rand_below(4) != 0) {
        return;
    }
    surface_height = surface_height_at(&moby->position, velocity);
    vec_scale(velocity, vars, 0.25f);
    particle_spawn_bubble(&moby->position, velocity, rand_range(0.05f, 0.1f) * 210000.0f, surface_height, 0x88A0A0A0);
}
/* localdecomp:end func_L01_0032BDD8 */

/* localdecomp:start func_L01_0032BE90 */
extern void moby_point_position(void *, s32, void *);
extern s32 coll_sphere_push(f32 *, s32, struct Moby *, f32);
extern s32 collision_hit_count[];

/* Destroys the Miniturret (state 8) when a small sphere at its joint point 0 is pushed out of
   collision and `collision_hit_count` is positive. */
void miniturret_joint_collision_check(struct Moby *moby) {
    f32 point[4];

    moby_point_position(moby, 0, point);
    if (coll_sphere_push(point, 2, moby, 0.2f) && collision_hit_count[0] > 0) {
        moby->state = 8;
    }
}
/* localdecomp:end func_L01_0032BE90 */

/* localdecomp:start func_L01_0032BEF0 */
extern void moby_carry_pose(void *, s32, void *, void *, void *, void *);
extern void raycast_down_height_front(void *, s32, s32, f32);
extern s32 coll_hit_moby[];

/* Carries the Miniturret along with the moby it landed on (pvars +0x70). On level 7 it also lets
   go when the ground probe below finds no moby. */
void miniturret_ride_moby(struct Moby *moby) {
    struct MiniturretVars *vars = moby->pvar;

    moby_carry_pose(moby, vars->hit, &moby->position, &moby->rotation, &moby->position, &moby->rotation);
    if (level_current == 7) {
        raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        if (coll_hit_moby[0] == 0) {
            vars->hit = 0;
        }
    }
}
/* localdecomp:end func_L01_0032BEF0 */

/* localdecomp:start func_L01_0032BF70 */
typedef struct {
    /* 0x00 */ s32 w[9];
} MiniturretSkipClasses;
extern MiniturretSkipClasses miniturret_aim_skip_classes;
extern u8 D_L01_001DAFF0;
__asm__(".extern D_L01_001DAFF0, 16");
extern f32 miniturret_target_range;
__asm__(".extern D_L01_001DCE44, 4");
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern void matrix_to_angles(void *, void *);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);

/* Searches for a target for the Miniturret; on finding one it starts firing (state 4). Without
   one, each time the current turn has finished it picks a new random direction to sweep towards. */
void miniturret_target_find(struct Moby *moby) {
    struct MiniturretVars *vars = moby->pvar;
    vu0_v4 world_up;
    vu0_v4 muzzle;
    vu0_v4 angles;
    vu0_v4 axis;
    vu0_v4 tail;
    vu0_v4 basis[4];
    Vec4f aim_hit;
    f32 yaw;
    f32 pitch;

    gravity_up(&moby->position, &world_up);
    moby_point_position(moby, 0, &muzzle);
    if ((u8 *)(void *)vars->target_68 == 0) {
        *(MiniturretSkipClasses *)&angles = miniturret_aim_skip_classes;
        if (D_L01_001DAFF0 != 0) {
            vars->target_68 = gun_aim_target(&muzzle, moby->matrix, 6.2831855f, 6.2831855f, 35.0f, &aim_hit, 0, 0, 0, 0.0f, 0.0f, 0, &angles, 1, -1, 0);
        } else {
            vars->target_68 = gun_aim_target(&muzzle, moby->matrix, 6.2831855f, 6.2831855f, miniturret_target_range, &aim_hit, 0, 0, 0, 0.0f, 0.0f, 1, &angles, 1, -1, 1);
        }
        if ((u8 *)(void *)vars->target_68 != 0) {
            struct Moby *target = vars->target_68;

            if (target->pclass != 0 && (((u8 *)target->pclass))[0x46] == 0x16) {
                vars->target_60 = target;
            }
            moby->state = 4;
            vars->timer = 0;
        }
    }
    if (vars->unk_4C != 0 || (u8 *)(void *)vars->target_68 != 0) {
        if ((u8 *)(void *)vars->target_68 == 0) {
            *(vu0_q *)&axis = 0;
            axis.z = 1.0f;
            basis[0] = vars->forward;
            vec3_cross(&basis[1], &basis[0], &axis);
            vec_set_length(&basis[1], &basis[1], 1.0f);
            vec3_cross(&basis[2], &basis[1], &basis[0]);
            basis[3].x = 0.0f;
            basis[3].y = 0.0f;
            basis[3].z = 0.0f;
            basis[3].w = 1.0f;
            matrix_to_angles(&basis[0], &angles);
            pitch = rand_range_signed(DEG_TO_RAD(45.0f), DEG_TO_RAD(90.0f));
            yaw = angle_add(angles.z, pitch);
            pitch = rand_range(-0.1f, 0.45f);
            dir_from_angles(&vars->unk_20, 1.0f, yaw, pitch);
        }
        vars->unk_4C = 0;
        vars->unk_54 = 0;
        vars->forward2 = vars->forward;
    }
}
/* localdecomp:end func_L01_0032BF70 */

/* localdecomp:start func_L01_0032C220 */
extern struct DamageRecord *moby_damage_record(void *);
extern void matrix_invert_rotation(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} AmmoPickupVarsItem;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} MiniturretTargetAimItemUnk24;


/* Aims the Miniturret at its target: stores the direction from joint point 0 to the target, in
   the turret's own frame, as the direction to turn to. Drops back to state 3 when the target is
   gone or no longer targetable. */
void miniturret_target_aim(struct Moby *moby) {
    struct AmmoPickupVars *vars = (struct AmmoPickupVars *)moby->pvar;
    struct DamageRecord *damage_record;
    struct MiniturretTargetAimVars *target;
    vu0_v4 aim_point;
    vu0_v4 world_up;
    vu0_v4 muzzle;
    vu0_v4 offset;
    vu0_v4 inverse[3];
    vu0_q qa, qb, qr;
    f32 scale;

    damage_record = moby_damage_record(vars->item);
    gravity_up(&moby->position, &world_up);
    *(vu0_q *)&aim_point = ((AmmoPickupVarsItem *)vars->item)->unk_10;
    if (damage_record != 0) {
        vec_scale(&offset, vars->item + 0xE0, damage_record->aim_height);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(aim_point));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(offset));
    } else {
        *(vu0_q *)&aim_point = ((MiniturretTargetAimItemUnk24 *)((struct MiniturretTargetAimItem *)vars->item)->unk_24)->unk_30;
        /* Without a damage record, aim at the center of the target class's sphere, scaled by the
           moby's scale. */
        scale = ((struct MiniturretTargetAimItem *)vars->item)->unk_2C * 0.0009765625f;
        vec_scale(&aim_point, &aim_point, scale);
        aim_point.w = aim_point.w * scale;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(aim_point));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(((struct MiniturretTargetAimItem *)vars->item)->unk_10));
    }
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(aim_point) : "j"(qr));
    target = vars->item;
    if (target == 0 || target->unk_20 == 0xFE || target->unk_20 == 0xFD || (target->unk_34 & 0x1000) == 0) {
        moby->state = 3;
        vars->item = 0;
    } else {
        vars = (struct AmmoPickupVars *)(vars->unk_20);
        moby_point_position(moby, 0, &muzzle);
        vec_sub_ab(&offset, &aim_point, &muzzle);
        vec_set_length(vars, &offset, 1.0f);
        matrix_invert_rotation(inverse, moby->matrix);
        vec_rotate_by_matrix(vars, vars, inverse);
    }
}
/* localdecomp:end func_L01_0032C220 */

/* localdecomp:start func_L01_0032C390 */
typedef struct {
    /* 0x00 */ u8 pad[0x4C];
    /* 0x4C */ f32 speed;
    /* 0x50 */ f32 fire_rate;
    /* 0x54 */ u8 tail[0x9C];
} MiniturretFireRow;
extern struct ItemWeaponRows item_weapon_rows;
extern MiniturretFireRow weapon_table_l01[];
extern s32 miniturret_idle_time;
__asm__(".extern D_L01_001DCE48, 4");
extern void carry_position_by_delta(void *, void *, void *);
extern void miniturret_shot_spawn(void *, void *);
extern s32 moby_is_class_500_to_540(void *);


/* Fires one Miniturret shot at the target once the fire delay has run out and the turn is nearly
   done: plays the sound, restarts the idle and muzzle flash timers, uses up ammo and destroys
   the turret when none is left. */
void miniturret_turret_fire(struct Moby *moby) {
    vu0_v4 world_up, aim_point, shot_velocity, muzzle, offset;
    struct MiniturretTurretFireVars *vars = moby->pvar;
    struct DamageRecord *damage_record;
    f32 sphere_scale;
    moby_point_position(moby, 1, &muzzle);
    gravity_up(&moby->position, &world_up);
    if (vars->unk_5C == 0.0f && vars->unk_50 && (u8 *)&vars->unk_68->bsphere) {
        damage_record = moby_damage_record(&vars->unk_68->bsphere);
        aim_point = vars->unk_68->position;
        if (damage_record) {
            vec_scale(&offset, &vars->unk_68->matrix[2], damage_record->aim_height);
            vec_add_ab(&aim_point, &aim_point, &offset);
        } else {
            aim_point = *(vu0_v4 *)vars->unk_68->pclass->unk_30;
            sphere_scale = vars->unk_68->scale * 0.0009765625f;
            vec_scale(&aim_point, &aim_point, sphere_scale);
            aim_point.w *= sphere_scale;
            vec_add_ab(&aim_point, &vars->unk_68->position, &aim_point);
        }
        vec_sub_ab(&shot_velocity, &aim_point, &muzzle);
        vec_set_length(&shot_velocity, &shot_velocity, item_weapon_rows.index[weapon_table_l01].speed * 0.020000001f);
        carry_position_by_delta(&shot_velocity, &shot_velocity, &muzzle);
        miniturret_shot_spawn(moby, &shot_velocity);
        moby_play_sound(0, 0, moby);
        vars->unk_40 = (miniturret_idle_time * 5 + 2) / 6;
        vars->unk_44 = 5;
        if (!moby_is_class_500_to_540(&vars->unk_68->bsphere)) (vars->timer)--;
        if ((s16)vars->timer <= 0) moby->state = 8;
        vars->unk_5C = 1.0f / weapon_table_l01[item_weapon_rows.index].fire_rate;
    }
}
/* localdecomp:end func_L01_0032C390 */
