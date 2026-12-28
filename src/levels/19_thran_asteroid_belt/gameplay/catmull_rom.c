#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/variants/levels/19_thran_asteroid_belt/gameplay/catmull_rom.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_hero.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"

typedef struct LaserCurveSettings {
    u8 pad_000[0x300];
    s32 unk_300;
    f32 unk_304;
    f32 unk_308;
    f32 unk_30C;
    f32 unk_310;
    f32 unk_314;
    f32 unk_318;
    f32 unk_31C;
    f32 unk_320;
    f32 unk_324;
    f32 unk_328;
    f32 unk_32C;
    f32 unk_330;
    s32 unk_334;
    s32 unk_338;
} LaserCurveSettings;

/* localdecomp:start func_L19_003CDD90 */
/* Catmull-Rom spline: the value at t (0 to 1) between p1 and p2, with p0 and p3 as the
   neighboring control points. */
f32 catmull_rom(f32 t, f32 p0, f32 p1, f32 p2, f32 p3) {
    f32 t2, t3;
    t2 = t * t;
    t3 = t2 * t;
    return 0.5f * (2.0f * p1 + (-p0 + p2) * t + (2.0f * p0 - p1 * 5.0f + p2 * 4.0f - p3) * t2 + (-p0 + p1 * 3.0f - p2 * 3.0f + p3) * t3);
}
/* localdecomp:end func_L19_003CDD90 */

/* localdecomp:start func_L19_003CDE10 */
extern f32 catmull_rom(f32, f32, f32, f32, f32);

/* Catmull-Rom interpolation of the x, y and z of four points at t, written to out. */
void catmull_rom_vec3(f32 *out, f32 *p0, f32 *p1, f32 *p2, f32 *p3, f32 t) {
    out[0] = catmull_rom(t, p0[0], p1[0], p2[0], p3[0]);
    out[1] = catmull_rom(t, p0[1], p1[1], p2[1], p3[1]);
    out[2] = catmull_rom(t, p0[2], p1[2], p2[2], p3[2]);
}
/* localdecomp:end func_L19_003CDE10 */

/* localdecomp:start func_L19_003CDEC0 */

__asm__(".extern D_001D66D0, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L19_001DF71C, 16");
__asm__(".extern D_L19_001DF800_003CDEC0_b, 16");
__asm__(".extern D_L19_001DF800_003CDEC0, 4");
__asm__(".extern D_L19_001DF050, 4");
extern s32 D_001D66D4;
extern s32 D_001D66D0;
extern s32 level_current;
extern u8 progress_flags[];
extern u8 *moby_array;
extern u8 *cuboids_003CDEC0_b;
extern u8 *cuboids_003CDEC0;
extern f32 screen_fade_level;
extern s32 message_slot_owner[];
extern struct Pad *hero_pad;
extern u16 D_001A7464[];
extern u8 hero_position[];
extern struct Hero hero;
extern u8 camera_position[];
extern struct GameCameras game_cameras;

