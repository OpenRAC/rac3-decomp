#include "common.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L12_003D2E60 (src/levels/shared/L12_003D2E60.c): func_003BE4F0's last argument 10 where PAL passes 8, $gp data 0x40 higher */
/* localdecomp:start func_L12_003D1258 */
typedef struct {
    u8 pad0[0x19E0];
    u8 *f19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    s32 f25C0;
} TurretHeroView;
typedef struct {
    u8 pad0[0x140];
    s32 f140;
    u8 pad144[0x160 - 0x144];
    u8 f160[0x1C8 - 0x160];
    f32 f1C8;
    u8 pad1CC[0x1E0 - 0x1CC];
    u8 f1E0[0x240 - 0x1E0];
    f32 f240;
    u8 pad244[0x274 - 0x244];
    f32 f274;
    f32 f278;
} TurretAimVars;

typedef struct {
    u8 pad0[0x40];
    f32 f40;
    u8 pad44[0x130 - 0x44];
    u8 b130[0x10];
    s32 w140;
    u8 pad144[0x270 - 0x144];
    s32 w270;
    f32 f274;
    f32 f278;
    f32 f27C;
} TurretVars;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[4];
    u8 b20;
    u8 pad21[0x60 - 0x21];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    TurretVars *p68;
} TurretMoby;

