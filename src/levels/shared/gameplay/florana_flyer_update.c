#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x30]; u16 f44; } Own_003A3988;
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[0x10];
    u8 f44;
    u8 pad45[0x1A];
    u8 f5F;
    u8 pad60[0x100];
    u8 b160[0xC0];
    vu0_v4 v220;
    s32 f230;
    s16 f234;
    u8 pad236[0x9A];
    s32 f2D0;
    u8 pad2D4[2];
    s16 f2D6;
    s32 f2D8;
    s32 f2DC;
    vu0_v4 v2E0;
    vu0_v4 v2F0;
    s32 f300;
    u8 b304[0xC];
    f32 f310;
    s32 f314;
    u8 pad318[8];
    u8 b320[0x10];
} Dat_003A3988;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    Own_003A3988 *owner;
    u8 pad28[0xC];
    union { u16 w; u8 b0; } fl;
    u8 pad36[0xC];
    u8 f42;
    u8 f43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x14];
    u8 f60;
    u8 pad61[7];
    Dat_003A3988 *d;
    u8 pad6C[0x29];
    u8 mode;
    u16 f96;
    s32 f98;
    u8 pad9C[0x20];
    u8 fBC;
    u8 padBD[0x37];
    f32 fF4;
    f32 fF8;
} Obj_003A3988;
typedef struct {
    u8 pad0[0xD8];
    f32 fD8;
    u8 padDC[0x284];
    s32 f360;
    u8 pad364[0x225C];
    s32 f25C0;
} Glob_003A3988;

/* localdecomp:start func_L02_003A3988 */
#include "vu0.h"


