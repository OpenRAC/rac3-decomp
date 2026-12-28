#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/hover_vehicle_gunner_anim_update.h"
#include "structs/camera_types.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_vehicles_records.h"
#include "structs/pad.h"
#include "structs/aquatos_records.h"
#include "structs/shared_enemies_records.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/particle.h"
#include "structs/enemy.h"

typedef void (*fn_3C5D58)(u8 *);


typedef struct {
    f32 m[16];
} HoverPodJoint;
typedef struct {
    u8 pad0[0x1F0];
    HoverPodJoint j[19];
    f32 a[4];
    f32 c[4];
} HoverPodVars;

typedef struct {
    u8 unk_00[0x10];
    u8 unk_10[0x10];
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    u8 unk_2C[0x14];
} HoverSprungPodJoint;
typedef struct {
    u8 pad[0x1E0];
    HoverSprungPodJoint m[4];
    u8 pad2[0x3D0];
    f32 a[4];
    f32 b[4];
} HoverSprungPodVars;


/* localdecomp:start func_L09_003C5E78 */
#include "vu0.h"


extern u8 *moby_array;
extern vu0_v4 hover_vehicle_rider_seat_offset __attribute__((section(".sdata")));
extern void moby_sounds_stop(void *, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, int, int);
extern int rand_int(int, int);
extern f32 moby_anim_frame_number(void *);

/* Drives the gunner who rides the hover vehicle: keeps him seated on the vehicle's joint 14
   frame and picks his animation from what the vehicle is doing (turning, braking, airborne, a
   kill, idle fidgets). */
void hover_vehicle_gunner_anim_update(struct Moby *vehicle) {
    vu0_v4 joints[4];
    f32 matrix[12] __attribute__((aligned(16)));
    vu0_v4 seat_offset;
    struct HoverVehicle2Vars *pvars = vehicle->pvar;
    struct Moby *gunner;
    s32 busy;

    if (pvars->moby_index == -1) return;
    gunner = moby_array + (pvars->moby_index << 8);
    if (pvars->health <= 0.0f && vehicle->class_byte != 9) {
        gunner->collision = 0;
        gunner->mode_flags = (gunner->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(gunner, 1);
    }
    moby_joint_matrix(vehicle, 14, joints);
    front_mat3_from_quat(pvars->unk_570, matrix);
    matrix_multiply(gunner->matrix, vehicle->matrix, matrix);
    vec_rotate_by_matrix(&seat_offset, &hover_vehicle_rider_seat_offset, gunner->matrix);
    vec_add_ab(&gunner->position, &joints[3], &seat_offset);
    busy = (gunner->state == 7 || gunner->state == 8);
    if (gunner->state != 6 && gunner->state_time > 17 && pvars->unk_78E >= 2) {
        if (pvars->unk_78E >= 4) {
            moby_anim_blend(gunner, 8, 0, 2);
            moby_set_state(gunner, 8, -1);
        } else {
            moby_anim_blend(gunner, 7, 0, 2);
            moby_set_state(gunner, 7, -1);
        }
        pvars->unk_78E = 0;
        busy = 1;
    }
    if (!busy && pvars->unk_7AE && gunner->state != 6) {
        moby_anim_blend(gunner, 6, 0, 2);
        moby_set_state(gunner, 6, -1);
    }
    if (!busy && pvars->unk_7AF && ((struct HoverVehicleGunnerAnimRecord *)*(u8 **)&pvars->unk_570[352])->unk_138 > 0.0400000028f &&
        (*(unsigned long *)&pvars->unk_790[24] & 0xF00000000000000UL)) {
        moby_anim_blend(gunner, 3, 0, 2);
        busy = 1;
        moby_set_state(gunner, 3, -1);
    }
    if (!busy && ((struct HoverVehicleGunnerAnimRecord *)*(u8 **)&pvars->unk_570[352])->unk_D8 > 0.0244346112f) {
        moby_anim_blend(gunner, 4, 0, 5);
        busy = 1;
        moby_set_state(gunner, 4, -1);
    }
    if (!busy && ((struct HoverVehicleGunnerAnimRecord *)*(u8 **)&pvars->unk_570[352])->unk_D8 < -0.0244346112f) {
        moby_anim_blend(gunner, 5, 0, 5);
        busy = 1;
        moby_set_state(gunner, 5, -1);
    }
    if (!busy && gunner->state != 9 && ((struct HoverVehicleGunnerAnimRecord *)*(u8 **)&pvars->unk_570[352])->unk_12A >= 13) {
        moby_anim_blend(gunner, 9, 0, 2);
        moby_set_state(gunner, 9, -1);
    }
    pvars->unk_7AE = 0;
    switch (gunner->state) {
    case 1:
        if (gunner->state_time > (pvars->unk_7AC * 5 + 2) / 6) {
            moby_anim_blend(gunner, 2, 0, 8);
            pvars->unk_7AC = rand_int(170, 300);
            moby_set_state(gunner, 2, -1);
        }
        break;
    case 2:
        if (gunner->state_time > (pvars->unk_7AC * 5 + 2) / 6) {
            moby_anim_blend(gunner, 1, 0, 8);
            pvars->unk_7AC = rand_int(150, 300);
            moby_set_state(gunner, 1, -1);
        }
        break;
    case 6:
        gunner->anim_speed = 1.5f;
        if (gunner->anim_flags & 2) {
            gunner->anim_speed = 1.0f;
            moby_anim_blend(gunner, 1, 0, 8);
            moby_set_state(gunner, 1, -1);
        }
        break;
    case 9:
        if (((struct HoverVehicleGunnerAnimRecord *)*(u8 **)&pvars->unk_570[352])->unk_128) {
            if (moby_anim_frame_number(gunner) >= 4.0f) gunner->anim_speed = 0.0f;
            else gunner->anim_speed = 0.15f;
        } else {
            gunner->anim_speed = 1.0f;
        }
    case 7:
    case 8:
        if (gunner->anim_flags & 2) {
            moby_anim_blend(gunner, 1, 0, 8);
            moby_set_state(gunner, 1, -1);
        }
        break;
    case 3:
    case 4:
    case 5:
        if (gunner->state_time > 25) {
            moby_anim_blend(gunner, 1, 0, 8);
            moby_set_state(gunner, 1, -1);
        }
        break;
    }
    ++gunner->state_time;
}
/* localdecomp:end func_L09_003C5E78 */

/* localdecomp:start func_L09_003C6388 */
/* Compiles at level 09, same stack (0xA0); diffs are scheduling. */
extern s32 frame_counter;
extern s32 level_current;
extern f32 annihilation_alt_damage_scale;
extern u8 annihilation_alt_scale_flag[];
extern f32 challenge_damage_scale_by_level[];
extern vu0_v4 hero_pickup_point;
extern void moby_point_position(void *, s32, void *);
extern u8 *target_search(void *, f32, f32, f32, f32, s32, s32);
extern f32 dist2_xy(void *, void *);
extern void timer_tick_short(void *);
extern f32 *moby_damage_record(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length(void *);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 fast_cos(f32);
extern s32 rand_int(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 challenge_mode_active(void);
extern void moby_play_sound(s32, s32, void *);
extern u8 *vehicle_bullet_spawn(void *, void *, void *, s32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void quat_from_axis_rotation(void *, s32, f32);


typedef struct {
    /* 0x0000 */ u8 pad_00[0x24E4];
    /* 0x24E4 */ s32 unk_24E4;
} HoverVehicleGunnerAnimUpdateHeroPickupPoint;


/*
 * Runs the hover vehicle's automatic turret: every 37 frames it picks a target, turns the turret
 * joint toward it and fires alternately from its two muzzle points; with no target the turret
 * wanders at random. Functional: high.
 */
void hover_vehicle_auto_turret_update(struct Moby *vehicle) {
    vu0_v4 temp, direction, muzzle, target;
    vu0_v4 *muzzle_ptr;
    struct HoverVehicleAutoTurretVars *pvars = vehicle->pvar;
    u8 *near_target, *far_target;
    struct DamageRecord *record;
    f32 *fire_record;
    f32 aim_yaw, turn_gain, turn_damping, turn_cap, damage, wander, near_dist, far_dist;

    if (pvars->unk_758 == -1) {
        return;
    }
    if (frame_counter % 37 == 0) {
        temp = hero_pickup_point;
        moby_point_position(vehicle, pvars->unk_762 ? 18 : 17, &muzzle);
        muzzle_ptr = &muzzle;
        hero_pickup_point = muzzle;
        if (((HoverVehicleGunnerAnimUpdateHeroPickupPoint *)(&hero_pickup_point))->unk_24E4 == 49) {
            near_target = target_search(&target, 18.0f, vehicle->rotation.z, 2.3561945f, 0.5f, 5, 1);
            far_target = target_search(&target, 30.0f, pvars->unk_724, 2.3561945f, 0.5f, 5, 1);
            if (near_target == 0) {
                pvars->unk_75C = far_target;
            } else if (far_target == 0) {
                pvars->unk_75C = near_target;
            } else {
                /* FAKEMATCH: do { } while (0) group; the group's loop notes make flow count these two reads of po at loop depth 2
                   (8 refs), so global alloc gives po $s3 before m, as retail; rac2 precedent for the
                   same effect: src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs
                   count deeper) */
                do {
                    far_dist = dist2_xy(muzzle_ptr, far_target + 0x10);
                    near_dist = dist2_xy(muzzle_ptr, near_target + 0x10);
                } while (0);
                if (near_dist < far_dist) {
                    pvars->unk_75C = near_target;
                } else {
                    pvars->unk_75C = far_target;
                }
            }
        } else {
            pvars->unk_75C = target_search(&target, 30.0f, pvars->unk_724, 2.3561945f, 0.5f, 5, 1);
        }
        hero_pickup_point = temp;
    }
    timer_tick_short(&pvars->timer);
    if (pvars->unk_75C != 0) {
        u8 *o = pvars->unk_75C;
        vec_sub_ab(&temp, o + 0x10, &vehicle->position);
        record = moby_damage_record(pvars->unk_75C);
        if (record != 0) {
            temp.z += record->aim_height;
        }
        aim_yaw = fast_atan2(temp.x, temp.y);
        if (vec_length(&temp) > 30.0f) {
            pvars->unk_75C = 0;
        }
        turn_gain = 2000.0f;
        turn_damping = 3000.0f;
        turn_cap = 300.0f;
        pvars->unk_764 = aim_yaw;
        if (pvars->timer <= 0 && pvars->unk_75C != 0) {
            {
                /* FAKEMATCH: register pins and an empty asm barrier; plain C ties a0/a2 in sched1 and moves a0 first (retail a2 first, a0 in the jal slot) */
                register void *r6 __asm__("$6") = muzzle_ptr = &muzzle;
                register s32 r5 __asm__("$5") = pvars->unk_762 ? 18 : 17;
                __asm__ volatile("" : "+r"(r6), "+r"(r5));
                moby_point_position(vehicle, r5, r6);
            }
            fire_record = moby_damage_record(pvars->unk_75C);
            target = ((HoverVehicleAutoTurretVarsUnk75C *)pvars->unk_75C)->target;
            if (fire_record != 0) {
                target.z += fire_record[4];
            }
            vec_sub_ab(&direction, &target, muzzle_ptr);
            vec_set_length(&direction, &direction, 0.6f);
            damage = 10.0f;
            if (challenge_mode_active() != 0) {
                damage = (level_current == 7 && annihilation_alt_scale_flag[0] != 0 ? annihilation_alt_damage_scale : challenge_damage_scale_by_level[level_current]) * damage;
            }
            moby_play_sound(3, 0, vehicle);
            vehicle_bullet_spawn(vehicle, muzzle_ptr, &direction, 0x10000, damage);
            pvars->timer = 8;
            pvars->unk_7AE = 1;
            (u16)pvars->unk_762 ^= 1;
        }
    } else {
        turn_gain = 200.0f;
        turn_damping = 5000.0f;
        turn_cap = 60.0f;
        pvars->unk_760 = pvars->unk_760 - 1;
        if (pvars->unk_760 <= 0) {
            wander = rand_range(-1.5707964f, 1.5707964f);
            if (wander > -0.5f && wander <= 0.0f) {
                wander = -0.5f;
            } else if (wander < 0.5f && wander > 0.0f) {
                wander = 0.5f;
            }
            pvars->unk_764 = angle_add(pvars->unk_764, wander);
            pvars->unk_760 = (rand_int(30, 300) * 5 + 2) / 6;
        }
        pvars->unk_770 = angle_add(pvars->unk_770, 0.06981318f);
        wander = fast_cos(pvars->unk_770) * 0.019f;
        pvars->unk_764 += wander;
    }
    angle_spring(&pvars->unk_724, pvars->unk_764, &pvars->unk_768[4],
                      (turn_gain * 0.017453292f) * 0.00040000002f,
                      (turn_damping * 0.017453292f) * 0.00040000002f,
                      (turn_cap * 0.017453292f) * 0.020000001f, 0);
    aim_yaw = angle_sub(pvars->unk_724, vehicle->rotation.z);
    quat_from_axis_rotation(&pvars->unk_00[1392], 2, aim_yaw);
}
/* localdecomp:end func_L09_003C6388 */

/* localdecomp:start func_L09_003C6890 */
extern struct CameraTransform camera_transform_tyhrranosis;
extern void rumble_start_id(s32, s32);

/* Starts rumble pattern 18 and sets up a 20-frame shake in the camera data; used when the hover
   vehicle takes a hit. */
void hover_vehicle_hit_shake(void *vehicle) {
    ((s32 (*)(s32, s32))rumble_start_id)(0x12, 0);
    camera_transform_tyhrranosis.shake = 0.3f;
    camera_transform_tyhrranosis.unk_30 = 0.1f;
    camera_transform_tyhrranosis.unk_40 = 0.01f;
    camera_transform_tyhrranosis.timer = 0x14;
    camera_transform_tyhrranosis.unk_38 = 0x14;
    camera_transform_tyhrranosis.unk_48 = 0x14;
    camera_transform_tyhrranosis.timer_2C = 0;
}
/* localdecomp:end func_L09_003C6890 */

/* localdecomp:start func_L09_003C6900 */
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} V_003C6900;
extern struct Hero hero;
extern struct CollResult coll_result_003C6900;
extern V_003C6900 coll_hit_point_tyhrranosis[];
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern f32 coll_sphere_cast(void *, void *, f32, s32, void *);
extern s32 hero_probe_capsule(void *, f32, f32, s32, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Finds a spot to put the hero when he leaves the vehicle: tries up to 12 directions, 3.5 units
   out, sweeping the hero's collision sphere and checking for ground, and writes the best
   position to a1. Same routine as the multiplayer `vehicle_find_exit_position`. */
void hover_vehicle_find_exit_position(void *vehicle, void *exit_pos) {
    struct Moby *moby = vehicle;
    V_003C6900 *result = exit_pos;
    V_003C6900 from;
    V_003C6900 to;
    V_003C6900 offset;
    V_003C6900 best;
    V_003C6900 center;
    s32 tries;
    s32 searching;
    s32 blocked;
    f32 ratchet_radius;
    f32 hero_height;
    f32 angle;
    f32 frac;
    vu0_q q1, q2;
    struct Hero *ratchet;

    ratchet = &hero;
    searching = 1;
    tries = 0;
    angle = 1.5707964f;
    center.q = *(vu0_q *)&moby->position;
    center.f[2] += 1.5f;
    ratchet_radius = ratchet->radius;
    hero_height = ratchet->capsule_top - ratchet->capsule_bottom;
    best.q = center.q;
    do {
        from.q = center.q;
        blocked = 0;
        frac = angle_add(angle, moby->rotation.z);
        offset.f[0] = fast_cos(frac) * 3.5f;
        offset.f[1] = fast_sin(frac) * 3.5f;
        offset.f[2] = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&offset));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&from));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&to) : "j"(q1));
        frac = coll_sphere_cast(&from, &to, ratchet_radius, 0x84, moby);
        if (frac > 0.9f) {
            vec_scale(&offset, &offset, frac);
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&from));
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&offset));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&to) : "j"(q2));
            from.q = to.q;
            from.f[2] -= 2.5f;
            if (coll_line(&to, &from, 4, 0, 0)) {
                frac = coll_sphere_cast(&to, &from, ratchet_radius, 0x84, 0);
                if (frac > 0.0f) {
                    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&to));
                    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&from));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&offset) : "j"(q2));
                    vec_scale(&offset, &offset, frac);
                    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&to));
                    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&offset));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&from) : "j"(q1));
                    if (frac >= 1.0f) {
                        best.q = from.q;
                    } else {
                        if (hero_height < 0.05f) hero_height = 0.05f;
                        if (hero_probe_capsule(&from, ratchet_radius, hero_height, 4, 0)) {
                            struct Moby *o = coll_result_003C6900.moby;
                            V_003C6900 *n;
                            if (o == 0 || o->oclass == 0x1981) blocked = 1;
                            n = &coll_hit_point_tyhrranosis[1];
                            best.q = n->q;
                            to.q = n->q;
                            from.q = n->q;
                            from.f[2] -= ratchet_radius + 0.05f;
                            if (!coll_line(&to, &from, 4, 0, 0)) goto next;
                            if (blocked) searching = 0;
                            result->q = best.q = coll_hit_point_tyhrranosis[0].q;
                        } else {
                            result->q = best.q = from.q;
                        }
                    }
                }
            }
        }
    next:
        if (++tries >= 12) {
            result->q = best.q;
            searching = 0;
        }
        angle = angle_sub(angle, DEG_TO_RAD(30.0f));
    } while (searching);
}
/* localdecomp:end func_L09_003C6900 */

