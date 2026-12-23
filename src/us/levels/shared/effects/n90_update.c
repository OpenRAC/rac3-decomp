#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00323368 (src/levels/shared/L01_00322F80.c). */
#include "common.h"

typedef struct { u8 pad[80]; s32 idx; } HydraSoundVars;
typedef struct { u8 pad[104]; HydraSoundVars *sub; } HydraSoundMoby;

extern s32 D_L01_001DC93C;
extern u8 zero_vector_us_l01[8];
extern f32 func_0037E250(f32, f32);
extern s32 func_L01_00424CB0(void *pos, f32 radius, f32 x, f32 r, f32 g, f32 b);
extern void func_L01_00323120(f32 *muzzle, u8 *zero, f32 charge);
extern void func_L01_00323080(f32 *muzzle);
#include "vu0.h"
extern void fe_func_00382580(void *, f32, f32);
extern void func_00388830(f32 *, s32, f32);
extern void func_L01_004735F0(void *, void *, s32, f32);
extern u8 zero_vector_us_l01[8];
extern u8 *D_L01_00221208[];
extern s32 fe_func_00382468(s32);
extern f32 func_L01_00443A18(f32, f32);
extern u8 *func_L01_0046A610(f32 *pos, u8 *velocity, s32 life, s32 alpha, s32 rgb, s32 spin,
                             f32 size, f32 growth, f32 f14, f32 f15, f32 f16);
extern u8 sound_slots_base_us[];
extern void fe_func_003A4F28(s32);


