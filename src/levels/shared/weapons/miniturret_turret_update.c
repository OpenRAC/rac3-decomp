#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e1090.h"
#include "names/levels/single/d_l01_001e1098.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/variants/levels/shared/weapons/miniturret_turret_update.h"
#include "vu0.h"

/* localdecomp:start func_L01_0032B408 */
typedef struct {
    vu0_v4 start; vu0_v4 pos; vu0_v4 vel; void *target; void *ignore; s32 ignore_count; f32 radius; f32 bounce_keep; f32 f44;
    s32 w48; s32 w4C; s32 w50; s32 material; s32 w58; f32 f5C;
} ThrownTurretSweep;
typedef struct { s32 w0; s32 w4; } SweepIgnoreClasses;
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
typedef struct { u8 pad[0x100]; s32 w100[0x40]; } MiniturretActiveList;
extern MiniturretActiveList miniturret_list_0032B408;
extern u8 *miniturret_platform_mobys[];
typedef struct { f32 x, y, z; } PlatformOffset;
extern PlatformOffset miniturret_platform_offsets[];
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
extern void miniturret_target_find(u8 *);
extern void miniturret_target_aim(u8 *);
extern void miniturret_turret_fire(u8 *);
extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
extern void miniturret_turret_sink(u8 *);
extern void miniturret_sink_bubbles(u8 *);
extern void small_blast_spawn(void *, void *, s32, f32, f32);
extern void joint_layer_free(s32);
extern s32 joint_layer_alloc(void *, s32);
extern void moby_list_remove(void *, s32);
extern void moby_remove(void *);
extern void miniturret_turn_step(void *);
extern s32 timer_tick_seconds(void *);
extern s32 timer_tick(void *);
extern void miniturret_shot_hit(void *);
extern void miniturret_joint_collision_check(u8 *);
extern void miniturret_ride_moby(u8 *);
extern f32 vec_distance_squared(void *, void *);
extern void miniturret_turret_expire(u8 *);
extern void miniturret_turret_draw();
extern void draw_callback_add(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Copies x, y and z of a vector into a three-float slot. */
static __inline__ void set_v3_0032B408(PlatformOffset *dst, vu0_v4 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Loads a three-float slot into a vector with w set to 0. */
static __inline__ void get_v3_0032B408(vu0_v4 *dst, PlatformOffset *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 0.0f;
}

/* Update of the Miniturret turret. State 1 flies the thrown turret until it lands (7 sinks in
   liquid, 8 destroys it); 2 deploys, 3 looks for a target, 4 aims and fires, 5 folds up, 6 waits
   to be one of the active turrets, 8 blows it up and 9 removes it once no shots are left in
   flight. */
void miniturret_turret_update(u8 *moby) {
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
    u8 *vars;
    s32 sweep_result;
    s32 n;
    f32 half_angle;
    u8 *hit;
    s32 class_id;
    f32 half;
    s32 one;
    s32 two;
    u8 *pos;
    s32 surface_class;

    vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        /* Each turret takes the next of 100 slots that remember the moving platform it stands
           on. */
        n = miniturret_next_platform_slot;
        *(s32 *)(vars + 0x6C) = n;
        miniturret_next_platform_slot = (n + 1) % 100;
        *(s32 *)(moby + 0x98) = 0;
    case 1:
        pos = moby + 0x10;
        gravity_up(pos, &world_up);
        half = 0.5f;
        vec_set_length(&barrel_axis, moby + 0xE0, 1.0f);
        one = 1;
        vec3_cross(&tilt_axis, &barrel_axis, &world_up);
        two = 2;
        half_angle = vec3_dot(&barrel_axis, &world_up) * half;
        vec_scale(&tilt_quat, &tilt_axis, fast_sin(half_angle));
        tilt_quat.w = fast_cos(half_angle);
        front_mat3_from_quat(&tilt_quat, tilt_matrix);
        matrix_multiply(moby + 0xC0, tilt_matrix, moby + 0xC0);
        old_position = *(vu0_v4 *)(moby + 0x10);
        vec_add_ab(moby + 0x10, moby + 0x10, vars);
        projectile_curve_update(*(s8 *)(vars + 0x4F), vars, 0);
        projectile_gravity_0032B408(pos, miniturret_gravity * 0.00040000002f, vars);
        ignored_classes.w0 = 0;
        ignored_classes.w4 = 0xC5A;
        sweep.start = old_position;
        sweep.pos = *(vu0_v4 *)(moby + 0x10);
        sweep.vel = *(vu0_v4 *)vars;
        sweep.target = moby;
        sweep.ignore = &ignored_classes;
        sweep.ignore_count = two;
        sweep.radius = 0.1f;
        sweep.bounce_keep = miniturret_bounce_keep;
        sweep.f44 = 0.5555556f;
        sweep.w48 = 0;
        sweep.w4C = 0;
        sweep.w58 = one;
        sweep.w50 = one;
        sweep.f5C = 0.074f;
        sweep_result = shot_bounce_resolve(&sweep, -1);
        *(vu0_v4 *)(moby + 0x10) = sweep.pos;
        *(vu0_v4 *)vars = sweep.vel;
        if (hero_ground_carry_check()) {
            vec_copy_unless_flag(pos, pos);
        }
        if (sweep_result == two) {
            if (sweep.target != 0) {
                class_id = *(s16 *)((u8 *)sweep.target + 0xAA);
                if (class_id == 0xCB || class_id == 0x1366 || class_id == 0x1367) {
                    goto bounce;
                }
            }
            qzero(vars);
            hit = (u8 *)sweep.target;
            *(u8 **)(vars + 0x70) = hit;
            if (hit != 0) {
                *(f32 *)(vars + 0x74) = *(f32 *)(hit + 0x10);
                *(f32 *)(vars + 0x78) = *(f32 *)(hit + 0x14);
                *(f32 *)(vars + 0x7C) = *(f32 *)(hit + 0x18);
            }
            surface_class = material_class(sweep.material);
            if (surface_class == sweep_result) {
                *(f32 *)(vars + 8) = -0.030000001f;
                moby[0x20] = 7;
                if (sweep.material == 0) {
                    u8 *splash_ring;
                    water_grid_disturb((void *)water_tiles, water_tile_count, 1, *(f32 *)(moby + 0x10), *(f32 *)(moby + 0x14), half, -0.35f);
                    splash_ring = fx_ring_spawn_level(pos, 3, 2.0f, 1.025f);
                    if (splash_ring != 0) {
                        splash_ring[0x23] = 0x70;
                    }
                }
            } else if (surface_class == one) {
                moby[0x20] = 8;
            } else {
                vars[0x4E] = moby_list_add(&miniturret_list_0032B408, moby);
                miniturret_list_pick_nearest();
                if (miniturret_list_0032B408.w100[(s8)vars[0x4E]] != 0) {
                    moby[0x20] = sweep_result;
                    moby_play_sound(1, 0, moby);
                    moby_anim_blend_flags(moby, 1, 0, 0, 0);
                } else {
                    moby[0x20] = 6;
                }
            }
            projectile_curve_release(*(s8 *)(vars + 0x4F));
            miniturret_platform_mobys[*(s32 *)(vars + 0x6C)] = carry_platform;
            if (carry_platform != 0) {
                vec_sub_ab(&platform_offset, moby + 0x10, carry_platform + 0x10);
                matrix_transpose_rotation(platform_inverse, miniturret_platform_mobys[*(s32 *)(vars + 0x6C)] + 0xC0);
                vec4_transform(&platform_offset, &platform_offset, platform_inverse);
                set_v3_0032B408(&miniturret_platform_offsets[*(s32 *)(vars + 0x6C)], &platform_offset);
            }
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        break;
    bounce:
        vec_scale(vars, vars, 1.1f);
        break;
    case 2:
        if (6.0f <= moby_anim_frame_number(moby)) {
            moby_anim_blend_flags(moby, 2, 0, 0, 0);
            moby[0x20] = 3;
        }
        break;
    case 3:
        miniturret_target_find(moby);
        goto tail34;
    case 4:
        miniturret_target_aim(moby);
        miniturret_turret_fire(moby);
    tail34:
        hit = *(u8 **)(vars + 0x70);
        if (hit != 0) {
            if (hit[0x20] == 0xFE) {
                goto reset;
            }
            if (hit[0x20] == 0xFD) {
            reset:
                *(s32 *)(moby + 0x98) = 0;
                vars[0x4F] = projectile_curve_acquire(moby, 0, 1.0f, 1.0f, 1.0f);
                moby[0x20] = 1;
                *(s32 *)(vars + 0x70) = 0;
            }
        }
        break;
    case 5:
        if (moby_anim_frame_number(moby) <= 1.21f) {
            moby_anim_blend_flags(moby, 0, 0, 0, 0);
            moby[0x20] = 6;
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        break;
    case 6:
        if (miniturret_list_0032B408.w100[(s8)vars[0x4E]] != 0) {
            moby[0x20] = 2;
            moby_play_sound(1, 0, moby);
            moby_anim_blend_flags(moby, 1, 0, 0, 0);
            *(s32 *)(vars + 0x48) = joint_layer_alloc(moby, 0);
        }
        break;
    case 7:
        miniturret_turret_sink(moby);
        miniturret_sink_bubbles(moby);
        break;
    case 8:
        moby_play_sound(3, 0, moby);
        small_blast_spawn(moby, moby + 0x10, -1, 0.5f, 13.0f);
        moby[0x20] = 9;
        *(u16 *)(moby + 0x34) |= 0x41;
        break;
    case 9:
        if (*(s16 *)(vars + 0x66) == 0) {
            if (*(s32 *)(vars + 0x48) != -1) {
                joint_layer_free(*(s32 *)(vars + 0x48));
            }
            if ((s8)vars[0x4E] != -1) {
                moby_list_remove(&miniturret_list_0032B408, (s8)vars[0x4E]);
            }
            moby_remove(moby);
            return;
        }
        break;
    }
    if (moby[0x20] >= 2) {
        if (miniturret_platform_mobys[*(s32 *)(vars + 0x6C)] != 0) {
            /* Ride the platform: rebuild the world position from the offset saved at landing. */
            get_v3_0032B408(&world_up, &miniturret_platform_offsets[*(s32 *)(vars + 0x6C)]);
            vec_rotate_by_matrix(&world_up, &world_up, miniturret_platform_mobys[*(s32 *)(vars + 0x6C)] + 0xC0);
            vec_add_ab(moby + 0x10, miniturret_platform_mobys[*(s32 *)(vars + 0x6C)] + 0x10, &world_up);
        }
    }
    if ((u8)(moby[0x20] - 3) < 2) {
        miniturret_turn_step(moby);
    }
    timer_tick_seconds(vars + 0x5C);
    if (timer_tick(vars + 0x40) != 0 || hero_state[0] == 0x74) {
        if (moby[0x20] != 9) {
            moby[0x20] = 8;
        }
    }
    miniturret_shot_hit(moby);
    if ((u8)(moby[0x20] - 3) < 2) {
        miniturret_joint_collision_check(moby);
        if (miniturret_list_0032B408.w100[(s8)vars[0x4E]] == 0) {
            moby_anim_blend_flags(moby, 1, 9, 0, 0);
            *(f32 *)(moby + 0x48) = -1.0f;
            moby[0x20] = 5;
            joint_layer_free(*(s32 *)(vars + 0x48));
            *(s32 *)(vars + 0x48) = -1;
            *(s16 *)(vars + 0x4C) = 1;
            *(s32 *)(vars + 0x50) = 0;
            *(s32 *)(vars + 0x44) = 0;
            *(s32 *)(vars + 0x68) = 0;
            *(vu0_v4 *)(vars + 0x30) = *(vu0_v4 *)(vars + 0x10);
            *(vu0_v4 *)(vars + 0x20) = *(vu0_v4 *)(vars + 0x10);
        }
    }
    if (moby[0x20] < 8) {
        if (*(s32 *)(vars + 0x70) != 0) {
            miniturret_ride_moby(moby);
        }
    }
    if (900.0f < vec_distance_squared(moby + 0x10, &hero_position)) {
        miniturret_turret_expire(moby);
    }
    draw_callback_add(miniturret_turret_draw, moby);
}
/* localdecomp:end func_L01_0032B408 */

/* localdecomp:start func_L01_0032BCB0 */
typedef int s128 __attribute__((mode(TI)));

extern f32 miniturret_gravity;
__asm__(".extern D_L01_001DCE30, 4");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
typedef struct {
    u8 pad0[0x100];
    s32 w100[0x40];
} T_0032BCB0;
extern T_0032BCB0 miniturret_list;
extern void projectile_gravity(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_list_add(void *, void *);
extern void miniturret_list_pick_nearest(void);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);

/* Moves a Miniturret sinking in liquid with a tenth of the normal gravity and switches to state
   8 when it hits something. On level 0x1C it instead rejoins the turret list and deploys or
   waits there. */
void miniturret_turret_sink(u8 *moby) {
    f32 old_position[4] __attribute__((aligned(16)));
    u8 *vars;

    *(s128 *)old_position = *(s128 *)(moby + 0x10);
    vars = *(u8 **)(moby + 0x68);
    vec_add_ab(moby + 0x10, moby + 0x10, vars);
    projectile_gravity(moby + 0x10, vars, miniturret_gravity * 0.00040000002f * 0.1f);
    if (coll_line(old_position, moby + 0x10, 0x10, moby, 0) != 0) {
        moby[0x20] = 8;
        if (level_current == 0x1C) {
            vars[0x4E] = moby_list_add(&miniturret_list, moby);
            miniturret_list_pick_nearest();
            if (miniturret_list.w100[(s8)vars[0x4E]] != 0) {
                moby[0x20] = 2;
                moby_play_sound(1, 0, moby);
                moby_anim_blend_flags(moby, 1, 0, 0, 0);
            } else {
                moby[0x20] = 6;
            }
        }
    }
}
/* localdecomp:end func_L01_0032BCB0 */

/* localdecomp:start func_L01_0032BDD8 */
/* from the NTSC-U draft of func_L01_0032B970 (nonmatching/levels/`miniturret_sink_bubbles`.c) */
/* log: draft with PAL catalogue names (`rand_below`, `surface_height_at`, `vec_scale`, `rand_range`, `particle_spawn_bubble`) -> MATCH under the file's @ps2as line */
extern s32 rand_below(s32);
extern f32 surface_height_at(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 particle_spawn_bubble(void *, void *, f32, f32, s32);

/* Spawns a bubble at a sinking Miniturret, on about one call in four. */
void miniturret_sink_bubbles(u8 *moby) {
    f32 velocity[4];
    f32 surface_height;
    u8 *vars = *(u8 **)(moby + 0x68);

    if (rand_below(4) != 0) {
        return;
    }
    surface_height = surface_height_at(moby + 0x10, velocity);
    vec_scale(velocity, vars, 0.25f);
    particle_spawn_bubble(moby + 0x10, velocity, rand_range(0.05f, 0.1f) * 210000.0f, surface_height, 0x88A0A0A0);
}
/* localdecomp:end func_L01_0032BDD8 */

/* localdecomp:start func_L01_0032BE90 */
extern void moby_point_position(void *, s32, void *);
extern s32 coll_sphere_push(f32 *, s32, u8 *, f32);
extern s32 collision_hit_count[];

/* Destroys the Miniturret (state 8) when a small sphere at its joint point 0 is pushed out of
   collision and `collision_hit_count` is positive. */
void miniturret_joint_collision_check(u8 *moby) {
    f32 point[4];

    moby_point_position(moby, 0, point);
    if (coll_sphere_push(point, 2, moby, 0.2f) && collision_hit_count[0] > 0) {
        moby[32] = 8;
    }
}
/* localdecomp:end func_L01_0032BE90 */

/* localdecomp:start func_L01_0032BEF0 */
extern void moby_carry_pose(void *, s32, void *, void *, void *, void *);
extern void raycast_down_height_front(void *, s32, s32, f32);
extern s32 level_current;
extern s32 coll_hit_moby[];

/* Carries the Miniturret along with the moby it landed on (pvars +0x70). On level 7 it also lets
   go when the ground probe below finds no moby. */
void miniturret_ride_moby(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    moby_carry_pose(moby, *(s32 *)(vars + 0x70), moby + 0x10, moby + 0xF0, moby + 0x10, moby + 0xF0);
    if (level_current == 7) {
        raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        if (coll_hit_moby[0] == 0) {
            *(s32 *)(vars + 0x70) = 0;
        }
    }
}
/* localdecomp:end func_L01_0032BEF0 */

/* localdecomp:start func_L01_0032BF70 */
typedef struct { s32 w[9]; } MiniturretSkipClasses;
typedef struct { f32 x, y, z, w; } Vec_0032BF70;
typedef struct {
    u8 p0[0x10];
    vu0_q q10;
    Vec_0032BF70 v20;
    vu0_q q30;
    u8 p40[0xC];
    s16 h4C;
    u8 p4E[6];
    s32 w54;
    u8 p58[4];
    s32 w5C;
    u8 *w60;
    u8 p64[4];
    u8 *w68;
} MiniturretSearchVars;
extern MiniturretSkipClasses miniturret_aim_skip_classes;
extern u8 D_L01_001DAFF0;
__asm__(".extern D_L01_001DAFF0, 16");
extern f32 miniturret_target_range;
__asm__(".extern D_L01_001DCE44, 4");
extern void gravity_up(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void matrix_to_angles(void *, void *);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);

/* Searches for a target for the Miniturret; on finding one it starts firing (state 4). Without
   one, each time the current turn has finished it picks a new random direction to sweep towards. */
void miniturret_target_find(u8 *moby) {
    MiniturretSearchVars *vars = *(MiniturretSearchVars **)(moby + 0x68);
    vu0_v4 world_up;
    vu0_v4 muzzle;
    vu0_v4 angles;
    vu0_v4 axis;
    vu0_v4 tail;
    vu0_v4 basis[4];
    Vec_0032BF70 aim_hit;
    f32 yaw;
    f32 pitch;

    gravity_up(moby + 0x10, &world_up);
    moby_point_position(moby, 0, &muzzle);
    if (vars->w68 == 0) {
        *(MiniturretSkipClasses *)&angles = miniturret_aim_skip_classes;
        if (D_L01_001DAFF0 != 0) {
            vars->w68 = gun_aim_target(&muzzle, moby + 0xC0, 6.2831855f, 6.2831855f, 35.0f, &aim_hit, 0, 0, 0, 0.0f, 0.0f, 0, &angles, 1, -1, 0);
        } else {
            vars->w68 = gun_aim_target(&muzzle, moby + 0xC0, 6.2831855f, 6.2831855f, miniturret_target_range, &aim_hit, 0, 0, 0, 0.0f, 0.0f, 1, &angles, 1, -1, 1);
        }
        if (vars->w68 != 0) {
            u8 *target = vars->w68;

            if (*(u8 **)(target + 0x24) != 0 && (*(u8 **)(target + 0x24))[0x46] == 0x16) {
                vars->w60 = target;
            }
            moby[0x20] = 4;
            vars->w5C = 0;
        }
    }
    if (vars->h4C != 0 || vars->w68 != 0) {
        if (vars->w68 == 0) {
            *(vu0_q *)&axis = 0;
            axis.z = 1.0f;
            basis[0] = *(vu0_v4 *)&vars->q30;
            vec3_cross(&basis[1], &basis[0], &axis);
            vec_set_length(&basis[1], &basis[1], 1.0f);
            vec3_cross(&basis[2], &basis[1], &basis[0]);
            basis[3].x = 0.0f;
            basis[3].y = 0.0f;
            basis[3].z = 0.0f;
            basis[3].w = 1.0f;
            matrix_to_angles(&basis[0], &angles);
            pitch = rand_range_signed(0.7853982f, 1.5707964f);
            yaw = angle_add(angles.z, pitch);
            pitch = rand_range(-0.1f, 0.45f);
            dir_from_angles(&vars->v20, 1.0f, yaw, pitch);
        }
        vars->h4C = 0;
        vars->w54 = 0;
        vars->q10 = vars->q30;
    }
}
/* localdecomp:end func_L01_0032BF70 */

/* localdecomp:start func_L01_0032C220 */
extern void *moby_damage_record(void *);
extern void gravity_up(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Aims the Miniturret at its target: stores the direction from joint point 0 to the target, in
   the turret's own frame, as the direction to turn to. Drops back to state 3 when the target is
   gone or no longer targetable. */
void miniturret_target_aim(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *damage_record;
    u8 *target;
    vu0_v4 aim_point;
    vu0_v4 world_up;
    vu0_v4 muzzle;
    vu0_v4 offset;
    vu0_v4 inverse[3];
    vu0_q qa, qb, qr;
    f32 scale;

    damage_record = moby_damage_record(*(void **)(vars + 0x68));
    gravity_up(moby + 0x10, &world_up);
    *(vu0_q *)&aim_point = *(vu0_q *)(*(u8 **)(vars + 0x68) + 0x10);
    if (damage_record != 0) {
        vec_scale(&offset, *(u8 **)(vars + 0x68) + 0xE0, *(f32 *)(damage_record + 0x10));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(aim_point));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(offset));
    } else {
        *(vu0_q *)&aim_point = *(vu0_q *)(*(u8 **)(*(u8 **)(vars + 0x68) + 0x24) + 0x30);
        /* Without a damage record, aim at the center of the target class's sphere, scaled by the
           moby's scale. */
        scale = *(f32 *)(*(u8 **)(vars + 0x68) + 0x2C) * 0.0009765625f;
        vec_scale(&aim_point, &aim_point, scale);
        aim_point.w = aim_point.w * scale;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(aim_point));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(*(u8 **)(vars + 0x68) + 0x10)));
    }
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(aim_point) : "j"(qr));
    target = *(u8 **)(vars + 0x68);
    if (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD || (*(u16 *)(target + 0x34) & 0x1000) == 0) {
        moby[0x20] = 3;
        *(s32 *)(vars + 0x68) = 0;
    } else {
        vars += 0x20;
        moby_point_position(moby, 0, &muzzle);
        vec_sub_ab(&offset, &aim_point, &muzzle);
        vec_set_length(vars, &offset, 1.0f);
        matrix_invert_rotation(inverse, moby + 0xC0);
        vec_rotate_by_matrix(vars, vars, inverse);
    }
}
/* localdecomp:end func_L01_0032C220 */