/* localdecomp:start func_L09_003C6C38 */
#include "vu0.h"
extern void hover_vehicle_find_exit_position(void *,void *);
extern void hero_teleport(void *,void *,int,int);
extern void moby_set_state(void *,int,int);

extern struct Hero hero_short[];

extern struct MessageSlot0Owner message_slot0_owner[];
/* Takes the hero out of the hover vehicle: teleports him to a clear spot facing the vehicle's
   way, clears the ridden vehicle and camera request, and gives his moby its collision back. */
void hover_vehicle_dismount_hero(struct Moby *vehicle) {
    vu0_v4 exit_pos,exit_angles;
    struct HoverVehicleVars *pvars=vehicle->pvar;
    struct HoverVehicleMotion2 *motion;
    struct Moby *ratchet_moby;
    exit_angles=vehicle->rotation;
    exit_angles.x=0.0f;exit_angles.y=0.0f;
    hover_vehicle_find_exit_position(vehicle,&exit_pos);
    if(hero_short[0].state==49)hero_teleport(&exit_pos,&exit_angles,0,1);
    else hero_teleport(&exit_pos,&exit_angles,hero_short[0].state,1);
    hero_short[0].camera_request=0;
    hero_short[0].vehicle_moby=0;
    hero_short[0].unk_19E4=-1;
    message_slot0_owner[0].unk_00=5;
    message_slot0_owner[0].unk_08=10;
    motion=pvars->motion;
    if(motion->length<=0.080000006f && motion->unk_128==0) {
        qzero((u8 *)motion+0xC0);*(int *)&((struct HoverVehicleMotion2 *)pvars->motion)->length=0;
    }
    ratchet_moby=(struct Moby *)hero_short[0].body_moby;
    ratchet_moby->collision=((struct MobyClass *)ratchet_moby->pclass)->collision;
    moby_set_state(vehicle,3,-1);
}
/* localdecomp:end func_L09_003C6C38 */

/* localdecomp:start func_L09_003C6D50 */
#include "vu0.h"
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, f32, f32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern void moby_point_position(void *, int, void *);
extern f32 vec_distance(void *, void *);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void dir_from_angles(void *, float, float, float);
extern struct Pad *hero_pad;
__asm__(".extern D_L09_001DA9F0, 4");
extern s32 hover_vehicle_fire_cooldown;
__asm__(".extern D_L09_001DE97C, 4");
extern f32 hover_vehicle_shot_damage;
__asm__(".extern D_L09_001DE980, 4");
extern s32 hover_vehicle_fire_rumble;
__asm__(".extern D_L09_001DE8C0, 4");


/* Player-fired gun of the hover vehicle: aim-assists from the muzzle, marks the chosen target on
   screen, and on the fire button spawns a bullet from alternate muzzle points. */
void hover_vehicle_driver_fire(struct Moby *vehicle) {
    vu0_v4 muzzle;
    vu0_v4 dir;
    vu0_v4 aim;
    vu0_v4 mark_pos;
    vu0_v4 at;
    struct HoverVehicleVars *pvars;
    struct HoverVehicleMotion2 *motion;
    u8 *target;
    struct DamageRecord *record;
    f32 range_ratio;
    f32 target_height;
    f32 damage;

    pvars = vehicle->pvar;
    motion = pvars->motion;
    aim = vehicle->matrix[0];
    vehicle->collision = 0;
    vec_scale(&muzzle, &vehicle->matrix[2], 0.5f);
    vec_add_ab(&muzzle, &muzzle, &vehicle->position);
    target = gun_aim_target(&muzzle, &aim, 0.12217305f, 0.08726646f, 40.0f, 0.17453292f, 0.2617994f, &at,
                          0, 0, 0, 1, 0, 1, -1, 0);
    vehicle->collision = vehicle->pclass->collision;
    moby_point_position(vehicle, pvars->unk_762 ? 0x12 : 0x11, &muzzle);
    if (target != 0) {
        range_ratio = vec_distance(&camera_transform_tyhrranosis, target + 0x10) / 150.0f;
        record = moby_damage_record(target);
        target_height = record ? record->aim_height : 0.1f;
        vec_scale(&mark_pos, target + 0xE0, target_height);
        vec_add_ba(&mark_pos, target + 0x10, &mark_pos);
        reticle_marker_add(0, vehicle, 0xFF0FFF0F, &mark_pos, 0x26, -1, 4, fabs_asm(0.9f - range_ratio * 0.65f), 0.0f, 90.0f,
                          0.5f, 0.5f, 40.0f, 40.0f);
        vec_sub_ab(&dir, &mark_pos, &muzzle);
        vec_set_length(&dir, &dir, motion->length + 1.8000001f);
    } else {
        dir_from_angles(&dir, motion->length + 1.8000001f, vehicle->rotation.z, vehicle->rotation.y + 0.03f);
    }
    if ((hero_pad->held & 0x28) && pvars->timer_716 <= 0) {
        pvars->unk_762 ^= 1;
        pvars->timer_716 = (hover_vehicle_fire_cooldown * 5 + 2) / 6;
        damage = 12.0f;
        if (level_current != 0x12) {
            damage = hover_vehicle_shot_damage;
        }
        if (challenge_mode_active()) {
            if (level_current == 7 && annihilation_alt_scale_flag[0] != 0) {
                damage *= annihilation_alt_damage_scale;
            } else {
                damage *= challenge_damage_scale_by_level[level_current];
            }
        }
        vehicle_bullet_spawn(vehicle, &muzzle, &dir, 0x10001, damage);
        moby_play_sound(3, 0, vehicle);
        rumble_start_id(hover_vehicle_fire_rumble, 0);
    }
    timer_tick_short(&pvars->timer_716);
}
/* localdecomp:end func_L09_003C6D50 */