extern s32 func_L02_003A49F0(void *);
extern void func_L02_003A5010(s32);
extern void func_L02_003A5030(void *);
extern void func_003C2880(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern void func_L01_004739D8(void *, void *, f32, s32, s32, s16, s32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_004561E0(void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_L01_00454370(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_0045A898(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_00448890(void *, void *, f32, f32, f32, f32, s32);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_00459188(void *, s32, void *);
extern void func_L01_00458F78(void *, void *, s32, s32);
extern void func_L01_0045A7A8(void *, void *, f32);
extern void func_L01_0045A748(void *, void *);
extern f32 func_L01_004395E0(void *);
extern void func_L01_0045BD10(void *, f32);
extern void func_L01_004468C8(void *, s32, f32, s32, f32, f32, s32, s32, s32);

__asm__(".extern D_L02_001D6694, 4");
__asm__(".extern D_L02_001DDCF0, 4");
__asm__(".extern D_L02_001DDD00, 4");
__asm__(".extern D_L02_001DDD04, 4");
__asm__(".extern D_L02_001DDD14, 4");
__asm__(".extern D_L02_001DDCF4, 4");
__asm__(".extern D_L02_001DDD10, 4");
__asm__(".extern D_L02_001DDD08, 4");
__asm__(".extern D_L02_001DDD0C, 4");
__asm__(".extern D_L02_001DDCF8, 4");
__asm__(".extern D_L02_001DDCFC, 4");
__asm__(".extern D_L02_001DDCA4, 4");
__asm__(".extern D_L02_001DDCAC, 4");
__asm__(".extern D_L02_001DDCB8, 4");
__asm__(".extern D_L02_001DDCBC, 4");
__asm__(".extern D_L02_001DDCC0, 4");
__asm__(".extern D_L02_001DDCC4, 4");
__asm__(".extern D_L02_001DDCE8, 4");
__asm__(".extern D_L02_001DDCC8, 4");
__asm__(".extern D_L02_001DDCA8, 4");
__asm__(".extern D_L02_001DDCCC, 4");
__asm__(".extern D_L02_001DDCD0, 4");
__asm__(".extern D_L02_001DDCB0, 4");
__asm__(".extern D_L02_001DDCB4, 4");
__asm__(".extern D_L02_001DDCD4, 4");
__asm__(".extern D_L02_001DDCDC, 4");
__asm__(".extern D_L02_001DDCE0, 4");
__asm__(".extern D_L02_001DDCD8, 4");
__asm__(".extern D_L02_001DDCEC, 4");
__asm__(".extern D_L02_001DDCE4, 4");
extern Glob_003A3988 D_001A4BE0;
extern s32 D_L02_001D6694;
extern s32 D_L02_001DDCF0;
extern f32 D_L02_001DDD00;
extern f32 D_L02_001DDD04;
extern f32 D_L02_001DDD14;
extern f32 D_L02_001DDCF4;
extern f32 D_L02_001DDD10;
extern f32 D_L02_001DDD08;
extern f32 D_L02_001DDD0C;
extern s32 D_L02_001DDCF8;
extern s32 D_L02_001DDCFC;
extern s32 D_L02_001DDCA4;
extern f32 D_L02_001DDCAC;
extern f32 D_L02_001DDCB8;
extern f32 D_L02_001DDCBC;
extern f32 D_L02_001DDCC0;
extern f32 D_L02_001DDCC4;
extern s32 D_L02_001DDCE8;
extern f32 D_L02_001DDCC8;
extern s32 D_L02_001DDCA8;
extern f32 D_L02_001DDCCC;
extern f32 D_L02_001DDCD0;
extern f32 D_L02_001DDCB0;
extern f32 D_L02_001DDCB4;
extern s32 D_L02_001DDCD4;
extern s32 D_L02_001DDCDC;
extern s32 D_L02_001DDCE0;
extern s32 D_L02_001DDCD8;
extern s32 D_L02_001DDCEC;
extern s32 D_L02_001DDCE4;

/* Per-frame update of a flying enemy: removes it when its setup or hit check says so, bursts it
   into particles when its health runs out, then runs its behavior sub-state (+0x95) and movement
   state (+0x20): wandering, approaching a point, circling back and attacking. */
void func_L02_003A3988(Obj_003A3988 *self) {
    Dat_003A3988 *vars;
    vu0_v4 axis, a, b, c;
    s32 i, k, j, knockback_result, s16v, s17v;
    f32 f20, f21;
    f32 *yaw;
    f32 target_yaw;

    vars = self->d;
    if (func_L02_003A49F0(self) != 0) {
        func_003C2880(self);
        return;
    }
    if (D_L02_001D6694 == 2) {
        if ((self->fl.b0 ^ 1) & 1) {
            self->f98 = 0;
            self->fl.w = (self->fl.w | 0x41) & 0xEFFF;
            func_L01_004AA7E8(self, 1);
            vars->f314 = 1;
        }
        return;
    }
    if (vars->f314 != 0) {
        self->fl.w &= 0xFFBE;
        self->fl.w |= self->owner->f44 & 0x1000;
        self->f98 = self->owner->f10;
        vars->f314 = 0;
    }
    /* Out of health: throw the two particle bursts and remove the moby. Sub-state 3 (knocked
       back) waits for the flight to end first. */
    if (vars->f30 <= 0.0f && self->mode != 3) {
        func_L02_003A5010((s32)self);
        func_003A52A0(3, 0, self);
        {
            s32 i, k, j;
            *(u128_t *)&axis = 0;
            axis.z = 1.0f;
            for (i = 0; i < D_L02_001DDCF0; i++) {
                func_0038CF68(&a, &axis, func_003824E0(D_L02_001DDD00, D_L02_001DDD04) * 0.020000001f);
                func_003C4C18(&a, D_L02_001DDD14 * 0.020000001f);
                func_0038CF68(&b, &axis, D_L02_001DDCF4);
                vec_add_ab(&b, &b, &self->pos);
                func_003C4C18(&b, D_L02_001DDD10);
                f20 = func_003824E0(D_L02_001DDD08, D_L02_001DDD0C) * 210000.0f;
                func_L01_004739D8(&b, &a, f20, D_L02_001DDCF8, D_L02_001DDCFC, (func_00382498(120, 240) * 5 + 2) / 6, 0);
            }
            for (k = 0; k < D_L02_001DDCA4; k++) { f32 ang2, hgt, rad;
                a = self->pos;
                func_003C4C18(&a, D_L02_001DDCAC);
                ang2 = func_00382538();
                rad = func_003824E0(D_L02_001DDCB8, D_L02_001DDCBC);
                hgt = func_003824E0(D_L02_001DDCC0, D_L02_001DDCC4);
                rad = rad * 0.020000001f;
                qzero(&b);
                b.x += func_0038D098(ang2) * rad;
                b.y += func_0038D0B0(ang2) * rad;
                b.z += hgt * 0.020000001f;
                c = b;
                c.z -= D_L02_001DDCC8 * 0.00040000002f * (f32)((D_L02_001DDCE8 * 5 + 2) / 6);
                for (j = 0; j < D_L02_001DDCA8; j++) {
                    f32 r1, r2;
                    r1 = func_003824E0(0.5f, 1.5f);
                    b.w = r1 * D_L02_001DDCCC;
                    c.w = r1 * D_L02_001DDCD0;
                    func_003C4C18(&a, D_L02_001DDCB0);
                    func_003C4C18(&c, D_L02_001DDCB4 * 0.020000001f);
                    s16v = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L02_001DDCD4, D_L02_001DDCDC);
                    s17v = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L02_001DDCD8, D_L02_001DDCE0);
                    r2 = func_003824E0((f32)D_L02_001DDCEC * 0.5f, (f32)D_L02_001DDCEC * 2.5f);
                    func_L01_00463378(&a, &b, &c, s16v, s17v, (D_L02_001DDCE4 * 5 + 2) / 6,
                                      (D_L02_001DDCE8 * 5 + 2) / 6, (s32)((r2 * 5.0f + 2.0f) / 6.0f), -1);
                }
            }
        }
        func_003C2880(self);
        return;
    }
    switch (self->mode) {
    case 0:
        if (func_L01_004561E0(self) != 0) {
            vars->f2D6 = (func_00382498(0, 30) * 5 + 2) / 6;
        }
        if (vars->f234 == 1) {
            if (func_0038CB00(&vars->f2D6) != 0) {
                func_L01_004450F0(self, 3, 2);
                break;
            }
        }
        if (vars->f2D8 != 0) {
            if (func_0038CB00(&vars->f2D6) != 0) {
                func_L01_004450F0(self, 2, 1);
                vars->f2D8 = 0;
                if (vars->f2D0 < 250) {
                    vars->f2D0 = (func_00382498(480, 600) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 1:
        if (vars->f234 == 1) {
            func_L01_004450F0(self, 3, 2);
            break;
        }
        if (vars->f2D0 == 0) {
            func_L01_004450F0(self, 1, 0);
        }
        break;
    case 2:
        if (vars->f230 == D_001A4BE0.f25C0) {
            if (D_001A4BE0.f360 != 0) {
                func_003C4138(&self->pos.z, D_001A4BE0.fD8, 0.060000002f);
            }
        } else {
            func_003C4138(&self->pos.z, vars->v220.z, 0.020000001f);
        }
        if (vars->f234 != 1) {
            if (func_L01_004561E0(self) == 0) {
                func_L01_004450F0(self, 1, 0);
                if (self->f43 != 1) {
                    func_003C3A10(self, 1, 0, 0);
                }
                vars->f2D0 = (func_00382498(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        knockback_result = func_L01_00454370(self, vars->b160);
        if (vars->f30 <= 0.0f) {
            self->fF4 = func_0038DAB8(self->fF4, 0.6981317f);
            if (self->fBC == 0) {
                func_003A52A0(3, 0, self);
                self->fBC = 1;
            }
        }
        if (knockback_result & 1) {
            func_L02_003A5010((s32)self);
            {
                s32 i, k, j;
                *(u128_t *)&axis = 0;
                axis.z = 1.0f;
                for (i = 0; i < D_L02_001DDCF0; i++) {
                    func_0038CF68(&a, &axis, func_003824E0(D_L02_001DDD00, D_L02_001DDD04) * 0.020000001f);
                    func_003C4C18(&a, D_L02_001DDD14 * 0.020000001f);
                    func_0038CF68(&b, &axis, D_L02_001DDCF4);
                    vec_add_ab(&b, &b, &self->pos);
                    func_003C4C18(&b, D_L02_001DDD10);
                    f20 = func_003824E0(D_L02_001DDD08, D_L02_001DDD0C) * 210000.0f;
                    func_L01_004739D8(&b, &a, f20, D_L02_001DDCF8, D_L02_001DDCFC, (func_00382498(120, 240) * 5 + 2) / 6, 0);
                }
                for (k = 0; k < D_L02_001DDCA4; k++) { f32 ang2, hgt, rad;
                    a = self->pos;
                    func_003C4C18(&a, D_L02_001DDCAC);
                    ang2 = func_00382538();
                    rad = func_003824E0(D_L02_001DDCB8, D_L02_001DDCBC);
                    hgt = func_003824E0(D_L02_001DDCC0, D_L02_001DDCC4);
                    rad = rad * 0.020000001f;
                    qzero(&b);
                    b.x += func_0038D098(ang2) * rad;
                    b.y += func_0038D0B0(ang2) * rad;
                    b.z += hgt * 0.020000001f;
                    c = b;
                    c.z -= D_L02_001DDCC8 * 0.00040000002f * (f32)((D_L02_001DDCE8 * 5 + 2) / 6);
                    for (j = 0; j < D_L02_001DDCA8; j++) {
                        f32 r1, r2;
                        r1 = func_003824E0(0.5f, 1.5f);
                        b.w = r1 * D_L02_001DDCCC;
                        c.w = r1 * D_L02_001DDCD0;
                        func_003C4C18(&a, D_L02_001DDCB0);
                        func_003C4C18(&c, D_L02_001DDCB4 * 0.020000001f);
                        s16v = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L02_001DDCD4, D_L02_001DDCDC);
                        s17v = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L02_001DDCD8, D_L02_001DDCE0);
                        r2 = func_003824E0((f32)D_L02_001DDCEC * 0.5f, (f32)D_L02_001DDCEC * 2.5f);
                        func_L01_00463378(&a, &b, &c, s16v, s17v, (D_L02_001DDCE4 * 5 + 2) / 6,
                                          (D_L02_001DDCE8 * 5 + 2) / 6, (s32)((r2 * 5.0f + 2.0f) / 6.0f), -1);
                    }
                }
            }
            func_003C2880(self);
            return;
        } else if (knockback_result & 2) {
            if (vars->f234 == 1) {
                func_L01_004450F0(self, 3, 2);
            } else {
                func_L01_004450F0(self, 2, 1);
                vars->f2D0 = (func_00382498(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    }
    /* Movement, by state. */
    switch (self->state) {
    case 2:
        break;
    case 1:
        if (func_L01_004561B8(self) != 0) {
            f20 = func_00382538();
            f21 = func_003824E0(1.0f, 3.0f);
            qzero(&vars->v2F0);
            vars->v2F0.x = func_0038D098(f20) * f21;
            vars->v2F0.y = func_0038D0B0(f20) * f21;
            vec_add_ab(&vars->v2F0, &vars->v2F0, &vars->v2E0);
            if (vars->f300 != -1 && func_L01_00456500(&vars->v2F0, vars->f300) == 0) {
                vars->v2F0 = vars->v2E0;
            }
            vars->f2DC = func_00382498(300, 530);
            func_L01_0045BD78(self, 0.0064000003f, 0.120000005f, 0.005585054f, 0.34906587f);
        }
        func_L01_0045A898(self, &vars->v2F0, self->fF8);
        yaw = &self->fF8;
        target_yaw = func_0038D160(vars->v2F0.x - self->pos.x, vars->v2F0.y - self->pos.y);
        func_L01_00448890(yaw, vars->b304, target_yaw, 0.005585054f, 0.005585054f, 0.34906587f, 0);
        if (func_0038CF38(&self->pos, &vars->v2F0) < 0.75f) {
            f20 = func_00382538();
            f21 = func_003824E0(1.0f, 3.0f);
            qzero(&vars->v2F0);
            vars->v2F0.x = func_0038D098(f20) * f21;
            vars->v2F0.y = func_0038D0B0(f20) * f21;
            vec_add_ab(&vars->v2F0, &vars->v2F0, &vars->v2E0);
            if (vars->f300 != -1 && func_L01_00456500(&vars->v2F0, vars->f300) == 0) {
                vars->v2F0 = vars->v2E0;
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(self) != 0) {
            func_L01_00459188(self, vars->f230, vars->b320);
            func_L01_0045BD78(self, 0.0068000006f, 0.14000002f, 0.010053097f, 0.25132743f);
        }
        func_L01_00458F78(self, vars->b320, 0, 0);
        func_L01_0045A7A8(self, vars->b320, vars->f310);
        if (func_0038CF38(&self->pos, &vars->v220) < 1.3f) {
            if (self->f43 != 3) {
                func_003C3A10(self, 3, 0, 5);
            }
            func_L01_004450F0(self, 4, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(self) != 0) {
            vec_sub_ba(&axis, &self->pos, &vars->v220);
            func_0038CF68(&axis, &axis, func_003824E0(4.0f, 5.0f));
            vec_add_ab(&vars->v2F0, &self->pos, &axis);
        }
        func_L01_0045A748(self, &vars->v2F0);
        if (func_0038CF38(&self->pos, &vars->v2F0) < 0.5f || self->f96 >= 0x79) {
            func_L01_004450F0(self, 3, -1);
        }
        break;
    case 4:
        func_L01_0045BD78(self, 0.0192f, 0.36f, 0.010053097f, 0.25132743f);
        if (func_0038CF38(&self->pos, &vars->v220) > 1.2f && self->f42 == 3 && func_L01_004395E0(self) > 8.0f) {
            self->f48 = 1.0f;
        } else if (self->f42 == 3) {
            func_L01_004395E0(self);
        }
        func_L01_0045BD10(self, func_0038D160(vars->v220.x - self->pos.x, vars->v220.y - self->pos.y));
        self->f48 = 1.0f;
        if (vars->f5F != 0) {
            func_L01_004468C8(self, 0, 0.5f, 0x10001, (f32)vars->f44, 1.0f, 0, 1, 0);
        } else {
            func_L01_004468C8(self, 0, 0.5f, 1, (f32)vars->f44, 1.0f, 0, 1, 0);
        }
        if (self->f60 & 2) {
            if (self->f43 != 1) {
                func_003C3A10(self, 1, 0, 5);
            }
            func_L01_004450F0(self, 5, -1);
            func_L01_0045BD78(self, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
            if (vars->f230 != D_001A4BE0.f25C0) {
                func_L01_004450F0(self, 3, -1);
            }
        }
        break;
    }
    func_L02_003A5030(self);
}
/* localdecomp:end func_L02_003A3988 */

/* localdecomp:start func_L02_003A49F0 */
extern s32 func_L02_003A4CC0(void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L02_003A5138(void *);
extern void func_L01_00459C50(s32);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 D_001D545C;
extern s32 D_001D545C_003A49F0;
__asm__(".extern D_001D545C_003A49F0, 16");
extern s32 D_001D67B0;
extern s32 D_001D67B0_003A49F0;
__asm__(".extern D_001D67B0_003A49F0, 16");
extern s32 D_L02_001DE4C0;

/* Damage and upkeep step for the flying enemy: returns 1 when it should be removed. Handles hits
   (counting kills by three weapon moby classes on level 5 toward skill point 7) and, every
   eighth frame, joins the enemy roster and looks for a target. */
s32 func_L02_003A49F0(void *arg)
{
    u8 *a0 = arg;
    u8 *vars = *(u8 **)(a0 + 0x68);
    u8 *attacker;

    if (a0[0x20] == 0 && func_L02_003A4CC0(a0) != 0) {
        return 1;
    }
    if (vars[0x3E] == 2) {
        goto die;
    }
    attacker = 0;
    if (D_001D545C == 5) {
        u8 *hit = func_L01_00447490(a0, 0x10000, 1);
        if (hit != 0) {
            attacker = *(u8 **)(hit + 0x20);
        }
    }
    if (func_L01_00452FB0(a0, vars + 0x160, 0, 0, 0) != 0) {
        func_L02_003A5138(a0);
        if (D_001D545C_003A49F0 == 5 && *(f32 *)(vars + 0x30) <= 0.0f && attacker != 0) {
            s16 attacker_class = *(s16 *)(attacker + 0xAA);
            if (attacker_class == 0x189B || attacker_class == 0x1BC3 || attacker_class == 0x1D3E) {
                s32 kill_count = D_001D67B0_003A49F0 + 1;
                D_001D67B0 = kill_count;
                if (kill_count >= 15) {
                    func_L01_00459C50(7);
                }
            }
        }
    }
    func_L01_00452860(a0, vars + 0x30, 0);
    if (vars[0x5E] != 0) {
die:
        func_L02_003A5010((s32)a0);
        return 1;
    }
    if ((*(s16 *)(a0 + 0xB2) + 8) % 8 != D_L02_001DE4C0 % 8) {
        return 0;
    }
    if (vars[0x5F] != 0) {
        func_L01_00456BD0(a0, 3);
        if (a0[0x95] == 0) {
            func_L01_00456C98(a0, *(s32 *)(vars + 0x2C0), *(f32 *)(vars + 0x2C4), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            func_L01_00456C98(a0, *(s32 *)(vars + 0x2C8), *(f32 *)(vars + 0x2CC), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        if (*(f32 *)(vars + 0x2CC) > 0.0f) {
            func_L01_00456BD0(a0, 3);
        }
        if (a0[0x95] == 0) {
            func_L01_00456C98(a0, *(s32 *)(vars + 0x2C0), *(f32 *)(vars + 0x2C4), vars + 0x2E0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        } else {
            func_L01_00456C98(a0, *(s32 *)(vars + 0x2C8), *(f32 *)(vars + 0x2CC), vars + 0x2E0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L02_003A49F0 */

/* localdecomp:start func_L02_003A4CC0 */
/* from the NTSC-U draft nonmatching/levels/func_L02_003A4CC0.c (func_L02_003A2DA8), with PAL names and constants */
typedef struct {
    u8 pad000[0x30];
    f32 f030;
    s16 h034;
    u8 pad036[0x3];
    u8 b039;
    u8 pad03A[0x4];
    u8 b03E;
    u8 pad03F[0x1];
    f32 f040;
    u8 pad044[0x14];
    u8 b058;
    u8 pad059[0x1];
    u8 b05A;
    u8 pad05B[0x15];
    f32 f070;
    f32 f074;
    f32 f078;
    f32 f07C;
    f32 f080;
    u8 pad084[0x18];
    f32 f09C;
    f32 f0A0;
    u8 pad0A4[0x4];
    s32 i0A8;
    u8 pad0AC[0xC4];
    u8 b170;
    u8 pad171[0x5];
    u8 b176;
    u8 pad177[0x5];
    f32 f17C;
    f32 f180;
    f32 f184;
    f32 f188;
    f32 f18C;
    f32 f190;
    f32 f194;
    u8 pad198[0x4];
    f32 f19C;
    f32 f1A0;
    u8 pad1A4[0x4];
    u8 b1A8;
    u8 pad1A9[0x29];
    u8 b1D2;
    u8 b1D3;
    u8 pad1D4[0x2];
    u8 b1D6;
    u8 b1D7;
    u8 b1D8;
    u8 b1D9;
    u8 b1DA;
    u8 b1DB;
    u8 pad1DC[0xE8];
    f32 f2C4;
    u8 pad2C8[0x18];
    vu0_v4 home;
    u8 pad2F0[0x18];
    f32 f308;
    u8 pad30C[0x4];
    f32 f310;
} Vars_003A4CC0;
typedef struct {
    u8 pad000[0x24];
    f32 scale;
} Class_003A4CC0;
typedef struct {
    u8 pad000[0x10];
    vu0_v4 pos;
    u8 pad020[0x4];
    Class_003A4CC0 *cls;
    u8 pad028[0x4];
    f32 scale;
    u8 pad030[0x13];
    u8 anim;
    u8 pad044[0x24];
    Vars_003A4CC0 *vars;
} Object_003A4CC0;
extern s32 D_L02_001D67B0;
__asm__(".extern D_L02_001D67B0, 4");
extern s32 D_001D545C;
extern s32 D_001D545C_003A4CC0;
__asm__(".extern D_001D545C_003A4CC0, 16");
extern f32 func_00382538(void);
extern f32 func_003C3D30(void *, s32, f32, void *);
extern f32 func_L01_00443A18(f32, f32);

/* Sets up the flying enemy's pvars on its first frame: home position, hover height, walker
   speeds, size (four times the class scale) and first state. Returns 1 when the enemy should be
   removed instead (level 2, with +0x2C4 below 1). */
s32 func_L02_003A4CC0(void *arg) {
    Object_003A4CC0 *moby = arg;
    Vars_003A4CC0 *vars = moby->vars;
    vu0_v4 *pos = &moby->pos;

    vars->home = moby->pos;
    D_L02_001D67B0 = 0;
    vars->f308 = func_00382538();
    moby->pos.z = func_003C3D30(pos, 0, 0.5f, 0) + 0.5f;
    if (moby->pos.z < 2.0f) {
        moby->pos.z = vars->home.z;
    }
    if (vars->f2C4 < 1.0f && D_001D545C == 2) {
        return 1;
    }
    vars->f310 = func_L01_00443A18(15.0f, 35.0f) * 0.017453292f;
    vars->b170 = 6;
    vars->b176 = 0;
    vars->b1D6 = 1;
    vars->f184 = 0.010000001f;
    vars->f190 = 0.5f;
    vars->b1A8 = 3;
    vars->b1D3 = 15;
    vars->b1D2 = 6;
    vars->f17C = 0.3f;
    vars->f180 = 0.020000001f;
    vars->f188 = 0.010000001f;
    vars->f18C = 0.00040000002f;
    vars->f194 = 0.5f;
    vars->f19C = 0.15f;
    vars->b1D7 = 1;
    vars->b1DB = 255;
    vars->b1D8 = 0;
    vars->b1D9 = 0;
    vars->b1DA = 0;
    if (vars->home.z > 310.0f) {
        if (D_001D545C_003A4CC0 == 2) {
            vars->f1A0 = 310.0f;
        }
    } else {
        if (D_001D545C_003A4CC0 == 2) {
            vars->f1A0 = 25.0f;
        }
    }
    if (D_001D545C_003A4CC0 == 5) {
        vars->f1A0 = moby->pos.z - 25.0f;
    }
    moby->scale = moby->cls->scale * 4.0f;
    vars->f07C = 1.0f;
    vars->i0A8 |= 4;
    vars->f070 = 0.45f;
    vars->f074 = 0.05f;
    vars->f078 = 0.5f;
    vars->f080 = 0.7853982f;
    vars->f0A0 = 0.34906584f;
    vars->f09C = 0.00392f;
    func_L01_0045BD78(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    vars->b058 = 20;
    vars->b05A = 14;
    if (vars->h034 == 0) {
        vars->f030 = 1.0f;
        vars->h034 = 1;
    }
    vars->b039 = 1;
    vars->b03E = 1;
    vars->f040 = 0.3f;
    func_L01_004450F0(moby, 1, 0);
    if (moby->anim != 1) {
        func_003C3A10(moby, 1, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L02_003A4CC0 */

/* localdecomp:start func_L02_003A5010 */
void func_L01_004443E8(s32, s32, s32);
/* Reports the moby as killed (moby_killed with 0 and 3). */
void func_L02_003A5010(s32 moby) {
    func_L01_004443E8(moby, 0, 3);
}
/* localdecomp:end func_L02_003A5010 */
