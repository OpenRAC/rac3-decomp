#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003163D0 (src/levels/shared/L01_00314158.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
typedef int s128_315A60 __attribute__((mode(TI)));
typedef struct {
    f32 angle0[3], speed0[3], scale0[3];
    f32 angle1[3], speed1[3], scale1[3];
    f32 padding[2];
    s128_315A60 output0, output1;
    u8 tail[16];
} DeathEntry;
extern DeathEntry plasma_coil_arc_oscillators_us[4];
extern f32 plasma_coil_idle_charge_us;
extern void func_003BDA38(void *, s32, void *);
extern void func_00388830(f32 *, f32 *, f32);
extern void plasma_coil_gun_draw_us(u8 *);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);


/* localdecomp:start func_L01_00315FA8 */
extern vu0_v4 plasma_coil_glow_offsets_us[];
extern vu0_v4 plasma_coil_arc_center_us __attribute__((section(".sdata")));
extern f32 plasma_coil_glow_angle_a_us;
__asm__(".extern D_L01_001DC7FC, 4");
extern f32 D_L01_001DC800_00315FA8;
__asm__(".extern D_L01_001DC800_00315FA8, 4");
extern f32 plasma_coil_idle_charge_us;
__asm__(".extern D_L01_001DC7E4, 4");
typedef struct {
    u8 pad0[0x10];
    f32 f10;
} Vars_003163D0;
extern void func_003A3EF0(s32, unsigned long);
extern void func_L01_00445208_00315FA8(void *, void *, s32 *, f32, f32, f32);
extern s32 func_0013D3E0(void);
extern f32 func_00389380(f32, f32);
extern void func_003C4F30(u8 *, s32, s32 *, void *);
void wobble_oscillators_update(s32 a0, f32 *e, s32 n);
void plasma_coil_arc_draw(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls);
void plasma_coil_arc_plane_normal(u8 *object, vu0_v4 *center, f32 *out, f32 scale);
void plasma_coil_glow(s32 unused, s32 target, u32 color, s32 n, f32 scale);
void moby_joint_offset_position(u8 *obj, s32 a1, f32 *out, void *offs);
void plasma_coil_sparkles_us(vu0_v4 *position, s32 count, f32 scale);