extern TurretHeroView D_001A4BE0_003D1258;
extern s32 turret_l12_open_delay_frames_us;
extern s32 turret_l12_scan_frames_min_us;
extern s32 turret_l12_scan_frames_max_us;
extern f32 turret_l12_aim_error_degrees_us;
extern f32 turret_l12_scan_pitch_min_us;
extern f32 turret_l12_scan_pitch_max_us;
extern f32 turret_l12_near_range_us;
extern s32 turret_l12_aim_frames_us;
extern s32 turret_l12_refire_frames_us;
extern s32 turret_l12_vehicle_aim_frames_us;
extern s32 turret_l12_vehicle_refire_frames_us;
__asm__(".extern D_L12_001DEF20, 4");
__asm__(".extern D_L12_001DEF28, 4");
__asm__(".extern D_L12_001DEF2C, 4");
__asm__(".extern D_L12_001DEF38, 4");
__asm__(".extern D_L12_001DEF44, 4");
__asm__(".extern D_L12_001DEF48, 4");
__asm__(".extern D_L12_001DEF50, 4");
__asm__(".extern D_L12_001DEF5C, 4");
__asm__(".extern D_L12_001DEF60, 4");
__asm__(".extern D_L12_001DEF64, 4");
__asm__(".extern D_L12_001DEF68, 4");
extern s32 turret_l12_setup_vars(u8 *, u8 *);
extern s32 turret_l12_check_hits(u8 *, u8 *);
extern void turret_l12_delete(u8 *, s32);
extern s32 turret_l12_find_target(s32, u8 *, s32);
extern void turret_l12_aim_joints_us(u8 *, TurretAimVars *);
extern void turret_l12_track_target(u8 *, u8 *);
extern void turret_fire(u8 *, u8 *);
extern s32 moby_state_entered(void *);
extern void func_003BDA38(void *, s32, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_00388398(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 dist2_xy(void *, void *);
extern f32 rand_range_signed(f32, f32);

void turret_update(TurretMoby *a) {
    TurretVars *s;
    f32 v[4];

    s = a->p68;
    if (a->b20 == 0 && turret_l12_setup_vars((u8 *)a, (u8 *)s) == 0) {
        return;
    }
    if (turret_l12_check_hits((u8 *)a, (u8 *)s) == 0) {
        turret_l12_delete((u8 *)a, 1);
        return;
    }
    switch (a->b20) {
    case 1:
        if (moby_state_entered(a) != 0) {
            func_003BDA38(a, 2, v);
            s->f40 = v[2] - a->f18;
            s->w270 = 0;
        }
        if (turret_l12_find_target((s32)a, (u8 *)s, 0) != 0) {
            if (s->w270 != 0) {
                if (func_00388398(&s->w270) != 0) {
                    func_003BE4F0(a, 1, 0, 10);
                    moby_set_state(a, 2, -1);
                }
            } else {
                s->w270 = turret_l12_open_delay_frames_us;
            }
        }
        break;
    case 2:
        func_003BDA38(a, 2, v);
        s->f40 = v[2] - a->f18;
        if ((a->b60 & 2) != 0) {
            func_003BE4F0(a, 2, 0, 10);
            if (turret_l12_find_target((s32)a, (u8 *)s, 1) != 0) {
                s->w270 = (s->w140 == D_001A4BE0_003D1258.f25C0 && D_001A4BE0_003D1258.f19E0 != 0 && *(s16 *)(D_001A4BE0_003D1258.f19E0 + 0xAA) == 0x1A17)
                              ? turret_l12_vehicle_aim_frames_us
                              : turret_l12_aim_frames_us;
                moby_set_state(a, 5, -1);
            } else {
                moby_set_state(a, 4, -1);
            }
        }
        break;
    case 3:
        func_003BDA38(a, 2, v);
        s->f40 = v[2] - a->f18;
        if ((a->b60 & 2) != 0) {
            func_003BE4F0(a, 0, 0, 10);
            moby_set_state(a, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a) != 0) {
            s->f274 = func_0037E2A8();
            s->f278 = func_0037E250(turret_l12_scan_pitch_min_us * 0.017453292f, turret_l12_scan_pitch_max_us * 0.017453292f);
            s->w270 = func_0037E208(turret_l12_scan_frames_min_us, turret_l12_scan_frames_max_us);
        }
        if (func_00388398(&s->w270) != 0) {
            if (turret_l12_find_target((s32)a, (u8 *)s, 1) != 0) {
                s->w270 = turret_l12_aim_frames_us;
                moby_set_state(a, 5, -1);
            } else if (turret_l12_find_target((s32)a, (u8 *)s, 0) != 0) {
                s->f274 = func_0037E2A8();
                s->f278 = func_0037E250(turret_l12_scan_pitch_min_us * 0.017453292f, turret_l12_scan_pitch_max_us * 0.017453292f);
                s->w270 = func_0037E208(turret_l12_scan_frames_min_us, turret_l12_scan_frames_max_us);
            } else {
                func_003BE4F0(a, 4, 0, 10);
                moby_set_state(a, 3, -1);
            }
        } else if (D_001A4BE0_003D1258.f19E0 != 0 && *(s16 *)(D_001A4BE0_003D1258.f19E0 + 0xAA) == 0x1A17 && turret_l12_find_target((s32)a, (u8 *)s, 1) != 0) {
            s->w270 = (s->w140 == D_001A4BE0_003D1258.f25C0) ? turret_l12_vehicle_aim_frames_us : turret_l12_aim_frames_us;
            moby_set_state(a, 5, -1);
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            if (dist2_xy((u8 *)a + 0x10, s->b130) < turret_l12_near_range_us * turret_l12_near_range_us) {
                s->f27C = rand_range_signed(turret_l12_aim_error_degrees_us * 0.75f * 0.017453292f, turret_l12_aim_error_degrees_us * 0.017453292f);
            } else {
                s->f27C = 0.0f;
            }
        }
        if (func_00388398(&s->w270) != 0) {
            if (turret_l12_find_target((s32)a, (u8 *)s, 1) != 0) {
                moby_set_state(a, 6, -1);
            } else {
                moby_set_state(a, 4, -1);
            }
        } else if (turret_l12_find_target((s32)a, (u8 *)s, 1) != 0) {
            turret_l12_track_target((u8 *)a, (u8 *)s);
        }
        break;
    case 6:
        if (moby_state_entered(a) != 0) {
            func_003BE4F0(a, 3, 0, 1);
            turret_fire((u8 *)a, (u8 *)s);
        }
        if ((a->b60 & 2) != 0) {
            if (s->w140 == D_001A4BE0_003D1258.f25C0 && D_001A4BE0_003D1258.f19E0 != 0 && *(s16 *)(D_001A4BE0_003D1258.f19E0 + 0xAA) == 0x1A17) {
                s->w270 = turret_l12_vehicle_refire_frames_us;
            } else {
                s->w270 = turret_l12_refire_frames_us;
            }
            func_003BE4F0(a, 2, 0, 1);
            moby_set_state(a, 5, -1);
        }
        break;
    }
    turret_l12_aim_joints_us((u8 *)a, (TurretAimVars *)s);
}
/* localdecomp:end func_L12_003D1258 */