extern s32 level_chunk_is_current_at(void *);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void fade_to_black(s32);
extern void level_chunk_load(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void hero_change_state_thran(s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_end_current(s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void catmull_rom_vec3(f32 *, f32 *, f32 *, f32 *, f32 *, f32);

/* Update of the controller of a scripted sequence. It shows a prompt in a trigger cuboid (or
   starts from a second cuboid), then runs a scripted camera over cuboid positions, the last part
   along a Catmull-Rom path, holds the hero at the end cuboid meanwhile and finally turns the
   camera back over to him. Skipped once its progress flag is set. */
void scripted_sequence_controller_update(struct Moby *moby) {
    struct ScriptedSequenceControllerVars *pvars;
    struct Moby *target_moby;
    struct ScriptedSequenceControllerL19Vars *target_pvars;
    struct Moby *target;
    u8 *cuboids;
    vu0_v4 camera_pos;
    vu0_v4 look_at;
    vu0_v4 camera_angles;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 *angles;
    struct Hero *ratchet;
    f32 f;

    if (level_chunk_is_current_at(&moby->position) == 0)
        return;
    if (D_001D66D4 == 1 || D_001D66D4 == 2)
        return;
    if (D_001D66D0 == 1)
        return;
    if (D_001D66D0 == 2)
        return;
    pvars = moby->pvar;
    if (moby->state == 0) {
        if (progress_flags[pvars->unk_08 + level_current * 16] & 0x80) {
            moby_set_triggered(moby_array + (pvars->moby_index3 << 8), 1);
            moby_set_state(moby, 3, -1);
        } else {
            pvars->unk_0C = 0;
            moby_set_state(moby, 1, -1);
        }
    }
    if (moby->state == 1) {
        if ((progress_flags[pvars->unk_08 + level_current * 16] & 0x80) == 0) {
            if (moby_group_count(pvars->group, -1, 0) == 0) {
                if (point_in_cuboid(hero_position, pvars->cuboid_index2, 0) != 0 && moby->class_byte == 0) {
                    moby_set_state(moby, 5, -1);
                } else if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0) {
                    message_slot_show(0, 9, 0x1420, 1, 0, 0, 0);
                    if (message_slot_owner[0] == 9 && hero_pad->pressed == 0x10) {
                        fade_to_black(0x19);
                        screen_fade_level = 1.0f;
                        level_chunk_load(1, 0);
                        hero_teleport(cuboids_003CDEC0_b + (pvars->cuboid_index3 << 7) + 0x30,
                                          cuboids_003CDEC0_b + (pvars->cuboid_index3 << 7) + 0x70, 0, 1);
                    }
                }
            }
        } else {
            D_001A7464[0] = 0;
            moby_set_triggered(moby_array + (pvars->moby_index3 << 8), 1);
            moby_set_state(moby, 3, -1);
        }
    }
    if (moby->state == 5) {
        if (moby_state_entered(moby) != 0) {
            camera_scripted_set(0, camera_position, camera_position + 0x10, 0, 0, 0);
            hero_change_state_thran(0x74, 1);
        }
        look_at = ((struct Moby *)moby_array)[pvars->moby_index].position;
        camera_pos = ((Cuboid *)cuboids_003CDEC0_b)[pvars->cuboid_index4].position;
        if (moby->state_time >= 0x33) {
            moby_set_state(moby, 4, -1);
            hero_change_state_thran(0, 1);
        }
        camera_angles.x = 0.0f;
        camera_angles.y = -fast_atan2(vec_distance_xy(&camera_pos, &look_at), look_at.z - camera_pos.z);
        camera_angles.z = fast_atan2(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
        camera_scripted_set_position(0, &camera_pos);
        camera_scripted_set_angles(0, &camera_angles);
    }
    if (moby->state == 4) {
        target_moby = moby_array + (pvars->moby_index2 << 8);
        if (moby_state_entered(moby) != 0) {
            target = moby_array + (pvars->moby_index2 << 8);
            target_pvars = target->pvar;
            cuboids = cuboids_003CDEC0_b;
            target_pvars->unk_88 = target_pvars->unk_88 + 3.1415927f;
            target_pvars->status = -1;
            target_pvars->timer = 50.0f;
            ((Cuboid *)cuboids)[target_pvars->cuboid_index].angles.z = ((Cuboid *)cuboids)[target_pvars->cuboid_index].angles.z + 3.1415927f;
            target_pvars->factor = 1.0f;
            moby_set_state(target, 4, -1);
            target->mode_flags = target->mode_flags & 0xFFFD;
        }
        camera_pos = ((Cuboid *)cuboids_003CDEC0_b)[pvars->unk_24].position;
        look_at = target_moby->position;
        look_at.z = look_at.z + 8.0f;
        if (moby->class_byte == 0) {
            if (moby->state_time >= 0x33) {
                game_cameras.unk_20 = 0.4f;
                game_cameras.timer = 0x4B;
                game_cameras.unk_2C = 0;
                moby_play_sound(1, 0, moby_array + (pvars->moby_index2 << 8));
                moby->class_byte = 1;
            }
        }
        camera_angles.x = 0.0f;
        camera_angles.y = -fast_atan2(vec_distance_xy(&camera_pos, &look_at), look_at.z - camera_pos.z);
        camera_angles.z = fast_atan2(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
        camera_scripted_set_position(0, &camera_pos);
        camera_scripted_set_angles(0, &camera_angles);
        if (moby->state_time >= 0x7E)
            moby_set_state(moby, 6, -1);
    }
    if (moby->state == 6) {
        f = (f32)moby->state_time;
        if (f < 75.0f) {
            f = f / 75.0f;
            from = ((Cuboid *)cuboids_003CDEC0)[pvars->unk_24].position;
            to = ((Cuboid *)cuboids_003CDEC0)[pvars->cuboid_index4].position;
            math_lerp_vec4(&camera_pos, &from, &to, f);
            look_at = ((struct Moby *)moby_array)[pvars->moby_index2].position;
            from.x = 0.0f;
            look_at.z = look_at.z + 8.0f;
            from.y = -fast_atan2(vec_distance_xy(&camera_pos, &look_at), look_at.z - camera_pos.z);
            from.z = fast_atan2(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
            look_at = ((Cuboid *)cuboids_003CDEC0_b)[pvars->unk_54].position;
            camera_angles.x = 0.0f;
            camera_angles.y = -fast_atan2(vec_distance_xy(&camera_pos, &look_at), look_at.z - camera_pos.z);
            camera_angles.z = fast_atan2(look_at.x - camera_pos.x, look_at.y - camera_pos.y) + 6.2831855f;
            math_lerp_vec4(&camera_angles, &from, &camera_angles, f);
            angles = &camera_angles;
        } else {
            f = f - 75.0f;
            f = f * 0.015f;
            if (f < 1.0f) {
                catmull_rom_vec3((f32 *)&camera_pos, (f32 *)(cuboids_003CDEC0_b + (pvars->cuboid_index4 << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (pvars->cuboid_index4 << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (pvars->cuboid_index5 << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (pvars->unk_4C << 7) + 0x30), f);
            } else if (f < 2.0f) {
                catmull_rom_vec3((f32 *)&camera_pos, (f32 *)(cuboids_003CDEC0 + (pvars->cuboid_index4 << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0 + (pvars->cuboid_index5 << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0 + (pvars->unk_4C << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0 + (pvars->unk_50 << 7) + 0x30), f - 1.0f);
            } else if (f < 3.0f) {
                catmull_rom_vec3((f32 *)&camera_pos, (f32 *)(cuboids_003CDEC0_b + (pvars->cuboid_index5 << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (pvars->unk_4C << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (pvars->unk_50 << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (pvars->unk_50 << 7) + 0x30), f - 2.0f);
            } else {
                camera_pos = ((Cuboid *)cuboids_003CDEC0_b)[pvars->unk_50].position;
            }
            f = f * 0.33333334f;
            if (f < 1.0f) {
                vec_sub_ba(&look_at, (void *)((pvars->unk_58 << 7) + (s32)cuboids_003CDEC0_b + 0x30),
                           (void *)((pvars->unk_54 << 7) + (s32)cuboids_003CDEC0_b + 0x30));
                vec_scale(&look_at, &look_at, f);
                vec_add_ab(&look_at, &look_at, (void *)((pvars->unk_54 << 7) + (s32)cuboids_003CDEC0_b + 0x30));
            } else {
                look_at = ((Cuboid *)cuboids_003CDEC0_b)[pvars->unk_58].position;
            }
            camera_angles.x = 0.0f;
            camera_angles.y = -fast_atan2(vec_distance_xy(&camera_pos, &look_at), look_at.z - camera_pos.z);
            camera_angles.z = fast_atan2(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
            angles = &camera_angles;
        }
        camera_scripted_set_position(0, &camera_pos);
        camera_scripted_set_angles(0, angles);
        if (moby->state_time >= 0x12D) {
            hero_teleport(cuboids_003CDEC0_b + (pvars->unk_5C << 7) + 0x30,
                              cuboids_003CDEC0_b + (pvars->unk_5C << 7) + 0x70, 0, 0);
            ratchet = &hero;
            ratchet->rot.z = fast_atan2(look_at.x - ratchet->pos.x, look_at.y - ratchet->pos.y);
            camera_end_current(0, 2);
            moby_set_state(moby, 1, -1);
        }
    }
    switch (moby->state) {
    case 5:
        if (moby->state_time < 10)
            break;
    case 4:
    case 6:
        camera_angles = ((Cuboid *)cuboids_003CDEC0_b)[pvars->unk_5C].position;
        camera_angles.z = camera_angles.z + 300.0f;
        hero_teleport(&camera_angles, cuboids_003CDEC0_b + (pvars->unk_5C << 7) + 0x70, 0x74, 0);
        break;
    }
    if (moby->state == 3)
        moby->mode_flags = moby->mode_flags | 2;
    if (moby->state_time < 0xFFFF)
        moby->state_time = moby->state_time + 1;
}
/* localdecomp:end func_L19_003CDEC0 */

/* localdecomp:start func_L19_003CE990 */
extern s32 frame_counter;
extern void turret_l19_init(struct Moby *);
extern void turret_aim(struct Moby *);
extern void turret_update_mount(struct Moby *);
extern void moby_anim_cut(void *, s32, s32);
extern s32 timer_tick(void *);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(struct Moby *);
extern struct TurretHit *damage_queue_get(struct Moby *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_colour_pulse_update(void *, void *);
extern void enemy_roster_add(void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} CatmullRomMountPvars;


/* Update of what is probably a turret that carries the moby named in pvars+0x114. It tracks with
   that mount while it has health (pvars+0x30); at zero it folds up, smokes, waits pvars+0x10C
   frames and comes back with full health. A hit from class 0x185E destroys it. */
void turret_l19_update(struct Moby *moby) {
    struct TurretL19Vars *pvars;
    struct TurretHit *hit;
    u8 *pulse;
    CatmullRomMountPvars *mount_pvars;
    vu0_v4 velocity;
    vu0_v4 velocity_end;
    vu0_v4 smoke_pos;
    f32 angle;
    f32 radius;
    s32 timer;
    s32 fade_in, blend_frames, fade_out;
    s32 start_colour, end_colour;
    vu0_v4 *velocity_ptr;

    if (level_chunk_is_current_at(&moby->position) == 0)
        return;
    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        turret_l19_init(moby);
        moby_set_state(moby, 4, -1);
        break;
    case 2:
        if (moby_state_entered(moby))
            moby_anim_cut(moby, 0, 0);
        timer_tick(&pvars->timer);
        if (pvars->timer == 0) {
            pvars->damage.health = (f32)pvars->damage.max_health;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) && moby->cur_seq != 1)
            moby_anim_blend(moby, 1, 0, 5);
        turret_aim(moby);
        if (moby->anim_flags & 2) {
            moby_anim_cut(moby, 2, 0);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby))
            moby_anim_cut(moby, 2, 0);
        turret_aim(moby);
        break;
    case 1:
        mount_pvars = ((struct Moby *)moby_array)[pvars->moby_index].pvar;
        if (moby->prev_seq == moby->cur_seq) {
            if (moby->prev_seq != 4 && mount_pvars->unk_18 == 0)
                moby_anim_blend(moby, 4, 0, 5);
            if (moby->prev_seq == moby->cur_seq && moby->prev_seq == 4 && (moby->anim_flags & 2)) {
                moby_anim_cut(moby, 0, 0);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 5:
        explosion_spawn(&moby->position, 0, 0, 0x14, 0, 8, 0x28, 4, 1.0f, 2.0f, 0.0f, 0.0f,
            1, 1, 1, 1, 1, 0, 0, 0, 0xFF4020FF, 0xFF6020C0, 0, 0, 0xFF802040, 0, 0xFFF02060, 0xFF4020FF, 0xFF802040, 0);
        moby_remove(moby);
        return;
    }
    hit = damage_queue_get(moby, -1, 0);
    pulse = pvars->pulse;
    if (hit != 0) {
        if (hit->unk_20 != moby_array + (pvars->moby_index << 8)) {
            if ((u32)(moby->state - 3) < 2 && frame_counter >= pvars->unk_118) {
                pvars->unk_77 = 0xFF;
                moby_hit_flash_start_front(moby, pulse);
                pvars->damage.health = pvars->damage.health - hit->unk_2C;
                if (pvars->damage.health <= 0.0f) {
                    pvars->timer = (pvars->timer2 * 5 + 2) / 6;
                    moby_set_state(moby, 1, -1);
                }
                if (hit->unk_2A == 0x185E)
                    moby_set_state(moby, 5, -1);
            }
        }
        moby->hit = 0xFF;
    }
    if (pvars->damage.health <= 0.0f) {
        velocity_ptr = &velocity;
        qzero(&velocity);
        velocity.z = rand_range(0.020000001f, 0.030000001f);
        qzero(&velocity_end);
        velocity_end.w = 0.25f;
        velocity.w = 0.15f;
        angle = rand_angle();
        radius = rand_range(-0.25f, 0.25f);
        smoke_pos.x = fast_cos(angle) * radius;
        smoke_pos.y = fast_sin(angle) * radius;
        smoke_pos.z = 0.0f;
        vec_add_ba(&smoke_pos, &smoke_pos, &moby->position);
        timer = pvars->timer;
        end_colour = ((timer >> 1) << 24) | 0x404040;
        start_colour = timer << 24;
        fade_in = (rand_int(5, 10) * 5 + 2) / 6;
        blend_frames = (rand_int(0x3C, 0x78) * 5 + 2) / 6;
        fade_out = (rand_int(0x1E, 0x3C) * 5 + 2) / 6;
        particle_spawn_three_phase(&smoke_pos, velocity_ptr, &velocity_end, start_colour, end_colour, fade_in, blend_frames, fade_out, -1);
    }
    turret_update_mount(moby);
    moby_colour_pulse_update(moby, pulse);
    if (0.0f < pvars->damage.health)
        enemy_roster_add(moby, 3);
}
/* localdecomp:end func_L19_003CE990 */

/* localdecomp:start func_L19_003CEEF8 */
extern vu0_v4 coll_hit_point_thran;
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec3_dot(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern void joint_layer_hook(void *, s32, void *);

/* First-frame setup of the turret: fills its health and pulse settings, snaps it to the ground
   along its up axis, finds where its aim point sits on that axis and hooks the two joint layers
   used for aiming. */
void turret_l19_init(struct Moby *moby) {
    struct TurretL19Vars *pvars = moby->pvar;
    vu0_v4 ray_start;
    vu0_v4 ray_end;

    pvars->damage.look_distance = 0xA;
    pvars->damage.look_height = 2;
    pvars->damage.aim_height = 0.3f;
    pvars->damage.life_state = 3;
    pvars->damage.hit_sound = 0;
    pvars->damage.suckable = 0;
    pvars->damage.riftable = 0;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 1;
        pvars->damage.health = 1.0f;
    }
    vec_add_ab(&ray_start, &moby->position, &moby->matrix[2]);
    vec_scale(&ray_end, &moby->matrix[2], -10.0f);
    vec_add_ab(&ray_end, &ray_end, &moby->position);
    if (coll_line(&ray_start, &ray_end, 0, moby, 0) != 0)
        *(vu0_v4 *)&moby->position = coll_hit_point_thran;
    pvars->unk_118 = 0;
    pvars->unk_110 = (pvars->unk_110 * 5 + 2) / 6;
    moby_anim_cut(moby, 2, 0);
    moby_point_position(moby, 1, &pvars->unk_130);
    vec_sub_ba(&pvars->unk_130, &pvars->unk_130, &moby->position);
    vec_scale(&pvars->unk_130, &moby->matrix[2], vec3_dot(&pvars->unk_130, &moby->matrix[2]));
    vec_add_ba(&pvars->unk_130, &pvars->unk_130, &moby->position);
    joint_layer_hook(moby, 2, &pvars->layer);
    joint_layer_hook(moby, 0, &pvars->layer.rotation);
}
/* localdecomp:end func_L19_003CEEF8 */

/* localdecomp:start func_L19_003CF090 */
extern Cuboid *cuboids_thran_asteroid_belt;
__asm__(".extern D_L19_001DEB30, 4");
extern f32 turret_yaw_offset;
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_to_moby_space(void *, void *, void *, s32);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern void quat_from_axis_rotation(void *, s32, f32);

/* Aims the turret. The target point either circles (pvars+0x11C set) or sweeps between two
   cuboids, with a period of pvars+0x110 frames; the yaw and pitch joint layers are then turned
   toward it. */
void turret_aim(struct Moby *moby) {
    struct TurretL19Vars *pvars = moby->pvar;
    vu0_v4 v;
    vu0_v4 w;
    f32 angle;
    f32 pitch;

    if (pvars->unk_11C != 0) {
        u8 *target = &pvars->target;
        angle = (f32)(frame_counter % pvars->unk_110);
        angle = angle * 6.2831855f;
        angle = angle / (f32)pvars->unk_110;
        angle = angle - 3.1415927f;
        vec_scale(target, moby->matrix, 128.0f);
        vec_rotate_axis(target, target, &moby->matrix[2], angle);
        vec_add_ab(&pvars->target, &pvars->target, &pvars->unk_130);
    } else {
        angle = (f32)(frame_counter % pvars->unk_110) * 6.2831855f / (f32)pvars->unk_110 - 3.1415927f;
        angle = fast_sin(angle);
        v = cuboids_thran_asteroid_belt[pvars->cuboid_index].position;
        w = cuboids_thran_asteroid_belt[pvars->cuboid_index2].position;
        math_lerp_vec4(&pvars->target, &v, &w, angle * 0.5f + 0.5f);
    }
    vec_sub_ba(&v, &pvars->target, &moby->position);
    vec_to_moby_space(moby, &v, &v, 0);
    angle = angle_add(fast_atan2(v.x, v.y), turret_yaw_offset);
    pitch = fast_atan2(vec_length_xy(&v), v.z);
    quat_from_axis_rotation(&pvars->layer.layer.transform, 1, -pitch);
    quat_from_axis_rotation(&pvars->layer.speed, 2, angle);
}
/* localdecomp:end func_L19_003CF090 */

/* localdecomp:start func_L19_003CF280 */
extern s32 turret_mount_offset_axis;
__asm__(".extern D_L19_001DEB38, 4");
extern f32 turret_mount_offset_distance;
__asm__(".extern D_L19_001DEB34, 4");
extern void moby_joint_matrix(void *, s32, void *);

/* Places the moby named in pvars+0x114 at an offset from joint 1 of the turret, turned to face
   the aim point, and marks the turret triggered while it is in state 4. */
void turret_update_mount(struct Moby *moby) {
    struct TurretL19Vars *pvars = moby->pvar;
    struct Moby *mount = moby_array + (pvars->moby_index << 8);
    vu0_v4 joint_matrix[4];
    vu0_v4 offset;
    struct TurretUpdateMountVars *mount_pvars;
    s32 n;

    moby_joint_matrix(moby, 1, joint_matrix);
    vec_scale(&offset, &joint_matrix[turret_mount_offset_axis], turret_mount_offset_distance);
    vec_add_ab(&mount->position, &offset, &joint_matrix[3]);
    mount->rotation.z = fast_atan2(pvars->target.x - mount->position.x, pvars->target.y - mount->position.y);
    mount->rotation.y = -fast_atan2(vec_distance_xy(&mount->position, &pvars->target), pvars->target.z - mount->position.z);
    *(s32 *)&mount->rotation.x = 0;
    mount->collision = 0;
    mount_pvars = mount->pvar;
    n = mount_pvars->unk_2C;
    if (n >= 2)
        n = 1;
    mount_pvars->unk_2C = n;
    moby_set_triggered(moby, moby->state == 4);
}
/* localdecomp:end func_L19_003CF280 */

/* localdecomp:start func_L19_003CF388 */
/* Sets the jagged-curve settings (from pvars+0x300) used to draw the laser beams. */
void rotating_laser_init_curve(struct Moby *moby) {
    LaserCurveSettings *curve = moby->pvar;

    curve->unk_300 = 4;
    curve->unk_304 = 0.33f;
    curve->unk_308 = 1200.0f;
    curve->unk_30C = 1500.0f;
    curve->unk_314 = 5.5f;
    curve->unk_318 = 0.1f;
    curve->unk_31C = 0.02f;
    curve->unk_320 = 0.05f;
    curve->unk_310 = 3.0f;
    curve->unk_324 = 3.0f;
    curve->unk_328 = 5.0f;
    curve->unk_32C = 0.2f;
    curve->unk_330 = 1.0f;
    curve->unk_334 = 0;
    curve->unk_338 = 0;
}
/* localdecomp:end func_L19_003CF388 */

/* localdecomp:start func_L19_003CF440 */
__asm__(".extern D_L19_001DEB3C, 4");
extern f32 rotating_laser_detail_falloff;
extern struct PlayerBolts player_bolts;
extern struct CollResult coll_hit_result;
extern u8 sound_slots_base[];
extern u8 zero_vector[8];
extern s32 rand_below(s32);
extern void rotating_laser_init_curve(struct Moby *);
extern void rotating_laser_cast_beams(struct Moby *);
extern void fx_curve_wobble_init(void *, void *);
extern f32 vec_distance(void *, void *);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void curve_handles_wobble(void *, void *);
extern void draw_callback_add(void *, void *);
extern void rotating_laser_draw(struct Moby *obj);
extern s32 damage_scale_for_armor(s32 a);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void mat3_from_euler_vu0(void *, void *);

/* Update of a rotating laser emitter with up to four beams (pvars+8). It spins at the speed in
   pvars+0, recomputes where each beam ends, damages what the beams cross and lowers their curve
   detail with distance from the hero. */
void rotating_laser_update(struct Moby *moby) {
    RotatingLaserUpdateRotatingLaserVars *pvars = moby->pvar;
    RotatingLaserBeam *beam;
    u8 *angles;
    struct SoundSlot *sound_slot;
    s32 i;
    s32 k;
    s32 beam_index;
    f32 size;
    f32 yaw;

    switch (moby->state) {
    case 0:
        moby->in_view = 0;
        moby->mode_flags |= 1;
        if (pvars->unk_08 > 4)
            pvars->unk_08 = 4;
        else if (pvars->unk_08 <= 0)
            pvars->unk_08 = 1;
        rotating_laser_init_curve(moby);
        pvars->spin = (pvars->unk_1C << 24) | (pvars->unk_18 << 16) | (pvars->unk_14 << 8) | pvars->unk_10;
        if (pvars->spin <= 0) {
            k = 0xFF;
            k = (k << (rand_below(3) * 8)) | 0xDD000000;
            pvars->spin = k;
        }
        rotating_laser_cast_beams(moby);
        for (i = 0; i < pvars->unk_08; i++) {
            beam = &pvars->e[i];
            beam->pos = *(vu0_v4 *)&moby->position;
            beam->unk_20 = -1;
            beam->unk_24 = -1;
            beam->spin = pvars->spin;
            beam->spin2 = pvars->spin;
            fx_curve_wobble_init(beam, &pvars->unk_300);
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->sound == -1 || (sound_slot = sound_slots_base + (pvars->sound << 7), sound_slot->owner != moby) || sound_slot->state == 0)
            pvars->sound = moby_play_sound(0, 4, moby);
        k = 12;
        k -= (s32)(vec_distance(&moby->position, hero_position) * rotating_laser_detail_falloff);
        if (k > 12)
            k = 12;
        else if (k < 4)
            k = 4;
        pvars->unk_300 = k;
        rotating_laser_cast_beams(moby);
        size = rand_range(1.0f, 2.0f);
        particle_spawn_sparkle(&moby->position, 2, size, size, pvars->spin, 0, 0, zero_vector, 0.0f, 0);
        for (beam_index = 0; beam_index < pvars->unk_08; beam_index++) {
            curve_handles_wobble(&pvars->e[beam_index], &pvars->unk_300);
            draw_callback_add(rotating_laser_draw, moby);
            if (coll_line_damage(moby, &moby->position, &pvars->e[beam_index].unk_10, 0x410001, 0, 1, 0,
                                  (f32)damage_scale_for_armor(player_bolts.max_health / 5 + 1), 1.0f) != 0
                && coll_hit_result.moby != 0 && pvars->unk_24 <= 0) {
                moby_play_sound(1, 0, moby);
                pvars->unk_24 = 0x11;
            }
        }
        angles = &moby->rotation;
        yaw = moby->rotation.y;
        moby->rotation.y = angle_add(yaw, pvars->unk_00 * 0.0200000014f);
        mat3_from_euler_vu0(moby->matrix, angles);
        break;
    }
}
/* localdecomp:end func_L19_003CF440 */

/* localdecomp:start func_L19_003CF7B8 */
extern s32 sphere_frustum_classify(void *, f32);

/* If the point is in view, spawns a sparkle there with a random size between min_size and
   max_size, and a second, smaller-starting one spinning the other way when second_life and
   second_colour are non-zero. */
void laser_end_sparks_spawn(void *pos, s32 life, s32 colour, s32 second_life, s32 second_colour, f32 min_size, f32 max_size) {
    vu0_q points[2];
    f32 size;
    f32 z;
    s32 spin;
    s32 r;
    points[0] = *(vu0_q *)pos;
    points[1] = *(vu0_q *)pos;
    ((f32 *)&points[1])[3] = 0.1f;
    if (sphere_frustum_classify(&points[1], 32.0f) > 0) {
        size = rand_range(min_size, max_size);
        spin = rand_below(2);
        z = 0.0f;
        if (spin == 0)
            spin--;
        particle_spawn_sparkle((u8 *)&points[0], (life * 5 + 2) / 6, size * 0.3f, size, colour, 0, spin, zero_vector, z, 0);
        if (second_life != 0 && second_colour != 0) {
            particle_spawn_sparkle((u8 *)&points[0], (second_life * 5 + 2) / 6, size * 0.04f, size * 0.4f, second_colour, 1, -spin, zero_vector, z, 0);
        }
    }
}
/* localdecomp:end func_L19_003CF7B8 */

/* localdecomp:start func_L19_003CF930 */
extern void jagged_curve_draw(void *, void *);
extern void laser_end_sparks_spawn(void *, s32, s32, s32, s32, f32, f32);

/* Draw callback of the rotating laser: draws each beam when its end or the emitter is in view
   and throws sparks at its far end, less often the farther the hero is. */
void rotating_laser_draw(struct Moby *moby) {
    RotatingLaserDrawVars *pvars = moby->pvar;
    vu0_v4 center;
    vu0_v4 end;
    vu0_v4 spark_pos;
    f32 hero_distance;
    s32 i;
    s32 life;
    s32 spark_rarity;
    vu0_v4 *end_ptr;

    center = *(vu0_v4 *)&moby->position;
    center.w = 0.05f;
    hero_distance = vec_distance(&moby->position, hero_position);
    for (i = 0; i < pvars->unk_08; i++) {
        end_ptr = (vu0_v4 *)((u8 *)pvars + 0x50 + i * 0xB0);
        end = *end_ptr;
        end.w = 1.0f;
        if (sphere_frustum_classify(&end, 64.0f) >= 0 || sphere_frustum_classify(&center, 64.0f) >= 0)
            jagged_curve_draw((u8 *)end_ptr - 0x10, pvars->unk_300);
        life = 0xF;
        spark_rarity = 1;
        /* Every distance of 10 or more takes this branch, so the three below it never run. */
        if (hero_distance >= 10.0f) {
            life = 0xA;
            spark_rarity = 2;
        } else if (hero_distance >= 20.0f) {
            life = 5;
            spark_rarity = 3;
        } else if (hero_distance >= 30.0f) {
            life = 1;
            spark_rarity = 4;
        } else if (hero_distance > 35.0f) {
            spark_rarity = 0;
        }
        if (spark_rarity == 1 || (spark_rarity > 0 && rand_below(spark_rarity) == 0)) {
            spark_pos = pvars->e[i].pos;
            laser_end_sparks_spawn(&spark_pos, (life * 5 + 2) / 6, pvars->colour, (life * 5 + 2) / 6, -1, 0.5f, 1.0f);
        }
    }
}
/* localdecomp:end func_L19_003CF930 */

/* localdecomp:start func_L19_003CFB20 */
typedef struct {
    /* 0x000 */ u8 pad[8];
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ f32 unk_0C;
    /* 0x010 */ u8 pad2[0x30];
    /* 0x040 */ RotatingLaserDrawBeam e[4];
} RotatingLaserCastVars;
extern void vec_set_length(void *, void *, f32);

/* Computes the end of each laser beam: 10 units from the moby, each beam turned pvars+0xC
   degrees further than the last, cut short where it hits the world. The moby's angles are
   restored afterwards. */
void rotating_laser_cast_beams(struct Moby *moby) {
    vu0_v4 old_angles;
    vu0_v4 end;
    RotatingLaserCastVars *pvars;
    s32 i;

    old_angles = *(vu0_v4 *)&moby->rotation;
    pvars = moby->pvar;
    for (i = 0; i < pvars->unk_08; i++) {
        moby->rotation.y = angle_add(moby->rotation.y, pvars->unk_0C * DEG_TO_RAD(1.0f));
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        end = *(vu0_v4 *)&moby->matrix[0];
        vec_set_length(&end, &end, 10.0f);
        vec_add_ab(&end, &end, &moby->position);
        if (coll_line(&moby->position, &end, 2, moby, 0) != 0)
            end = *(vu0_v4 *)&coll_hit_point_thran;
        pvars->e[i].pos = end;
    }
    *(vu0_v4 *)&moby->rotation = old_angles;
    mat3_from_euler_vu0(moby->matrix, &moby->rotation);
}
/* localdecomp:end func_L19_003CFB20 */
