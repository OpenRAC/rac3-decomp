#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L07_0035B3B8 */
typedef union { vu0_q q; f32 f[4]; } QV_35B3B8;
struct M_35B3B8;
typedef struct V_35B3B8 {
    u8 pad0[0x64];
    f32 f64;
    u8 pad68[0x134 - 0x68];
    u8 f134[0xC];
    struct M_35B3B8 *f140;
    u8 f144[0xC];
    s32 f150;
    u8 pad154[0x160 - 0x154];
    QV_35B3B8 v160;
    QV_35B3B8 v170;
    QV_35B3B8 v180;
    QV_35B3B8 v190;
    QV_35B3B8 v1A0;
    u8 pad1B0[0x1C0 - 0x1B0];
    s32 f1C0;
    u8 pad1C4[4];
    f32 f1C8;
    f32 f1CC;
    struct M_35B3B8 *f1D0;
    f32 f1D4;
} V_35B3B8;
typedef struct M_35B3B8 {
    u8 pad0[0x10];
    union { vu0_q pos; f32 pf[4]; };
    u8 state;
    u8 pad21[0x1F];
    u8 pad40[2];
    u8 anim;
    u8 b43;
    u8 pad44[4];
    f32 speed;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[7];
    V_35B3B8 *vars;
    u8 pad6C[0xC];
    u32 w78;
    u8 pad7C[0xF8 - 0x7C];
    f32 yaw;
} M_35B3B8;
typedef struct { M_35B3B8 *p; s32 pad[3]; } G16_35B3B8;
extern G16_35B3B8 D_001A71A0;
extern G16_35B3B8 D_001E8C18;
extern vu0_q D_001A4C60;

