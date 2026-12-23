#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L09_003C6388: the 60 Hz values (frame % 45 for % 37, scale 0.5f for 0.6f, cooldown 10 for 8, no 50 Hz rescale of the random wait, 1/60 steps for 0.02, turn 0.0581776f for 0.0698132f). accel/speed declared swapped so the f22/f23 allocation matches. */
/* localdecomp:start func_L09_003C4A30 */
/* functional: high. Rewritten from the PAL assembly (NTSC draft differs: frame counter % 37, cooldown 8, scale 0.6f, other globals/callees); VU0 xyz subs as plain float ops. Compiles at level 09, same stack (0xA0); diffs are scheduling. Switch-free; `hero_pickup_point_us`+0x24E4 is the game-mode word the draft names as .state. */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C6388;
extern s32 frame_counter_tyhrranosis_us;
extern s32 level_current_us;
extern f32 annihilation_alt_damage_scale_us;
extern u8 annihilation_alt_scale_flag_us[];
extern f32 challenge_damage_scale_by_level_us[];
extern V4_003C6388 hero_pickup_point_us;
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_L01_004E9980(void *, f32, f32, f32, f32, s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_0038CB00(void *);
extern f32 *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_0041A4F0(void);
extern void func_003A52A0(s32, s32, void *);
extern u8 *vehicle_bullet_spawn(void *, void *, void *, s32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern void func_0038D750(void *, s32, f32);

void hover_vehicle_auto_turret_update_us(u8 *m) {
    V4_003C6388 temp, direction, origin, target;
    V4_003C6388 *po;
    u8 *p = *(u8 **)(m + 0x68);
    u8 *a, *b;
    f32 *extra, *extra2;
    f32 yaw, speed, accel, limit, shot, turn, da, db;

    if (*(s32 *)(p + 0x758) == -1) {
        return;
    }
    if (frame_counter_tyhrranosis_us % 45 == 0) {
        temp = hero_pickup_point_us;
        func_003C2F58(m, *(s16 *)(p + 0x762) ? 18 : 17, &origin);
        po = &origin;
        hero_pickup_point_us = origin;
        if (*(s32 *)((u8 *)&hero_pickup_point_us + 0x24E4) == 49) {
            a = func_L01_004E9980(&target, 18.0f, *(f32 *)(m + 0xF8), 2.3561945f, 0.5f, 5, 1);
            b = func_L01_004E9980(&target, 30.0f, *(f32 *)(p + 0x724), 2.3561945f, 0.5f, 5, 1);
            if (a == 0) {
                *(u8 **)(p + 0x75C) = b;
            } else if (b == 0) {
                *(u8 **)(p + 0x75C) = a;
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
                    *(u8 **)(p + 0x75C) = a;
                } else {
                    *(u8 **)(p + 0x75C) = b;
                }
            }
        } else {
            *(u8 **)(p + 0x75C) = func_L01_004E9980(&target, 30.0f, *(f32 *)(p + 0x724), 2.3561945f, 0.5f, 5, 1);
        }
        hero_pickup_point_us = temp;
    }
    func_0038CB00(p + 0x716);
    if (*(u8 **)(p + 0x75C) != 0) {
        u8 *o = *(u8 **)(p + 0x75C);
        vec_sub_ab(&temp, o + 0x10, m + 0x10);
        extra = func_00382348(*(u8 **)(p + 0x75C));
        if (extra != 0) {
            temp.z += extra[4];
        }
        yaw = func_0038D160(temp.x, temp.y);
        if (func_0038CEA8(&temp) > 30.0f) {
            *(u8 **)(p + 0x75C) = 0;
        }
        accel = 2000.0f;
        speed = 3000.0f;
        limit = 300.0f;
        *(f32 *)(p + 0x764) = yaw;
        if (*(s16 *)(p + 0x716) <= 0 && *(u8 **)(p + 0x75C) != 0) {
            {
                /* FAKEMATCH: register pins and an empty asm barrier; plain C ties a0/a2 in sched1 and moves a0 first (retail a2 first, a0 in the jal slot) */
                register void *r6 __asm__("$6") = po = &origin;
                register s32 r5 __asm__("$5") = *(s16 *)(p + 0x762) ? 18 : 17;
                __asm__ volatile("" : "+r"(r6), "+r"(r5));
                func_003C2F58(m, r5, r6);
            }
            extra2 = func_00382348(*(u8 **)(p + 0x75C));
            target = *(V4_003C6388 *)(*(u8 **)(p + 0x75C) + 0x10);
            if (extra2 != 0) {
                target.z += extra2[4];
            }
            vec_sub_ab(&direction, &target, po);
            func_0038CF68(&direction, &direction, 0.5f);
            shot = 10.0f;
            if (func_L01_0041A4F0() != 0) {
                shot = (level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0 ? annihilation_alt_damage_scale_us : challenge_damage_scale_by_level_us[level_current_us]) * shot;
            }
            func_003A52A0(3, 0, m);
            vehicle_bullet_spawn(m, po, &direction, 0x10000, shot);
            *(s16 *)(p + 0x716) = 10;
            *(u8 *)(p + 0x7AE) = 1;
            *(u16 *)(p + 0x762) ^= 1;
        }
    } else {
        accel = 200.0f;
        speed = 5000.0f;
        limit = 60.0f;
        *(s16 *)(p + 0x760) = *(s16 *)(p + 0x760) - 1;
        if (*(s16 *)(p + 0x760) <= 0) {
            turn = func_003824E0(-1.5707964f, 1.5707964f);
            if (turn > -0.5f && turn <= 0.0f) {
                turn = -0.5f;
            } else if (turn < 0.5f && turn > 0.0f) {
                turn = 0.5f;
            }
            *(f32 *)(p + 0x764) = func_0038DAB8(*(f32 *)(p + 0x764), turn);
            *(s16 *)(p + 0x760) = func_00382498(30, 300);
        }
        *(f32 *)(p + 0x770) = func_0038DAB8(*(f32 *)(p + 0x770), 0.0581776462f);
        turn = func_0038D098(*(f32 *)(p + 0x770)) * 0.019f;
        *(f32 *)(p + 0x764) += turn;
    }
    func_L01_00448728(p + 0x724, *(f32 *)(p + 0x764), p + 0x76C,
                      (accel * 0.017453292f) * 0.000277777785f,
                      (speed * 0.017453292f) * 0.000277777785f,
                      (limit * 0.017453292f) * 0.0166666675f, 0);
    yaw = func_0038DB00(*(f32 *)(p + 0x724), *(f32 *)(m + 0xF8));
    func_0038D750(p + 0x570, 2, yaw);
}
/* localdecomp:end func_L09_003C4A30 */
