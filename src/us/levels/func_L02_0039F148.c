/* NTSC-U counterpart of func_L02_003A0EE8 (src/levels/02_florana/L02_003A0EE8.c). */
#include "common.h"

/* localdecomp:start func_L02_0039F148 */
#include "vu0.h"
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");

typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0EE8;
typedef struct {
    s32 f0;
    u8 f4;
    u8 f5;
    s16 f6;
    f32 f8;
    s32 fC;
    V4_3A0EE8 v;
    s32 t20;
    f32 f24;
    f32 f28;
    s16 f2C;
    s16 f2E;
} Vars_3A0EE8;
typedef struct Self_3A0EE8 {
    u8 pad0[0x10];
    V4_3A0EE8 pos;
    u8 state;
    u8 pad21[3];
    struct { u8 pad[0x10]; s32 f10; } *f24;
    u8 pad28[0x40];
    Vars_3A0EE8 *vars;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0xE];
    u16 fAA;
    u8 padAC[0x44];
    f32 fF0;
    u8 padF4[4];
    f32 fF8;
} Self_3A0EE8;
typedef struct { u8 pad0[0x18]; u8 f18; u8 f19; u16 f1A; u8 pad1C[4]; } Info_3A0EE8;
typedef struct {
    u8 pad0[0x1DC]; s16 f1DC; u8 pad1DE[0x15E]; f32 f33C; u8 pad340[0x2E]; s16 f36E;
    u8 pad370[0x2250]; s32 f25C0; s32 f25C4; u8 pad25C8[0x288]; s32 f2850;
} G_3A0EE8;
typedef struct { u8 pad[0x20]; f32 f20; u8 pad24[4]; s32 f28; s32 f2C; } T_3A0EE8;
typedef struct { u8 pad[0xAA]; s16 fAA; } Obj_3A0EE8;
typedef union { V4_3A0EE8 v[2]; Info_3A0EE8 i; } A_3A0EE8;

