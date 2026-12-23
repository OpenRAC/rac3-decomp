#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L04_003E20D0 (src/levels/shared/L04_003E20D0.c). */
#include "common.h"

/* localdecomp:start func_L04_003E0198 */
extern s32 moby_state_entered(void *);
extern s32 func_00388398(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 auto_turret_find_target(s32, u8 *, s32);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void auto_turret_aim(void *, u8 *);
extern s32 anim_frame_reached_us(void *, f32);
extern void auto_turret_fire(void *, u8 *);
extern void auto_turret_joints_update(void *, u8 *);
extern void moby_set_state(void *, s32, s32);
__asm__(".extern D_L04_001DF070, 4");
__asm__(".extern D_L04_001DF074, 4");
__asm__(".extern D_L04_001DF078, 4");
__asm__(".extern D_L04_001DF07C, 4");
__asm__(".extern D_L04_001DF084, 4");
__asm__(".extern D_L04_001DF088, 4");
__asm__(".extern D_L04_001DF09C, 4");
__asm__(".extern D_L04_001DF0A0, 4");
extern s32 auto_turret_idle_colour_us;
extern s32 auto_turret_active_colour_us;
extern s32 auto_turret_idle_time_us;
extern s32 auto_turret_spin_up_time_us;
extern s32 auto_turret_sweep_time_min_us;
extern s32 auto_turret_sweep_time_max_us;
extern f32 auto_turret_sweep_pitch_min_us;
extern f32 auto_turret_sweep_pitch_max_us;

typedef struct {
    u8 pad_0[0x60];
    s32 timer;              /* 0x60 */
    f32 unk_64;                /* 0x64 */
    f32 unk_68;              /* 0x68 */
} AutoTurretVars;

typedef struct {
    u8 pad_0[0x20];
    u8 state;               /* 0x20 */
    u8 pad_21[0x43 - 0x21];
    u8 cur_seq;             /* 0x43 */
    u8 pad_44[0x48 - 0x44];
    f32 anim_speed;         /* 0x48 */
    u8 pad_4C[0x60 - 0x4C];
    u8 anim_flags;          /* 0x60 */
    u8 pad_61[0x68 - 0x61];
    AutoTurretVars *pvar;       /* 0x68 */
    u8 pad_6C[0x78 - 0x6C];
    s32 unk_78;              /* 0x78 */
} AutoTurretMoby;

void auto_turret_update(AutoTurretMoby *a0) {
    AutoTurretVars *p = a0->pvar;
    f32 t;

    switch (a0->state) {
    case 1:
        break;
    case 2:
        if (moby_state_entered(a0))
            p->timer = auto_turret_idle_time_us;
        if (func_00388398(&p->timer)) {
            moby_set_state(a0, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(a0)) {
            p->timer = auto_turret_spin_up_time_us;
            func_003BE4F0(a0, 1, 0, 0);
            a0->anim_speed = 0.25f;
        }
        if (a0->cur_seq == 1 && (a0->anim_flags & 2))
            func_003BE4F0(a0, 2, 0, 0);
        if (func_00388398(&p->timer) && a0->cur_seq != 1) {
            a0->unk_78 = auto_turret_active_colour_us;
            p->unk_68 = auto_turret_sweep_pitch_max_us * 0.017453292f;
            moby_set_state(a0, 4, -1);
        } else {
            t = 1.0f - (f32)p->timer / (f32)auto_turret_spin_up_time_us;
            a0->unk_78 = func_003894A0(auto_turret_idle_colour_us, auto_turret_active_colour_us, t);
            p->unk_68 = t * (auto_turret_sweep_pitch_max_us * 0.017453292f);
        }
        break;
    case 4:
        if (moby_state_entered(a0)) {
            func_003BE4F0(a0, 2, 0, 6);
            p->timer = auto_turret_sweep_time_min_us;
        }
        if (auto_turret_find_target((s32)a0, (u8 *)p, 0)) {
            moby_set_state(a0, 6, -1);
        } else if (func_00388398(&p->timer)) {
            p->unk_64 = func_0037E2A8();
            p->unk_68 = func_0037E250(auto_turret_sweep_pitch_min_us * 0.017453292f, auto_turret_sweep_pitch_max_us * 0.017453292f);
            p->timer = func_0037E208(auto_turret_sweep_time_min_us, auto_turret_sweep_time_max_us);
        }
        break;
    case 5:
        break;
    case 6:
        if (moby_state_entered(a0))
            func_003BE4F0(a0, 3, 5, 6);
        if (!auto_turret_find_target((s32)a0, (u8 *)p, 1)) {
            moby_set_state(a0, 4, -1);
        } else {
            auto_turret_aim(a0, (u8 *)p);
            if (anim_frame_reached_us(a0, 0.5f))
                auto_turret_fire(a0, (u8 *)p);
        }
        break;
    }
    auto_turret_joints_update(a0, (u8 *)p);
}
/* localdecomp:end func_L04_003E0198 */
