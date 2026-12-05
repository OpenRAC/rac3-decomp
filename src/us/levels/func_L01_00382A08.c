#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"

/* NTSC-U counterpart of func_L01_00383BA0. */
/* localdecomp:start func_L01_00382A08 */
extern u8 D_001425C0[];
extern struct WeaponRow D_L01_002C5640[];
extern u8 D_001A4EC0[];
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
extern u8 *D_L01_00221118[];
extern u8 *D_L01_002211EC[];
extern f32 func_0037E250(f32, f32);
extern f32 func_L01_00440918(f32, f32);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(vu0_q *, vu0_q *, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0013D3E0(void);
extern void func_003BF6A8(void *, f32);
extern u8 *func_L01_00466F98_00382A08(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *func_L01_00462190(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

void func_L01_00382A08(void *moby, void *first, void *second) {
    vu0_v4 start, end, velocity, point, step, smoke;
    u8 *vars;
    u8 *particle;
    u8 *puff;
    s32 tint, count, i, level, life, spin, color, alpha;
    f32 size, length, speed;

    *(vu0_q *)&start = *(vu0_q *)first;
    *(vu0_q *)&end = *(vu0_q *)second;
    vars = *(u8 **)((u8 *)moby + 0x68);
    size = func_0037E250(0.75f, 1.0f) * 210000.0f;
    length = func_00388770(vars);
    count = (s32)(length / 0.1f);
    *(vu0_q *)&point = *(vu0_q *)&end;
    vec_sub_ab(&step, &start, &end);
    func_00388830(&step, &step, length / (f32)count);
    level = D_L01_002C5640[D_001425C0[0x87]].level;
    if (level >= 2) {
        count -= 5;
        size = func_0037E250(0.2f, 0.4f) * 210000.0f;
        if (count < 0) {
            count = 0;
        }
    }
    for (i = 0; i < count; i++) {
        spin = (s32)func_L01_00440918(1.0f, 3.0f);
        speed = func_0037E250(0.1f, 0.2f) * 0.016666668f;
        func_003886E8((vu0_q *)&velocity, (vu0_q *)D_001A4EC0, -speed);
        life = func_0037E208(12, 15);
        if (func_0013D3E0() & 2) {
            alpha = 95;
            color = 0x404040;
        } else {
            alpha = 79;
            color = 0x404050;
        }
        point.x += func_0037E250(0.35f, -0.35f);
        point.y += func_0037E250(0.35f, -0.35f);
        point.z += func_0037E250(0.35f, -0.35f);
        particle = func_L01_00466F98_00382A08(&point, D_L01_001D66B0, life, alpha, color, spin, size, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&point, &point, &step);
        if (particle) {
            particle[2] = level >= 2 ? *D_L01_00221118[0x5B] : *D_L01_00221118[0x17];
            if (alpha == 0x40) {
                particle[3] = 0x48;
            }
        }
    }
    if (*(s32 *)(vars + 0x30) < 60 && func_0037E1D8(2)) {
        func_003886E8((vu0_q *)&smoke, (vu0_q *)vars, -0.033333335f);
        func_003BF6A8(&smoke, 0.100000009f);
        smoke.z += 0.0500000045f;
        tint = 0x7F80DFFF;
        if (func_0037E1D8(2)) {
            tint = 0x7F407FFF;
        }
        puff = func_L01_00462190((u8 *)moby + 0x10, &smoke, tint, 255, func_0037E208(10, 20), 0, -1, -1, 0, 94500.0f);
        if (puff) {
            *(f32 *)(puff + 0x2C) = 0.0016666667f;
            puff[2] = *D_L01_002211EC[0];
        }
    }
}
/* localdecomp:end func_L01_00382A08 */
