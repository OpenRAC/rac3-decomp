#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x10];
    f32 radius;
    s32 timer;
    f32 growth;
    s32 alpha;
    u8 p20[4];
    s32 flash_alpha;
    s32 slot;
} St_311430;

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 p21[0x34 - 0x21];
    u16 h34;
    u8 p36[0x68 - 0x36];
    St_311430 *s;
    u8 p6C[0xAA - 0x6C];
    s16 hAA;
} Mb_311430;

typedef struct {
    u8 p0[0x30];
    s32 f30;
    u8 p34[4];
    s32 f38;
} G_311430;

typedef struct {
    u8 p0[0x7C];
    s32 f7C;
} Pt_311430;

typedef struct {
    vu0_v4 v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 p1C[4];
    s32 f20;
} Info_311430;

typedef struct {
    u8 p0[0x25C0];
    Mb_311430 *f25C0;
} H_311430;

typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 f28;
    s32 f2C;
} T_311430;

extern s32 func_L01_00457458(s32, s32);
extern void func_L01_003119E0(void);
extern void func_003C2880(void *);
extern void func_L01_004CAB30(void *, void *);
extern s32 func_L01_004572B0(void *, s32, void *);
extern char *func_L01_00457480(s32, s32);
extern s32 func_L01_003113E8(s32);
extern void func_003C5180(void *, void *, s32);
extern void func_L01_0044BB30(void *, void *, f32, f32, s32);
extern void func_L01_00312B60(void *, s32, void *, void *, f32);
extern void func_L01_003119F0(void *, void *);
extern s32 func_0038DC20(void *, f32);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_0038CAD0(void *);
extern void *func_00382348(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);
extern void func_L01_00312C88(void *);
extern void func_L01_00404A10_00311430(void *, void *);
extern void func_L01_00311D08(void *);

extern G_311430 *D_L01_001E1730;
extern G_311430 *D_L01_001E1730_00311430;
extern Pt_311430 *D_L01_001E1734_00311430;
extern s32 *D_L01_001E1738;
__asm__(".extern D_L01_001E1730, 4");
__asm__(".extern D_L01_001E1730_00311430, 16");
__asm__(".extern D_L01_001E1734_00311430, 16");
__asm__(".extern D_L01_001E1738, 16");
extern T_311430 D_L01_001E2A40_00311430;
extern Mb_311430 *D_L01_001EEA80_00311430[];
extern u8 D_001A4BE0[];
extern f32 D_L01_001DC6A4;
extern f32 D_L01_001DC6A0;
__asm__(".extern D_L01_001DC6A4, 4");
__asm__(".extern D_L01_001DC6A0, 4");

/* localdecomp:start func_L01_00311430 */
/* Update of a large explosion effect. It claims a shared effect slot, shakes the camera
   (probably), throws debris and particles, then grows a blast for 17 frames that damages what it
   touches, fades it over 33 more and waits for the particles to die before removing itself. */
