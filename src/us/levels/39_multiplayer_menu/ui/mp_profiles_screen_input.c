#include "common.h"

/* NTSC-U counterpart of func_L39_0068BAD8: the state-7 "yes" path gains the clan/team dialogs
 * (0x1925/0x1031 by D_001A5E50.f174, 0xF62/0x1946, 0x1255/0x1947), the f2BA path drops func_L39_0068B478. */

typedef struct { char pad[0xF0]; void (*fn)(void *); } VT;
typedef struct { char pad[0x60]; VT *vt; } Obj;

/* declared by functions of L39_0068B768.c, which this file was cut from */
extern s32 D_001DC3F4_sda;

/* declared by functions of L39_0068B950.c, which this file was cut from */
extern s32 func_00381FF0(s32);

/* localdecomp:start func_L39_00688ED8 */
typedef struct { char pad[0x18]; s32 f18; } I_0068BAD8;
typedef struct { s32 f0; s32 n; I_0068BAD8 **arr; } L_0068BAD8;
typedef struct { u8 f0; char pad[0xC]; u8 fD; char pad2[6]; L_0068BAD8 list; } Q_0068BAD8;
typedef struct { char pad[0x28]; s32 f28; u8 f2C; } C_0068BAD8;
typedef struct { char pad[0x30]; C_0068BAD8 *f30; char pad2[0x44]; Q_0068BAD8 *f78; } G_0068BAD8;
typedef struct { char pad[0x30]; s32 *f30; char pad2[0x10]; s32 f44; s32 f48; char pad3[0x2C]; s32 f78; } M_0068BAD8;
typedef struct { char pad[0x280]; u8 f280; char pad2[3]; s32 f284; } W_0068BAD8;
typedef struct { char pad[0x5E]; char name[0x12]; s32 f70; char pad1[0x100]; s32 f174; char pad2[0x16C]; u8 f2E4; } P_0068BAD8;
typedef struct { char pad[0x1D]; char name[0xCF]; u8 fEC; char pad2[0x103]; } E_0068BAD8;
typedef struct { s32 f0; s32 f4; u8 f8; char pad[0x1F]; } R_0068BAD8;
typedef struct {
    char pad[0x290]; s32 f290; char pad2[0x26]; u8 f2BA; u8 f2BB; char f2BC[0x30];
    s32 f2EC; char pad3[4]; char f2F4[0x40]; s32 f334; s32 f338;
} S_0068BAD8;

extern s32 D_001A4560[];
extern P_0068BAD8 D_001A5E50;
extern E_0068BAD8 D_U_001FC830[];
extern R_0068BAD8 D_U_001FD7B0[];
extern W_0068BAD8 *D_U_00247A74;
__asm__(".extern D_U_00247A74, 16");
extern M_0068BAD8 *D_U_0024D860;
__asm__(".extern D_U_0024D860, 16");
extern s32 D_U_0024D870;
__asm__(".extern D_U_0024D870, 16");
extern s32 D_U_0024D8A8;
__asm__(".extern D_U_0024D8A8, 16");
extern s32 D_001E1FDC_sda;
extern G_0068BAD8 *D_001E1FD0_sda;
extern W_0068BAD8 *D_001DC1E4_sda;
extern u8 D_001DC304_sda;

extern s32 func_L39_00688CB0(void);
extern void func_L39_0068A228(S_0068BAD8 *);
extern s32 func_00381FF0(s32);
extern s32 func_L39_00684D80(W_0068BAD8 *, s32, s32, s32);
extern s32 func_L39_00685798(s32, s32, s32);
extern s32 func_L39_006847C8(W_0068BAD8 *, s32, s32, s32, s32, f32);
extern void func_L39_0068A4F8(S_0068BAD8 *, s32);
extern void func_L01_0048A0B8(s32, s32);
extern s32 func_L39_00689760(S_0068BAD8 *);
extern s32 func_L39_00689A88(S_0068BAD8 *, s32);
extern void func_L39_006DC4B8(void);
extern void func_L39_006DC5B8(void);
extern s32 func_001206F4(char *, char *);
extern s32 func_L39_006D4888(s32);
extern s32 func_L39_006D62D8(G_0068BAD8 *);
extern s32 func_001986B8(void);
extern char *func_001375B0(char *, char *, s32);
extern s32 func_L39_0067C078(void);
extern void func_L39_00686F20(S_0068BAD8 *, char *);
extern s32 func_L39_0067C0B0(void);
extern s32 func_L39_006D46C0(s32, s32, s32, s32 *);
extern void func_L39_006D46A0(s32, s32, s32 *);
extern s32 func_L39_00684C90(W_0068BAD8 *, s32);
extern s32 func_L39_00689E60(S_0068BAD8 *, s32);
extern void func_L39_006899D8(S_0068BAD8 *);
extern I_0068BAD8 *func_L39_006D7138(s32, char *);


