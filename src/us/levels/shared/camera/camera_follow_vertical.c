#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003E4F20 (src/levels/shared/L01_003E3930.c). */
#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} CameraCurrentView;

/* localdecomp:start func_L01_003E3130 */
#include "vu0.h"
extern s32 D_L01_001DF698, camera_custom_gravity_hold_frames_us;
__asm__(".extern D_L01_001DF698, 4");
__asm__(".extern D_L01_001DF6A0, 4");
static __inline__ void vsubst_3E4F20(void *d, vu0_q a, vu0_q b) {
    __asm__("vsub.xyz %0, %1, %2" : "=j"(a) : "j"(a), "j"(b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(a));
}
extern s32 level_custom_gravity_us;
extern CameraCurrentView camera_transform_us[];
/* camera vertical follow step: per-frame update of the follow point's vertical motion
   (cam->follow + 0x60, mode byte +0xE4) from the hero's state; writes the follow point to *out */
void camera_follow_vertical_us(u8 *cam, u128_t *out) {
    extern s32 camera_ground_below(u8 *, void *, s32);
    extern void camera_rise_target(CameraCurrentView *, void *, f32, s32);
    extern void camera_hero_position(u8 *, u128_t *);
    extern f32 camera_head_angle(u8 *, f32);
    extern f32 func_00388730(void *, void *);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_00388770(void *);
    extern void func_003886C0(void *, void *, void *, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    vu0_v4 target, scratch;
    u8 *entry = (u8 *)&camera_transform_us[*(s32 *)(cam + 0x94)];
    u8 *v = *(u8 **)(cam + 0x70) + 0x60;
    u8 *hero = entry + 0x150;
    u8 *motion = entry + 0x60;
    u8 *axis;
    s32 mode, flag;
    f32 dot, a, b, ang;

    if (func_00388730(entry + 0x80, entry + 0x90) < 0.99900001f || level_custom_gravity_us != 0) {
        v[0x10E] = 1;
        if (level_custom_gravity_us != 0) {
            v[0x10F] = camera_custom_gravity_hold_frames_us;
        } else if ((s8)v[0x10F] <= 0) {
            v[0x10F] = D_L01_001DF698;
        } else {
            v[0x10F] += 2;
            if ((s8)v[0x10F] > D_L01_001DF698) v[0x10F] = D_L01_001DF698;
        }
    }
    if (*(s16 *)(hero + 0x124) != 0 || level_custom_gravity_us != 0 ||
        (v[0x10E] != 0 && *(s16 *)(hero + 0x122) != 0)) {
        dot = func_00388730(v, motion + 0x30);
        func_003886E8(v + 0x10, motion + 0x30, dot);
        *(u128_t *)(v + 0x20) = *(u128_t *)(v + 0x10);
        *out = *(u128_t *)(v + 0x10);
        mode = v[0xE4];
        if ((u32)(mode - 5) < 3 || mode == 3)
            camera_rise_target((CameraCurrentView *)entry, (void *)(v + 0x30), 1.5f, 1);
    }
    axis = motion + 0x30;
    camera_hero_position(cam, (u128_t *)&target);

    if (*(s32 *)(hero + 0x100) == 0x79) {
        dot = func_00388730(v, axis);
        func_003886E8(out, axis, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(out)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(v)));
            vsubst_3E4F20(v, qa, qb);
        }
        dot = func_00388730(axis, v + 0x60);
        func_003886E8(out, axis, dot);
        *(u128_t *)(v + 0x10) = *out;
        if (v[0xE4] != 0xB) {
            u8 *follow;
            v[0xE4] = 0xB;
            *(u128_t *)(cam + 0x40) = *(u128_t *)cam;
            follow = *(u8 **)(cam + 0x70);
            *(s16 *)(follow + 0x20) = 90;
            *(f32 *)(follow + 0x44) = 0.0111111114f;
        }
        return;
    }
    switch (v[0xE4]) {
    case 2:
        if (*(s32 *)(hero + 0x100) == 17 ||
            (hero[0x12A] != 0 && 0.2f < *(f32 *)(hero + 0x114) &&
             ((ang = camera_head_angle(cam, *(f32 *)(v + 0xD0))) < -0.01f || 1.57079637f < ang))) {
            v[0xE4] = 1;
            *(s16 *)(v + 0xE6) = 10;
            *(f32 *)(v + 0xE8) = 0.1f;
        }
        flag = 0;
        if (*(s16 *)(hero + 0x120) != 0 && (hero[0x12A] == 0 || *(s16 *)(hero + 0x128) >= 16)) {
            flag = 1;
        } else {
            if (camera_ground_below(entry, &scratch, 1) != 1) {
                flag = 1;
            } else {
                a = func_00388730(&scratch, axis);
                b = func_00388770(v + 0x10);
                if (a < b) flag = 1;
            }
        }
        if (flag) {
            *out = *(u128_t *)(v + 0x10);
            dot = func_00388730(&target, axis);
            func_003886E8(&scratch, axis, dot);
            {
                vu0_q qa, qb;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&target)));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
                vsubst_3E4F20(v, qa, qb);
            }
        } else {
            camera_ground_below(entry, &scratch, 1);
            dot = func_00388730(&scratch, axis);
            func_003886E8(out, axis, dot);
            {
                vu0_q qa, qb;
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(out)));
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&scratch)));
                vsubst_3E4F20(v, qa, qb);
            }
        }
        break;
    case 3: case 5: case 6: case 7:
        func_003886C0(v + 0x10, v + 0x30, v + 0x20, (f32)*(s16 *)(v + 0xF4) * *(f32 *)(v + 0xEC));
        if (v[0xF7] == 0) {
            if (coll_sphere_push(cam + 0x30, 18, 0, 0.2f)) {
                v[0xF7] = 1;
                *(u128_t *)(v + 0x30) = *(u128_t *)(v + 0x10);
            }
        }
        *out = *(u128_t *)(v + 0x10);
        dot = func_00388730(&target, axis);
        func_003886E8(&scratch, axis, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&target)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
            vsubst_3E4F20(v, qa, qb);
        }
        if (func_003883C8(v + 0xF4)) {
            mode = v[0xE4];
            if (mode == 9) {
                u128_t q = *(u128_t *)(v + 0x10);
                v[0xE4] = 10;
                *(s16 *)(v + 0xF4) = 30;
                *(u128_t *)(v + 0x20) = q;
                func_003886E8(&scratch, axis, *(f32 *)(v + 0xF0));
                {
                    vu0_q qa, qb;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(v + 0x20)));
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
                    vsubst_3E4F20(v + 0x30, qa, qb);
                }
            } else if (mode == 6) {
                u128_t old20 = *(u128_t *)(v + 0x20);
                u128_t cur10 = *(u128_t *)(v + 0x10);
                v[0xE4] = 7;
                *(s16 *)(v + 0xF4) = 35;
                *(u128_t *)(v + 0x30) = old20;
                *(u128_t *)(v + 0x20) = cur10;
            } else {
                v[0xE4] = 4;
                *(s16 *)(v + 0xE6) = 20;
                *(f32 *)(v + 0xE8) = 0.05f;
            }
        }
        break;
    case 8:
        *out = *(u128_t *)(v + 0x10);
        dot = func_00388730(&target, axis);
        func_003886E8(&scratch, axis, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&target)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
            vsubst_3E4F20(v, qa, qb);
        }
        break;
    case 9: case 10:
        dot = func_00388730(&target, axis);
        func_003886E8(out, axis, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&target)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(out)));
            vsubst_3E4F20(v, qa, qb);
        }
        func_003886C0(out, out, v + 0x20, 0.5f);
        break;
    default:
        dot = func_00388730(&target, axis);
        func_003886E8(out, axis, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(out)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&target)));
            vsubst_3E4F20(v, qa, qb);
        }
        break;
    }
}
/* localdecomp:end func_L01_003E3130 */