void func_L01_00311430(Mb_311430 *self) {
    St_311430 *pvars;
    u8 *v;
    u8 *q;
    u8 *ip;
    vu0_v4 blast_point;
    vu0_v4 up;
    vu0_v4 vec2;
    vu0_v4 push;
    Info_311430 damage;
    s32 out;
    s32 *timer;
    s32 hit_count;
    s32 hits_left;
    u16 t;
    s32 i;
    char *slot_data;
    Mb_311430 **hit;
    Pt_311430 *pp;

    pvars = self->s;
    if (self->b20 != 0) {
        if (func_L01_00457458(self->hAA, pvars->slot) == 0) {
            func_L01_003119E0();
            func_003C2880(self);
            return;
        }
    }
    v = (u8 *)self + 0x10;
    func_L01_004CAB30(v, v);
    q = v;
    switch (self->b20) {
    case 0:
        self->b20 = 1;
        pvars->radius = 0.0f;
        pvars->timer = 0x11;
        pvars->growth = 0.8000001f;
        pvars->alpha = 0x7F;
        pvars->flash_alpha = 0x6F;
        pvars->slot = func_L01_004572B0(self, 0, &out);
        slot_data = func_L01_00457480(self->hAA, pvars->slot);
        D_L01_001E1730 = (G_311430 *)slot_data;
        D_L01_001E1734_00311430 = (Pt_311430 *)func_L01_003113E8((s32)(slot_data + 0x50));
        D_L01_001E1738 = (s32 *)func_L01_003113E8((s32)D_L01_001E1734_00311430 + 0xA000);
        v = (u8 *)&vec2;
        for (i = 0; i < 0x90; i++) {
            D_L01_001E1738[i] = 0;
        }
        pp = D_L01_001E1734_00311430;
        for (i = 0x13F; i >= 0; i--) {
            pp[i].f7C = 0;
        }
        D_L01_001E1730_00311430->f30 = 0;
        blast_point = self->pos;
        func_003C5180(q, &up, 1);
        vec_add_ba(&blast_point, &self->pos, &up);
        func_L01_0044BB30(self, &blast_point, 2.0f, 20.0f, -1);
        func_L01_00312B60(self, 0x11, q, pvars, 0.20000002f);
        func_L01_003119F0(self, q);
        vec2 = blast_point;
        vec2.w = 2.0f;
        if (func_0038DC20(v, 100.0f) != -1) {
            D_L01_001E2A40_00311430.f20 = 0.45f;
            D_L01_001E2A40_00311430.f28 = 0x21;
            D_L01_001E2A40_00311430.f2C = 0;
        }
        /* fall through */
    case 1:
        pvars->flash_alpha -= 5;
        if (pvars->flash_alpha < 0) {
            pvars->flash_alpha = 0;
        }
        timer = &pvars->timer;
        pvars->radius = pvars->radius + pvars->growth;
        hit_count = func_003D4D00(q, 0, self, 0, (1.0f - (f32)pvars->timer / 17.0f) * 8.0f + 0.001f);
        if (hit_count > 0) {
            hit = D_L01_001EEA80_00311430;
            hits_left = hit_count;
            do {
                if ((func_00382348(*hit) != 0 || ((*hit)->h34 & 0x4000) != 0)
                    && *hit != ((H_311430 *)D_001A4BE0)->f25C0
                    && (*hit)->hAA != 0xA5A) {
                    vec_sub_ab(&push, &(*hit)->pos, &self->pos);
                    func_0038CF68(&push, &push, 1.0f);
                    ip = (u8 *)&damage;
                    func_0038CF68(ip, ip, 1.0f);
                    func_L01_00446760(ip, self, 0x01030000, 1.0f, &push);
                    damage.v = push;
                    t = 3;
                    damage.b19 = t;
                    damage.f20 = 1;
                    damage.v.w = 5627.925f;
                    damage.b18 = 5;
                    t = (*hit)->hAA;
                    damage.h1A = t;
                    func_L01_00446978(*hit, ip);
                }
                hit++;
                hits_left--;
            } while (hits_left != 0);
        }
        if (func_0038CAD0(timer) != 0) {
            self->b20 = 2;
            pvars->timer = 0x21;
        }
        break;
    case 2:
        pvars->radius = pvars->radius + pvars->growth;
        {
            s32 cur = pvars->timer;
            f32 ratio = (f32)cur / 40.0f;
            if (cur == 0x14) {
                func_L01_003119F0(self, v);
            }
            if (func_0038CAD0(&pvars->timer) != 0) {
                if (pvars->alpha != 0) {
                    pvars->alpha = pvars->alpha - 1;
                } else {
                    pvars->alpha = 0;
                    self->b20 = 6;
                }
            } else {
                pvars->alpha = (s32)(ratio * 127.0f);
            }
        }
        break;
    case 6:
        pvars->growth = pvars->growth - 0.020000001f;
        if (pvars->growth < 0.10000001f) {
            pvars->growth = 0.10000001f;
        }
        pvars->radius = pvars->radius + pvars->growth;
        if (D_L01_001E1730_00311430->f38 == 0) {
            func_L01_003119E0();
            func_003C2880(self);
            return;
        }
        break;
    }
    /* Scroll the explosion's texture offsets, kept above -8. */
    D_L01_001DC6A4 = D_L01_001DC6A4 - 0.04f;
    if (D_L01_001DC6A0 < -8.0f) {
        D_L01_001DC6A0 = D_L01_001DC6A0 + 8.0f;
    }
    if (D_L01_001DC6A4 < -8.0f) {
        D_L01_001DC6A4 = D_L01_001DC6A4 + 8.0f;
    }
    func_L01_00312C88(self);
    func_L01_00404A10_00311430((void *)func_L01_00311D08, self);
}
/* localdecomp:end func_L01_00311430 */