/* localdecomp:start func_L09_003C70C0 */
extern CameraEyeView D_L09_001E29C0;
extern float fast_atan2(float, float);
extern float rand_range_signed(float, float);
extern float rand_range(float, float);
extern float angle_add(float, float);
extern struct Particle *particle_spawn_smoke(float, float, float, float,
                                    void *, int, void *, int, int);

/* Spawns one dark smoke particle near one of the moby's class points, drifting roughly toward
   the camera's side; radius scales the spread, speed and size. A nonzero third argument gives a
   slower, flatter puff. */
void hover_vehicle_smoke_puff(struct Moby *moby, int point_index, int slow, float radius) {
    float point_pos[4], spawn_pos[4], velocity[4];
    float camera_yaw, speed, tilt, yaw;
    struct Particle *particle;
    SmokeData *particle_data;
    int one = 1;
    int r;
    moby_point_position(moby, point_index, point_pos);
    camera_yaw = fast_atan2(D_L09_001E29C0.position.x - moby->position.x,
                            D_L09_001E29C0.position.y - moby->position.y);
    spawn_pos[0] = point_pos[0] + rand_range_signed(0, radius);
    spawn_pos[1] = point_pos[1] + rand_range_signed(0, radius);
    spawn_pos[2] = point_pos[2] + rand_range_signed(0, radius);
    if (slow != 0) {
        speed = rand_range(radius * 0.020000001f, radius * 2 * 0.020000001f);
        tilt = rand_range_signed(0, 1.3962634f);
    } else {
        speed = rand_range(radius * 2 * 0.020000001f, radius * 4.0f * 0.020000001f);
        tilt = rand_range_signed(0.69813168f, 0.87266463f);
    }
    yaw = angle_add(camera_yaw, rand_range_signed(0, 1.5707964f));
    dir_from_angles(velocity, speed, yaw, tilt);
    particle = particle_spawn_smoke(0, 1.0f, 1.01f, radius * 210000.0f,
                             spawn_pos, -one, velocity, 0x101010, 0);
    if (particle != 0) {
        particle->blend = 0x44;
        particle->timer = (rand_int(40, 70) * 5 + 2) / 6;
        particle->draw_range = 0x64;
        particle_data = &particle->data.smoke;
        r = rand_int(1, 10);
        particle_data->state = 3;
        particle_data->alpha = 0x7F;
        particle_data->drift.w = (r * 5 + 2) / 6;
        particle_data->fade_frames = particle->timer;
    }
}
/* localdecomp:end func_L09_003C70C0 */

/* localdecomp:start func_L09_003C7338 */
extern u8 *D_L09_00220184[];

/* Like the smoke puff before it, but orange-tinted, additive and slower, probably a flame; the
   third argument is unused. */
void hover_vehicle_flame_puff(struct Moby *moby, int point_index, int joint, float radius) {
    float point_pos[4], spawn_pos[4], velocity[4];
    float camera_yaw, speed, tilt, yaw;
    struct Particle *particle;
    SmokeData *particle_data;
    int r;

    moby_point_position(moby, point_index, point_pos);
    camera_yaw = fast_atan2(D_L09_001E29C0.position.x - moby->position.x,
                            D_L09_001E29C0.position.y - moby->position.y);
    spawn_pos[0] = point_pos[0] + rand_range_signed(0, radius);
    spawn_pos[1] = point_pos[1] + rand_range_signed(0, radius);
    spawn_pos[2] = point_pos[2] + rand_range_signed(0, radius);
    speed = rand_range(radius * 0.5f * 0.020000001f, radius * 0.020000001f);
    tilt = rand_range_signed(0, 1.3962634f);
    yaw = angle_add(camera_yaw, rand_range_signed(0, 1.5707964f));
    dir_from_angles(velocity, speed, yaw, tilt);
    particle = particle_spawn_smoke(0, 1.0f, 1.01f, radius * 210000.0f,
                             spawn_pos, -1, velocity, 0x306F6FAF, 0);
    if (particle != 0) {
        particle->blend = 0x48;
        particle->timer = (rand_int(40, 70) * 5 + 2) / 6;
        particle->draw_range = 100;
        particle_data = &particle->data.smoke;
        r = rand_int(1, 10);
        particle_data->state = 3;
        particle_data->alpha = 0x7F;
        particle_data->drift.w = (r * 5 + 2) / 6;
        particle_data->fade_frames = particle->timer;
        particle->texture = *D_L09_00220184[0];
    }
}
/* localdecomp:end func_L09_003C7338 */

