#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vehicles_types.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `hover_vehicle_auto_turret_update` in
 * src/levels/shared/vehicles/hover_vehicle_gunner_anim_update.c: the 60 Hz values (frame % 45 for
 * % 37, scale 0.5f for 0.6f, cooldown 10 for 8, no 50 Hz rescale of the random wait, 1/60 steps
 * for 0.02, turn 0.0581776f for 0.0698132f). accel/speed declared swapped so the f22/f23
 * allocation matches.
 */
/* localdecomp:start func_L09_003C4A30 */
/* Compiles at level 09, same stack (0xA0); diffs are scheduling. */
extern s32 frame_counter_tyhrranosis_us;
extern s32 level_current_us;
extern f32 annihilation_alt_damage_scale_us;
extern u8 annihilation_alt_scale_flag_us[];
extern f32 challenge_damage_scale_by_level_us[];
extern vu0_v4 hero_pickup_point_us;
extern void moby_point_position_us(void *, s32, void *);
extern u8 *func_L01_004E9980(void *, f32, f32, f32, f32, s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern void timer_tick_short_us(void *);
extern f32 *moby_damage_record_us(void *);
extern f32 vec3_scale_in_place_us(f32, f32);
extern f32 vec_length_us(void *);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 fast_cos_us(f32);
extern s32 func_00382498(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 func_L01_0041A4F0(void);
extern void moby_play_sound_us(s32, s32, void *);
extern u8 *vehicle_bullet_spawn(void *, void *, void *, s32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern void quat_from_axis_rotation_us(void *, s32, f32);


typedef struct {
    /* 0x0000 */ u8 pad_00[0x24E4];
    /* 0x24E4 */ s32 unk_24E4;
} HoverVehicleAiTurretUpdateHeroPickupPoint;


/*
 * Runs the hover vehicle's automatic turret: every 45 frames it picks a target, turns the turret
 * joint toward it and fires alternately from its two muzzle points; with no target the turret
 * wanders at random. Functional: high.
 */
void hover_vehicle_auto_turret_update_us(struct Moby *m) {
    vu0_v4 temp, direction, origin, target;
    vu0_v4 *po;
    struct HoverVehicleAutoTurretVars *p = m->pvar;
    u8 *a, *b;
    struct DamageRecord *extra;
    f32 *extra2;
    f32 yaw, speed, accel, limit, shot, turn, da, db;

    if (p->unk_758 == -1) {
        return;
    }
    if (frame_counter_tyhrranosis_us % 45 == 0) {
        temp = hero_pickup_point_us;
        moby_point_position_us(m, p->unk_762 ? 18 : 17, &origin);
        po = &origin;
        hero_pickup_point_us = origin;
        if (((HoverVehicleAiTurretUpdateHeroPickupPoint *)(&hero_pickup_point_us))->unk_24E4 == 49) {
            a = func_L01_004E9980(&target, 18.0f, m->rotation.z, 2.3561945f, 0.5f, 5, 1);
            b = func_L01_004E9980(&target, 30.0f, p->unk_724, 2.3561945f, 0.5f, 5, 1);
            if (a == 0) {
                p->unk_75C = b;
            } else if (b == 0) {
                p->unk_75C = a;
            } else {
                /* FAKEMATCH: do { } while (0) group; the group's loop notes make flow count these two reads of po at loop depth 2
                   (8 refs), so global alloc gives po $s3 before m, as retail; rac2 precedent for the
                   same effect: src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs
                   count deeper) */
                do {
                    db = func_L01_0040E570(po, b + 0x10);
                    da = func_L01_0040E570(po, a + 0x10);
                } while (0);
                if (da < db) {
                    p->unk_75C = a;
                } else {
                    p->unk_75C = b;
                }
            }
        } else {
            p->unk_75C = func_L01_004E9980(&target, 30.0f, p->unk_724, 2.3561945f, 0.5f, 5, 1);
        }
        hero_pickup_point_us = temp;
    }
    timer_tick_short_us(&p->timer);
    if (p->unk_75C != 0) {
        u8 *o = p->unk_75C;
        vec_sub_ab(&temp, o + 0x10, &m->position);
        extra = moby_damage_record_us(p->unk_75C);
        if (extra != 0) {
            temp.z += extra->aim_height;
        }
        yaw = vec3_scale_in_place_us(temp.x, temp.y);
        if (vec_length_us(&temp) > 30.0f) {
            p->unk_75C = 0;
        }
        accel = 2000.0f;
        speed = 3000.0f;
        limit = 300.0f;
        p->unk_764 = yaw;
        if (p->timer <= 0 && p->unk_75C != 0) {
            {
                /* FAKEMATCH: register pins and an empty asm barrier; plain C ties a0/a2 in sched1 and moves a0 first (retail a2 first, a0 in the jal slot) */
                register void *r6 __asm__("$6") = po = &origin;
                register s32 r5 __asm__("$5") = p->unk_762 ? 18 : 17;
                __asm__ volatile("" : "+r"(r6), "+r"(r5));
                moby_point_position_us(m, r5, r6);
            }
            extra2 = moby_damage_record_us(p->unk_75C);
            target = ((HoverVehicleAutoTurretVarsUnk75C *)p->unk_75C)->target;
            if (extra2 != 0) {
                target.z += extra2[4];
            }
            vec_sub_ab(&direction, &target, po);
            vec_set_length_us(&direction, &direction, 0.5f);
            shot = 10.0f;
            if (func_L01_0041A4F0() != 0) {
                shot = (level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0 ? annihilation_alt_damage_scale_us : challenge_damage_scale_by_level_us[level_current_us]) * shot;
            }
            moby_play_sound_us(3, 0, m);
            vehicle_bullet_spawn(m, po, &direction, 0x10000, shot);
            p->timer = 10;
            p->unk_7AE = 1;
            (u16)p->unk_762 ^= 1;
        }
    } else {
        accel = 200.0f;
        speed = 5000.0f;
        limit = 60.0f;
        p->unk_760 = p->unk_760 - 1;
        if (p->unk_760 <= 0) {
            turn = rand_range_us(-1.5707964f, 1.5707964f);
            if (turn > -0.5f && turn <= 0.0f) {
                turn = -0.5f;
            } else if (turn < 0.5f && turn > 0.0f) {
                turn = 0.5f;
            }
            p->unk_764 = angle_add_us(p->unk_764, turn);
            p->unk_760 = func_00382498(30, 300);
        }
        p->unk_770 = angle_add_us(p->unk_770, DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME);
        turn = fast_cos_us(p->unk_770) * 0.019f;
        p->unk_764 += turn;
    }
    func_L01_00448728(&p->unk_724, p->unk_764, &p->unk_768[4],
                      (accel * DEG_TO_RAD(1.0f)) * 0.000277777785f,
                      (speed * DEG_TO_RAD(1.0f)) * 0.000277777785f,
                      (limit * DEG_TO_RAD(1.0f)) * NTSC_FRAME_TIME, 0);
    yaw = angle_sub_us(p->unk_724, m->rotation.z);
    quat_from_axis_rotation_us(&p->unk_00[1392], 2, yaw);
}
/* localdecomp:end func_L09_003C4A30 */
