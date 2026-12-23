#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003EAC70 (src/levels/shared/L01_003E5700.c). */
#include "common.h"
typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void camera_reset_follow(s32, s32);
#include "vu0.h"
extern f32 func_00388990(f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003E8DD8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003EAC70;
typedef struct {
    V_003EAC70 pos;
    u8 p10[0x7C - 0x10];
    u8 b7C;
    u8 p7D[0x84 - 0x7D];
    s16 h84;
    s16 h86;
    u8 p88[0x94 - 0x88];
    s32 w94;
} M_003EAC70;
typedef struct {
    u8 p0[0xC0];
    V_003EAC70 vC0;
} T_003EAC70;
typedef struct {
    u8 p0[0x40];
    u128_t q40;
    u8 p50[0x58 - 0x50];
    f32 f58;
    u8 p5C[0xF0 - 0x5C];
    T_003EAC70 *pF0;
    u8 pF4[0xFC - 0xF4];
    s32 wFC;
} F_003EAC70;
typedef struct {
    u8 p0[0x50];
    M_003EAC70 *p50;
    M_003EAC70 *p54;
    u8 p58[0x90 - 0x58];
    V_003EAC70 v90;
    u8 pA0[0x150 - 0xA0];
    F_003EAC70 f150;
    u8 p250[0x460 - 0x250];
} E_003EAC70;
typedef struct {
    u8 p0[0x20];
    s16 h20[4];
    s16 h28[4];
    s16 h30[4];
    u8 p38[4];
    u8 b3C[4];
} LookCameraVars;
typedef struct {
    u8 p0[0x1C];
    LookCameraVars *r;
} CameraInstanceEntry;
typedef struct {
    u8 p0[0x198];
    u16 h198;
    u16 p19A;
    u32 w19C;
    u32 w1A0;
} St_003EAC70;
typedef struct {
    u8 p0[0x18];
    s32 w18;
} H_003EAC70;


extern CameraInstanceEntry *D_L01_001DF884;
extern E_003EAC70 camera_transform_us[];
extern s32 D_L01_001DF740_003E8DD8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF740_003E8DD8, 4");
extern St_003EAC70 usage_records_us;
extern s32 play_time_ticks_us;
extern s32 level_current_us;
extern H_003EAC70 *camera_collider_at(void *, f32);
extern f32 func_00388730(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388770(void *);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388990(f32);
extern s32 func_003883C8(void *);
extern void camera_steer_at(s32, f32 *, f32, f32);
extern void camera_reset_follow(s32, s32);

s32 camera_look_cond_us(M_003EAC70 *o, M_003EAC70 *a) {
    V_003EAC70 v;
    V_003EAC70 d1;
    V_003EAC70 d2;
    E_003EAC70 *e;
    F_003EAC70 *f;
    LookCameraVars *r;
    M_003EAC70 *p;
    s32 *slot;
    f32 len;
    s32 n;

    e = &camera_transform_us[o->w94];
    slot = &D_L01_001DF740_003E8DD8[o->w94];
    r = D_L01_001DF884[o->h84].r;
    f = &e->f150;
    if (*slot != 0) {
        *slot = 0;
        return 0;
    }
    *slot = 0;
    if (f->wFC == o->h86 || f->wFC == 0x51) {
        p = e->p50;
        if ((a->h86 == 0x20 || a->h86 == 0 || a->h86 == 10 || a->h86 == 14 || a->h86 == 2) &&
            (a->h86 == 0x20 || p->h86 == 0 || p->h86 == 10 || p->h86 == 14 || p->h86 == 2)) {
            H_003EAC70 *h;
            *(u128_t *)&v = f->q40;
            h = camera_collider_at(&v, 0.25f);
            if (h != 0 && (h->w18 & 1)) {
                return 0;
            }
            r->h28[o->w94] = 1;
            r->h30[o->w94] = 0;
            r->h20[o->w94]++;
            if (r->h20[o->w94] >= 7) {
                if ((e->p54 != 0 && e->p54->h86 == 0x20) || p->h86 == 0x20) {
                    r->b3C[o->w94] = 1;
                    return 1;
                }
                if (p->h86 == 0) {
                    o->b7C = 5;
                }
                return 1;
            }
            if ((e->p54 != 0 && e->p54->h86 == 0x20) || p->h86 == 0x20) {
                r->b3C[o->w94] = 1;
                return 1;
            }
            v.x = func_00388960(f->f58);
            v.y = func_00388978(f->f58);
            v.z = 0.0f;
            camera_steer_at(o->w94, &v.x, 0.06981317f, v.z);
        } else {
            r->h20[o->w94] = 0;
            r->h28[o->w94] = 0;
        }
    } else {
        r->h20[o->w94] = 0;
        if (r->h28[o->w94] != 0) {
            r->h28[o->w94] = 0;
            if (e->p50->h86 == 0) {
                if (usage_records_us.h198 < 0xFFFF) {
                    usage_records_us.h198++;
                }
                n = (play_time_ticks_us);
                if (usage_records_us.w19C < n) {
                    usage_records_us.w19C = n;
                }
                usage_records_us.w1A0 = usage_records_us.w1A0 | (1 << level_current_us) | 0x80000000;
                func_003886E8(&v, &e->v90, func_00388730(&e->v90, e->p50));
                vec_sub_ba(&d1, &e->p50->pos, &v);
                func_003886E8(&v, &e->v90, func_00388730(&e->v90, &f->pF0->vC0));
                vec_sub_ba(&d2, &f->pF0->vC0, &v);
                len = func_00388770(&d2);
                if (len != 0.0f) {
                    len *= func_00388770(&d1);
                }
                if (len != 0.0f) {
                    if (1.5707964f - func_00388990(func_00388730(&d2, &d1) / len) >= 1.3962634f) {
                        camera_reset_follow(o->w94, 1);
                        return 0;
                    }
                }
                r->h30[o->w94] = 0x1e;
            }
        }
    }
    if (r->h30[o->w94] != 0 && e->p50->h86 != 0x20 && (e->p54 == 0 || e->p54->h86 == 0x20)) {
        func_003883C8(&r->h30[o->w94]);
        v.x = func_00388960(f->f58);
        v.y = func_00388978(f->f58);
        v.z = 0.0f;
        camera_steer_at(o->w94, &v.x, 0.13962634f, v.z);
    }
    return 0;
}
/* localdecomp:end func_L01_003E8DD8 */