struct O_3A2320;
extern void func_L02_003A0540(struct O_3A2320 *);
extern s32 func_L01_00453210(void *, s32);
extern f32 func_00389380(f32, f32);
extern s32 func_003883C8(void *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 func_L01_003F9498(void *, s32, void *, f32);
extern void func_L01_0040C260(void *, void *, void *);
extern f32 func_00388770(void *);
extern f32 func_0037E250(f32, f32);
extern f32 func_L01_00440918(f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern u8 *func_L01_0046C468(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 func_003887C8(void *, void *);
extern void func_L01_00444070(void *, f32);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern void func_003886E8(void *, void *, f32);
extern s32 func_L01_00417EA0(void);
extern void func_L01_00443628(void *, void *, s32, f32, void *);
extern void func_L01_00443610(void *, void *, s32, f32);
extern void func_L01_00443840(void *, void *);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void func_0039FB08(s32);
extern s32 func_L01_004A6D20(void *, s32);
extern void func_003BF6A8(void *, f32);
extern void *func_L01_00301508(void *, s32, f32, f32);
extern void func_L01_00438908(void *, s32, s32, s32);
extern f32 func_0037E2A8(void);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern u8 *func_L01_00465410(void *, void *, s32, s32);
extern s32 func_00388398(void *);
extern void func_003BD360(void *);

extern u8 D_001A4C60[];
extern u8 D_001A30B0[];
extern G_3A0EE8 D_001A4BE0;
extern V4_3A0EE8 D_L02_001E80C0[];
extern T_3A0EE8 D_L02_001E1380;
extern Obj_3A0EE8 *D_L02_001E80D8[];
extern Obj_3A0EE8 *D_L02_001EC140[];
extern f32 D_L02_002EF270[];
extern u8 *D_L02_0021E158[];
extern s32 D_001D545C_sda;

void func_L02_0039F148(Self_3A0EE8 *self) {
    Vars_3A0EE8 *v;
    V4_3A0EE8 prev;
    A_3A0EE8 a;
    V4_3A0EE8 pos2;
    V4_3A0EE8 tmp;
    u8 *rr;
    f32 f;
    f32 d;
    s32 i;
    s32 n;
    s32 hit;
    s32 mode;
    s32 cnt;
    s32 k;

    func_L02_003A0540((struct O_3A2320 *)self);
    v = self->vars;
    switch (self->state) {
    case 1:
        if (v->f0 != -1 && func_L01_00453210(D_001A4C60, v->f0) != 0) {
            self->state = 2;
        }
        break;
    case 2:
        prev = self->pos;
        v->v.z -= v->f8;
        vec_add_ab(&self->pos, &self->pos, &v->v);
        self->fF0 = func_00389380(self->fF0, v->f28);
        if (v->f6 == 1) self->fF8 = 2.3561945f;
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (func_003883C8(&v->f2C) != 0
            && (func_003CE740(&prev, &self->pos, 2, self, 0) != 0
                || func_L01_003F9498(&self->pos, 2, self, v->f24) != 0)) {
            V4_3A0EE8 *contact;
            if (v->f4 != 0) {
                func_L01_0040C260(&v->v, &v->v, &D_L02_001E80C0[4]);
                v->f28 = func_00388770(&v->v);
            } else {
                func_L01_0040C260(&v->v, &v->v, &D_L02_001E80C0[4]);
                v->v.z *= 0.7f;
                v->v.y *= 1.15f;
                v->v.x = 0.0f;
                v->f28 = func_00388770(&v->v) * 0.6f;
                if (v->v.y < -0.100000001f) v->v.y = -0.150000006f;
                if (v->f28 > 1.10000002f) v->f28 = 1.10000002f;
            }
            contact = &D_L02_001E80C0[2];
            a.v[0] = *contact;
            a.v[0].z += 0.15f;
            cnt = v->f2E * 6;
            for (i = 0; i < cnt; i++) {
                f32 f = func_0037E250(0.3f, 0.6f) * 210000.0f;
                u8 *rr;
                a.v[1].x = func_L01_00440918(0.0f, 0.0166666675f);
                a.v[1].y = func_L01_00440918(0.0f, 0.0166666675f);
                a.v[1].z = func_0037E250(0.25f, 0.8f) * 0.0166666675f;
                pos2 = a.v[0];
                pos2.x += func_L01_00440918(0.0f, 0.6f);
                pos2.y += func_L01_00440918(0.0f, 0.6f);
                pos2.z += func_L01_00440918(0.0f, 0.2f);
                rr = func_L01_0046C468(&pos2, &a.v[1], (func_0037E208(35, 60)), 0x128090A0,
                                       func_0037E1D8(2) != 0 ? 1 : -1, 0x32, 0, f, f, 0.0f, 0);
                if (rr != 0) {
                    rr[2] = D_L02_0021E158[23][0];
                    rr[3] = 0x44;
                }
                if (v->f4 != 0) {
                    self->state = 3;
                    v->v.z = 0.0f;
                    self->pos.z = D_L02_001E80C0[2].z + 0.98f;
                    v->f8 = 0.00555555569f;
                }
            }
            func_0039FE80(0, 0, self);
            {
            f32 dd = func_003887C8(&self->pos, D_001A4C60);
            f32 e = ((f32)v->f2E * dd == 0.0f) ? 1.0f : 0.5f / dd;
            D_L02_001E1380.f20 = e;
            }
            D_L02_001E1380.f28 = 0x19;
            D_L02_001E1380.f2C = 0;
            if (--v->f2E == 0) self->state = 3;
        }
        func_L01_00444070(self, v->f6 == 0 ? 0.7f : 1.1f);
        hit = 0;
        n = func_003CF790(&self->pos, 0, self, 0, v->f6 == 0 ? 0.8f : 1.1f);
        if (n != 0) {
            s32 j;
            for (j = 0; j < n; j++) {
                if (D_L02_001EC140[j]->fAA != 0x18C2) {
                    if (D_L02_001EC140[j]->fAA == 0) {
                        if (D_001A4BE0.f36E != 0 && D_001A4BE0.f33C > 0.5f) {
                            tmp = v->v;
                            func_003886E8(&tmp, &tmp, 3.0f);
                            tmp.w = 5627.9248f;
                            self->f98 = self->f24->f10;
                            func_L01_00443628(&a, self, 1, func_L01_00417EA0() != 0 ? D_L02_002EF270[D_001D545C] : 1.0f, &tmp);
                        } else if (D_001A4BE0.f25C4 != 0x91 && D_001A4BE0.f2850 != 0) {
                            if (D_001A4BE0.f1DC == 0) {
                                self->f98 = 0;
                                func_L01_00443610(&a, self, 8,
                                                  func_L01_00417EA0() != 0 ? D_L02_002EF270[D_001D545C_sda] : 1.0f);
                                hit = 1;
                            } else {
                                D_001A4BE0.f1DC = 0;
                                self->f98 = 0;
                                func_L01_00443610(&a, self, 8, 0.0f);
                                hit = 1;
                            }
                        }
                    } else {
                        tmp = v->v;
                        func_003886E8(&tmp, &tmp, 3.0f);
                        tmp.w = 5627.9248f;
                        self->f98 = self->f24->f10;
                        func_L01_00443628(&a, self, 0x10000, func_L01_00417EA0() != 0 ? D_L02_002EF270[D_001D545C] : 1.0f, &tmp);
                        hit = 1;
                    }
                    a.i.f19 = 1;
                    a.i.f1A = self->fAA;
                    a.i.f18 = 0;
                    func_L01_00443840(D_L02_001EC140[j], &a);
                }
            }
        }
        if (hit != 0) {
            if ((s32)D_L02_001E80D8[0] != D_001A4BE0.f25C0 || D_001A4BE0.f1DC == 0) {
                func_0039FE80(2, 0, self);
            }
        }
        if ((v->f6 == 0 && self->pos.y < 248.0f) || self->pos.z <= 22.0f) {
            self->state = 4;
            if (v->fC != -1) {
                u8 *e = D_001A30B0 + (v->fC << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) func_0039FB08(v->fC);
            }
            v->fC = -1;
            self->f98 = self->f24->f10;
        }
        break;
    case 3:
        prev = self->pos;
        v->v.z -= v->f8;
        vec_add_ab(&self->pos, &self->pos, &v->v);
        self->fF0 = func_00389380(self->fF0, v->f28);
        if (v->f6 == 1) self->fF8 = 2.3561945f;
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (func_L01_004A6D20(self, v->fC) == 0) v->fC = func_0039FE80(1, 4, self);
        if (func_003883C8(&v->f2C) != 0
            && (func_003CE740(&prev, &self->pos, 2, self, 0) != 0
                || func_L01_003F9498(&self->pos, 2, self, v->f24) != 0)) {
            V4_3A0EE8 *contact;
            f32 f;
            u8 *rr;
            if (v->f4 != 0) {
                if (D_L02_001E80D8[0] != 0 && D_L02_001E80D8[0]->fAA == 0x18C2) {
                    self->pos.z += 0.2f;
                } else {
                    func_L01_0040C260(&v->v, &v->v, &D_L02_001E80C0[4]);
                    v->f28 = func_00388770(&v->v);
                    if (v->v.z > 0.0f) v->v.z = 0.0f;
                }
            } else {
                func_L01_0040C260(&v->v, &v->v, &D_L02_001E80C0[4]);
                v->v.z *= 0.300000012f;
                v->v.y *= 1.14999998f;
                v->v.x = 0.0f;
                v->f28 = func_00388770(&v->v) * 0.600000024f;
                if (v->v.y < -0.100000001f) v->v.y = -0.150000006f;
                if (v->f28 > 1.10000002f) v->f28 = 1.10000002f;
            }
            contact = &D_L02_001E80C0[2];
            a.v[0] = *contact;
            func_003BF6A8(&a.v[0], 0.2f);
            *(u128_t *)&pos2 = 0;
            pos2.z = func_0037E250(0.05f, 0.5f) * 0.0166666675f;
            a.v[1] = pos2;
            f = func_0037E250(0.7f, 1.0f) * 210000.0f;
            rr = func_L01_0046C468(&a.v[0], &a.v[1], (func_0037E208(35, 60)), 0x128090A0,
                                   func_0037E1D8(2) != 0 ? 1 : -1, 0x32, 0, f, f, 0.0f, 0);
            if (rr != 0) {
                rr[2] = D_L02_0021E158[23][0];
                rr[3] = 0x44;
            }
            if (v->f4 != 0) self->pos.z = contact->z + 0.98f;
        }
        func_L01_00444070(self, v->f6 == 0 ? 0.7f : 1.1f);
        hit = 0;
        n = func_003CF790(&self->pos, 0, self, 0, v->f6 == 0 ? 0.8f : 1.1f);
        if (n != 0) {
            s32 j;
            for (j = 0; j < n; j++) {
                if (D_L02_001EC140[j]->fAA != 0x18C2) {
                    if (D_L02_001EC140[j]->fAA == 0) {
                        if (D_001A4BE0.f36E != 0 && D_001A4BE0.f33C > 0.5f) {
                            tmp = v->v;
                            func_003886E8(&tmp, &tmp, 3.0f);
                            tmp.w = 5627.9248f;
                            self->f98 = self->f24->f10;
                            func_L01_00443628(&a, self, 1, func_L01_00417EA0() != 0 ? D_L02_002EF270[D_001D545C] : 1.0f, &tmp);
                        } else if (D_001A4BE0.f25C4 != 0x91 && D_001A4BE0.f2850 != 0) {
                            if (D_001A4BE0.f1DC == 0) {
                                self->f98 = 0;
                                func_L01_00443610(&a, self, 8,
                                                  func_L01_00417EA0() != 0 ? D_L02_002EF270[D_001D545C_sda] : 1.0f);
                                hit = 1;
                            } else {
                                D_001A4BE0.f1DC = 0;
                                self->f98 = 0;
                                func_L01_00443610(&a, self, 8, 0.0f);
                                hit = 1;
                            }
                        }
                    } else {
                        tmp = v->v;
                        func_003886E8(&tmp, &tmp, 3.0f);
                        tmp.w = 5627.9248f;
                        self->f98 = self->f24->f10;
                        func_L01_00443628(&a, self, 0x10000, func_L01_00417EA0() != 0 ? D_L02_002EF270[D_001D545C] : 1.0f, &tmp);
                        hit = 1;
                    }
                    a.i.f19 = 1;
                    a.i.f1A = self->fAA;
                    a.i.f18 = 0;
                    func_L01_00443840(D_L02_001EC140[j], &a);
                }
            }
        }
        if (hit != 0) {
            if ((s32)D_L02_001E80D8[0] != D_001A4BE0.f25C0 || D_001A4BE0.f1DC == 0) {
                func_0039FE80(2, 0, self);
            }
        }
        if ((v->f6 == 0 && self->pos.y < 248.0f) || (d = func_003BE7F0(&self->pos, 0, 0, 0.5f), self->pos.z + 20.0f < d)
            || self->pos.z <= 22.0f) {
            self->state = 4;
            if (v->fC != -1) {
                u8 *e = D_001A30B0 + (v->fC << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) func_0039FB08(v->fC);
            }
            v->fC = -1;
            self->f98 = self->f24->f10;
        }
        break;
    case 4:
        prev = self->pos;
        v->v.z -= v->f8;
        vec_add_ab(&self->pos, &self->pos, &v->v);
        self->fF0 = func_00389380(self->fF0, v->f28);
        if (v->f6 == 1) self->fF8 = 2.3561945f;
        mode = self->pos.z <= 22.0f ? 0xB20 : 0;
        if (func_003883C8(&v->f2C) != 0
            && (func_003CE740(&prev, &self->pos, mode, self, 0) != 0
                || func_L01_003F9498(&self->pos, mode, self, v->f24) != 0)) {
            f32 f;
            u8 *rr;
            func_L01_0040C260(&v->v, &v->v, &D_L02_001E80C0[4]);
            v->v.x *= 0.899999976f;
            v->v.y *= 0.899999976f;
            a.v[0] = D_L02_001E80C0[2];
            func_003BF6A8(&a.v[0], 0.2f);
            *(u128_t *)&pos2 = 0;
            pos2.z = func_0037E250(0.05f, 0.5f) * 0.0166666675f;
            a.v[1] = pos2;
            f = func_0037E250(0.3f, 1.0f) * 210000.0f;
            rr = func_L01_0046C468(&a.v[0], &a.v[1], (func_0037E208(35, 60)), 0x128090A0,
                                   func_0037E1D8(2) == 0 ? -1 : 1, 0x10, 0, f, f, 0.0f, 0);
            if (rr != 0) {
                rr[2] = D_L02_0021E158[23][0];
                rr[3] = 0x44;
            }
            func_0039FE80(0, 0, self);
        }
        if (v->f5 == 0) {
            if (self->pos.z < 21.0f) {
                rr = func_L01_00301508(&self->pos, 9, v->f6 == 1 ? 2.5f : 2.0f, 1.1f);
                if (rr != 0) func_L01_00438908(rr, 0x7F, 0x30, 0x1F);
                for (k = 0; k < 20; k++) {
                    f32 ang = func_0037E2A8();
                    f32 dd = func_0037E250(0.0f, 0.0500000045f);
                    u8 *r;
                    a.v[0].x = func_00388960(ang) * dd;
                    a.v[0].y = func_00388978(ang) * dd;
                    a.v[0].z = func_0037E250(0.0500000045f, 0.13333334f);
                    r = func_L01_00465410(&self->pos, &a.v[0], func_0037E1D8(2), func_0037E208(90, 120));
                    if (r != 0) r[2] = D_L02_0021E158[91][0];
                }
                v->f5 = 1;
            }
        }
        if (func_00388398(&v->t20) != 0 || self->pos.z < 17.0f || self->pos.x < 2.0f || self->pos.x > 1021.0f
            || self->pos.y < 2.0f || self->pos.y > 1021.0f || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        break;
    case 5:
        func_003BD360(self);
        break;
    }
}
/* localdecomp:end func_L02_0039F148 */
