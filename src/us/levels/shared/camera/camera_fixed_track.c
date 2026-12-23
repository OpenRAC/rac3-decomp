#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003EDFF0 (src/levels/shared/L01_003EB9C8.c). */
#include "common.h"
#include "vu0.h"
extern s32 (**func_L01_0043B568(s32, s32, s32))(void *);

/* localdecomp:start func_L01_003EC0B0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x460];
} Ent_H003EDFF0;
typedef struct {
    u8 pad0[0x30];
    u8 pos[0x50];
} Pt_H003EDFF0;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 pad14[0x26 - 0x14];
    s16 x26;
    u8 pad28[0x34 - 0x28];
    s32 x34;
    u8 pad38[0x4A - 0x38];
    s16 x4A;
} Info_H003EDFF0;
typedef struct {
    u8 pad0[0x1C];
    Info_H003EDFF0 *info;
} Row_H003EDFF0;

extern Ent_H003EDFF0 camera_transform_us[];
extern Row_H003EDFF0 *D_L01_001DF884;

typedef int Q_003EDFF0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003EDFF0;
typedef struct {
    u8 pad0[0x20];
    s32 x20;
    s16 x24;
    s16 x26;
    f32 x28;
    f32 x2C;
    f32 x30;
    u8 pad34[0x38 - 0x34];
    f32 x38;
    f32 x3C;
    f32 x40;
    f32 x44;
} CameraFixedRecord;
typedef struct {
    f32 x0;
    f32 x4;
    f32 x8;
    u8 padC[0x14 - 0xC];
    f32 x14;
    f32 x18;
    u8 pad1C[0x20 - 0x1C];
} Tbl_003EDFF0;

__asm__(".extern D_001D52FC, 16");
extern u8 *hero_pad_us;
extern s32 game_mode_frames_us;
extern Tbl_003EDFF0 *D_L01_001DF884_001DF804 __attribute__((section(".sdata")));
extern u8 hero_us[];
extern u8 D_001A4C00[];
extern u8 fps_cam[];
extern void fps_cam_reset(void *, void *, f32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 camera_fixed_inside_us(u8 *);
extern s32 camera_follow_claim(u8 *);
extern s32 camera_follow_release(u8 *);
extern s32 func_0039E928(s32, s32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00388730(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388770(void *);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_no_push_back(s32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);
extern void camera_set_arm_drag(s32, s32);
extern void camera_set_extra_yaw(s32, f32, f32, f32);

void func_L01_003EC0B0(u8 *a)
{
    u8 *ent = (u8 *)((s32)camera_transform_us + *(s32 *)(a + 0x94) * 0x460);
    CameraFixedRecord *info = (CameraFixedRecord *)D_L01_001DF884[*(s16 *)(a + 0x84)].info;
    u8 *st = ent + 0x150;
    s32 n;
    V4_003EDFF0 v0;
    V4_003EDFF0 d;
    V4_003EDFF0 pr;
    V4_003EDFF0 pe;
    Q_003EDFF0 q1, q2, q3;

    if (!camera_fixed_inside_us(a)) {
        u8 *p;
        u8 *c;

        if (info->x20 != 0) {
            info->x26 = 1;
        }
        info->x20 = 0;
        camera_follow_release(a);
        p = D_001A4C00;
        c = p - 0x20;
        func_00388830(&v0, p, *(f32 *)(c + 0x16CC));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(v0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_003EDFF0 *)(c + 0x80)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
        __asm__("sqc2 %1, %0" : "=m"(v0) : "j"(q2));
        fps_cam_reset(p + 0x1520, &v0, *(f32 *)(c + 0x98), 0.0f);
        return;
    }
    if (camera_follow_claim(a) <= 0) {
        if (info->x20 != 0) {
            info->x26 = 1;
        }
        info->x20 = 0;
        return;
    }
    if ((*(u32 *)(hero_pad_us + 0x1A0) & func_0039E928(4, 0)) && game_mode_frames_us >= 11) {
        u8 *q;

        if (info->x20 != 0) {
            info->x26 = 1;
        }
        info->x20 = 0;
        camera_follow_release(a);
        q = fps_cam;
        fps_cam_reset(q, q - 0x14C0, *(f32 *)(q - 0x14A8), 0.0f);
        return;
    }

    if (info->x20 < 2) {
        f32 ang;
        f32 dot;
        f32 t;
        u8 *owner;
        u8 *sub;
        u8 *s180;
        u8 *s20;
        u8 *s60;
        u8 *s210;

        if (info->x2C == 0.0f && info->x30 == 0.0f) {
            Tbl_003EDFF0 *tbl = D_L01_001DF884_001DF804;
            info->x2C = tbl[*(s16 *)(a + 0x84)].x14;
            info->x30 = tbl[*(s16 *)(a + 0x84)].x18;
        }
        ang = func_00388A28(*(f32 *)(st + 0x40) - ((Tbl_003EDFF0 *)D_L01_001DF884)[*(s16 *)(a + 0x84)].x0,
                            *(f32 *)(st + 0x44) - ((Tbl_003EDFF0 *)D_L01_001DF884)[*(s16 *)(a + 0x84)].x4);
        if (func_00389468(info->x30, ang) > 0.034906585f) {
            info->x44 = func_003893C8(info->x30, ang);
        }
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(V4_003EDFF0 *)(st + 0x40)));
        v0.x = ((Tbl_003EDFF0 *)D_L01_001DF884)[*(s16 *)(a + 0x84)].x0;
        v0.y = ((Tbl_003EDFF0 *)D_L01_001DF884)[*(s16 *)(a + 0x84)].x4;
        v0.z = ((Tbl_003EDFF0 *)D_L01_001DF884)[*(s16 *)(a + 0x84)].x8;
        v0.w = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(v0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(d) : "j"(q3));
        dot = func_00388730(&d, (st + 0x80));
        func_003886E8(&pr, (st + 0x80), dot);
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(d));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(pr));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(pe) : "j"(q3));
        info->x38 = func_00388770(&pe);
        info->x3C = -dot;
        t = info->x2C;
        if (__builtin_fabsf(t) == 1.5707964f) {
            info->x40 = 0.0f;
        } else {
            f32 tn = func_00388978(t) / func_00388960(t);
            info->x40 = info->x3C - info->x38 * tn;
        }

        owner = *(u8 **)(ent + 0x50);
        *(V4_003EDFF0 *)(owner + 0x30) = v0;
        sub = *(u8 **)(owner + 0x70);
        s180 = sub + 0x180;
        s20 = sub + 0x20;
        s60 = sub + 0x60;
        s210 = sub + 0x210;
        *(f32 *)(s180 + 0x2C) = info->x38;
        *(f32 *)(s180 + 0x30) = info->x3C;
        *(f32 *)(s20 + 0x28) = info->x44;
        *(f32 *)(s60 + 0xD0) = info->x40;
        func_003886E8(&pr, (st + 0x80), -*(f32 *)(s180 + 0x30));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(pr));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_003EDFF0 *)(st + 0x40)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_003EDFF0 *)(sub + 0xB0)) : "j"(q3));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(V4_003EDFF0 *)(sub + 0xB0)));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(v0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_003EDFF0 *)(sub + 0x180)) : "j"(q3));
        *(V4_003EDFF0 *)(sub + 0x190) = *(V4_003EDFF0 *)(sub + 0x180);
        func_003886E8(&pr, (st + 0x80), -*(f32 *)(s60 + 0xD0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_003EDFF0 *)(st + 0x40)));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(pr));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_003EDFF0 *)(sub + 0xA0)) : "j"(q3));
        *(V4_003EDFF0 *)(sub + 0x110) = *(V4_003EDFF0 *)(sub + 0xA0);
        *(V4_003EDFF0 *)(sub + 0xC0) = *(V4_003EDFF0 *)(sub + 0x60) = *(V4_003EDFF0 *)(st + 0x40);
        *(V4_003EDFF0 *)(sub + 0x0) = *(V4_003EDFF0 *)(owner + 0x30);
        *(V4_003EDFF0 *)(sub + 0x230) = *(V4_003EDFF0 *)(owner + 0x30);
        *(f32 *)(s210 + 0x30) = 0.0f;
        *(f32 *)(s20 + 0x14) = 0.0f;
        *(f32 *)(s20 + 0x4) = *(f32 *)(s60 + 0xD0);
        *(f32 *)(s20 + 0x8) = *(f32 *)(s180 + 0x30);
        *(s16 *)(s20 + 0x2) = 0;
        *(f32 *)(s20 + 0x18) = *(f32 *)(s20 + 0x14);
        *(f32 *)(s20 + 0x10) = *(f32 *)(s20 + 0x14);
        *(f32 *)(s20 + 0xC) = *(f32 *)(s20 + 0x14);
    }

    n = info->x20 + 1;
    info->x20 = n;
    if (n >= 0xC9) {
        info->x20 = 0xC8;
    }
    if (info->x38 != 0.0f) {
        camera_set_distance(*(s32 *)(a + 0x94), 0, info->x38, 0.003f);
        camera_no_push_back(*(s32 *)(a + 0x94));
    }
    if (info->x3C != 0.0f) {
        camera_set_height(*(s32 *)(a + 0x94), info->x3C, 0.003f);
    }
    if (info->x40 != 0.0f) {
        camera_set_look_height(*(s32 *)(a + 0x94), 0, info->x40, 0.005f);
    }
    if (info->x28 != 0.0f) {
        camera_set_tilt(*(s32 *)(a + 0x94), info->x28 * 0.017453292f);
    }
    if (info->x24 == 0) {
        camera_set_arm_drag(*(s32 *)(a + 0x94), 0);
    }
    if (info->x44 != 0.0f) {
        camera_set_extra_yaw(*(s32 *)(a + 0x94), info->x44, 60.0f, 60.0f);
    }
    *(s32 *)(hero_us + 0x238) = 10;
}
/* localdecomp:end func_L01_003EC0B0 */