/* localdecomp:start func_L09_003C7568 */
extern s32 explosion_spawn(void*, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 rand_below(s32 a);
extern void moby_point_position(void *a, int b, void *c);
extern void hover_vehicle_smoke_puff(struct Moby *object, int a1, int joint, float radius);
extern void hover_vehicle_flame_puff(struct Moby *object, int a1, int joint, float radius);

/* While the vehicle is wrecked (state 9), puffs smoke and flame at random from the n listed
   class points and sets off a small explosion at one of them every 30 frames. */
void hover_vehicle_wreck_effects(struct Moby *vehicle, s32 point_count, s32 *points) {
    vu0_v4 blast_pos;
    s32 i;
    if (vehicle->class_byte == 9) {
    for (i = 0; i < point_count; i++) {
        if (rand_below(2) != 0) {
            hover_vehicle_smoke_puff(vehicle, points[i], 0, rand_range(0.3f, 0.7f));
            hover_vehicle_flame_puff(vehicle, points[i], 0, rand_range(0.2f, 0.4f));
        }
    }
    if (frame_counter % 30 == 0) {
        moby_point_position(vehicle, points[rand_below(point_count)], &blast_pos.x);
        explosion_spawn(&blast_pos, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    }
}
/* localdecomp:end func_L09_003C7568 */

/* localdecomp:start func_L09_003C7748 */

extern fn_3C5D58 *class_vtable_get_kind0(s32, s32);
extern void hover_vehicle_dismount_hero(struct Moby *);
extern void moby_remove(struct Moby *);
extern u8 *hero_ridden_vehicle[];

/* If pvars +0x1D0 is set, runs the class 0x19E1 handlers on the vehicle (the second one too when
   a1 is nonzero), first dismounting the hero when a1 is zero and he is riding it; otherwise
   removes the vehicle. */
void hover_vehicle_hand_over(struct Moby *vehicle, s32 respawning) {
    struct HoverVehicleVars *pvars = vehicle->pvar;
    fn_3C5D58 *handlers;
    if (pvars->unk_1D0 != 0) {
        handlers = class_vtable_get_kind0(6625, 108);
        if (respawning == 0 && hero_ridden_vehicle[0] == vehicle) {
            hover_vehicle_dismount_hero(vehicle);
        }
        handlers[0](vehicle);
        if (respawning != 0) {
            handlers[1](vehicle);
        }
    } else {
        moby_remove(vehicle);
    }
}
/* localdecomp:end func_L09_003C7748 */

/* localdecomp:start func_L09_003C77E8 */
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_break_apart(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern u8 zero_vector[8];

/* Blows the hover vehicle up: a large explosion plus thrown debris pieces. */
void hover_vehicle_explode(u8 *vehicle) {
    explosion_spawn(vehicle + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.5f, 10.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    moby_break_apart(vehicle, 0x3FF, zero_vector, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
}
/* localdecomp:end func_L09_003C77E8 */

/* localdecomp:start func_L09_003C7928 */
#include "vu0.h"

extern u8 hover_vehicle_wreck_points[8];
__asm__(".extern D_L09_001DE890, 8");
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void hud_health_show(s32);
extern void hover_vehicle_hit_shake(void *);
extern void hover_vehicle_hand_over(struct Moby *, s32);
extern void hover_vehicle_wreck_effects(struct Moby *, s32, s32 *);
extern void hover_vehicle_explode(u8 *);


/* Handles the hover vehicle's damage and life cycle: takes pending hits off its health, wrecks
   it at zero (state 9), blows it up and ejects the hero after 76 frames (state 10), and after
   168 more frames restores it at its spawn position. */
void hover_vehicle_damage_update(struct Moby *vehicle) {
    struct HoverVehicleVars *pvars = vehicle->pvar;
    struct MobyHit *hit = damage_queue_get(vehicle, 1, 0);
    vu0_q zero;
    hud_health_show(25);
    timer_tick_short(&pvars->damage.hit_delay);
    if (hit != 0) {
        if (pvars->damage.hit_delay <= 0) {
            if (vehicle->class_byte != 9 && vehicle->class_byte != 11 && vehicle->class_byte != 10) {
                pvars->damage.health -= hit->damage;
                hover_vehicle_hit_shake(vehicle);
                pvars->damage.hit_delay = 50;
                if (pvars->damage.health < 0.0f) pvars->damage.health = 0.0f;
                if (pvars->damage.health <= 0.0f) {
                    vehicle->class_byte = 9;
                    vehicle->state_time = 0;
                }
            }
        }
        vehicle->hit = 255;
    }
    if (vehicle->class_byte == 10) {
        if (vehicle->state_time >= 168) {
            s32 gunner_index;
            struct Moby *gunner;
            if (pvars->unk_7D4) hover_vehicle_hand_over(vehicle, 1);
            vehicle->collision = vehicle->pclass->collision;
            vehicle->mode_flags &= 0xFFBE;
            vehicle->class_byte = 0;
            moby_set_state(vehicle, 1, -1);
            *(vu0_q *)&vehicle->position = ((HoverVehicleVarsMotion *)pvars->motion)->unk_E0;
            *(vu0_q *)&vehicle->rotation = ((HoverVehicleVarsMotion *)pvars->motion)->unk_F0;
            pvars->damage.health = (f32)pvars->damage.max_health;
            gunner_index = pvars->gunner_index;
            if (gunner_index != -1) {
                gunner = (struct Moby *)(moby_array + (gunner_index << 8));
                gunner->mode_flags &= 0xFFBE;
                gunner->mode_flags |= gunner->pclass->mode_flags & 0x1000;
                gunner->collision = gunner->pclass->collision;
            }
        }
    } else if (vehicle->class_byte == 9) {
        hover_vehicle_wreck_effects(vehicle, 6, hover_vehicle_wreck_points);
        if (vehicle->state_time >= 76) {
            struct HoverVehicleDamageRatchet *ratchet;
            vehicle->class_byte = 10;
            moby_set_state(vehicle, 4, -1);
            vehicle->collision = 0;
            vehicle->mode_flags |= 0x41;
            ratchet = hero_short;
            if (ratchet->vehicle_moby == vehicle) {
                qzero(&zero);
                hover_vehicle_dismount_hero(vehicle);
                ratchet->health = 0;
                pvars->unk_7D4 = 1;
                rumble_start_id(0x1C, 0);
            } else {
                pvars->unk_7D4 = 0;
            }
            hover_vehicle_explode((u8 *)vehicle);
        }
    }
}
/* localdecomp:end func_L09_003C7928 */

/* localdecomp:start func_L09_003C7B78 */
#include "vu0.h"


__asm__(".extern D_L09_001DE8B0, 4");
extern f32 hover_vehicle_max_health;
__asm__(".extern D_L09_001DE8B4, 4");
extern f32 hover_vehicle_max_health_level18;
__asm__(".extern D_L09_001DA9F8, 4");
extern f32 annihilation_alt_health_scale;
extern f32 challenge_health_scale_by_level[];
extern f32 hover_vehicle_probe_lengths[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001E22B8, 16");
extern const f32 hover_vehicle_probe_rest_heights_003C7B78[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9C8_003C7B78, 16");
extern const f32 hover_vehicle_probe_droops_003C7B78[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9B8_003C7B78, 16");
extern void hover_vehicle_front_pod_pose(HoverPodVars *, s32);
extern void hover_vehicle_sprung_pod_pose(HoverSprungPodVars *, s32);
extern void matrix_from_angles_xyz(void *, void *);


typedef struct {
    u8 pad0[0xC0];
    vu0_v4 unk_C0;
    u8 padD0[0x130 - 0xD0];
    f32 health;
    f32 health2;
    f32 unk_138;
} HoverVehicleResetMotion;

typedef struct {
    u8 pad0[0x2B0];
    u8 unk_2B0[0x100];
    u8 unk_3B0[0x10];
    u8 pad3C0[0x260];
    vu0_v4 unk_620;
    vu0_v4 unk_630;
    vu0_v4 unk_640;
    vu0_v4 unk_650;
    u8 pad660[0x40];
    vu0_v4 unk_6A0;
    s32 unk_6B0[4];
    f32 unk_6C0[4];
    HoverVehicleResetMotion * unk_6D0;
    s32 unk_6D4;
    f32 unk_6D8;
    s32 unk_6DC;
    s32 unk_6E0;
    u8 pad6E4[0x4];
    s32 unk_6E8;
    u8 pad6EC[0x4];
    f32 unk_6F0;
    f32 unk_6F4;
    s32 unk_6F8;
    u8 pad6FC[0x4];
    f32 unk_700;
    s32 unk_704;
    s32 unk_708;
    s32 unk_70C;
    u16 unk_710;
    u8 pad712[0x1];
    u8 unk_713;
    u8 unk_714;
    u8 pad715[0x3];
    s16 unk_718;
    s16 unk_71A;
    s16 unk_71C;
    s16 unk_71E;
    u8 * unk_720;
    f32 unk_724;
    s32 unk_728;
    s32 unk_72C;
    s32 unk_730;
    u8 pad734[0x18];
    f32 unk_74C;
    f32 unk_750;
    u8 pad754[0x50];
    s32 unk_7A4;
    s32 unk_7A8;
} HoverVehicleResetVars;

/* Resets the hover vehicle's motion state to a standstill: health from the level's setting
   (scaled in challenge mode), velocities, timers and suspension, and poses its joints. */
void hover_vehicle_reset(struct Moby *moby) {
    struct Moby *vehicle = moby;
    vu0_v4 angles;
    struct HoverVehicleResetVars *pvars = vehicle->pvar;
    HoverVehicleResetMotion *motion = pvars->motion;
    struct HoverVehicleResetHandling *handling;
    f32 health;
    s32 i;
    s32 *probe_flags;
    f32 *applied_depth;

    qzero(&motion->unk_C0);
    motion->unk_138 = 0.0f;
    if (level_current == 0x12) health = hover_vehicle_max_health_level18;
    else if (level_current == 0x14) health = 200.0f;
    else health = hover_vehicle_max_health;
    motion->health = health;
    motion->health2 = health;
    if (challenge_mode_active()) {
        motion->health = motion->health *
            ((level_current == 7 && annihilation_alt_scale_flag[0]) ? annihilation_alt_health_scale : challenge_health_scale_by_level[level_current]);
        motion->health2 = motion->health2 *
            ((level_current == 7 && annihilation_alt_scale_flag[0]) ? annihilation_alt_health_scale : challenge_health_scale_by_level[level_current]);
    }
    handling = pvars->handling;
    pvars->unk_700 = handling->unk_80;
    pvars->unk_6F8 = 0;
    qzero(&pvars->unk_620);
    qzero(&pvars->unk_6A0);
    pvars->unk_704 = 0;
    qzero(&pvars->unk_630);
    pvars->unk_708 = 0;
    qzero(&pvars->unk_640);
    pvars->unk_718 = 0;
    qzero(&pvars->unk_650);
    pvars->unk_71A = 0;
    pvars->unk_6DC = 0;
    pvars->unk_6D4 = 0;
    pvars->unk_6D8 = handling->unk_70;
    pvars->unk_710 &= 4;
    pvars->unk_714 = 0;
    pvars->unk_713 = 0;
    pvars->unk_7A4 = 0;
    pvars->unk_7A8 = 0;
    pvars->unk_6F0 = 0.0f;
    pvars->unk_6F4 = 0.0f;
    pvars->unk_74C = 0.0f;
    pvars->unk_750 = 0.0f;
    pvars->unk_70C = 0;
    pvars->unk_71C = 0;
    pvars->unk_71E = 0;
    pvars->unk_724 = vehicle->rotation.z;
    pvars->unk_728 = 0;
    pvars->unk_730 = 0;
    pvars->unk_72C = -1;
    pvars->unk_6E8 = 0;
    pvars->unk_6E0 = 0;
    probe_flags = pvars->unk_6B0;
    applied_depth = &pvars->unk_6B0[16];
    for (i = 0; i < 4; i++) {
        probe_flags[i] = 0;
        applied_depth[i] = -1.0f;
        hover_vehicle_probe_lengths[i] = hover_vehicle_probe_rest_heights_003C7B78[i] + fabs_asm(hover_vehicle_probe_droops_003C7B78[i]);
    }
    hover_vehicle_front_pod_pose((HoverPodVars *)pvars, 0);
    hover_vehicle_front_pod_pose((HoverPodVars *)pvars, 1);
    hover_vehicle_sprung_pod_pose((HoverSprungPodVars *)pvars, 2);
    hover_vehicle_sprung_pod_pose((HoverSprungPodVars *)pvars, 3);
    qzero(&angles);
    angles.x = pvars->unk_6F0;
    angles.y = pvars->unk_74C;
    matrix_from_angles_xyz(&pvars->unk_00[688], &angles);
    qzero(&angles);
    angles.x = pvars->unk_6F0;
    angles.y = -pvars->unk_74C;
    matrix_from_angles_xyz(&pvars->unk_00[944], &angles);
}
/* localdecomp:end func_L09_003C7B78 */

/* localdecomp:start func_L09_003C7DF8 */
#include "vu0.h"

__asm__(".extern D_L09_001DE994, 4");
__asm__(".extern D_L09_001DE998, 4");
extern f32 hover_vehicle_splash_size;
extern f32 hover_vehicle_droplet_size;

extern struct ParticleTextureLists particle_texture_lists_tyhrranosis;
extern s32 sphere_in_view(void *, s32, f32);
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern struct Particle *particle_spawn_ripple(void *, void *, s32, f32, f32);
extern f32 rand_angle(void);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);

/* If the vehicle is near the view, spawns n1 rings, n2 ripples and n3 flying droplets around the
   point offset by a1, probably a splash while it sinks. */
void hover_vehicle_splash_spawn(struct Moby *vehicle, f32 *offset, s32 ripple_count, s32 droplet_count, s32 ring_count) {
    vu0_v4 bounds;
    vu0_v4 v;
    vu0_v4 vel;
    vu0_v4 pos;
    f32 size, ang, spd;
    s32 i, j;
    struct Particle *particle;
    vu0_v4 *pv;

    bounds = vehicle->position;
    bounds.w = 5.0f;
    if (sphere_in_view(&bounds, 0, 32.0f) > 0) {
        for (i = 0; i < ring_count; i++) {
            vec_add_ab(&v, offset, &vehicle->position);
            fx_ring_spawn_level(&v, 3, rand_range(hover_vehicle_splash_size * 0.75f, hover_vehicle_splash_size * 1.25f), 1.025f);
        }
        for (i = 0; i < ripple_count; i++) {
            pv = &v;
            v.x = vehicle->position.x + offset[0] + rand_range(-0.3f, 0.3f);
            v.y = vehicle->position.y + offset[1] + rand_range(-0.3f, 0.3f);
            v.z = vehicle->position.z + offset[2];
            size = rand_range(0.3f, 0.6f);
            particle_spawn_ripple(pv, offset + 2, -1, size * hover_vehicle_splash_size * 0.5f, 5250.0f);
        }
        for (j = 0; j < droplet_count; j++) {
            ang = rand_angle();
            spd = rand_range(0.040000003f, 0.120000005f);
            vel.x = fast_cos(ang) * spd;
            vel.y = fast_sin(ang) * spd;
            vel.z = rand_range(0.10000001f, 0.16000001f);
            pos.x = vehicle->position.x + offset[0] + vel.x * 8.0f;
            pos.y = vehicle->position.y + offset[1] + vel.x * 8.0f;
            pos.z = vehicle->position.z + offset[2] - rand_range(0.0f, 0.2f);
            particle = particle_spawn_spinning_sprite(&pos, &vel, (rand_int(60, 120) * 5 + 2) / 6, 2, 0x80808080, 0x808080, 0,
                                  hover_vehicle_droplet_size * 210000.0f,
                                  rand_range(hover_vehicle_droplet_size * 0.5f, hover_vehicle_droplet_size) * 210000.0f, 10.0f);
            if (particle != 0) {
                particle->blend = 0x44;
                particle->texture = *particle_texture_lists_tyhrranosis.unk_8C;
            }
        }
    }
}
/* localdecomp:end func_L09_003C7DF8 */

/* localdecomp:start func_L09_003C8158 */
extern s32 collision_hit_material(void);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern void hero_death_done(void);
extern void hover_vehicle_reset(struct Moby *);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern vu0_v4 world_up_axis_tyhrranosis __attribute__((section(".sdata")));
__asm__(".extern D_L09_001D9B60, 16");
__asm__(".extern D_L09_001E22B8, 16");
extern vu0_v4 hover_vehicle_probe_offsets[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE8D0, 4");
extern u8 coll_result[];
extern f32 hover_vehicle_probe_rest_heights[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9C8, 16");
extern f32 hover_vehicle_probe_droops[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9B8, 16");

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 *unk_18;
} HoverVehicleGunnerAnimUpdateColl;


typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 *unk_18;
} HoverVehicleGunnerAnimUpdateCollView;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} HoverVehicleGunnerAnimUpdateUnk71C;


/* the vehicle's four probe offsets */
static __inline__ vu0_v4 *probe_003C8158(s32 i) {
    return &hover_vehicle_probe_offsets[i];
}

/* the last collision query's result */
static __inline__ u8 *coll_003C8158(void) {
    return coll_result;
}

/* the probes' ground depths in the vehicle's state */
static __inline__ f32 *depth_003C8158(struct HoverVehicleSuspensionRecord *h) {
    return (f32 *)h->unk_6B0;
}

/* Hover suspension: casts four probes down from the vehicle's corners and pushes it up and tilts
   it by how compressed each is. Landing on certain surface types sends the vehicle back to its
   spawn point, ejecting the hero. */
void hover_vehicle_suspension_update(struct HoverVehicleSuspensionRecord *pvars) {
    vu0_v4 start, end, force, sample, gravity, local;
    s32 i;
    s32 offset;
    s32 was;
    struct HoverVehicleSuspensionMotion *motion;
    struct Moby *vehicle;
    f32 total_length;

    total_length = 0.0f;
    motion = pvars->motion;
    was = pvars->was;
    vehicle = (struct Moby *)motion->vehicle;
    vec_scale(&gravity, &world_up_axis_tyhrranosis, -0.002f);
    qzero(&force);
    if (pvars->unk_7A8) {
        vehicle->position.z += pvars->unk_7A4;
        pvars->unk_7A8 = 0;
    }
    pvars->was = 0;
    motion->unk_128 = 1;
    for (i = 0, offset = 0; i < 4; offset += 4, i++) {
        s32 material, type;
        f32 distance, depth, fraction, strength;
        struct Moby *obj;
        u8 *coll;
        sample = *probe_003C8158(i);
        vec_rotate_by_matrix(&start, &sample, vehicle->matrix);
        vec_add_ab(&start, &start, &vehicle->position);
        end = start;
        start.z += 1.5f;
        end.z -= hover_vehicle_probe_lengths[i];
        if (coll_line(&start, &end, 0xC24, vehicle, 0)) {
            material = collision_hit_material();
            type = -1;
            coll = coll_003C8158();
            obj = ((HoverVehicleGunnerAnimUpdateColl *)coll)->unk_18;
            if (obj) {
                type = obj->oclass;
            }
            if (type >= 0) {
                if (type == 0x1ADE) {
                    goto missed;
                }
                if (type == 0x1BAE) {
                    damage_queue_add(obj, vehicle, 1, coll + 0x20, motion->push,
                                      motion->unk_138 / ((HoverVehicleGunnerAnimUpdateUnk71C *)(*(u8 **)&pvars->unk_71C[4]))->unk_0C * 40.0f + 60.0f);
                }
            }
            if (!((HoverVehicleGunnerAnimUpdateCollView *)coll_003C8158())->unk_18 || type != 0x10C4) {
                if (material == 1 || material == 13 || material == 3 || material == 11) {
                    if (motion->unk_130 > 0.0f) {
                        pvars->unk_710 |= 8;
                        if (hero_short[0].vehicle_moby == (s32)vehicle) {
                            struct Moby *p;
                            hero_short[0].camera_request = 0;
                            hero_short[0].unk_19E4 = -1;
                            hero_short[0].vehicle_moby = 0;
                            p = (struct Moby *)hero_short[0].body_moby;
                            p->collision = p->pclass->collision;
                            hero_death_done();
                        }
                        hover_vehicle_reset(vehicle);
                        vehicle->position = motion->position;
                        vehicle->rotation = motion->rotation;
                        mat3_from_euler_vu0(vehicle->matrix, &vehicle->rotation);
                        moby_set_state(vehicle, 1, -1);
                        return;
                    }
                }
            }
            *(vu0_q *)&sample = *(vu0_q *)&((struct CollResult *)coll_result)->normal;
            vec_set_length(&force, &sample, 1.0f);
            if (force.z < 0.707f) {
                continue;
            }
            if (pvars->unk_715 == 1 && pvars->unk_71A >= 0x26 && material == 5) {
                pvars->was = 1;
            }
            motion->unk_128 = 0;
            vec_sub_ba(&sample, coll_result + 0x20, &start);
            distance = vec_length(&sample) - 1.5f;
            if (distance < 0.0f) {
                vehicle->position.z -= distance;
                distance = 0.0f;
            }
            depth = *(f32 *)((u8 *)hover_vehicle_probe_rest_heights + offset) - distance;
            vec4_transform(&local, &force, motion);
            strength = hover_vehicle_probe_lengths[i] - distance;
            fraction = strength / hover_vehicle_probe_lengths[i];
            strength *= 0.025f;
            if (pvars->was && i >= 2 && pvars->unk_71A >= 0x26) {
                strength *= 0.5f;
            }
            vec_scale(&sample, &local, strength);
            vec_add_ba((u8 *)&pvars->unk_00[1632] + i * 16, (u8 *)&pvars->unk_00[1632] + i * 16, &sample);
            vec_scale(&sample, &world_up_axis_tyhrranosis, strength * (fraction * 0.275f * fraction));
            vec_add_ab(&pvars->unk_6A0, &pvars->unk_6A0, &sample);
            *(f32 *)((u8 *)depth_003C8158(pvars) + offset) = depth;
        } else {
        missed:
            if (!was || motion->unk_12A >= 9) {
                vec_add_ab((u8 *)&pvars->unk_00[1632] + i * 16, (u8 *)&pvars->unk_00[1632] + i * 16, &gravity);
            }
            approach_float((f32 *)pvars->unk_6B0 + i, *(f32 *)((u8 *)hover_vehicle_probe_droops + offset), 0.040000003f);
        }
        total_length += hover_vehicle_probe_lengths[i] - *(f32 *)((u8 *)depth_003C8158(pvars) + offset);
    }
    if (was && motion->unk_128 && motion->unk_12A < 0x25) {
        pvars->was = 1;
    }
    if (pvars->unk_754 == 0) {
        pvars->unk_7A8 = 1;
        approach_float(&pvars->unk_7A4, (1.0f - total_length * 0.25f / hover_vehicle_probe_lengths[0]) * -0.8f, 0.040000003f);
        vehicle->position.z -= pvars->unk_7A4;
    }
}
/* localdecomp:end func_L09_003C8158 */

/* localdecomp:start func_L09_003C8740 */
#include "vu0.h"
#define COLL_3C8740 ({ u8 *c_ = D_L09_001E98C0; c_; })

extern vu0_v4 hover_vehicle_corner_offsets[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE910, 4");
extern vu0_v4 D_L09_001DE920[] __attribute__((section(".sdata")));
extern vu0_v4 D_L09_001DE930[] __attribute__((section(".sdata")));
extern vu0_v4 D_L09_001DE940[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DA9F0, 4");
extern void *hero_moby[];
extern vu0_v4 coll_resolved_position;

extern f32 vec3_dot(void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern s32 moby_is_class_500_to_540(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} HoverVehicleGunnerAnimUpdateUnk718;


/* Collides one corner of the hover vehicle with the world: sweeps a sphere along its velocity,
   damages or notifies what it hits, slides the velocity off the surface and adds the impact to
   that corner's push. Returns 1 if it touched anything. */
s32 hover_vehicle_corner_collide(struct Moby *vehicle, vu0_v4 *push, vu0_v4 *velocity, vu0_v4 *hit_point, s32 *unused, s32 corner, vu0_v4 *corner_pos,
                      f32 speed, f32 unusedf, f32 radius) {
    vu0_v4 delta, pos, end, tmp, normal, nearpos;
    u8 record[0x30] __attribute__((aligned(16)));
    struct HoverVehicleVars *pvars = vehicle->pvar;
    struct HoverVehicleMotion2 *motion = pvars->motion;
    struct Moby *object;
    s32 touched = 0, pass = 0, damaged;
    s32 mode = 0;
    f32 frac, damage, dotx, doty, dotz, length;
    f32 *hp;

    vec_rotate_by_matrix(&tmp, &hover_vehicle_corner_offsets[corner], vehicle->matrix);
    vec_add_ba(&pos, &tmp, &vehicle->position);
    *(vu0_q *)corner_pos = *(vu0_q *)&pos;
    vec_add_ab(&tmp, &pos, velocity);
    *unused = 0;
    *(vu0_q *)&delta = *(vu0_q *)velocity;
    damaged = 0;
    vec_add_ab(&end, &pos, &delta);
    frac = coll_sphere_cast(&pos, &end, 1.0f, 0x84, vehicle);
    if (frac <= 0.0f) {
        if (coll_sphere_push(&pos, 4, vehicle, 1.0f)) {
            vec_sub_ab(&tmp, &coll_resolved_position, &pos);
            vec_add_ba(push, push, &tmp);
        }
        goto final;
    }
    if (!(frac < 1.0f)) {
        goto final;
    }
again:
    if (vehicle->state == 3) {
        qzero(&motion->unk_C0);
        *(s32 *)&motion->length = 0;
    }
    touched = 1;
    *(vu0_q *)hit_point = *(vu0_q *)&((struct CollResult *)coll_result)->pos;
    pvars->touched = touched;
    object = ((struct HoverVehicleCornerCollideCOLL *)COLL_3C8740)->moby;
    if (object) {
        if (moby_is_class_500_to_540(object)) {
            damage_queue_add(((struct CollResult *)coll_result)->moby, vehicle, 0x10000, coll_result + 0x20, zero_vector, 5.0f);
            damaged = 1;
        } else if (!pass) {
            object = ((struct HoverVehicleCornerCollideCOLL *)COLL_3C8740)->moby;
            if (object->oclass == 0x1BAE || object->oclass == 0x1E58) {
                damage = speed / ((HoverVehicleGunnerAnimUpdateUnk718 *)(*(u8 **)&((struct HoverVehicleVars *)pvars)->unk_718[8]))->unk_0C * 40.0f + 60.0f;
                if (challenge_mode_active()) {
                    if (level_current == 7 && annihilation_alt_scale_flag[0] != 0) {
                        damage *= annihilation_alt_damage_scale;
                    } else {
                        damage *= challenge_damage_scale_by_level[level_current];
                    }
                }
                damage_queue_add(((struct HoverVehicleCornerCollideCOLL *)COLL_3C8740)->moby, vehicle, 1, coll_result + 0x20, velocity, damage);
                damaged = 1;
            } else if ((u8 *)object->pclass && object->pclass->kind == 5) {
                hp = moby_damage_record(object);
                if (hp && *hp > 0.0f) {
                    damage = 3.0f;
                    if (level_current == 9) {
                        damage = speed / (((HoverVehicleGunnerAnimUpdateUnk718 *)(*(u8 **)&((struct HoverVehicleVars *)pvars)->unk_718[8]))->unk_0C * 0.020000001f) * 17.0f + damage;
                    } else {
                        damage = speed / (((HoverVehicleGunnerAnimUpdateUnk718 *)(*(u8 **)&((struct HoverVehicleVars *)pvars)->unk_718[8]))->unk_0C * 0.020000001f) * 80.0f + 20.0f;
                    }
                    if (challenge_mode_active()) {
                        if (level_current == 7 && annihilation_alt_scale_flag[0] != 0) {
                            damage *= annihilation_alt_damage_scale;
                        } else {
                            damage *= challenge_damage_scale_by_level[level_current];
                        }
                    }
                    *(vu0_q *)&tmp = *(vu0_q *)velocity;
                    tmp.z = 0.0f;
                    vec_scale(&tmp, &tmp, 5.0f);
                    vec_sub_ba(&nearpos, ((struct HoverVehicleCornerCollideCOLL *)COLL_3C8740)->moby + 0x10, &vehicle->position);
                    vec_set_length(&nearpos, &nearpos, 1.0f);
                    if (vec3_dot(&vehicle->matrix[1], &nearpos) > 0.0f) {
                        vec_scale(&nearpos, &vehicle->matrix[1], 0.5f);
                    } else {
                        vec_scale(&nearpos, &vehicle->matrix[1], -0.5f);
                    }
                    vec_add_ab(&tmp, &tmp, &nearpos);
                    tmp.w = 5627.9248f;
                    damage_info_fill(record, hero_moby[0], 0x10000, damage, &tmp);
                    damaged = 1;
                    record[0x18] = 10;
                    record[0x19] = 2;
                    ((struct FireballDamage *)record)->oclass = (u16)vehicle->oclass;
                    damage_queue(((struct HoverVehicleCornerCollideCOLL *)COLL_3C8740)->moby, record);
                    *hp -= damage;
                    if (*hp < 0.0f) {
                        *hp = 0.0f;
                    }
                }
            }
        }
        ((struct HoverVehicleCornerCollideCOLL *)COLL_3C8740)->unk_48 = 0.0f;
    }
    if (((struct HoverVehicleCornerCollideCOLL *)COLL_3C8740)->unk_48 > 0.0f && level_current != 24) {
        ((struct CollResult *)coll_result)->normal.z = 0.0f;
    }
    vec_set_length(&normal, coll_result + 0x40, 1.0f);
    dotx = vec3_dot(&normal, vehicle->matrix);
    doty = vec3_dot(&normal, &vehicle->matrix[1]);
    dotz = vec3_dot(&normal, &vehicle->matrix[2]);
    if (corner == 0) {
        if (dotx < 0.0f && doty > 0.0f && vehicle->matrix[2].z < 0.707f) {
            vec_scale(&normal, vehicle->matrix, -1.0f);
        } else if (dotx > 0.0f && doty < 0.0f) {
            vec_scale(&normal, &vehicle->matrix[1], -1.0f);
        } else if (dotz > 0.5f && doty > 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)&vehicle->matrix[2];
        }
    } else if (corner == 2) {
        if (dotx > 0.0f && doty > 0.0f) {
            vec_scale(&normal, vehicle->matrix, 1.0f);
        } else if (dotx < 0.0f && doty < 0.0f) {
            vec_scale(&normal, &vehicle->matrix[1], -1.0f);
        } else if (dotz > 0.5f && doty > 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)&vehicle->matrix[2];
        }
    } else if (corner == 1) {
        if (dotx < 0.0f && doty < 0.0f && vehicle->matrix[2].z < 0.707f) {
            vec_scale(&normal, vehicle->matrix, -1.0f);
        } else if (dotx > 0.0f && doty > 0.0f) {
            vec_scale(&normal, &vehicle->matrix[1], 1.0f);
        } else if (dotz > 0.5f && doty < 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)&vehicle->matrix[2];
        }
    } else if (corner == 3) {
        if (dotx > 0.0f && doty < 0.0f) {
            vec_scale(&normal, vehicle->matrix, 1.0f);
        } else if (dotx < 0.0f && doty > 0.0f) {
            vec_scale(&normal, &vehicle->matrix[1], 1.0f);
        } else if (dotz > 0.5f && doty < 0.0f) {
            *(vu0_q *)&normal = *(vu0_q *)&vehicle->matrix[2];
        }
    }
    damage = vec3_dot(&delta, &normal) * -1.01f;
    vec_scale(&end, &delta, frac);
    vec_add_ba(&pos, &pos, &end);
    vec_scale(&tmp, &normal, damage * (1.0f - frac));
    vec_add_ba(push, push, &tmp);
    vec_scale(&tmp, &normal, damage);
    if (!damaged) {
        vec_add_ab(velocity, velocity, &tmp);
    }
    if (mode == 12 && velocity->z > 0.0f) {
        velocity->z = 0.0f;
    }
    length = vec_length(velocity);
    if (speed < length) {
        vec_scale(velocity, velocity, speed / length);
        length = speed;
    } else if (length < speed) {
        speed = length;
    }
    if (motion->length > 0.0f) {
        motion->length = length;
    } else if (length < speed) {
        motion->length = -length;
    }
    vec4_transform(&tmp, &normal, motion);
    vec_scale(&tmp, &tmp, length * 0.01f);
    vec_add_ba((u8 *)&pvars->unk_440[544] + corner * 16, (u8 *)&pvars->unk_440[544] + corner * 16, &tmp);
    if (!pass) {
        vec_scale(&delta, velocity, 1.0f - frac);
        vec_add_ab(&end, &pos, &delta);
        frac = coll_sphere_cast(&pos, &end, radius, 0x84, vehicle);
        if (frac < 1.0f && frac >= 0.0f) {
            pass = 1;
            goto again;
        }
    }
final:
    *(vu0_q *)record = *(vu0_q *)&pos;
    switch (corner) {
    case 0:
        vec_rotate_by_matrix(&tmp, D_L09_001DE940, vehicle->matrix);
        break;
    case 1:
        vec_rotate_by_matrix(&tmp, D_L09_001DE930, vehicle->matrix);
        break;
    case 2:
        vec_rotate_by_matrix(&tmp, D_L09_001DE920, vehicle->matrix);
        break;
    case 3:
        vec_rotate_by_matrix(&tmp, &hover_vehicle_corner_offsets[0], vehicle->matrix);
        break;
    }
    vec_add_ab(&nearpos, &tmp, &vehicle->position);
    frac = coll_sphere_cast(&nearpos, record, 1.0f, 0x84, vehicle);
    if (frac > 0.0f) {
        vec_sub_ba(&tmp, &nearpos, record);
        vec_scale(&tmp, &tmp, 1.0f - frac);
        vec_add_ba(push, push, &tmp);
    }
    return touched;
}
/* localdecomp:end func_L09_003C8740 */

/* localdecomp:start func_L09_003C92E0 */
extern s32 timer_tick_short_003C92E0(void *);
#include "vu0.h"

/* `hover_vehicle_physics_update`: the hover vehicle's per-frame physics (the player's vehicle). Same routine as
 * the multiplayer menu's `vehicle_type0_drive` (src/levels/shared/vehicles/mp_hover_vehicle_suspension_update.c), with the player
 * (hero globals) where that one has a rider pointer. */

extern u8 *coll_query_mobys_tyhrranosis[];
__asm__(".extern D_L09_001D9B60, 16");
__asm__(".extern D_L09_001DE8D0, 4");
__asm__(".extern D_L09_001DE950, 8");
extern vu0_v4 hover_vehicle_tilt_pivot __attribute__((section(".sdata")));

extern void matrix_transpose_rotation(void *, void *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 quad_ease_out(f32);
extern f32 lerp(f32, f32, f32);
extern f32 angle_between(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 func_L01_0040E728(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern s32 ball_damage(void *, f32, s32, void *, s32);
extern f32 vec_distance_squared(void *, void *);
extern void hover_vehicle_suspension_update(struct HoverVehicleSuspensionRecord *);
extern void vec3_cross(void *, void *, void *);
extern void moby_update_bounds(void *);
extern s32 hover_vehicle_corner_collide(struct Moby *m, vu0_v4 *result, vu0_v4 *velocity, vu0_v4 *hit, s32 *unused, s32 side, vu0_v4 *origin, f32 speed, f32 unusedf, f32 radius);

/* The pvars of the moby at HoverVehiclePhysicsVars.unk_7B0. */
struct HoverVehicleGunVars {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ struct Moby *gun;
};
typedef struct HoverVehicleLinkedMoby {
    u8 pad0[0x24];
    u8 *pclass;
    u8 pad28[0x2C];
    struct HoverVehicleLinkedMoby *first_joint_layer;
    u8 pad58[0x10];
    struct HoverVehicleLinkedMoby *pvar;
    u8 pad6C[0x2C];
    s32 collision;
    s32 ray_coll;
    u8 padA0[0x60];
} HoverVehicleLinkedMoby;

typedef s32 (*Probe_003C92E0)(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32, s32 *, f32, s32, vu0_v4 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x54];
    /* 0x54 */ u8 *unk_54;
    /* 0x58 */ u8 pad_58[0x40];
    /* 0x98 */ s32 unk_98;
} HoverVehicleGunnerAnimUpdateData;


typedef struct {
    /* 0x00 */ u8 pad_00[0x98];
    /* 0x98 */ s32 unk_98;
} HoverVehicleGunnerAnimUpdateDataUnk54;


static __inline__ void vzero_003C92E0(vu0_v4 *v) {
    qzero(v);
}

/* Moves a hover vehicle: thrust, turning, gravity, and the push of the ground and of walls. */
void hover_vehicle_physics_update(struct Moby *moby) {
    vu0_v4 offset;
    vu0_v4 hit_point;
    vu0_v4 oldpos;
    vu0_v4 tilt;
    vu0_v4 vel;
    u8 *list[12];
    vu0_v4 shove;
    vu0_v4 outv[4];
    f32 tmp;
    s32 out;
    HoverVehiclePhysicsVars *pvars;
    /* FAKEMATCH: dead initialisers of o/c/yaw0 dropped so the extra pin insns keep the gcse hash bucket count (spill-slot order). */
    struct Moby *vehicle;
    HoverVehiclePhysicsUpdateHoverVehicleMotion *motion;
    VehicleType0Handling *handling = 0;
    struct Pad *pad;
    struct HoverVehicleGunVars *u = 0;
    struct Moby *e = 0;
    HoverVehicleGunnerAnimUpdateData *r = 0;
    u8 *base = 0;
    f32 *camera_yaw;
    s32 reversing;
    s32 i;
    s32 j = 0;
    s32 n = 0;
    f32 yaw0;
    f32 speed = 0.0f;
    f32 speed_ratio = 0.0f;
    f32 top_speed = 0.0f;
    f32 a = 0.0f;
    f32 b = 0.0f;
    f32 turn_rate = 0.0f;
    f32 turn_scale = 0.0f;

    vehicle = (struct Moby *)moby;
    reversing = 0;
    pad = 0;
    camera_yaw = 0;
    pvars = vehicle->pvar;
    yaw0 = vehicle->rotation.z;
    motion = pvars->c;
    out = 0;
    if (pvars->s == 0) {
        return;
    }
    handling = pvars->s;
    if (vehicle->class_byte == 0xB && (pvars->unk_710 & 8)) {
        return;
    }
    base = (u8 *)moby_array;
    for (i = 0; i < 7; i++) {
        if (pvars->unk_7B4[i] != -1) {
            e = (struct Moby *)(base + (pvars->unk_7B4[i] << 8));
            e->collision = e->pclass->collision;
        }
    }
    if (pvars->moby_index != -1) {
        u = ((struct Moby *)(moby_array + (pvars->moby_index << 8)))->pvar;
        if (u->gun != 0) {
            u->gun->collision = u->gun->pclass->collision;
            moby_update_bounds(u->gun);
        }
    }
    if (vehicle->state == 3) {
        hero.body_moby->ray_coll = -1;
        moby_update_bounds((struct HoverVehicleLinkedMoby *)hero.body_moby);
    }
    /* FAKEMATCH: c/o->mtx pinned to $4/$5 and the vel copy through a $3 temp, with a volatile barrier before the
     * store, so retail's order (move a0; lq; addiu fp; lwc1 f20; lui/lw s2; jal; sq in the delay slot) comes out. */
    {
        register void *r4 __asm__("$4") = motion;
        register void *r5 __asm__("$5") = vehicle->matrix;
        register vu0_q t __asm__("$3") = *(vu0_q *)&hero.stick_x;
    a = hero.stick_mag;
    camera_yaw = &hero.move_angle;
    pad = (struct Pad *)hero_pad;
        __asm__ volatile(""); /* FAKEMATCH: barrier, sq after the m load */
        *(vu0_q *)&vel = t;
        matrix_transpose_rotation(r4, r5);
    }
    if (motion->speed < 0.0f) {
        reversing = 1;
    }
    *(vu0_q *)&oldpos = *(vu0_q *)&vehicle->position;
    for (j = 0; j < 4; j++) {
        vzero_003C92E0(&pvars->unk_660[j]);
    }
    top_speed = handling->top_speed;
    if (vehicle->state == 2) {
        yaw0 = *camera_yaw;
        tmp = vel.x * a * handling->unk_18;
        if (motion->unk_128) {
            tmp = tmp * 0.15f;
        }
        if (reversing) {
            *camera_yaw = angle_sub(vehicle->rotation.z, tmp * 0.017453292f * 0.020000001f);
        } else {
            *camera_yaw = angle_add(vehicle->rotation.z, tmp * 0.017453292f * 0.020000001f);
        }
        if ((pad->held & 0x40) && !(pvars->unk_710 & 8)) {
            pvars->unk_78C += 1;
            a = handling->forward_gain;
            b = handling->forward_damping;
            if (level_current == 0x15CC || level_current == 0xBC2 || level_current == 0x18) {
                if ((pad->held & 4) || (pvars->unk_710 & 2)) {
                    if (timer_tick_short_003C92E0(&pvars->unk_71E) != 0) { /* per-caller name: the file declares `timer_tick_short` void, retail tests its return */
                        pvars->unk_710 &= ~2;
                    }
                    a = a + a;
                    top_speed = handling->boost_top_speed;
                }
            }
            if (pad->held & 4) {
                top_speed = top_speed * 0.8f;
            }
            if (pvars->unk_713) {
                a = 0.12f;
                b = 0.1f;
                top_speed = 23.5f;
            }
            game_spring(&motion->speed, &pvars->speed_rate, top_speed * 0.020000001f, a * 1.44f, b * 1.44f, handling->forward_cap * 0.00040000002f);
        } else {
            pvars->unk_78C -= 2;
        }
        if (!(pvars->unk_710 & 1) && (pad->held & 4) && 0.05f < fabs_asm(vel.x)) {
            pvars->unk_710 |= 1;
            pvars->unk_70C = vehicle->rotation.z;
            pvars->slide_frames = 0;
        }
        if ((((pad->held & 0x80) && !(pvars->unk_710 & 8)) || ((pvars->unk_710 & 8) && 0.0f < motion->speed)) && motion->unk_128 == 0) {
            if (motion->speed <= 0.0f) {
                game_spring(&motion->speed, &pvars->speed_rate, handling->reverse_top_speed * 0.020000001f, handling->reverse_gain * 1.44f, handling->reverse_damping * 1.44f, handling->reverse_cap * 0.00040000002f);
            } else if ((pad->held & 0x40) && !(pvars->unk_710 & 8)) {
                game_spring(&motion->speed, &pvars->speed_rate, handling->top_speed * 0.6f * 0.020000001f, handling->forward_gain * 1.44f, handling->forward_damping * 1.44f, handling->forward_cap * 0.00040000002f);
            } else {
                game_spring(&motion->speed, &pvars->speed_rate, 0.0f, handling->brake_gain * 1.44f, handling->brake_damping * 1.44f, handling->brake_cap * 0.00040000002f);
            }
        }
        if (!(pad->held & 0xC0)) {
            game_spring(&motion->speed, &pvars->speed_rate, 0.0f, handling->coast_gain * 1.44f, handling->coast_damping * 1.44f, handling->coast_cap * 0.00040000002f);
        }
    } else if (motion->unk_128 == 0) {
        game_spring(&motion->speed, &pvars->speed_rate, 0.0f, handling->brake_gain * 1.44f, handling->brake_damping * 1.44f, handling->brake_cap * 0.00040000002f);
    }
    if (motion->speed < 0.0f) {
        reversing = 1;
        speed = -motion->speed;
    } else {
        speed = motion->speed;
    }
    if ((reversing == 0 && motion->speed < 0.0015f) || (vehicle->state != 2 && fabs_asm(motion->speed) < 0.0025f)) {
        speed = 0.0f;
        motion->speed = speed;
    }
    speed_ratio = speed / (top_speed * 0.020000001f);
    if (1.0f < speed_ratio) {
        speed_ratio = 1.0f;
    }
    if (vehicle->state != 2) {
        a = handling->grip;
    } else if (motion->unk_128) {
        a = handling->slide_grip;
    } else {
        tmp = quad_ease_out(fabs_asm(vel.x));
        if (pvars->unk_710 & 1) {
            pvars->slide_frames += 1;
            a = lerp(handling->grip, handling->slide_grip, tmp);
        } else if (pvars->air_frames < 0x11 && pvars->unk_700 < handling->target) {
            a = handling->unk_7C;
        } else if (0.5f < speed_ratio) {
            a = lerp(handling->grip, handling->unk_78, tmp);
        } else {
            a = handling->grip;
        }
    }
    tmp = angle_between(vehicle->rotation.z, fast_atan2(motion->vel.x, motion->vel.y));
    if (a < pvars->grip) {
        approach_float(&pvars->grip, a, pvars->unk_700 * 5.0f * 1.44f);
    } else {
        approach_float(&pvars->grip, a, pvars->unk_700 * 1.44f);
    }
    a = handling->unk_1C * 1.44f;
    b = handling->unk_20 * 1.44f;
    if ((pvars->unk_710 & 1) && 17.0f < (f32)pvars->slide_frames) {
        if (motion->counter >= 0x16 || speed_ratio < 0.5f || handling->grip * 0.15f <= pvars->grip) {
            tmp = angle_between(vehicle->rotation.z, pvars->unk_70C);
            pvars->unk_710 &= ~1;
            if (pvars->slide_frames >= 9 && 0.43633232f < tmp) {
                pvars->unk_710 |= 2;
                pvars->unk_71E = 0x19;
            }
        }
    }
    turn_rate = lerp(handling->unk_04 * 0.017453292f * 0.020000001f, handling->unk_00 * 0.017453292f * 0.020000001f, speed_ratio);
    turn_scale = (1.0f - speed_ratio) + 1.0f;
    if (1.9f < turn_scale) {
        turn_scale = 1.9f;
    }
    a = a * turn_scale;
    if (reversing) {
        a = a * 0.5f;
        turn_rate = turn_rate * 0.5f;
    }
    if (speed < handling->full_turn_speed * 0.020000001f) {
        tmp = speed / (handling->full_turn_speed * 0.020000001f);

        if (pvars->unk_714) {
            if (tmp < 0.7f) {
                tmp = 0.7f;
            }
        } else {
            if (tmp < 0.25f) {
                tmp = 0.25f;
            }
        }
        tmp = tmp * tmp;
        turn_rate = turn_rate * tmp;
    }
    if (pvars->unk_710 & 1) {
        a = a * 1.15f;
        turn_rate = turn_rate * 1.15f;
    }
    if (turn_rate < 0.00034906587f) {
        turn_rate = 0.00034906587f;
    }
    approach_float(&pvars->damping, turn_rate, 0.0069813174f);
    if (vehicle->state == 2) {
        if (motion->unk_128) {
            if (yaw0 == *camera_yaw) {
                motion->angle -= motion->angle * 0.020000001f;
                if (fabs_asm(motion->angle) < 0.001f) {
                    motion->angle = 0.0f;
                }
                vehicle->rotation.z = angle_add(vehicle->rotation.z, motion->angle);
            } else {
                tmp = motion->angle;
                angle_spring(&vehicle->rotation.z, *camera_yaw, &tmp, a, b, pvars->damping, 0);
                if (tmp != 0.0f) {
                    motion->angle = tmp;
                }
            }
        } else {
            angle_spring(&vehicle->rotation.z, *camera_yaw, &motion->angle, a, b, pvars->damping, 0);
        }
    } else {
        motion->angle -= motion->angle * 0.020000001f;
        if (fabs_asm(motion->angle) < 0.005f) {
            motion->angle = 0.0f;
        }
        vehicle->rotation.z = angle_add(vehicle->rotation.z, motion->angle);
    }
    vec_sub_ab(&motion->vel, &motion->vel, &pvars->push_x);
    tmp = 0.0f;
    if (motion->unk_128) {
        a = fast_atan2(motion->vel.x, motion->vel.y);
    } else {
        tmp = -vehicle->rotation.y;
        if (reversing) {
            a = angle_add(vehicle->rotation.z, 3.1415927f);
        } else {
            a = vehicle->rotation.z;
        }
    }
    dir_from_angles(&offset, speed, a, tmp);
    vec_scale(&offset, &offset, pvars->grip);
    vec_add_ab(&motion->vel, &motion->vel, &offset);
    if (motion->unk_128) {
        a = 9.0f;
        if (pvars->unk_713 == 0) {
            a = handling->unk_24;
        }
        motion->vel.z -= a * 0.00040000002f;
        func_L01_0040E728(&motion->vel, &motion->vel, speed);
    } else {
        motion->vel.z -= handling->gravity * 0.00040000002f;
        if (motion->vel.z < handling->gravity * -3.0f * 0.020000001f) {
            motion->vel.z = handling->gravity * -3.0f * 0.020000001f;
        }
        clamp_vector_length(&motion->vel, &motion->vel, speed);
    }
    *(vu0_q *)&pvars->unk_620 = *(vu0_q *)&motion->vel;
    pvars->push_x -= pvars->push_x * 0.07000001f;
    if (fabs_asm(pvars->push_x) < 0.001f) {
        pvars->push_x = 0.0f;
    }
    pvars->push_y -= pvars->push_y * 0.07000001f;
    if (fabs_asm(pvars->push_y) < 0.001f) {
        pvars->push_y = 0.0f;
    }
    pvars->push_z -= pvars->push_z * 0.07000001f;
    if (fabs_asm(pvars->push_z) < 0.001f) {
        pvars->push_z = 0.0f;
    }
    vec_add_ab(&motion->vel, &motion->vel, &pvars->push_x);
    n = ball_damage(&vehicle->position, 4.0f, 0, moby, 0);
    for (i = 0; i < n; i++) {
        if (moby_is_class_500_to_540(coll_query_mobys_tyhrranosis[i]) != 0) {
            if (vec_distance_squared(coll_query_mobys_tyhrranosis[i] + 0x10, &vehicle->position) < 4.0f) {
                shove.x = fast_cos(vehicle->rotation.z) * 0.2f;
                shove.y = fast_sin(vehicle->rotation.z) * 0.2f;
                shove.z = 0.0f;
                damage_queue_add(coll_query_mobys_tyhrranosis[i], moby, 0x10000, &vehicle->position, &shove, 1.0f);
            }
        }
    }
    pvars->unk_714 = 0;
    pvars->unk_7AF = 0;
    pvars->unk_7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide)(moby, &vehicle->position, &motion->vel, &hit_point, fabs_asm(motion->speed), 0.2f, &out, 1.5f, 0, &outv[0]);
    pvars->unk_7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide)(moby, &vehicle->position, &motion->vel, &hit_point, fabs_asm(motion->speed), 0.2f, &out, 1.5f, 1, &outv[1]) << 1;
    pvars->unk_7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide)(moby, &vehicle->position, &motion->vel, &hit_point, fabs_asm(motion->speed), 0.2f, &out, 1.5f, 2, &outv[2]) << 2;
    /* FAKEMATCH: a0, &v10 and the raw c->f138 pinned to $4/$7/$f12 and tied in one empty asm, so the fourth
     * probe call sets up lw a3; move a0; ...; lwc1 f12; addiu t1; lw t0; abs.s; jal; lw t2 as in retail. */
    {
        register u8 *r4 __asm__("$4") = moby;
        register vu0_v4 *r7 __asm__("$7") = &hit_point;
        register f32 f12 __asm__("$f12") = motion->speed;
        __asm__("" : "+r"(r4), "+r"(r7), "+f"(f12));
        pvars->unk_7AF |= ((Probe_003C92E0)hover_vehicle_corner_collide)(r4, &vehicle->position, &motion->vel, r7, __builtin_fabsf(f12), 0.2f, &out, 1.5f, 3, &outv[3]) << 3;
    }
    vec_add_ab(&vehicle->position, &vehicle->position, &motion->vel);
    hover_vehicle_suspension_update((u8 *)pvars);
    if (motion->unk_128) {
        if (!reversing) {
            vec_scale(&offset, &world_up_axis_tyhrranosis, -0.0015f);
            vec_add_ba(&pvars->unk_660[0], &pvars->unk_660[0], &offset);
            vec_add_ab(&pvars->unk_660[1], &pvars->unk_660[1], &offset);
        }
        motion->counter += 1;
        if (motion->counter >= 0x12) {
            pvars->air_frames = 0;
        }
    } else {
        pvars->air_frames += 1;
        if (pvars->air_frames > 1000) {
            pvars->air_frames = 1000;
        }
        if (motion->counter >= 0x1A) {
            pvars->unk_700 = handling->unk_84;
        }
        approach_float(&pvars->unk_700, handling->target, handling->unk_88 * 0.020000001f);
        motion->counter = 0;
        pvars->pos_z = vehicle->position.z;
    }
    for (j = 0; j < 4; j++) {
        vec_sub_ba(&offset, &hover_vehicle_probe_offsets[j], &hover_vehicle_tilt_pivot);
        vec3_cross(&tilt, &pvars->unk_660[j], &offset);
        pvars->tilt_x = angle_add(pvars->tilt_x, tilt.x);
        pvars->tilt_y = angle_add(pvars->tilt_y, tilt.y);
        pvars->tilt_z = angle_add(pvars->tilt_z, tilt.z);
    }
    pvars->tilt_x -= pvars->tilt_x * 0.40000004f;
    if (fabs_asm(pvars->tilt_x) < 0.0005f) {
        pvars->tilt_x = 0.0f;
    }
    pvars->tilt_y -= pvars->tilt_y * 0.40000004f;
    if (fabs_asm(pvars->tilt_y) < 0.0005f) {
        pvars->tilt_y = 0.0f;
    }
    pvars->tilt_z -= pvars->tilt_z * 0.20000002f;
    if (fabs_asm(pvars->tilt_z) < 0.0005f) {
        pvars->tilt_z = 0.0f;
    }
    vehicle->rotation.x = angle_add(vehicle->rotation.x, pvars->tilt_x);
    if (0.9f < fabs_asm(vehicle->rotation.x)) {
        if (vehicle->rotation.x < -0.9f) {
            vehicle->rotation.x = -0.9f;
            if (pvars->tilt_x < 0.0f) {
                pvars->tilt_x = 0.0f;
            }
        } else if (0.9f < vehicle->rotation.x) {
            vehicle->rotation.x = 0.9f;
            if (0.0f < pvars->tilt_x) {
                pvars->tilt_x = 0.0f;
            }
        }
    }
    vehicle->rotation.y = angle_add(vehicle->rotation.y, pvars->tilt_y);
    if (0.9f < fabs_asm(vehicle->rotation.y)) {
        if (vehicle->rotation.y < -0.9f) {
            vehicle->rotation.y = -0.9f;
            if (pvars->tilt_y < 0.0f) {
                pvars->tilt_y = 0.0f;
            }
        } else if (0.9f < vehicle->rotation.y) {
            vehicle->rotation.y = 0.9f;
            if (0.0f < pvars->tilt_y) {
                pvars->tilt_y = 0.0f;
            }
        }
    }
    vehicle->rotation.z = angle_add(vehicle->rotation.z, pvars->tilt_z);
    if (vehicle->state == 2) {
        *(vu0_q *)&hero.pos = *(vu0_q *)&vehicle->position;
        *(vu0_q *)&hero.rot = *(vu0_q *)&vehicle->rotation.x;
        *(vu0_q *)&hero.body_moby->position = *(vu0_q *)&vehicle->position;
        *(vu0_q *)&hero.body_moby->rotation = *(vu0_q *)&vehicle->rotation.x;
        *(vu0_q *)&hero.body_center = *(vu0_q *)&vehicle->position;
        hero.body_center.z += 0.5f;
    }
    if (pvars->moby_index != -1) {
        r = *(u8 **)&((struct Moby *)(moby_array + (pvars->moby_index << 8)))->pvar;
        if (r->unk_54 != 0) {
            ((HoverVehicleGunnerAnimUpdateDataUnk54 *)r->unk_54)->unk_98 = 0;
        }
    }
    if (vehicle->state == 3) {
        hero.body_moby->ray_coll = 0;
        moby_update_bounds((struct HoverVehicleLinkedMoby *)hero.body_moby);
    }
    for (i = 0; i < 7; i++) {
        if (pvars->unk_7B4[i] != -1) {
            ((struct Moby *)(moby_array + (pvars->unk_7B4[i] << 8)))->collision = 0;
        }
    }
}
/* localdecomp:end func_L09_003C92E0 */

/* localdecomp:start func_L09_003CA6A8 */

typedef struct {
    /* 0x000 */ u8 pad_00[0x200];
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ f32 unk_208;
} HoverVehicleGunnerAnimUpdatePvars;


/* Poses the joints of hover pod i (0 or 1) from how far its suspension probe is compressed, when
   that value has changed. */
void hover_vehicle_front_pod_pose(HoverPodVars *pvars, s32 probe) {
    f32 compression;
    f32 sign;
    s32 first_joint;
    s32 t;
    f32 angle;
    s32 o;
    s32 q;
    s32 r;

    compression = pvars->a[probe];
    if (__builtin_fabsf(compression - pvars->c[probe]) < 0.0005f) {
        return;
    }
    sign = 1.0f;
    first_joint = 0;
    if (probe == 0) {
        first_joint = 8;
    } else if (probe == 1) {
        sign = -1.0f;
        first_joint = 0xB;
    }
    angle = compression * sign;
    pvars->c[probe] = pvars->a[probe];
    o = first_joint << 6;
    q = o + (s32)pvars;
    q += 0x1F0;
    quat_from_axis_rotation((void *)q, 0, angle);
    q = o + (s32)pvars;
    q += 0x230;
    quat_from_axis_rotation((void *)q, 0, -angle);
    r = o + (s32)pvars;
    r += 0x270;
    quat_from_axis_rotation((void *)r, 0, compression * 0.42f);
    t = first_joint + 2;
    ((HoverVehicleGunnerAnimUpdatePvars *)((s32)pvars + (t << 6)))->unk_200 = 1.0f;
    ((HoverVehicleGunnerAnimUpdatePvars *)((s32)pvars + (t << 6)))->unk_204 = 1.0f;
    ((HoverVehicleGunnerAnimUpdatePvars *)((s32)pvars + (t << 6)))->unk_208 = 1.0f - compression * 1.15f;
}
/* localdecomp:end func_L09_003CA6A8 */

/* localdecomp:start func_L09_003CA7E8 */


/* Same as the previous for suspension probes 2 and 3, with one of the joints following its angle
   through a spring. */
void hover_vehicle_sprung_pod_pose(HoverSprungPodVars *pvars, s32 probe) {
    u8 *s = (u8 *)pvars;
    f32 compression;
    f32 sign;
    f32 angle;
    s32 joint;
    f32 *p;
    f32 *q;
    struct HoverVehicleSprungRecord *t;

    compression = pvars->a[probe];
    if (__builtin_fabsf(compression - pvars->b[probe]) < 0.001f) {
        return;
    }
    sign = 1.0f;
    joint = 0;
    p = 0;
    q = 0;
    if (probe == 2) {
        p = (f32 *)(s + 0x6E0);
        q = (f32 *)(s + 0x6E4);
    } else if (probe == 3) {
        sign = -1.0f;
        joint = 4;
        p = (f32 *)(s + 0x6E8);
        q = (f32 *)(s + 0x6EC);
    }
    angle = compression * sign;
    pvars->b[probe] = pvars->a[probe];
    quat_from_axis_rotation(pvars->m[joint].unk_10, 0, angle);
    angle_spring(p, angle * sign, q, 0.050400004f, 0.072000004f, 0.0f, 0);
    quat_from_axis_rotation(pvars->m[joint + 1].unk_10, 2, *p);
    quat_from_axis_rotation(pvars->m[joint + 2].unk_10, 1, compression * 0.32f);
    t = s + (joint + 2) * 64;
    t->unk_200 = 1.0f;
    t->unk_204 = 1.0f;
    t->unk_208 = 1.0f - compression * 1.15f;
}
/* localdecomp:end func_L09_003CA7E8 */

/* localdecomp:start func_L09_003CA998 */
#include "vu0.h"

__asm__(".extern D_L09_001DE9A0, 4");
extern f32 hover_vehicle_lean_scale;
__asm__(".extern D_L09_001DE9A4, 4");
extern f32 hover_vehicle_pod_tilt_limit;
__asm__(".extern D_L09_001DE9A8, 4");
extern f32 hover_vehicle_pod_tilt_scale;
__asm__(".extern D_L09_001DE9B0, 4");
extern f32 hover_vehicle_pod_tilt_accel;
__asm__(".extern D_L09_001DE9B4, 4");
extern f32 hover_vehicle_pod_tilt_decel;
extern f32 D_L09_001A6E40[];
extern void hover_vehicle_splash_spawn(struct Moby *, f32 *, s32, s32, s32);
extern s32 timer_tick(void *);
extern f32 angle_spring(void*, f32, void*, f32, f32, f32, s32);
extern void hover_vehicle_front_pod_pose(HoverPodVars*p, s32 i);
extern void hover_vehicle_sprung_pod_pose(HoverSprungPodVars*s0, s32 idx);
/* Updates the hover vehicle's moving parts each frame: eases the steering and lean angles onto
   their joints and poses the four pods. In state 11 it also tips the vehicle, lowers it and
   throws up splashes, probably as it sinks. */
void hover_vehicle_parts_update(struct Moby *vehicle) {
    vu0_v4 offset;
    vu0_v4 part;
    HoverVehiclePartVars *pvars = vehicle->pvar;
    HoverVehiclePartMotion *motion = pvars->unk_6D0;

    if (vehicle->class_byte == 11) {
        if (motion->f2E8 >= 0x94) {
            if (motion->f2E8 == 0x96) {
                moby_play_sound(10, 0, vehicle);
            }
            vec_scale(&offset, &vehicle->matrix[0], rand_range(-1.5f, 1.5f));
            vec_scale(&part, &vehicle->matrix[1], rand_range(-1.5f, 1.5f));
            vec_add_ba(&offset, &offset, &part);
            vec_scale(&part, &vehicle->matrix[2], rand_range(-1.0f, 0.0f));
            vec_add_ab(&offset, &offset, &part);
            hover_vehicle_splash_spawn(vehicle, &offset, 5, rand_int(0x14, 0x23), 2);
        }
        vehicle->rotation.x += 0.003f;
        vehicle->rotation.y += 0.003f;
        vehicle->position.z -= 0.01f;
        motion->f310 = 0.0f;
        qzero(&motion->f270);
        timer_tick(&motion->f2E8);
    }
    pvars->unk_6F4 = motion->f310 * hover_vehicle_lean_scale;
    pvars->unk_6F0 = angle_add(pvars->unk_6F0, pvars->unk_6F4);
    if (vehicle->state == 2) {
        angle_spring((s32)&pvars->unk_74C, D_L09_001A6E40[0] * hover_vehicle_pod_tilt_scale, (s32)&pvars->unk_750,
                          hover_vehicle_pod_tilt_accel * 0.017453292f * 0.00040000002f, hover_vehicle_pod_tilt_decel * 0.017453292f * 0.00040000002f, 0.0f, 0);
        if (hover_vehicle_pod_tilt_limit < pvars->unk_74C) {
            pvars->unk_74C = hover_vehicle_pod_tilt_limit;
        }
        if (pvars->unk_74C < -hover_vehicle_pod_tilt_limit) {
            pvars->unk_74C = -hover_vehicle_pod_tilt_limit;
        }
    }
    qzero(&offset);
    offset.x = pvars->unk_6F0;
    offset.y = pvars->unk_74C;
    matrix_from_angles_xyz(pvars->unk_2B0, &offset);
    qzero(&offset);
    offset.x = pvars->unk_6F0;
    offset.y = -pvars->unk_74C;
    matrix_from_angles_xyz(pvars->unk_3B0, &offset);
    hover_vehicle_front_pod_pose(pvars, 0);
    hover_vehicle_front_pod_pose(pvars, 1);
    hover_vehicle_sprung_pod_pose(pvars, 2);
    hover_vehicle_sprung_pod_pose(pvars, 3);
}
/* localdecomp:end func_L09_003CA998 */
