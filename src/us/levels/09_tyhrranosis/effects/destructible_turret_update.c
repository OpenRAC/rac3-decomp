#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L09_003CA908 */
/* from the NTSC-U draft of its twin `destructible_turret_update` */
typedef int V4_003CA908 __attribute__((mode(TI)));
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern void hover_vehicle_dismount_hero_us(void *);
extern void hero_change_state_tyhrranosis_us(s32, s32);
extern s32 func_003883C8(void *);
extern s32 func_00388398(void *);
extern void camera_flythrough_start(void *);
extern void moby_explosions_spawn(u8 *, s32, f32, f32, f32, f32, s32, s32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_L01_0044ED60(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void func_0039FE80(s32, s32, void *);
extern s32 challenge_mode_active(void);
extern void func_L01_0032FE90(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void flag_vendor_item(void *);
extern void objective_report(void *, s32, s32, s32);
extern void func_003BDA38(void *, s32, void *);
extern f32 func_00388A28(f32, f32);
extern float func_00388960(float);
extern float func_00388978(float);
extern void enemy_streak_shot_spawn_us(void *, void *, void *, f32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00389468(f32, f32);
extern void angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern void class_sounds_stop(s32, void *);
extern s32 level_current_us, D_001D545C_sda;
extern u8 progress_flags_us[], zero_vector_tyhrranosis_us[8];
typedef struct { u8 a[0x1DC]; s16 timer; u8 b[0x1802]; void *obj; } DestructibleTurretHero;
extern DestructibleTurretHero hero_us;
typedef struct { u8 a[0x20]; f32 x; s32 b, c, d; } TurretCameraShake;
extern TurretCameraShake camera_transform_tyhrranosis_us;
extern s16 D_001A4DBC[];
extern u8 annihilation_alt_scale_flag_us[];
extern f32 D_001DAA30_sda, challenge_damage_scale_by_level_us[];
extern u8 *moby_array_base_tyhrranosis_us;
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_001D545C_sda, 4");
__asm__(".extern D_001DAA30_sda, 4");
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_L09_001E2C00, 16");

void destructible_turret_update(u8 *m) {
    u8 pos[16] __attribute__((aligned(16)));
    u8 vel[16] __attribute__((aligned(16)));
    u8 *p;
    s32 active;
    f32 t;
    if (!level_chunk_is_current_at(m + 0x10)) return;
    active = 1;
    p = *(u8 **)(m + 0x68);
    switch (m[0x20]) {
    case 0:
        m[0x30] = 255;
        if (!moby_state_entered(m)) {
            if (progress_flags_us[m[0xB0] + (level_current_us << 4)] & 0x80) {
                *(u16 *)(m + 0x34) |= 0x41;
                moby_set_state(m, 6, -1);
            } else moby_set_state(m, 1, -1);
        } else *(f32 *)(p + 0x10) = *(f32 *)(m + 0xF8);
        return;
    case 2:
        if (moby_state_entered(m)) {
            *(s16 *)(p + 8) = 60;
            if (hero_us.obj) hover_vehicle_dismount_hero_us(hero_us.obj);
            hero_us.timer = 60;
            hero_change_state_tyhrranosis_us(116, 1);
        }
        if (func_003883C8(p + 8)) {
            camera_flythrough_start(*(void **)p);
            moby_set_state(m, 3, -1);
        }
        break;
    case 3: {
        f32 y;
        s32 n;
        if (moby_state_entered(m)) {
            *(s16 *)(p + 8) = 120;
            D_001A4DBC[0] = 120;
        }
        if (*(s16 *)(p + 8) % 20 == 0) moby_explosions_spawn(m, 10, 7.0f, 2.0f, 4.0f, 1.0f, 128, 2);
        if (func_003883C8(p + 8)) {
            camera_transform_tyhrranosis_us.c = 45;
            camera_transform_tyhrranosis_us.x = 0.8f;
            camera_transform_tyhrranosis_us.d = 0;
            *(u16 *)(m + 0x34) |= 0x41;
            *(s32 *)(m + 0x98) = 0;
            y = func_0037E250(10, 20);
            n = func_0037E208(90, 150);
            func_L01_0044ED60(m, 0x1FFF, zero_vector_tyhrranosis_us, 2.0f, 3.0f, 5.0f, 7.0f, 255, 6.0f, y, n, 0, 0, 35, 1.0f, 1.0f, 0, 3);
            moby_spawn_at_moby(m, 0x1EF4, 0);
            func_0039FE80(0, 16, m);
            func_0039FE80(3, 16, m);
            *(s16 *)(p + 8) = 130;
            D_001A4DBC[0] = 180;
            m[0xBC] = 0;
            *(V4_003CA908 *)pos = *(V4_003CA908 *)(m + 0x10);
            *(f32 *)(pos + 8) += 7;
            if (challenge_mode_active()) {
                s32 index = D_001D545C_sda;
                if (index != 7 || !annihilation_alt_scale_flag_us[0]) t = challenge_damage_scale_by_level_us[index] * 30;
                else t = D_001DAA30_sda * 30;
            } else t = 30;
            func_L01_0032FE90(pos, 8, 0, 30, 20, 20, 20, 15, 4, 0, t, 15, 0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            active = 0;
            moby_set_state(m, 4, -1);
        }
        break;
    }
    case 4:
        if (m[0xBC] == 0) {
            if (*(s16 *)(p + 8) % 3 == 0) moby_explosions_spawn(m, 10, 10.0f, 4.0f, 4.0f, 1.0f, 128, 2);
            if (func_003883C8(p + 8)) {
                *(s16 *)(p + 8) = 50;
                m[0xBC] = 1;
            }
        } else if (m[0xBC] == 1) {
            if (func_003883C8(p + 8)) moby_set_state(m, 5, -1);
        }
        active = 0;
        break;
    case 5:
        D_001A4DBC[0] = 30;
        hero_change_state_tyhrranosis_us(0, 1);
        if (*(s32 *)(p + 4) != -1) {
            flag_vendor_item(*(void **)p);
            objective_report(moby_array_base_tyhrranosis_us + (*(s32 *)(p + 4) << 8), *(s32 *)(p + 12), m[0xB0], *(s32 *)(p + 0x20));
        }
        active = 0;
        moby_set_state(m, 6, -1);
        break;
    case 6:
        *(u16 *)(m + 0x34) |= 2;
        active = 0;
        break;
    }
    if (active) {
        if (func_003883C8(p + 10)) {
            f32 x, z;
            *(s16 *)(p + 10) = func_0037E208(45, 80);
            func_003BDA38(m, 0, pos);
            x = func_00388960(func_00388A28(*(f32 *)pos - *(f32 *)(m + 16), *(f32 *)(pos + 4) - *(f32 *)(m + 20)));
            x *= func_0037E250(62, 66) * 0.0166666675f;
            *(f32 *)vel = x;
            z = func_00388978(func_00388A28(*(f32 *)pos - *(f32 *)(m + 16), *(f32 *)(pos + 4) - *(f32 *)(m + 20)));
            z *= func_0037E250(62, 66) * 0.0166666675f;
            *(f32 *)(vel + 4) = z;
            *(s32 *)(vel + 8) = 0;
            func_0039FE80(1, 0, m);
            enemy_streak_shot_spawn_us(m, vel, pos, 0, 0);
        }
        if (func_00388398(p + 0x1C)) {
            *(s32 *)(p + 0x1C) = (s32)(func_0037E208(5, 10) * 60.0f);
            *(f32 *)(p + 0x14) = func_00389380(*(f32 *)(p + 0x10), rand_range_signed(10, 40) * 0.0174532924f);
        }
        angle_approach(m + 0xF8, p + 0x18, *(f32 *)(p + 0x14), 0.000277777785f, 0.000277777785f, 0.0833333358f, 0);
        if (func_00389468(*(f32 *)(m + 0xF8), *(f32 *)(p + 0x14)) > 0.0349065848f) {
            if (moby_substate_entered(m)) func_0039FE80(2, 4, m);
        } else {
            m[0xBE] &= 0xFD;
            class_sounds_stop(2, m);
        }
    } else class_sounds_stop(2, m);
}
/* localdecomp:end func_L09_003CA908 */
