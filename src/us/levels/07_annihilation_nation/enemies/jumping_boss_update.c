#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

extern u8 zero_vector_l07_us[] __attribute__((section(".sdata")));
extern s32 func_0037E1D8(s32);
extern s32 func_0038CB00(void *);
extern s32 func_003883C8(void *);
extern f32 func_00388800(void *, void *);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern void enemy_group_kill(void *);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);
extern void sound_stream_queue_clear(void);

/* localdecomp:start func_U_L07_003B36E0 */
extern s32 walker_step_in_place(void *);
extern s32 walker_step_facing_point(void *, void *);
extern void jumping_boss_init_us(u8 *);
extern void jumping_boss_update_common(u8 *);
extern void jumping_boss_set_state(u8 *, s32);
extern s32 fast_subtract_rotations_cf(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 fast_fmod(f32, f32);
extern s32 func_00382468(s32);
extern void moby_debris_throw(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void jumping_boss_start_attack(u8 *, s32);
extern void jumping_boss_aim_joints(u8 *);
extern f32 jumping_boss_lead_yaw(u8 *, u8 *);
extern void jumping_boss_fire_beam_us(u8 *, u8);
extern s32 jumping_boss_should_switch(u8 *, u8);
extern void jumping_boss_throw(u8 *, u8);
extern void jumping_boss_strike(u8 *);
extern void jumping_boss_leap_around(u8 *);
extern void jumping_boss_leap_to_point(u8 *);
extern void jumping_boss_thrusters(void *);
extern void jumping_boss_face(u8 *);
extern void arena_boss_flame_burst(u8 *);
extern void jumping_boss_leap_back(u8 *);
extern u8 *annihilation_moby_base_us;
extern u8 D_L07_001DE4B8[8];
__asm__(".extern D_L07_001DE4B8, 8");
extern u8 annihilation_camera_us[];

typedef struct { f32 rate; s32 pad4; s32 count; s32 phase; u8 pad10[0x10]; } CameraShake;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B4FD0;

void func_U_L07_003B36E0(u8 *obj) {
    u8 *p;
    u8 *target;
    u8 *flags;
    f32 lim;
    f32 a;
    f32 step;
    f32 f;
    s32 k;
    u8 n;
    s32 x;
    V4_003B4FD0 v;

    if (obj[0x20] == 0) {
        jumping_boss_init_us(obj);
    }
    jumping_boss_update_common(obj);
    p = *(u8 **)(obj + 0x68);
    switch (obj[0x20]) {
    case 1:
        break;
    case 2:
        walker_step_in_place(obj);
        if (func_0038CB00(p + 0x19E)) {
            jumping_boss_set_state(obj, 3);
        }
        break;
    case 3:
        jumping_boss_set_state(obj, 4);
        break;
    case 4:
        if (moby_state_entered(obj)) {
            *(u16 *)(obj + 0x34) |= 0x5000;
        }
        walker_step_facing_point(obj, *(u8 **)(p + 0x190) + 0x10);
        if (dist2_xy(*(u8 **)(p + 0x190) + 0x10, obj + 0x10) < 484.0f) {
            p[0x1AE] = 1;
            jumping_boss_set_state(obj, 5);
        }
        break;
    case 5:
        walker_step_in_place(obj);
        jumping_boss_start_attack(obj, 0);
        break;
    case 6:
        if (moby_state_entered(obj) && *(s16 *)(p + 0x328) == 0) {
            sound_stream_queue_add(2, (s32)obj, 0, 120);
            *(s16 *)(p + 0x328) = 600;
        }
        walker_step_in_place(obj);
        if (obj[0x60] & 2) {
            jumping_boss_set_state(obj, 7);
        }
        break;
    case 7:
        if (moby_state_entered(obj)) {
            if (*(s16 *)(p + 0x32A) == 0) {
                sound_stream_queue_add(14, (s32)(annihilation_moby_base_us + (*(s32 *)(p + 0x300) << 8)), 0, 120);
                *(s16 *)(p + 0x32A) = 1200;
            }
            moby_set_triggered(obj, 0);
        }
        walker_step_in_place(obj);
        jumping_boss_aim_joints(obj);
        if (dist2_xy(obj + 0x10, p + 0x80) < 64.0f) {
            jumping_boss_set_state(obj, 0x11);
        } else if (obj[0x60] & 2) {
            jumping_boss_set_state(obj, 8);
        }
        break;
    case 8:
        if (moby_state_entered(obj)) {
            *(s16 *)(p + 0x31A) = 90;
            if (p[0x321] == 5) {
                *(s16 *)(p + 0x318) = 400;
            } else {
                *(s16 *)(p + 0x318) = 600;
            }
            p[0x31C] = 6;
            p[0x31D] = func_00382468(4);
        }
        target = p + 0x80;
        walker_step_in_place(obj);
        lim = 0.5235988f;
        jumping_boss_aim_joints(obj);
        a = jumping_boss_lead_yaw(obj, target);
        step = (func_0038DBA0(*(f32 *)(obj + 0xF8), a) / lim * 0.7f + 0.3f) * 0.017453294f;
        if (obj[0x42] == 8) {
            *(f32 *)(obj + 0xF8) = func_0038DB00(*(f32 *)(obj + 0xF8), step);
            if (func_0038DB00(*(f32 *)(obj + 0xF8), a) < -0.5235988f && obj[0x43] != 7) {
                func_003C3A10(obj, 7, 0, 3);
            }
        } else if (obj[0x42] == 7) {
            *(f32 *)(obj + 0xF8) = func_0038DAB8(*(f32 *)(obj + 0xF8), step);
            if (lim < func_0038DB00(*(f32 *)(obj + 0xF8), a) && obj[0x43] != 8) {
                func_003C3A10(obj, 8, 0, 3);
            }
        }
        func_0038CB00(p + 0x31A);
        if (fast_subtract_rotations_cf(p + 0x31C)) {
            jumping_boss_fire_beam_us(obj, p[0x31D]);
            p[0x31C] = 6;
            p[0x31D] = (p[0x31D] + 1) % 4;
        }
        if (dist2_xy(obj + 0x10, p + 0x80) < 64.0f) {
            jumping_boss_set_state(obj, 0x11);
        } else if (func_0038CB00(p + 0x318) || jumping_boss_should_switch(obj, 1)) {
            *(s32 *)(p + 0xD8) &= ~0x10;
            jumping_boss_set_state(obj, 9);
        }
        break;
    case 9:
        walker_step_in_place(obj);
        if (obj[0x60] & 2) {
            jumping_boss_set_state(obj, 10);
        }
        break;
    case 10:
        walker_step_in_place(obj);
        if (obj[0x60] & 2) {
            p[0x320]++;
            if (p[0x321] == 0 || p[0x321] == 5) {
                jumping_boss_leap_around(obj);
            } else if (p[0x320] >= 2) {
                p[0x320] = 0;
                jumping_boss_leap_around(obj);
            } else {
                if (*(s16 *)(p + 0x328) == 0) {
                    sound_stream_queue_add(4, (s32)obj, 0, 120);
                    *(s16 *)(p + 0x328) = 600;
                }
                jumping_boss_set_state(obj, 12);
            }
        }
        break;
    case 11:
        walker_step_in_place(obj);
        if (obj[0x60] & 2) {
            jumping_boss_set_state(obj, 12);
        }
        break;
    case 12:
        if (moby_state_entered(obj)) {
            moby_set_triggered(obj, 0);
        }
        walker_step_in_place(obj);
        if (obj[0x60] & 2) {
            jumping_boss_set_state(obj, 13);
        }
        break;
    case 13:
        walker_step_in_place(obj);
        if (moby_state_entered(obj)) {
            p[0x31E] = 0xFF;
            *(s16 *)(p + 0x318) = 240;
            if (p[0x321] == 2) {
                *(s16 *)(p + 0x318) = 120;
            }
        }
        n = (s32)(fast_fmod(moby_anim_frame_number(obj) + 1.0f, 10.0f) * 0.5f);
        if (p[0x31E] != 0xFF && p[0x31E] != n) {
            jumping_boss_throw(obj, D_L07_001DE4B8[n]);
        }
        p[0x31E] = n;
        if (p[0x321] == 3) {
            if ((annihilation_moby_base_us + (*(s32 *)(p + 0x300) << 8))[0x20] == 1) {
                p[0x321] = 4;
                jumping_boss_set_state(obj, 14);
            } else if (func_0038CB00(p + 0x318)) {
                jumping_boss_set_state(obj, 14);
            }
        } else if (func_0038CB00(p + 0x318) || jumping_boss_should_switch(obj, 1)) {
            jumping_boss_set_state(obj, 14);
        }
        break;
    case 14:
        walker_step_in_place(obj);
        if (obj[0x60] & 2) {
            if (p[0x321] == 5) {
                jumping_boss_set_state(obj, 7);
            } else if (p[0x321] == 3) {
                jumping_boss_set_state(obj, 0x16);
            } else if (p[0x321] == 4) {
                p[0x321] = 5;
                jumping_boss_leap_back(obj);
            } else {
                jumping_boss_set_state(obj, 15);
            }
        }
        break;
    case 15:
        walker_step_in_place(obj);
        if (obj[0x60] & 2) {
            p[0x320]++;
            if (p[0x321] == 0) {
                jumping_boss_leap_around(obj);
            } else if (p[0x320] >= 2) {
                p[0x320] = 0;
                jumping_boss_leap_around(obj);
            } else {
                jumping_boss_set_state(obj, 7);
            }
        }
        break;
    case 17:
        f = moby_anim_frame_number(obj);
        if (obj[0x42] == 14 && 10.0f <= f && f <= 20.0f) {
            jumping_boss_strike(obj);
        }
        if (obj[0x60] & 2) {
            jumping_boss_leap_around(obj);
        }
        break;
    case 18:
        if (moby_state_entered(obj)) {
            *(s32 *)(p + 0xD8) &= ~0x415;
            *(u16 *)(obj + 0x34) &= 0xAFFF;
            if (0.0f < *(f32 *)(p + 0x148)) {
                *(f32 *)(p + 0x148) = 0.0f;
            }
        }
        walker_step_in_place(obj);
        if (obj[0x60] & 2) {
            jumping_boss_leap_to_point(obj);
        }
        break;
    case 19:
        if (moby_state_entered(obj)) {
            flags = p + 0xA0;
            *(s32 *)(flags + 0x38) |= 0x415;
        }
        if (obj[0x42] == 2 && 5.0f < moby_anim_frame_number(obj)) {
            jumping_boss_thrusters(obj);
            jumping_boss_face(obj);
            v = *(V4_003B4FD0 *)(obj + 0x10);
            v.z += 50.0f;
            walker_step_facing_point(obj, &v);
        } else {
            walker_step_in_place(obj);
        }
        if (obj[0x60] & 2) {
            jumping_boss_set_state(obj, 0x14);
        }
        break;
    case 20:
        if (moby_state_entered(obj)) {
            *(f32 *)(p + 0x314) = func_0038CF38(obj + 0x10, p + 0x2F0);
        }
        jumping_boss_thrusters(obj);
        jumping_boss_face(obj);
        v = *(V4_003B4FD0 *)(p + 0x2F0);
        v.z += func_0038CF38(obj + 0x10, &v) * 20.0f / *(f32 *)(p + 0x314) + 5.0f;
        if (walker_step_facing_point(obj, &v) & 0x80) {
            jumping_boss_set_state(obj, 0x15);
        }
        break;
    case 21:
        if (obj[0x42] != 4 || moby_anim_frame_number(obj) <= 15.0f) {
            jumping_boss_thrusters(obj);
            jumping_boss_face(obj);
            walker_step_facing_point(obj, p + 0x2F0);
        } else {
            if (moby_state_entered(obj)) {
                if (p[0x322] != 0x16) {
                    CameraShake *fx = (CameraShake *)annihilation_camera_us;
                    fx[1].rate = 0.05f;
                    fx[1].count = 15;
                    fx[2].rate = 0.05f;
                    fx[2].count = 15;
                    fx[1].phase = 0;
                }
                arena_boss_flame_burst(obj);
            }
            walker_step_in_place(obj);
        }
        if (obj[0x60] & 2) {
            *(s32 *)(p + 0xD8) &= ~0x415;
            if (p[0x322] == 0xFF) {
                x = p[0x31F];
                if (p[0x321] == 5) {
                    x = 1;
                } else if (p[0x321] == 1 || jumping_boss_should_switch(obj, 0)) {
                    if (x) {
                        x = 0;
                    } else {
                        x = 1;
                    }
                }
                jumping_boss_start_attack(obj, x);
            } else {
                jumping_boss_set_state(obj, p[0x322]);
            }
            if (p[0x321] == 5) {
                sound_stream_queue_add(5, (s32)obj, 0, 120);
            }
        }
        break;
    case 22:
        walker_step_in_place(obj);
        if (moby_state_entered(obj)) {
            *(s16 *)(p + 0x318) = func_00382468(120) + 240;
        }
        func_0038CB00(p + 0x318);
        if (p[0x321] == 3) {
            if ((annihilation_moby_base_us + (*(s32 *)(p + 0x300) << 8))[0x20] == 1) {
                p[0x321] = 5;
                sound_stream_queue_add(7, (s32)obj, 0, 120);
                jumping_boss_leap_back(obj);
            } else if (*(s16 *)(p + 0x318) == 0) {
                jumping_boss_set_state(obj, 12);
            }
        } else {
            k = obj[0xBC];
            if (k == 4) {
                p[0x321] = 3;
                jumping_boss_set_state(obj, 12);
                obj[0xBC] = 0;
            } else if (k == 3) {
                jumping_boss_leap_back(obj);
                obj[0xBC] = 0;
            } else if (*(s16 *)(p + 0x318) == 0) {
                if (k == 2) {
                    jumping_boss_set_state(obj, 0x17);
                    obj[0xBC] = 0;
                } else if (k == 1) {
                    jumping_boss_set_state(obj, 0x18);
                    obj[0xBC] = 0;
                }
            }
        }
        break;
    case 23:
    case 24:
        walker_step_in_place(obj);
        if (obj[0x60] & 2) {
            jumping_boss_set_state(obj, 0x16);
        }
        break;
    case 25:
        if (obj[0x60] & 2) {
            sound_stream_queue_clear();
            if (func_00382468(2)) {
                sound_stream_queue_add(0x4F, (s32)obj, 0, 120);
            } else {
                sound_stream_queue_add(0x50, (s32)obj, 0, 120);
            }
            moby_debris_throw(obj, 0x1FFF, zero_vector_l07_us, 2, 3, 0xFF, 0xB4, 0,
                3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f);
            enemy_group_kill(obj);
        }
        break;
    }
}
/* localdecomp:end func_U_L07_003B36E0 */
