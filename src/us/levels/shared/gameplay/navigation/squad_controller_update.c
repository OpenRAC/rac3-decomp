#include "common.h"

/* NTSC-U counterpart of func_L39_00559A38: 60 Hz floats 1/30, 0.05, 7/60 for PAL's 0.04, 0.06, 0.14. */
/* localdecomp:start func_L39_00558FC0 */
extern f32 func_00388800(u8 *, u8 *);
extern void func_00388830(u8 *, u8 *, f32);
extern void func_L39_00558F08(u8 *);
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00559A38;
typedef struct VD_00559A38 {
    u8 pad0[0x254];
    u16 state;
    u8 pad256[0x2E0 - 0x256];
    V_00559A38 tgt;
    u8 pad2F0[0x350 - 0x2F0];
    f32 heading;
    s32 valid;
    u8 pad358[0x3A0 - 0x358];
    V_00559A38 aim;
} VD_00559A38;
typedef struct VF_00559A38 {
    u8 pad0[0x264];
    u16 state;
    u8 pad266[0x2D3 - 0x266];
    u8 flag;
    u8 pad2D4[0x2E4 - 0x2D4];
    f32 heading;
    u8 pad2E8[4];
    s32 valid;
    u8 pad2F0[0x310 - 0x2F0];
    V_00559A38 tgt;
    u8 pad320[0x350 - 0x320];
    V_00559A38 home;
    u8 pad360[0x374 - 0x360];
    s32 init;
    u8 pad378[0x3A0 - 0x378];
    u8 x3A0[0x10];
} VF_00559A38;
typedef struct M_00559A38 {
    u8 pad0[0x10];
    V_00559A38 pos;
    u8 pad20[0x48];
    void *vars;
    u8 pad6C[0x24];
    u8 *x90;
    u8 pad94[0x16];
    s16 hAA;
    u8 padAC[0x4C];
    f32 fF8;
} M_00559A38;
typedef struct G_00559A38 {
    s32 count;
    u8 pad4[4];
    u8 *player;
    u8 padC[4];
    M_00559A38 *mobys[0x18];
    s32 state;
    u8 pad74[4];
    s32 x78;
    f32 f7C;
    V_00559A38 base;
    V_00559A38 out[5];
    V_00559A38 offs[5];
    u8 pad130[0x14];
    f32 *x144;
} G_00559A38;