/* localdecomp:start func_L01_00322E68 */
#include "vu0.h"
typedef struct {
 u8 pad0[0xBD8]; u8 *lockTarget;
 u8 padBDC[0x1210-0xBDC]; s32 fireButton;
 u8 pad1214[0x1220-0x1214]; s32 handTicks;
 u8 pad1224[0x1430-0x1224]; u8 *target;
 u8 pad1434[0x16B0-0x1434]; s32 f16B0;
 u8 pad16B4[0x16D4-0x16B4]; s32 f16D4; s32 f16D8;
 u8 pad16DC[0x25C0-0x16DC]; u8 *moby; s32 state;
 u8 pad25C8[0x25E9-0x25C8]; u8 firing;
 u8 pad25EA[3]; u8 noFiring;
 u8 pad25EE[0x28BC-0x25EE]; s32 aimingWait;
} N90HeroView;
extern N90HeroView hero_us;
extern vu0_v4 D_L01_001E2A40_00322E68;
extern u8 *hero_pad_us;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00323368;
extern s32 game_mode_current_us;
extern s32 n90_fire_delay_us;
extern s32 n90_held_shot_count_us;
extern s32 n90_empty_sound_pending_us;
extern s32 D_L01_001DCA40_00322E68;
__asm__(".extern D_L01_001DCA40_00322E68, 4");
extern f32 n90_left_muzzle_offset_us;
extern f32 n90_right_muzzle_offset_us;
__asm__(".extern D_L01_001DC9E0, 4");
__asm__(".extern D_L01_001DC9F0, 4");
extern V_00323368 camera_forward_us;
extern u8 D_L01_002AEA10_00322E68[];
/* hydra_gun_update: aim the Spitting Hydra at the locked target each frame and fire on the button. */
void n90_update_us(u8 *m) {
    extern void n90_muzzle_draw();
    extern u8 *AcquireEntitySlot(u8 *, s32, s32 *);
    extern u8 *align_l01_up_16(u8 *);
    extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
    extern void timer_tick_seconds(void *);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void target_mark_draw(void *, u8 *, s32);
    extern f32 func_003887C8(void *, void *);
    extern f32 func_00389380(f32, f32);
    extern s32 crosshair_colour_us(f32, f32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim_us(s32, u8 *);
    extern void func_003BE4F0(u8 *, s32, s32, s32);
    extern s32 rumble_start(void *, s32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0039FE80(s32, s32, u8 *);
    extern u8 *entity_slot_data(s32, s32);
    extern void func_L01_004FC518_00322E68(s32, s32);
    extern void n90_bullet_spawn_us(void *, u8 *, u8 *);
    extern void draw_callback_add(void *, u8 *);
    extern void n90_muzzle_flames_spawn(u8 *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern s32 rumble_step_active(s32, s32);
    extern void reticle_marker_add(s32, u8 *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    V_00323368 sp0, sp10, sp20;
    u8 *vars = *(u8 **)(m + 0x68);
    u8 *obj;
    u8 *P;
    u8 *hero;
    s32 idx;
    s32 found, i;
    f32 f20;
    if (m[0x20] == 0) {
        m[0x30] = 0xFF;
        n90_held_shot_count_us = 0;
        *(s16 *)(vars + 0x58) = -1;
        m[0x20] = 1;
        idx = (s32)AcquireEntitySlot(m, 0, &found);
        *(s16 *)(vars + 0x5A) = idx;
        if (found == 0) {
            u8 *p = entity_slot_data(*(s16 *)(m + 0xAA), (s16)idx);
            s32 v = (s32)align_l01_up_16(p + 0x40);
            for (i = 0; i < 16; i++) {
                *(s32 *)(p + i * 4) = v;
                v += 0x280;
            }
        }
    }
    if (hero_us.state == 1) func_L01_004FC518_00322E68(0x1D, 1);
    if (m[0x42] == m[0x43]) {
        if (m[0x60] & 2) moby_anim_blend_flags(m, 1, 0, 2, 0);
    }
    timer_tick_seconds(vars + 0x50);
    func_003888C8(&sp0, &n90_left_muzzle_offset_us, m + 0xC0);
    vec_add_ab(&sp0, &sp0, (V_00323368 *)(m + 0x10));
    *(V_00323368 *)(vars + 0x10) = sp0;
    func_003888C8(&sp10, &n90_right_muzzle_offset_us, m + 0xC0);
    vec_add_ab(&sp10, &sp10, (V_00323368 *)(m + 0x10));
    *(V_00323368 *)(vars + 0x20) = sp10;
    func_00388830(vars + 0x40, m + 0xD0, -20.0f);
    func_00388830(vars + 0x30, hero_us.moby + 0xC0, 1.0f);
    obj = gun_target(vars + 0x10, vars + 0x30, 0.052359879f, 0.052359879f, 35.0f, 0.7853982f, 0.610865235f, 0);
    if (obj) {
        target_mark_draw(&sp20, obj, 0);
        vec_sub_ba((V_00323368 *)(vars + 0x30), &sp20, (V_00323368 *)(vars + 0x10));
        func_00388830(vars + 0x30, vars + 0x30, 20.0f);
        vec_add_ab((V_00323368 *)vars, (V_00323368 *)(vars + 0x30), &sp0);
        if (hero_us.state != 0x1D && hero_us.f16B0 == 0) {
            f20 = func_003887C8(&D_L01_001E2A40_00322E68, &sp20) / 150.0f;
            *(f32 *)(vars + 0x5C) = func_00389380(*(f32 *)(vars + 0x5C), 0.0349065848f);
            f20 = f20 * 0.65f;
            reticle_marker_add(0, m, 0xFF0FFF0F, &sp20, 0x26, -1, 4,
                              fabs_asm(0.9f - f20), -*(f32 *)(vars + 0x5C), 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            hero_us.lockTarget = obj;
        }
    }
    if (hero_us.state == 0x1D || hero_us.f16B0 != 0) {
        func_00388830(vars + 0x30, &camera_forward_us, 20.0f);
        vec_add_ba((V_00323368 *)vars, (V_00323368 *)(vars + 0x30), &sp0);
        reticle_marker_add(0, m, crosshair_colour_us(0.99f, 150.0f), 0, 0x56, -1, 4,
                          0.75f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        hero_us.lockTarget = obj;
    } else {
        if (!obj) {
            func_00388830(vars + 0x30, hero_us.moby + 0xC0, 20.0f);
            vec_add_ab((V_00323368 *)vars, (V_00323368 *)(vars + 0x30), &sp0);
        }
        hero_us.f16D4 = 0;
        hero_us.f16D8 = 0;
    }
    if ((hero_us.noFiring == 0 && game_mode_current_us == 0 && hero_us.handTicks >= 0x17 && m[0x42] < 2
         && (*(s32 *)((u8 *)hero_pad_us + 0x1A0) & hero_us.fireButton))
        || ((*(s32 *)((u8 *)hero_pad_us + 0x1A0) & 8) && hero_us.state == 0x1D)) {
        /* one shot more and the 17-frame hold; the do-while block keeps retail's order (it forms
           &`n90_fire_delay_us` only after both stores) */
        do {
            n90_held_shot_count_us = n90_held_shot_count_us + 1;
            *(s32 *)(vars + 0x54) = 0x14;
        } while (0);
        if (func_00388398((s32)&n90_fire_delay_us)) {
            if (ammo_use(-1, 1)) {
                f20 = 3.0f;
                hero_fire_anim_us(-1, (u8 *)hero_pad_us);
                *(f32 *)(m + 0x48) = f20;
                if (m[0x43] != 2) func_003BE4F0(m, 2, 0, 0);
                *(f32 *)(m + 0x48) = f20;
                n90_empty_sound_pending_us = 1;
                *(s16 *)(vars + 0x58) = (s16)rumble_start(D_L01_002AEA10_00322E68, 0);
                func_00388830(&sp20, vars + 0x30, func_0037E250(60.0f, 80.0f) * 0.0166666675f);
                func_0039FE80(3, 0, m);
                if (D_L01_001DCA40_00322E68) {
                    n90_bullet_spawn_us(vars + 0x20, m, obj);
                    D_L01_001DCA40_00322E68 = 0;
                } else {
                    n90_bullet_spawn_us(vars + 0x10, m, obj);
                    D_L01_001DCA40_00322E68 = 1;
                }
                n90_fire_delay_us = 10;
                draw_callback_add(n90_muzzle_draw, m);
                n90_muzzle_flames_spawn(m);
            } else {
                if ((*(s32 *)((u8 *)hero_pad_us + 0x1A4) & hero_us.fireButton) || n90_empty_sound_pending_us == 1) {
                    func_0039FE80(4, 0, m);
                    n90_empty_sound_pending_us = 0;
                }
            }
        }
    } else {
        s32 t;
        hero_fire_stop();
        t = *(s32 *)(vars + 0x54);
        n90_fire_delay_us = 0;
        if (t <= 0) n90_held_shot_count_us = 0;
    }
    if ((*(s32 *)((u8 *)hero_pad_us + 0x1A0) & hero_us.fireButton) == 0 || ammo_get(-1) == 0
        || hero_us.firing == 0) {
        if (*(s16 *)(vars + 0x58) < 0) return;
        rumble_stop(*(s16 *)(vars + 0x58), 0);
        *(s16 *)(vars + 0x58) = -1;
    }
    {
        s32 h = *(s16 *)(vars + 0x58);
        if (h > 0) {
            if (rumble_step_active(h - 1, 0) == 0) *(s16 *)(vars + 0x58) = -1;
        }
    }
}
/* localdecomp:end func_L01_00322E68 */