/* localdecomp:start func_L01_0032C390 */
typedef struct { u8 pad[0x15]; u8 index; } ItemWeaponIndex;
typedef struct { u8 pad[0x4C]; f32 speed, fire_rate; u8 tail[0x9C]; } MiniturretFireRow;
extern ItemWeaponIndex item_weapon_rows;
extern MiniturretFireRow weapon_table_l01[];
extern s32 miniturret_idle_time;
__asm__(".extern D_L01_001DCE48, 4");
extern void carry_position_by_delta(void *, void *, void *);
extern void miniturret_shot_spawn(void *, void *);
extern s32 moby_is_class_500_to_540(void *);


/* Fires one Miniturret shot at the target once the fire delay has run out and the turn is nearly
   done: plays the sound, restarts the idle and muzzle flash timers, uses up ammo and destroys
   the turret when none is left. */
void miniturret_turret_fire(u8 *moby) {
    vu0_v4 world_up, aim_point, shot_velocity, muzzle, offset;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *damage_record;
    f32 sphere_scale;
    moby_point_position(moby, 1, &muzzle);
    gravity_up(moby + 0x10, &world_up);
    if (*(f32 *)(vars + 0x5C) == 0.0f && *(s32 *)(vars + 0x50) && *(u8 **)(vars + 0x68)) {
        damage_record = moby_damage_record(*(u8 **)(vars + 0x68));
        aim_point = *(vu0_v4 *)(*(u8 **)(vars + 0x68) + 0x10);
        if (damage_record) {
            vec_scale(&offset, *(u8 **)(vars + 0x68) + 0xE0, *(f32 *)(damage_record + 0x10));
            vec_add_ab(&aim_point, &aim_point, &offset);
        } else {
            aim_point = *(vu0_v4 *)(*(u8 **)(*(u8 **)(vars + 0x68) + 0x24) + 0x30);
            sphere_scale = *(f32 *)(*(u8 **)(vars + 0x68) + 0x2C) * 0.0009765625f;
            vec_scale(&aim_point, &aim_point, sphere_scale);
            aim_point.w *= sphere_scale;
            vec_add_ab(&aim_point, *(u8 **)(vars + 0x68) + 0x10, &aim_point);
        }
        vec_sub_ab(&shot_velocity, &aim_point, &muzzle);
        vec_set_length(&shot_velocity, &shot_velocity, item_weapon_rows.index[weapon_table_l01].speed * 0.020000001f);
        carry_position_by_delta(&shot_velocity, &shot_velocity, &muzzle);
        miniturret_shot_spawn(moby, &shot_velocity);
        moby_play_sound(0, 0, moby);
        *(s32 *)(vars + 0x40) = (miniturret_idle_time * 5 + 2) / 6;
        *(s32 *)(vars + 0x44) = 5;
        if (!moby_is_class_500_to_540(*(u8 **)(vars + 0x68))) (*(u16 *)(vars + 0x64))--;
        if (*(s16 *)(vars + 0x64) <= 0) moby[0x20] = 8;
        *(f32 *)(vars + 0x5C) = 1.0f / weapon_table_l01[item_weapon_rows.index].fire_rate;
    }
}
/* localdecomp:end func_L01_0032C390 */