extern f32 D_L39_0024B4B4 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B4B4, 4");
extern f32 D_L39_0024B4B0 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B4B0, 4");
extern f32 D_L39_0024B4B8 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B4B8, 4");
extern f32 D_L39_0024B4BC __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B4BC, 4");
extern f32 D_L39_0024B40C __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B40C, 4");
extern f32 D_L39_0024B4AC __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B4AC, 4");
extern f32 D_L39_0024B408 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B408, 4");
__asm__(".extern D_L39_0024B420, 4");
extern f32 D_L39_0024B420[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B440_00558FC0, 4");
extern f32 D_L39_0024B440_00558FC0[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B460_00558FC0, 4");
extern f32 D_L39_0024B460_00558FC0[] __attribute__((section(".sdata")));
extern f32 *D_L39_0024B404 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B404, 4");
extern f32 D_L39_0024B3D8[];
extern s32 D_L39_002412AC;

/* Spreads a 0x109D moby around the target's aim point when k (func_L39_00558CC8) is
   set; pt0/pt50/pt60 are the caller's work vectors. Retail needs k to reach these two
   tests as a copy (the inline parameter): the first thread_jumps then does not thread
   the caller's `k == 0` jump past them and cse1 keeps the test on the k == 0 path
   (k9 a1/b5). Written in place: 406 rows; in place with a block-local copy of k for
   the two tests it matches too. LESSONS "Static inline helpers and hoisting"
   (func_L01_00348A98: a helper whose parameter copy is retail's move). */
static inline void spread_00559A38(G_00559A38 *v, M_00559A38 *m, VD_00559A38 *mv, VD_00559A38 *d8C, s32 i, s32 k, V_00559A38 *pt0, V_00559A38 *pt50, V_00559A38 *pt60) {
    extern f32 func_00388A28(f32, f32);
    if (k != 0) {
        func_00388830((u8 *)pt0, (u8 *)pt0, (f32)i * D_L39_0024B4AC + func_00388800((u8 *)&d8C->aim, (u8 *)&v->base));
        vec_add_ab(&mv->tgt, pt0, &v->base);
        mv->tgt.z = v->f7C;
        *pt50 = m->pos;
        *pt60 = mv->tgt;
        if (4.0f < m->pos.z - v->f7C) {
            pt60->z = m->pos.z + 0.5f;
        } else if (4.0f < v->f7C - m->pos.z) {
            pt50->z = v->f7C + 0.5f;
        }
        mv->heading = func_00388A28(pt60->x - pt50->x, pt60->y - pt50->y);
        if (k != 1) {
            v->x78 = 0;
        }
    }
}

/* Turns *heading by g (func_00389380) and, when g is not zero, puts the target
   3 units ahead along the new heading; t is the caller's work vector. The 0x109D
   arms call it with 0.0f. There the inlined `g != 0.0f` test is decided at
   inlining, but its $fcc0 compare of g's copy (a hard-register set) stays until
   flow; that use keeps the copy `g = 0.0` alive past jump1 (which deletes a copy
   nothing uses), so cse1 passes g instead of the constant in the call's block and
   loop.c hoists the copy out of the loop, the function's other 0.0 sets merged with
   it, into $f26, as retail does (`mov.s $f12,$f26`).
   The literal 0.0f at those calls, or a helper that only makes the call: 511 rows.
   A local vector in place of t takes a stack slot of its own (94 rows, offsets):
   the caller's vector is reused as scratch, as func_L01_0038BB10 reuses its hit
   record (LESSONS, "A struct reused as scratch space"). */
static inline void steer_00559A38(f32 g, f32 *heading, V_00559A38 *tgt, M_00559A38 *m, V_00559A38 *t) {
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    *heading = func_00389380(g, *heading);
    if (g != 0.0f) {
        t->x = func_00388960(*heading) * 3.0f;
        t->y = func_00388978(*heading) * 3.0f;
        t->z = 0.0f;
        vec_add_ab(t, &m->pos, t);
        *tgt = *t;
    }
}

void func_L39_00558FC0(u8 *obj) {
    extern void func_L39_00558C38(u8 *);
    extern void func_L39_00669B68(s32);
    extern void func_L39_00558980(u8 *);
    extern void func_L39_005585A0(u8 *);
    extern M_00559A38 *func_L39_00557F78(u8 *, s32);
    extern void func_L39_00558750(M_00559A38 *, u8 *);
    extern void func_L39_005587F0(M_00559A38 *, u8 *, s32);
    extern s32 func_L39_005583F0(u8 *);
    extern s32 func_L39_00558CC8(u8 *);
    extern s32 func_L39_00558340(u8 *, M_00559A38 *, V_00559A38 *);
    extern s32 func_L39_00558308(V_00559A38 *, V_00559A38 *);
    extern f32 func_L39_00557FE0(f32, M_00559A38 *, u8 *, u8 *);
    extern void func_L39_00558228(M_00559A38 *, u8 *, u8 *);
    extern void func_L39_005576A0(u8 *);
    extern f32 func_L39_005B2510(f32, f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    G_00559A38 *v = *(G_00559A38 **)(obj + 0x68);
    V_00559A38 t0;
    V_00559A38 t10;
    V_00559A38 t20;
    V_00559A38 t30;
    V_00559A38 t40;
    V_00559A38 t50;
    V_00559A38 t60;
    V_00559A38 t70;
    M_00559A38 *m1;
    M_00559A38 *m2;
    VF_00559A38 *d88;
    VD_00559A38 *d8C;
    M_00559A38 *target;
    M_00559A38 *m;
    VD_00559A38 *mv;
    s32 k;
    s32 i;
    s32 j;

    func_L39_00558C38(obj);
    if (v->player == 0 || *(u8 **)(v->player + 0x2558) == 0) {
        for (j = 0; j < v->count; j++) {
            u8 *e = v->mobys[j]->x90;
            if (e[0x31] == 1) {
                func_L39_00669B68(*(s32 *)e);
            }
        }
        v->count = 0;
        return;
    }
    if (*(f32 *)(v->player + 0x1A4) < 0.033333335f || v->state == 1) {
        if (v->state == 0) {
            v->base = (*(M_00559A38 **)(v->player + 0x2524))->pos;
            v->state = 1;
        }
        if (D_L39_0024B4B4 < func_00388800((u8 *)&v->base, (u8 *)&(*(M_00559A38 **)(v->player + 0x2524))->pos)) {
            v->state = 0;
        }
    } else {
        v->state = 0;
        func_L39_00558980(obj);
    }
    func_L39_005585A0(obj);
    if (v->count > 0) {
        v->player[0x1A11] = 1;
    } else {
        v->player[0x1A11] = 0;
    }
    func_L39_00558F08(obj);
    m1 = func_L39_00557F78(obj, 0x109F);
    m2 = func_L39_00557F78(obj, 0x109D);
    if (m1 == 0 && m2 == 0) {
        return;
    }
    d88 = 0;
    d8C = 0;
    if (m2 != 0) {
        d8C = m2->vars;
    }
    if (m1 != 0) {
        d88 = m1->vars;
    }
    target = m1;
    v->x78 = -1;
    if (m2 != 0) {
        target = m2;
    }
    if (m1 != 0) {
        func_L39_00558750(m1, obj);
    }
    if (m2 != 0) {
        func_L39_005587F0(m2, obj, 0);
    }
    if (v->x144 == 0) {
        v->x144 = D_L39_0024B3D8;
    }
    D_L39_0024B404 = v->x144;
    if (func_L39_005583F0(obj) != 0) {
        for (i = 0; i < v->count; i++) {
            m = v->mobys[i];
            if (m->hAA == 0x109F) {
                ((VF_00559A38 *)m->vars)->flag = 1;
            }
        }
    }
    if (v->state == 1) {
        for (i = 0; i < v->count; i++) {
            if (v->mobys[i]->hAA != 0x109D) {
                break;
            }
            if (D_L39_0024B4B0 < func_00388800((u8 *)&v->mobys[i]->pos, *(u8 **)(v->player + 0x2558) + 0x180)) {
                break;
            }
        }
        if (i == v->count) {
            for (i = 0; i < v->count; i++) {
                VD_00559A38 *e;
                if (v->mobys[i]->hAA != 0x109D) {
                    break;
                }
                e = v->mobys[i]->vars;
                e->state = 1;
                e->tgt = v->mobys[i]->pos;
                e->valid = 0;
            }
            v->x78 = 0;
            return;
        }
    }
    k = func_L39_00558CC8(obj);
    for (i = 0; i < v->count; i++) {
        m = v->mobys[i];
        if (m->hAA == 0x109D) {
            mv = m->vars;
            mv->state = v->state;
            if (m == target) {
                d8C->tgt = d8C->aim;
                d8C->valid = 1;
                vec_add_ab(&d8C->tgt, &d8C->tgt, &v->offs[i]);
                t20 = m2->pos;
                t30 = d8C->tgt;
                if (4.0f < m2->pos.z - v->f7C) {
                    t30.z = m2->pos.z + 0.5f;
                } else if (4.0f < v->f7C - m2->pos.z) {
                    t20.z = v->f7C + 0.5f;
                }
                d8C->heading = func_00388A28(t30.x - t20.x, t30.y - t20.y);
                if (v->player == 0 || *(s16 *)(v->player + 0x2D8) == 0) {
                    mv->tgt.z = v->f7C + D_L39_0024B40C + func_L39_005B2510(D_L39_0024B4B8, D_L39_0024B4BC);
                } else {
                    mv->tgt.z = v->f7C;
                    t40 = *(V_00559A38 *)(v->player + 0x250);
                    func_00388830((u8 *)&t40, (u8 *)&t40, -(D_L39_0024B40C + func_L39_005B2510(D_L39_0024B4B8, D_L39_0024B4BC)));
                    vec_add_ab(&mv->tgt, &mv->tgt, &t40);
                }
                if (mv->valid == 0) {
                    mv->tgt = m->pos;
                }
                if (d8C == 0) {
                    break;
                }
                if (d8C->valid == 1) {
                    /* FAKEMATCH: dead branch: steer's `g != 0.0f` arm is never taken with 0.0f; its folded compare keeps the 0.0 copy alive so loop.c hoists it into $f26 as retail */
                    steer_00559A38(0.0f, &d8C->heading, &d8C->tgt, m, &t40);
                    *(v->out + i) = mv->tgt;
                } else {
                    v->x78 = 0;
                }
                /* Dead store, deleted by flow after gcse: it keeps a join block
                   between this if/else and the continue, where gcse PRE inserts
                   i + 1 as in retail. Without it PRE puts i + 1 at the end of both
                   arms and jump2 cross-jumps the else arm with the 0x109F
                   `v->x78 = 0; continue;` (587 diff). Precedent: LESSONS
                   func_L01_0033AC78 (`ok = 0;`), rac3 func_L01_0036B670. */
                mv = 0;
                continue;
            }
            if (func_L39_00558340(v->player, m, &t20) != 0) {
                mv->heading = func_00388A28(t20.x - m->pos.x, t20.y - m->pos.y);
                mv->valid = 1;
                continue;
            }
            {
                f32 r;
                f32 f;
                f32 ang;
                f32 tab;

                vec_sub_ab(&t0, &d8C->aim, &v->base);
                f = 1.0f;
                ang = func_00389380(func_00388A28(t0.x, t0.y), D_L39_0024B420[i] * 0.017453292f);
                tab = D_L39_0024B404[i];
                do {
                    r = f * tab;
                    t10.x = func_00388960(ang) * r;
                    t10.y = func_00388978(ang) * r;
                    t10.z = 0.0f;
                    f += 0.3f;
                    vec_add_ab(&mv->tgt, &v->base, &t10);
                    mv->tgt.z = v->f7C;
                    vec_sub_ab(&t60, &mv->tgt, &m->pos);
                    t50 = t60;
                    t30 = t60;
                    vec_sub_ab(&t60, &(*(M_00559A38 **)(v->player + 0x2524))->pos, &v->base);
                    t40 = t60;
                    t50 = t60;
                    t40.z = 0.0f;
                    if (1.0f <= f) {
                        if (func_L39_00558308(&t30, &t40) == 1) {
                            if (func_00388800((u8 *)&m->pos, (u8 *)&mv->tgt) < 0.0f) {
                                mv->tgt.x = func_00388960(m->fF8) * 1.5f;
                                mv->tgt.y = func_00388978(m->fF8) * 1.5f;
                                mv->tgt.z = 0.0f;
                                vec_add_ab(&mv->tgt, &mv->tgt, &m->pos);
                            }
                        }
                        break;
                    }
                    if (*(f32 *)(v->player + 0x1A4) < 0.050000004f) {
                        break;
                    }
                } while (func_L39_00558308(&t30, &t40) == 1);
                mv->valid = 1;
                vec_add_ab(&mv->tgt, &mv->tgt, &v->offs[i]);
                t50 = m->pos;
                t60 = mv->tgt;
                if (4.0f < m->pos.z - v->f7C) {
                    t60.z = m->pos.z + 0.5f;
                } else if (4.0f < v->f7C - m->pos.z) {
                    t50.z = v->f7C + 0.5f;
                }
                if (k == 0) {
                    mv->heading = func_00388A28(t60.x - t50.x, t60.y - t50.y);
                }
                /* FAKEMATCH: second name: the helper's parameter copy of k, so cse1 keeps the two k tests as retail */
                spread_00559A38(v, m, mv, d8C, i, k, &t0, &t50, &t60);
                if (v->player == 0 || *(s16 *)(v->player + 0x2D8) == 0) {
                    mv->tgt.z = v->f7C + D_L39_0024B40C + func_L39_005B2510(D_L39_0024B4B8, D_L39_0024B4BC);
                } else {
                    mv->tgt.z = v->f7C;
                    t70 = *(V_00559A38 *)(v->player + 0x250);
                    func_00388830((u8 *)&t70, (u8 *)&t70, -(D_L39_0024B40C + func_L39_005B2510(D_L39_0024B4B8, D_L39_0024B4BC)));
                    vec_add_ab(&mv->tgt, &mv->tgt, &t70);
                }
                if (mv->valid == 0) {
                    mv->tgt = m->pos;
                }
                if (mv->valid == 1) {
                    /* FAKEMATCH: dead branch: steer's `g != 0.0f` arm is never taken with 0.0f; its folded compare keeps the 0.0 copy alive so loop.c hoists it into $f26 as retail */
                    steer_00559A38(0.0f, &mv->heading, &mv->tgt, m, &t40);
                    *(v->out + i) = mv->tgt;
                } else {
                    v->x78 = 0;
                }
            }
        } else if (m->hAA == 0x109F) {
            f32 t;
            f32 ang;
            f32 f;
            f32 r;
            VF_00559A38 *mv;

            mv = m->vars;
            mv->state = v->state;
            if (v->state == 1) {
                if (func_00388800((u8 *)&m->pos, *(u8 **)(v->player + 0x2558) + 0x180) < 5.0f) {
                    mv->tgt = m->pos;
                    mv->valid = 0;
                    v->x78 = 0;
                    continue;
                }
            }
            vec_sub_ab(&t20, &d88->home, &v->base);
            ang = func_00388A28(t20.x, t20.y);
            t = *(f32 *)(v->player + 0x1A4);
            if (v->state == 1 || t < 0.050000004f) {
                t = 0.0f;
            }
            t = t / 0.116666675f;
            if (1.0f < t) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            t = (D_L39_0024B440_00558FC0[i] - D_L39_0024B460_00558FC0[i]) + t * D_L39_0024B460_00558FC0[i];
            ang = func_00389380(ang, t * 0.017453292f);
            func_00388800((u8 *)&m->pos, (u8 *)&v->base);
            /* f is set after the call: with the call right before the loop
               label, flow adds a (use (const_int 0)) after it and sched1 orders
               the preheader differently (2 diff). */
            f = 1.0f;
            do {
                r = f * D_L39_0024B408;
                t30.x = func_00388960(ang) * r;
                t30.y = func_00388978(ang) * r;
                t30.z = 0.0f;
                f += 0.3f;
                vec_add_ab(&mv->tgt, &v->base, &t30);
                mv->tgt.z = v->f7C;
                vec_sub_ab(&t70, &mv->tgt, &m->pos);
                t60 = t70;
                t40 = t70;
                vec_sub_ab(&t70, &(*(M_00559A38 **)(v->player + 0x2524))->pos, &v->base);
                t50 = t70;
                t60 = t70;
                t50.z = 0.0f;
                if (1.0f <= f) {
                    if (func_L39_00558308(&t40, &t50) == 1) {
                        if (func_00388800((u8 *)&m->pos, (u8 *)&mv->tgt) < 1.5f) {
                            mv->tgt.x = func_00388960(m->fF8) * 1.5f;
                            mv->tgt.y = func_00388978(m->fF8) * 1.5f;
                            mv->tgt.z = 0.0f;
                            vec_add_ab(&mv->tgt, &mv->tgt, &m->pos);
                        }
                    }
                    break;
                }
                if (*(f32 *)(v->player + 0x1A4) < 0.050000004f) {
                    break;
                }
            } while (func_L39_00558308(&t40, &t50) == 1);
            mv->valid = 1;
            mv->heading = func_00388A28(mv->tgt.x - m->pos.x, mv->tgt.y - m->pos.y);
            if (mv->init == 0) {
                mv->init = 1;
                t60 = m->pos;
                t70 = mv->tgt;
                if (4.0f < v->f7C - t60.z) {
                    t60.z = v->f7C + 0.5f;
                } else if (4.0f < t60.z - v->f7C) {
                    t70.z = t60.z + 0.5f;
                }
                *(v->out + i) = mv->tgt;
            } else {
                *(v->out + i) = mv->tgt;
            }
            /* The two stores above are one in retail (jump2 cross-jumps the
               identical tails after reload); written once after the if/else,
               the register choices differ (17 diff). The stagger test below
               is moved by gcse PRE to the end of the loop preheader, after
               mv + 0x310, as in retail. */
            if (mv->valid == 1) {
                steer_00559A38(func_L39_00557FE0(mv->heading, m, (u8 *)&mv->x3A0, v->player), &mv->heading, &mv->tgt, m, &t40);
            }
            if ((D_L39_002412AC & 0x3F) == (((s32)m >> 8) & 0x3F)) {
                func_L39_00558228(m, (u8 *)&mv->x3A0, obj);
            }
            if (i == 1) {
                func_L39_005576A0(obj);
            }
        }
    }
    if (v->x78 == -1) {
        v->x78 = 1;
    }
}
/* localdecomp:end func_L39_00558FC0 */
