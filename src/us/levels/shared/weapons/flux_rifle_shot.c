#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00345C08 (src/levels/shared/L01_00344C70.c). */
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_00345350 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00345C08;
extern u8 item_weapon_rows_us[];
typedef struct {
    u8 p0[0x6F0];
    u8 f6F0;
    u8 p6F1[0x4E7];
    s32 fBD8;
    u8 pBDC[0x634];
    s32 f1210;
    u8 p1214[0x10];
    s32 f1224;
    u8 p1228[0x208];
    s32 f1430;
    u8 p1434[0x27C];
    s32 f16B0;
    u8 p16B4[0xF0C];
    void *f25C0;
    s32 f25C4;
    u8 p25C8[0x1D];
    u8 f25E5;
    u8 p25E6[0x3];
    u8 f25E9;
    u8 p25EA[0x3];
    u8 f25ED;
    u8 p25EE[0x286];
    s16 f2874;
    u8 p2876[0x46];
    s32 f28BC;
} GS_4BE0;
extern u8 hero_us[];
extern struct WeaponRow D_L01_002C5640_00345350[];
extern u8 camera_matrix_us[];
extern u8 camera_transform_us[];
extern u8 gun_target_now_us[];
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));

extern s32 carry_platform_us;
void flux_rifle_shot_us(void *arg) {
    u8 *self = arg;
    extern void func_003BDA38(s32, s32, void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_00388730(void *, void *);
    extern s32 light_add(f32, f32, void *, s32);
    extern void aim_bend_to_point(void *, void *, f32, f32, f32);
    extern void aim_at_target(u8 *, void *, void *, f32);
    extern void ball_damage_pushed(u8 *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern u8 *flux_shot_spawn_us(u8 *, u8 *, s32, s32);
    extern void flux_scope_beam_spawn_us(u8 *, void *, void *, void *, s32, s32, s32, f32);
    extern void func_0037E2F0(void *, f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
    extern u8 *particle_spawn_sparkle(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);
    extern u8 *particle_spawn_burst(u8 *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
    Vec_00345C08 q10, q20, q30, q40, q50;
    u8 *v = *(u8 **)(self + 0x68);
    u8 *fp, *t, *r;
    f32 f20, f;
    s32 mode, w, tier;
    s32 c16, c17;

    f20 = (*(struct WeaponRow *)((u8 *)D_L01_002C5640_00345350 + item_weapon_rows_us[0x6F] * 0xF0)).shot_speed * 0.0166666675f;
    if ((*(GS_4BE0 *)&hero_us).f2874 == 1) {
        func_003BDA38((s32)self, 1, &q10);
        func_00388830(&q20, self + 0xD0, -f20);
    } else if ((*(GS_4BE0 *)&hero_us).f16B0 != 0) {
        func_003BDA38((s32)self, 1, &q10);
        func_00388830(&q20, camera_matrix_us, f20);
    } else {
        func_003BDA38((s32)self, 1, &q10);
        func_00388830(&q20, &(*(GS_4BE0 *)&hero_us).f6F0, f20);
    }
    fp = (u8 *)&q20;
    mode = 0;
    *(s32 *)(v + 0x10) = light_add(10.0f, 0.0f, &q10, 0xFF0000FF);
    *(s32 *)(v + 0x14) = 30;
    w = (*(GS_4BE0 *)&hero_us).f25C4;
    if (w == 1 || w == 0x1D) {
        if ((*(GS_4BE0 *)&hero_us).f25E5 != 0) {
            mode = 2;
            aim_bend_to_point(fp, &q10, f20, 128.0f, 0.3490658402442932f);
            goto have_flag;
        }
    }
    if ((*(GS_4BE0 *)&hero_us).fBD8 != 0) aim_at_target((u8 *)(*(GS_4BE0 *)&hero_us).fBD8, &q10, fp, f20);
have_flag:
    if (carry_platform_us != 0) {
        t = *(u8 **)(v + 0x2C);
        if ((t != 0 && (*(GS_4BE0 *)&hero_us).f16B0 != 0) ||
            ((*(GS_4BE0 *)&hero_us).fBD8 != 0 && (*(GS_4BE0 *)&hero_us).f16B0 == 0)) {
            if (t != 0) q30 = *(Vec_00345C08 *)(t + 0x10);
            else q30 = *(Vec_00345C08 *)gun_target_now_us;
            vec_sub_ab(&q40, &q30, &q10);
            func_00388830(&q50, fp, 1.0f);
            f = func_00388730(&q50, &q40);
            func_003886E8(fp, &q50, f + 3.0f);
            mode = 2;
        }
    }
    func_003886E8(&q30, self + 0xD0, -1.5f);
    vec_add_ab(&q30, &q30, self + 0x10);
    func_003886E8(&q40, self + 0xC0, 0.2750000059604645f);
    vec_add_ab(&q30, &q30, &q40);
    ball_damage_pushed(self, &q10, 0x10000, 0, 1, 0, 1.5f, (*(struct WeaponRow *)((u8 *)D_L01_002C5640_00345350 + item_weapon_rows_us[0x6F] * 0xF0)).damage, 1.0f);
    r = flux_shot_spawn_us((u8 *)&q10, fp, *(s32 *)(v + 0x18), mode);
    if (r != 0) *(u8 **)(r + 0xB8) = self;

    w = (*(GS_4BE0 *)&hero_us).f25C4;
    if ((w != 1 && w != 0x1D) || (*(GS_4BE0 *)&hero_us).f25E5 == 0) {
        c16 = 0xBF204080;
        c17 = 0xBF2040A0;
        tier = (*(struct WeaponRow *)((u8 *)D_L01_002C5640_00345350 + item_weapon_rows_us[0x6F] * 0xF0)).level;
        if (tier == 0) {
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    func_0037E2F0(&q50, 0.0833333358f, 0.166666672f);
                    particle_spawn_moving_ray(&q10, &q50, func_0037E208(10, 25), 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0x80408020, 0xFF00, 0, 0);
            }
            }
            c16 = 0xBF408020;
            c17 = 0xBF406020;
        }
        if ((*(struct WeaponRow *)((u8 *)D_L01_002C5640_00345350 + item_weapon_rows_us[0x6F] * 0xF0)).level == 1) {
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    func_0037E2F0(&q50, 0.0833333358f, 0.166666672f);
                    particle_spawn_moving_ray(&q10, &q50, func_0037E208(10, 25), 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0x80804020, 0xFF0000, 0, 0);
            }
            }
            c16 = 0xBF804020;
            c17 = 0xBF604020;
        }
        if ((*(struct WeaponRow *)((u8 *)D_L01_002C5640_00345350 + item_weapon_rows_us[0x6F] * 0xF0)).level == 2) {
            c16 = 0xBF804020;
            c17 = 0xBF204080;
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    func_0037E2F0(&q50, 0.0833333358f, 0.166666672f);
                    particle_spawn_moving_ray(&q10, &q50, func_0037E208(10, 25), 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1432A0, 0xFF, 0, 0);
            }
            }
        }
        if ((*(struct WeaponRow *)((u8 *)D_L01_002C5640_00345350 + item_weapon_rows_us[0x6F] * 0xF0)).level == 3) {
            c16 = 0xBF204080;
            c17 = 0xBF2040A0;
            {
            s32 cnt;
            for (cnt = 0; cnt < 12; cnt++) {
                    func_0037E2F0(&q50, 0.0833333358f, 0.166666672f);
                    particle_spawn_moving_ray(&q10, &q50, func_0037E208(10, 25), 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1414A0, 0xFF, 0, 0);
            }
            }
        }
        if ((*(struct WeaponRow *)((u8 *)D_L01_002C5640_00345350 + item_weapon_rows_us[0x6F] * 0xF0)).level >= 4) {
            c16 = 0xBF804020;
            c17 = 0xBF604020;
            {
            s32 cnt;
            for (cnt = 0; cnt < 14; cnt++) {
                    func_0037E2F0(&q50, 0.0833333358f, 0.166666672f);
                    particle_spawn_moving_ray(&q10, &q50, func_0037E208(10, 25), 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1414A0, 0xFF, 0, 0);
            }
            }
        }
        particle_spawn_sparkle(&q10, 0xE, 5.25f, 0.10000000149011612f, c16, 2, 1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(&q10, 0xE, 3.75f, 0.10000000149011612f, c17, 2, -1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(&q10, 0xE, 2.625f, 0.10000000149011612f, 0xC0FFFFFF, 2, 1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(&q10, 0xE, 1.875f, 0.10000000149011612f, 0xB0FFFFFF, 2, -1, zero_vector_us_l01, 0.0f, 1);
        particle_spawn_burst((u8 *)&q10, 20, 1.0800000429153442f, 0.8400000333786011f, 0x46787878, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
        particle_spawn_burst((u8 *)&q10, 20, 2.0400002002716064f, 0.8400000333786011f, 0x46787878, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
        particle_spawn_burst((u8 *)&q10, 20, 2.4000000953674316f, 1.8000000715255737f, 0x2D787878, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
    } else {
            if ((*(GS_4BE0 *)&hero_us).f16B0 != 0 || w == 0x1D) {
                struct WeaponRow *row = &(*(struct WeaponRow *)((u8 *)D_L01_002C5640_00345350 + item_weapon_rows_us[0x6F] * 0xF0));
                flux_scope_beam_spawn_us(self, camera_transform_us, fp, camera_transform_us + 0x380,
                                  (row->level >= 3) ? 0x110000 : 0x10000, 0, 1, row->damage);
            }
    }
}
/* localdecomp:end func_L01_00345350 */