extern s32 func_L07_0035C958(M_35B3B8 *);
extern void func_L07_0035CC10(M_35B3B8 *, f32);
extern void func_L07_0035D080(M_35B3B8 *);
extern void func_L07_0035CAB8(M_35B3B8 *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_003C3410(u8 *);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_0045A898(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 *func_00382348(void *);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 func_L01_004395E0(void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003C41A0(void *, void *, f32, f32, f32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_00382468(s32);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0045AA30(void *, void *);
extern s32 func_0038CAD0(void *);

/* Update of a deployed helper robot, probably an Agent of Doom: it follows the hero, wanders
   near him when close, jumps or drops to reach goals, chases any enemy it has found and blows up
   on reaching it or when its lifetime timer runs out. */
void func_L07_0035B3B8(M_35B3B8 *moby) {
    V_35B3B8 *vars = moby->vars;
    QV_35B3B8 point;
    QV_35B3B8 offset;

    func_L07_0035C958(moby);
    switch (moby->state) {
    /* Follow the hero. */
    case 3: {
        s32 mode;
        f32 ang;
        f32 *yp;
        QV_35B3B8 *vp;
        if (func_L01_004561B8(moby)) {
            M_35B3B8 *p = D_001A71A0.p;
            vars->f1D0 = p;
            vars->v190.q = p->pos;
            vars->v180.q = p->pos;
            vars->v1A0.q = p->pos;
            func_L07_0035CC10(moby, 12.0f);
            vars->v170.q = moby->pos;
            func_L01_0045BD78(moby, 0.0052000005f, 0.050000004f, 0.0050265486f, 0.25132743f);
        }
        mode = func_L01_003C3410((u8 *)moby);
        if (mode == 0) {
            func_L07_0035D080(moby);
            point.q = D_001A4C60;
            if (func_0038CF38(&vars->v1A0, &point) > 1.0f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                func_L07_0035CC10(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            vp = &vars->v180;
            if (func_0038CF38(&moby->pos, vp) < 0.75f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                func_L07_0035CC10(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            if (func_0038CF38(&moby->pos, &vars->v170) > 4.0f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                func_L07_0035CC10(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            vars->v190.q = vars->f1D0->pos;
            yp = &moby->yaw;
            func_L01_0045A898(moby, vp, moby->yaw);
            ang = func_0038D160(vars->v180.f[0] - moby->pf[0], vars->v180.f[1] - moby->pf[1]);
            func_L01_00448890(yp, ang, vars->f134, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        if (func_0038CF38(&moby->pos, &D_001A4C60) < 2.0f) {
            if (moby->b43 != 5) func_003C3A10(moby, 5, 0, 8);
            func_L01_004450F0(moby, 0, -1);
        }
        if (mode == 1) {
            if (vars->f1CC <= moby->pf[2] || fabs_asm(moby->pf[2] - vars->f1CC) < 0.5f) {
                func_L01_004450F0(moby, 7, -1);
            } else {
                func_L01_004450F0(moby, 8, -1);
            }
            if (moby->b43 != 8) func_003C3A10(moby, 8, 0, 7);
        } else if (mode == 2) {
            yp = &moby->yaw;
            ang = func_0038D160(vars->v190.f[0] - moby->pf[0], vars->v190.f[1] - moby->pf[1]);
            func_L01_00448890(yp, ang, vars->f134, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        break;
    }
    case 7: {
        f32 d;
        f32 *s;
        vu0_q *pp;
        pp = &moby->pos;
        point.q = moby->pos;
        if (func_L01_004561B8(moby)) {
            vars->f1C8 = 0;
            vars->f1D4 = moby->pf[2];
            vars->v160.f[2] = vars->f1CC;
            vars->f150 = 0;
        }
        if (vars->f140) {
            s = func_00382348(vars->f140);
            d = func_0038CF38(pp, &vars->f140->pos);
            if (d < 1.5f && vars->f140 && vars->f140->state != 0xFE && vars->f140->state != 0xFD && s && *s > 0.0f) {
                func_L07_0035CAB8(moby);
                break;
            }
            func_L01_003FB640(&moby->pos, 1, (u8 *)moby, 0.3f);
            if (D_001E8C18.p == vars->f140) {
                func_L07_0035CAB8(moby);
                break;
            }
        }
        d = func_L01_004395E0(moby);
        if ((moby->anim == 8 && 7.0f <= d) || (*(long *)&moby->pad40 & 0xFFFF0000) == 0x07FF0000 ||
            moby->anim == 6 || (moby->anim == 7 && d <= 28.0f)) {
            if (moby->pf[2] != vars->f1CC) {
                f32 k = 0.20000002f;
                offset.f[0] = func_0038D098(moby->yaw) * k;
                offset.f[1] = func_0038D0B0(moby->yaw) * k;
                offset.f[2] = 0;
                vec_add_ab(&point, &point, &offset);
            }
        }
        if (moby->b43 == 6) {
            if (fabs_asm(vars->f1CC - moby->pf[2]) <= 1.35f) {
                if (moby->anim == 6) func_003C3A10(moby, 7, 0, 0);
                else func_003C3A10(moby, 7, 0, 7);
            } else if (moby->anim != 6) {
                func_003C41A0(&point.f[2], &vars->f1C8, vars->f1CC, 0.002f, 0.004f, 0.080000006f);
            } else {
                func_003C41A0(&point.f[2], &vars->f1C8, vars->f1CC, 0.016f, 0.040000003f, 0.76000005f);
            }
        }
        if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
            if (7.0f <= func_L01_004395E0(moby) && moby->anim == moby->b43) {
                func_003C41A0(&point.f[2], &vars->f1C8, vars->f1D4 + 1.35f, 0.028f, 0.008f, 0.6f);
            }
            if (moby->b60 & 2) {
                vars->f1C8 = 0;
                if (moby->b43 != 6) func_003C3A10(moby, 6, 0, 12);
            }
        }
        if (moby->anim == 7) {
            if (func_L01_004395E0(moby) <= 28.0f) {
                func_003C41A0(&point.f[2], &vars->f1C8, vars->f1CC, 0.012f, 0.040000003f, 0.15f);
            }
            if (moby->b60 & 2) {
                if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                func_L01_004450F0(moby, 3, -1);
            }
        }
        if (moby->b43 == 7 && moby->anim != moby->b43 && moby->anim != 6) {
            func_003C41A0(&point.f[2], &vars->f1C8, vars->f1CC, 0.002f, 0.012f, 0.080000006f);
        }
        vec_sub_ab(&offset, &point, &moby->pos);
        func_L01_0045AA30(moby, &offset);
        break;
    }
    case 8: {
        f32 d;
        f32 *s;
        vu0_q *pp;
        pp = &moby->pos;
        point.q = moby->pos;
        if (func_L01_004561B8(moby)) {
            vars->f1C8 = 0;
            vars->f1D4 = moby->pf[2];
            vars->v160.f[2] = vars->f1CC;
            vars->f150 = 0;
        }
        if (vars->f140) {
            s = func_00382348(vars->f140);
            d = func_0038CF38(pp, &vars->f140->pos);
            if (d < 1.5f && vars->f140 && vars->f140->state != 0xFE && vars->f140->state != 0xFD && s && *s > 0.0f) {
                func_L07_0035CAB8(moby);
                break;
            }
            func_L01_003FB640(&moby->pos, 1, (u8 *)moby, 0.3f);
            if (D_001E8C18.p == vars->f140) {
                func_L07_0035CAB8(moby);
                break;
            }
        }
        d = func_L01_004395E0(moby);
        if ((moby->anim == 8 && 7.0f <= d) || (*(long *)&moby->pad40 & 0xFFFF0000) == 0x07FF0000 ||
            moby->anim == 6 || (moby->anim == 7 && d <= 28.0f)) {
            if (moby->pf[2] != vars->f1CC) {
                f32 k = 0.26000002f;
                offset.f[0] = func_0038D098(moby->yaw) * k;
                offset.f[1] = func_0038D0B0(moby->yaw) * k;
                offset.f[2] = 0;
                vec_add_ab(&point, &moby->pos, &offset);
            }
        }
        if (moby->b43 == 6) {
            if (fabs_asm(vars->f1CC - moby->pf[2]) <= 1.0f && vars->f1C8 <= 0.0f) {
                if (moby->anim == 6) func_003C3A10(moby, 7, 0, 0);
                else func_003C3A10(moby, 7, 0, 7);
            } else if (moby->anim != 6) {
                func_003C41A0(&point.f[2], &vars->f1C8, vars->f1CC, 0.016f, 0.040000003f, 0.76000005f);
            } else {
                func_003C41A0(&point.f[2], &vars->f1C8, vars->f1CC, 0.016f, 0.040000003f, 0.76000005f);
            }
        }
        if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
            if (7.0f <= func_L01_004395E0(moby) && moby->anim == moby->b43) {
                func_003C41A0(&point.f[2], &vars->f1C8, vars->f1CC + 4.0f, 0.028f, 0.008f, 1.2f);
            }
            if (moby->b60 & 2) {
                if (moby->b43 != 6) func_003C3A10(moby, 6, 0, 12);
            }
        }
        if (moby->anim == 7) {
            if (func_L01_004395E0(moby) <= 28.0f) {
                func_003C41A0(&point.f[2], &vars->f1C8, vars->f1CC, 0.016f, 0.040000003f, 0.76000005f);
            }
            if (moby->b60 & 2) {
                if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                func_L01_004450F0(moby, 3, -1);
            }
        }
        if (moby->b43 == 7 && moby->anim != moby->b43 && moby->anim != 6) {
            func_003C41A0(&point.f[2], &vars->f1C8, vars->f1CC, 0.016f, 0.040000003f, 0.76000005f);
        }
        vec_sub_ab(&offset, &point, &moby->pos);
        func_L01_0045AA30(moby, &offset);
        break;
    }
    case 0: {
        s32 hit;
        hit = 0;
        if (moby->anim == 5) {
            if (func_L01_0044E1B8(moby, 59.0f)) {
                hit = 1;
                if (func_00382468(2)) {
                    if (moby->b43 != hit) func_003C3A10(moby, 1, 0, 3);
                } else {
                    if (moby->b43 != 4) func_003C3A10(moby, 4, 0, 3);
                }
            }
        }
        if (moby->anim == 4) {
            if (func_L01_0044E1B8(moby, 30.0f)) {
                hit = 1;
                if (func_00382468(2)) {
                    if (moby->b43 != hit) func_003C3A10(moby, 1, 0, 3);
                } else {
                    if (moby->b43 != 5) func_003C3A10(moby, 5, 0, 3);
                }
            }
        }
        if (moby->anim == 1) {
            if (func_L01_0044E1B8(moby, 35.0f)) {
                hit = 1;
                if (func_00382468(2)) {
                    if (moby->b43 != 5) func_003C3A10(moby, 5, 0, 3);
                } else {
                    if (moby->b43 != 4) func_003C3A10(moby, 4, 0, 3);
                }
            }
        }
        if (hit) {
            if (!func_00382468(10)) {
                if (moby->b43 != 2) func_003C3A10(moby, 2, 0, 14);
                func_L01_004450F0(moby, 1, -1);
            }
            if (4.0f < func_0038CF38(&moby->pos, &D_001A4C60)) {
                if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                func_L01_004450F0(moby, 3, -1);
            }
        }
        break;
    }
    /* Wander to random points around the hero. */
    case 1: {
        f32 ang;
        f32 *yp;
        if (func_L01_004561B8(moby)) {
            f32 a;
            f32 b;
            vars->f64 = 0.4f;
            func_L01_0045BD78(moby, 0.00040000002f, 0.0050000004f, 0.0025132743f, 0.020943953f);
            a = func_00382538();
            b = func_003824E0(2.0f, 6.0f);
            qzero(&vars->v160);
            vars->v160.f[0] = func_0038D098(a) * b;
            vars->v160.f[1] = func_0038D0B0(a) * b;
            vec_add_ba(&vars->v160, &vars->v160, &D_001A4C60);
        }
        func_L01_0045A898(moby, &vars->v160, moby->yaw);
        yp = &moby->yaw;
        ang = func_0038D160(vars->v160.f[0] - moby->pf[0], vars->v160.f[1] - moby->pf[1]);
            func_L01_00448890(yp, ang, vars->f134, 0.0018151426f, 0.0018151426f, 0.020943953f, 0);
        if (func_0038CF38(&moby->pos, &vars->v160) <= 0.5f) {
            f32 a;
            f32 b;
            a = func_00382538();
            b = func_003824E0(2.0f, 6.0f);
            qzero(&vars->v160);
            vars->v160.f[0] = func_0038D098(a) * b;
            vars->v160.f[1] = func_0038D0B0(a) * b;
            vec_add_ab(&vars->v160, &vars->v160, &D_001A4C60);
        }
        if (7.0f < func_0038CF38(&moby->pos, &D_001A4C60)) {
            if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    }
    /* Chase the found enemy. */
    case 5: {
        s32 mode;
        f32 ang;
        f32 *yp;
        QV_35B3B8 *vp;
        vu0_q *pp;
        f32 *s;
        if (func_L01_004561B8(moby)) {
            M_35B3B8 *p;
            func_L01_0045BD78(moby, 0.0052000005f, 0.050000004f, 0.0050265486f, 0.25132743f);
            p = vars->f140;
            vars->f1D0 = p;
            vars->v190.q = p->pos;
            vars->v180.q = p->pos;
            vars->v1A0.q = p->pos;
            func_L07_0035CC10(moby, 12.0f);
            vars->v170.q = moby->pos;
            moby->w78 = 0x80202080;
        }
        mode = func_L01_003C3410((u8 *)moby);
        if (mode == 0) {
            func_L07_0035D080(moby);
            point.q = vars->f1D0->pos;
            if (func_0038CF38(&vars->v1A0, &point) > 1.0f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                func_L07_0035CC10(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            pp = &moby->pos;
            vp = &vars->v180;
            if (func_0038CF38(pp, vp) < 0.75f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                func_L07_0035CC10(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            if (func_0038CF38(pp, &vars->v170) > 4.0f) {
                vars->v180.q = vars->f1D0->pos;
                vars->v1A0.q = vars->f1D0->pos;
                func_L07_0035CC10(moby, 12.0f);
                vars->v170.q = moby->pos;
                vars->f1C0 = 0;
            }
            yp = &moby->yaw;
            func_L01_0045A898(moby, vp, moby->yaw);
            ang = func_0038D160(vars->v180.f[0] - moby->pf[0], vars->v180.f[1] - moby->pf[1]);
            func_L01_00448890(yp, ang, vars->f134, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        vars->v190.q = vars->f1D0->pos;
        if (mode == 1) {
            if (vars->f1CC <= moby->pf[2] || fabs_asm(moby->pf[2] - vars->f1CC) < 0.5f) {
                func_L01_004450F0(moby, 7, -1);
            } else {
                func_L01_004450F0(moby, 8, -1);
            }
            if (moby->b43 != 8) func_003C3A10(moby, 8, 0, 7);
        } else if (mode == 2) {
            yp = &moby->yaw;
            ang = func_0038D160(vars->v190.f[0] - moby->pf[0], vars->v190.f[1] - moby->pf[1]);
            func_L01_00448890(yp, ang, vars->f134, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        if (vars->f140) {
            s = func_00382348(vars->f140);
            if (vars->f140 == 0 || vars->f140->state == 0xFE || vars->f140->state == 0xFD || (s && *s <= 0.0f)) {
                func_L01_004450F0(moby, 3, -1);
                if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
            }
            if (func_0038CF38(&moby->pos, &vars->f140->pos) < 1.5f) func_L07_0035CAB8(moby);
        } else {
            func_L01_004450F0(moby, 3, -1);
            if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
        }
        break;
    }
    }
    if (func_0038CAD0(vars->f144)) func_L07_0035CAB8(moby);
}
/* localdecomp:end func_L07_0035B3B8 */

/* localdecomp:start func_L07_0035C880 */
extern void func_003C2F58(void *, s32, void *);
extern void func_003D9508(void *, int, int, int, float, float, float);

/* Draw callback: draws a glow at the robot's points 2 and 3, colored differently while it is
   chasing (state 5). */
void func_L07_0035C880(u8 *moby)
{
    u8 point[0x10];
    s32 color;

    color = moby[0x20] == 5 ? 0x40202080 : 0x40802020;
    func_003C2F58(moby, 2, point);
    func_003D9508(point, 0xB, color, 1, 0.1f, 0.08f, 0.0f);
    func_003C2F58(moby, 3, point);
    func_003D9508(point, 0xB, color, 1, 0.1f, 0.08f, 0.0f);
}
/* localdecomp:end func_L07_0035C880 */

/* localdecomp:start func_L07_0035C958 */
extern void *func_L01_00450010(void *, s32, f32, f32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L07_0035C880(u8 *);
extern s32 D_001DD6B0;
__asm__(".extern D_001DD6B0, 4");
/* Looks for an enemy within 20 units and, unless the robot is jumping, switches it to chasing
   that enemy; also sets the animation speed and queues the glow draw callback. Returns 0. */
s32 func_L07_0035C958(M_35B3B8 *moby) {
    vu0_q pos;
    V_35B3B8 *vars = moby->vars;
    if (moby->state != 5) {
        void *enemy;
        pos = moby->pos;
        enemy = func_L01_00450010(&pos, 0, 1.5707964f, 20.0f, -1.0f, -1.0f);
        vars->f140 = enemy;
        if (enemy && moby->state != 8 && moby->state != 7) {
            vars->f1D0 = enemy;
            func_L01_004450F0(moby, 5, -1);
            if (D_001DD6B0 == 2) {
                func_003C3A10(moby, 0, 0, 0);
                moby->speed = 2.0f;
            } else {
                func_003C3A10(moby, 3, 0, 8);
                moby->speed = 2.0f;
            }
        }
    }
    if (moby->anim == 2) moby->speed = 0.5f;
    else moby->speed = 1.0f;
    func_L01_00404808(func_L07_0035C880, moby);
    return 0;
}
/* localdecomp:end func_L07_0035C958 */