void plasma_coil_gun_draw_us(u8 *obj) {
    extern void func_003888F0(void *, void *, void *);
    extern void func_00388758(void *, void *, void *);
    Vars_003163D0 *vars;
    vu0_v4 q[5];
    vu0_v4 o[5];
    vu0_v4 mat[4];
    vu0_v4 vE0, vF0, v100, v110;
    s32 a120;
    s32 a124;
    s32 i;

    func_003A3EF0(0x47, 0x53001);
    vars = *(Vars_003163D0 **)(obj + 0x68);
    wobble_oscillators_update((s32)obj, (f32 *)plasma_coil_arc_oscillators_us, 4);
    a120 = 0;
    func_003C4F30(obj, 1, &a120, &mat[0]);
    mat[3].w = 1.0f;
    mat[3].x = 0.0f;
    mat[3].y = 0.0f;
    mat[3].z = 0.0f;
    plasma_coil_glow_offsets_us[1].x = -func_00388960(D_L01_001DC800_00315FA8) * 0.01510000042617321f;
    plasma_coil_glow_offsets_us[1].z = func_00388960(plasma_coil_glow_angle_a_us) * 0.01489999983459711f;
    plasma_coil_glow_offsets_us[1].y = -(func_00388978(plasma_coil_glow_angle_a_us) * 0.014999999664723873f + 0.4000000059604645f);
    plasma_coil_glow_angle_a_us = func_00389380(plasma_coil_glow_angle_a_us, 0.418879062f);
    D_L01_001DC800_00315FA8 = func_00389380(D_L01_001DC800_00315FA8, 0.413061261f);
    for (i = 0; i < 5; i++) {
        func_003888F0(&o[i], &plasma_coil_glow_offsets_us[i], &mat[0]);
    }
    moby_joint_offset_position(obj, 0, (f32 *)&q[0], &o[0]);
    plasma_coil_glow((s32)obj, (s32)&q[0], 0x7F7F2020, 0x40, 0.10999999940395355f);
    plasma_coil_glow((s32)obj, (s32)&q[0], 0x7FFF4040, 0x78, 0.05000000074505806f);
    moby_joint_offset_position(obj, 0, (f32 *)&q[1], &o[1]);
    if (plasma_coil_arc_center_us.w == -1.0f) {
        plasma_coil_arc_center_us = q[1];
        plasma_coil_arc_center_us.w = 0.0f;
    } else {
        a124 = 0;
        func_L01_00445208_00315FA8(&plasma_coil_arc_center_us, &q[1], &a124, 0.25f, 0.200000018f, 0.5f);
    }
    plasma_coil_glow((s32)obj, (s32)&plasma_coil_arc_center_us, 0x7F00397F, 0x40, vars->f10 * 2.0f * 0.08249999582767487f);
    plasma_coil_glow((s32)obj, (s32)&plasma_coil_arc_center_us, 0x7F0072FF, 0x78, vars->f10 * 2.0f * 0.03750000149011612f);
    moby_joint_offset_position(obj, 1, (f32 *)&q[2], &o[2]);
    plasma_coil_glow((s32)obj, (s32)&q[2], 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&q[2], 0x7FFF4040, 0x78, 0.02500000037252903f);
    moby_joint_offset_position(obj, 2, (f32 *)&q[3], &o[3]);
    plasma_coil_glow((s32)obj, (s32)&q[3], 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&q[3], 0x7FFF4040, 0x78, 0.02500000037252903f);
    moby_joint_offset_position(obj, 3, (f32 *)&q[4], &o[4]);
    plasma_coil_glow((s32)obj, (s32)&q[4], 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&q[4], 0x7FFF4040, 0x78, 0.02500000037252903f);
    plasma_coil_arc_draw((s32)obj, &q[0], &plasma_coil_arc_center_us, (u8 *)&plasma_coil_arc_oscillators_us[0]);
    plasma_coil_arc_plane_normal(obj, &plasma_coil_arc_center_us, (f32 *)&vE0, vars->f10 * 0.3499999940395355f);

    vec_sub_ba(&vF0, &plasma_coil_arc_center_us, &q[2]);
    func_00388830((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_00388758(&vF0, &vF0, &vE0);
    func_00388830((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_00388758(&vF0, &vF0, &vE0);
    func_00388830((f32 *)&vF0, (f32 *)&vF0, vars->f10 * 0.44999998807907104f);
    vec_add_ab(&v100, &vF0, &plasma_coil_arc_center_us);
    plasma_coil_arc_draw((s32)obj, &q[2], &v100, (u8 *)&plasma_coil_arc_oscillators_us[1]);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0 && vars->f10 > plasma_coil_idle_charge_us) {
        plasma_coil_sparkles_us(&v100, 1, 0.0f);
    }

    vec_sub_ba(&vF0, &plasma_coil_arc_center_us, &q[3]);
    func_00388830((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_00388758(&vF0, &vF0, &vE0);
    func_00388830((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_00388758(&vF0, &vF0, &vE0);
    func_00388830((f32 *)&vF0, (f32 *)&vF0, vars->f10 * 0.44999998807907104f);
    vec_add_ab(&v100, &vF0, &plasma_coil_arc_center_us);
    plasma_coil_arc_draw((s32)obj, &q[3], &v100, (u8 *)&plasma_coil_arc_oscillators_us[2]);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0 && vars->f10 > plasma_coil_idle_charge_us) {
        plasma_coil_sparkles_us(&v100, 1, 0.0f);
    }

    vec_sub_ba(&vF0, &plasma_coil_arc_center_us, &q[4]);
    func_00388830((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_00388758(&vF0, &vF0, &vE0);
    func_00388830((f32 *)&vF0, (f32 *)&vF0, 1.0f);
    func_00388758(&vF0, &vF0, &vE0);
    func_00388830((f32 *)&vF0, (f32 *)&vF0, vars->f10 * 0.44999998807907104f);
    vec_add_ab(&v100, &vF0, &plasma_coil_arc_center_us);
    plasma_coil_arc_draw((s32)obj, &q[4], &v100, (u8 *)&plasma_coil_arc_oscillators_us[3]);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v100, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0 && vars->f10 > plasma_coil_idle_charge_us) {
        plasma_coil_sparkles_us(&v100, 1, 0.0f);
    }

    func_003BDA38(obj, 1, &v110);
    plasma_coil_arc_draw((s32)obj, &v110, &q[2], (u8 *)&plasma_coil_arc_oscillators_us[3]);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7FFF4040, 0x78, 0.02500000037252903f);
    func_003BDA38(obj, 2, &v110);
    plasma_coil_arc_draw((s32)obj, &v110, &q[3], (u8 *)&plasma_coil_arc_oscillators_us[2]);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7FFF4040, 0x78, 0.02500000037252903f);
    func_003BDA38(obj, 3, &v110);
    plasma_coil_arc_draw((s32)obj, &v110, &q[4], (u8 *)&plasma_coil_arc_oscillators_us[1]);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&v110, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0) {
        plasma_coil_sparkles_us(&q[1 + func_0013D3E0() % 4], 1, 0.0010000000474974513f);
    }
    func_003A3EF0(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00315FA8 */