static __inline__ s32 has_0068BAD8(s32 idx) {
    I_0068BAD8 *e = func_L39_006D7138(D_U_0024D860->f48, D_U_001FC830[idx].name);
    s32 v = 0;
    if (e != 0) v = e->f18 >= 0;
    return v;
}

static __inline__ u8 swap_0068BAD8(W_0068BAD8 *w, u8 v) { u8 o = w->f280; w->f280 = v; return o; }

s32 func_L39_00688ED8(Obj *a, s32 *state) {
    S_0068BAD8 *p = (S_0068BAD8 *)a;
    s32 buf[100];
    s32 buf2[100];

    /* FAKEMATCH: state tied to $16 through an empty asm ("0" operand), so state takes $s0 and &D_001A4560 $s1 as on
     * NTSC-U (PAL's do { s = *state; } while (0) does the same but adds a loop-alignment nop here). */
    state = ({ register s32 *b __asm__("$16"); __asm__("" : "=r"(b) : "0"(state)); b; });
    if (D_001A4560[0x57] >= 3) goto done;
    if (D_001A4560[0x59] >= 0) goto done;
    if (func_L39_00688CB0() != 0) goto done;
    func_L39_0068A228(p);
    if (p->f338 == 0 && p->f2BB == 0) {
        s32 s;
        s = *state;
        if (s == 7) {
            s32 idx = p->f290 - 1;
            s = idx == p->f334;
            if (!s && D_001A4560[2] == 2) {
                s32 cancel;
                s32 ok;
                W_0068BAD8 *m = D_U_00247A74;
                s32 r = func_L39_00684D80(m, func_00381FF0(0x1923), func_00381FF0(0x1255), 1);
                if (r != 0) {
                    if (r != 1) goto done;
                    func_L39_00685798(4, 0, 0);
                    m = D_001DC1E4_sda;
                    if (D_001A5E50.f174 != 0) {
                        r = func_L39_006847C8(m, func_00381FF0(0x1255), func_00381FF0(0x1925), 0x43, 0, 0.6f);
                    } else {
                        r = func_L39_006847C8(m, func_00381FF0(0x1255), func_00381FF0(0x1031), 0x43, 0, 0.6f);
                    }
                    cancel = 0x40;
                    if (r == cancel) goto done;
                    if (r != 1) goto done;
                    if (D_001A5E50.f174 != 0) goto last;
                    if (func_L39_00689760(p) == 0) goto done;
                    ok = (u8)has_0068BAD8(idx);
                    if (ok != r) goto fail;
                    {
                        W_0068BAD8 *m2;
                        s32 t = func_00381FF0(0x1946);
                        m2 = D_U_00247A74;
                        {
                            f32 k = 0.6f;
                            register s32 v __asm__("$2") = func_00381FF0(0xF62);
                            /* FAKEMATCH: asm body: this call's argument setup, so mov.s $f12 comes before the jal and
                             * move $t0, $zero sits in its delay slot as on NTSC-U (sched put them the other way round). */
                            __asm__(".set noreorder\n\tmove $4, %1\n\tmove $5, $2\n\tmove $6, %2\n\taddiu $7, $0, 0x43\n\t"
                                             "mov.s $f12, %3\n\tjal %4\n\tmove $8, $0\n\t.set reorder"
                                             : "+r"(v) : "r"(m2), "r"(t), "f"(k), "i"(func_L39_006847C8)
                                             : "$3","$4","$5","$6","$7","$8","$9","$10","$11","$12","$13","$14","$15","$24","$25","$f0","$f1","$f2","$f3","$f4","$f5","$f6","$f7","$f8","$f9","$f10","$f11","$f12","$f13","$f14","$f15","$f16","$f17","$f18","$f19","memory");
                            r = v;
                        }
                    }
                    if (r == cancel) goto fail;
                    if (r != ok) goto fail;
                    if (func_L39_00689E60(p, idx) != 0) goto fail;
                    {
                        W_0068BAD8 *m3;
                        s32 t = func_00381FF0(0x1947);
                        m3 = D_U_00247A74;
                        if (func_L39_006847C8(m3, func_00381FF0(0x1255), t, 3, 0, 0.6f) != 2) goto fail;
                    }
                    func_L39_006899D8(p);
                done:
                    return 1;
                fail:
                    func_L39_006899D8(p);
                last:
                    func_L39_0068A4F8(p, idx);
                    goto done;
                }
            }
            func_L39_00685798(4, 0, 0);
            func_L01_0048A0B8(idx, s);
            D_U_00247A74->f284 = 0x1D;
            goto done;
        }
        if (s == 6 && D_001A5E50.f174 == 0) {
            s32 idx = p->f290 - 1;
            s32 off = idx * 0x1F0;
            if (((E_0068BAD8 *)((char *)D_U_001FC830 + off))->fEC != 0) {
                s32 i;
                func_L39_00685798(4, 0, 0);
                if (func_L39_00689760(p) == 0) goto done;
                if (func_L39_00689A88(p, idx) == 0) goto done;
                p->f338++;
                func_L39_006DC4B8();
                func_L39_006DC5B8();
                func_001206F4(D_001A5E50.name, D_U_001FC830[idx].name);
                if (func_L39_006D4888(D_U_0024D860->f78)) p->f2BB = 1;
                for (i = 0; i < 11; i++) {
                    D_U_001FD7B0[i].f0 = -1;
                    D_U_001FD7B0[i].f4 = 0;
                    D_U_001FD7B0[i].f8 = 0;
                }
                p->f338--;
                D_U_0024D870 = 0;
                D_U_0024D8A8 = 0;
                D_001E1FDC_sda = 0;
                goto done;
            }
            func_L39_00685798(5, 0, 0);
            {
                W_0068BAD8 *m = D_U_00247A74;
                func_L39_006847C8(m, func_00381FF0(0x1EBF), 0, 4, 0, 0.6f);
            }
        } else if (s == 5) {
            func_L39_00685798(0x17, 0, 0);
            if (D_001A5E50.f174 == 0) {
                W_0068BAD8 *m = D_U_00247A74;
                s32 r = func_L39_006847C8(m, func_00381FF0(0xF5F), func_00381FF0(0x1031), 3, 0, 0.6f);
                if (r == 1) {
                    s32 old = swap_0068BAD8(D_U_00247A74, r);
                    p->f338++;
                    if (D_001A5E50.f2E4 == r) func_L39_006D62D8(D_001E1FD0_sda);
                    func_001986B8();
                    D_U_00247A74->f280 = old;
                    func_001375B0(p->f2BC, p->f2F4, 0x40);
                    if (p->f2EC != 5) {
                        p->f2BA = r;
                        func_L39_0067C078();
                    } else {
                        D_001DC1E4_sda->f284 = 0x18;
                    }
                }
            } else {
                D_001DC304_sda = 1;
                return 1;
            }
            goto done;
        }
    }
    if (p->f2BA) {
        func_001375B0(p->f2BC, p->f2F4, 0x40);
        func_L39_00686F20(p, p->f2F4);
        if (p->f2EC != 5) {
            if (func_L39_0067C0B0() < 30001) goto done;
        }
        p->f2BA = 0;
        D_U_00247A74->f284 = 0x18;
        goto done;
    }
    if (p->f2BB) {
        Q_0068BAD8 *q = D_001E1FD0_sda->f78;
        if (q->f0 == 0) {
            s32 v = 0;
            s32 found;
            p->f2BB = 0;
            found = func_L39_006D46C0(D_U_0024D860->f44, *D_U_0024D860->f30, 0, buf);
            if (found == 1) {
                L_0068BAD8 *l;
                s32 i;
                v = buf[0];
                l = q->fD ? &q->list : 0;
                found = 0;
                for (i = 0; i < l->n; i++) {
                    s32 x = l->arr[i]->f18;
                    if ((u32)(x - 0x28) < 0x3C && v == x) {
                        found = 1;
                        break;
                    }
                }
            }
            if (v == 0 || !found) {
                s32 h;
                goto test;
                do {
                    v = func_L39_00684C90(D_001DC1E4_sda, 0);
                test:;
                } while ((u32)(v - 0x28) >= 0x3C);
                h = D_U_0024D860->f44;
                if (func_L39_006D46C0(h, *D_U_0024D860->f30, 0, buf2)) {
                    buf2[0] = v;
                    func_L39_006D46A0(h, 0, buf2);
                }
            }
            if (v) {
                D_001E1FD0_sda->f30->f28 = v;
                D_001A5E50.f70 = v;
                if (D_001E1FD0_sda->f30->f2C == 0) D_001DC1E4_sda->f284 = 0x14;
                else D_001DC1E4_sda->f284 = 2;
            }
        }
    }
    if (p->f338 != 0 || p->f2BB != 0) goto done;
    return 0;
}
/* localdecomp:end func_L39_00688ED8 */
