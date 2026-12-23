#include "common.h"

/* localdecomp:start func_L22_00351D20 */
#include "vu0.h"

typedef struct { vu0_v4 a; vu0_v4 b; vu0_v4 c; } Ent_00351D20;
typedef struct { s32 st; s32 pad4; void *f8; s32 fC; } Inf_00351D20;
typedef struct Ob_00351D20 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 *f20;
    u8 *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    u8 *f68;
    u8 pad6C[0xAA - 0x6C];
    s16 fAA;
    u8 padAC[4];
    u8 fB0;
    u8 padB1[7];
    struct Ob_00351D20 *fB8;
} Ob_00351D20;
typedef struct { u8 pad0[0x18]; Ob_00351D20 *f18; s16 f1C; } R_00351D20;
typedef struct {
    s32 f0;
    Ob_00351D20 *f4;
    Ob_00351D20 *f8;
    u8 pad0C[0x10];
    s32 f1C;
    u8 pad20[4];
    s32 f24;
    s32 f28;
    u8 pad2C[4];
    Ob_00351D20 *f30;
    s32 f34;
    u8 pad38[0x50 - 0x38];
    Ent_00351D20 ent[4];
    Inf_00351D20 inf[4];
} S_00351D20;
typedef struct {
    vu0_v4 v;
    u8 pad10[8];
    u8 f18;
    u8 pad19;
    u16 f1A;
    u8 pad1C[0x30 - 0x1C];
} Hit_00351D20;
typedef struct { u8 pad0[0x18]; Ob_00351D20 *tgt; u8 pad1C[4]; vu0_v4 pos; } H_00351D20;
typedef struct { u8 pad0[0x1DC]; s16 f1DC; u8 pad1DE[0x25C0 - 0x1DE]; Ob_00351D20 *hero; } G_00351D20;

extern H_00351D20 D_L22_001E9840;
extern G_00351D20 D_001A4BE0;
extern s32 D_001D545C;
extern s32 D_L22_001DF8C0;
extern u8 *D_L22_001DFE80;
extern u8 *D_L22_001DFD9C;
extern Ob_00351D20 *D_001A71A0[];
extern u8 D_001BBC40[];
extern u8 D_001BBB18[];
__asm__(".extern D_L22_001E1810, 4");
extern u8 *D_L22_001E1810[] __attribute__((section(".sdata")));
__asm__(".extern D_L22_001DD408, 4");
extern s32 D_L22_001DD408;
__asm__(".extern D_L22_001DD3C0, 4");
extern void *D_L22_001DD3C0[] __attribute__((section(".sdata")));

extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_L04_0035A660(u8 **, s32 *, void *);
extern void func_L04_0035A6A0(u8 **, s32 *);
extern void func_L04_0035A528(void *, void *);
extern s32 func_L04_0035A5B8(void *, void *, void *);
extern s32 func_L01_00366FC8(void);
extern void func_L01_003F3740(s32);
extern void func_L01_003F3768(s32);
extern s32 func_L01_00367080(void *, void *, void *, void *);
extern void func_L01_00367260(void *, s32, void *, void *, void *, s32);
extern void func_L04_0037A5B8(void *, void *, s32);
extern void func_L04_00379CC0(void *, void *);
extern void func_L04_003796C8(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_L13_004A9378(void);
extern s32 func_003C4B50(void *);
extern R_00351D20 *func_00382348(void *);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern s32 func_L04_0035B838(void *, void *, s32);
extern void func_L01_00367430(void *, f32);
extern void func_L01_00456230(void *, s32);

static __inline__ void qcopy_00351D20(void *d, void *src) { *(vu0_q *)d = *(vu0_q *)src; }

/* Traces laser beam k of an emitter from its start point, following hits: it passes through some
   mobys, lights receivers, is redirected by others and stops at walls. It records the end point
   and hit kind, and recurses for the reflected beam. */
void func_L22_00351D20(Ob_00351D20 *emitter, S_00351D20 *beams, s32 beam, s32 reflected)
{
    vu0_v4 v00, v10, v20, v30, v40, v50, v60, v70, v80;
    Hit_00351D20 g90;
    Ent_00351D20 *segment = &beams->ent[beam];
    Inf_00351D20 *beam_info = &beams->inf[beam];
    H_00351D20 *h;
    s32 cnt, redirect, clip_result, blocked, d4;
    s32 hit_flags;
    Ob_00351D20 *hp, *o2;
    R_00351D20 *r2;
    u8 *b68;
    u8 *u2;
    s32 i2, f2;

    qcopy_00351D20(&v00, &segment->b);
    vec_sub_ba(&v10, &segment->b, &segment->a);
    func_0038CF68(&v10, &v10, 1.0f);
    hit_flags = 0x110001;
    if (beam == 2 || beam == 3) hit_flags += 0x100000;
    qzero(&v20);
    v20.z = 1.0f;
    func_0038CE90(&v30, &v10, &v20);
    func_0038CE20(&v30, &v30, func_L01_00443A18(0.5f, 1.0f));
    if (D_001D545C == 0x10) {
        func_L01_00446760(&g90, emitter, hit_flags, 50.0f, &v30);
    } else {
        func_L01_00446760(&g90, emitter, hit_flags, 1.0f, &v30);
    }
    g90.f18 = 9;
    g90.f1A = emitter->fAA;
    if (beams->f4 != 0) {
        if (beam == 2 || beam == 3) {
            func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, beams->f4);
        } else {
            beams->f4->f34 &= 0xBFFF;
        }
    }
    if (func_L01_00366FC8()) {
        func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, D_001A71A0[0]);
    }
    redirect = 0;
    func_L01_003F3740(0);
    clip_result = 0;
    beam_info->st = 0;
    func_L04_0035A528(segment, beam_info);
    if (reflected == 0) {
        switch (beam) {
        case 1:
        case 3:
            clip_result = func_L01_00367080(segment, &segment->b, &v60, &v70);
            if (clip_result != 0) {
                if (clip_result == 2) {
                    beams->f0 = 1;
                    {
                        s32 off = beam * 16 + 8;
                        func_L01_00367260(emitter, beam, *(void **)((u8 *)D_L22_001DD3C0 + off), segment, &v60, -1);
                    }
                } else {
                    redirect = 1;
                }
            }
            break;
        case 0:
        case 2:
            clip_result = func_L01_00367080(segment, &segment->b, &v60, &v70);
            if (clip_result != 0) {
                if (clip_result == 2) {
                    beams->f0 = 1;
                    {
                        s32 off = beam * 16 + 8;
                        func_L01_00367260(emitter, beam, *(void **)((u8 *)D_L22_001DD3C0 + off), segment, &v60, -1);
                    }
                    if (beam != 0) beam = 3; else beam = 1;
                    qcopy_00351D20(&beams->ent[beam].a, &segment->a);
                    qcopy_00351D20(&segment->a, &v70);
                    qcopy_00351D20(&segment->b, &v70);
                    qcopy_00351D20(&beams->ent[beam].b, &v00);
                    func_L22_00351D20(emitter, beams, beam, 1);
                    func_L04_0035A6A0(D_L22_001E1810, &D_L22_001DD408);
                    if (beams->f4 != 0 && beam != 2 && beam != 3) {
                        beams->f4->f34 |= 0x4000;
                    }
                    func_L01_003F3768(0);
                    return;
                }
                redirect = 1;
                func_0038CE20(&segment->b, &v10, 0.01f);
                vec_add_ab(&segment->b, &segment->b, &v60);
                if (beam == 0) beam_info->st = 5; else beam_info->st = 6;
                if (clip_result & 2) reflected = 1;
            }
            break;
        }
    }
    blocked = 0;
    d4 = 0;
    if (beam == 2 || beam == 3) d4 = 1;
    qcopy_00351D20(&v40, &segment->a);
    qcopy_00351D20(&v50, &segment->b);
    for (cnt = 0; cnt < 5 && func_003D3CB0(&v40, &v50, 0, 0, &g90); cnt++) {
        h = &D_L22_001E9840;
        hp = h->tgt;
        if (hp == 0 || hp->fAA == 0x1B92) {
            qcopy_00351D20(&segment->b, &h->pos);
            beam_info->st = 1;
            if (beams->f4 != 0 && d4) {
                if (beams->f1C != 0) {
                    if (emitter->fB0 != 0xFF) {
                        if (D_001BBC40[emitter->fB0 + (D_001D545C << 4)] & 0x80) break;
                    }
                    if (beams->f34 != -1) {
                        if (D_001BBB18[beams->f34 + (D_001D545C << 3)] != 0) break;
                    }
                }
                func_L04_003796C8(beams->f4);
            }
            break;
        }
        if (hp->fAA == 0x192F || hp->fAA == 0x1930 || hp->fAA == 0x1A77) {
            qcopy_00351D20(&v40, &h->pos);
            if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, hp) == 0) break;
            continue;
        }
        if (hp->fAA == 0x1BA8) {
            Ob_00351D20 *t1;
            t1 = 0;
            func_L01_00456230(hp, 1);
            i2 = *(s32 *)h->tgt->f68;
            if (i2 != -1) h->tgt = (Ob_00351D20 *)(D_L22_001DFD9C + (i2 << 8));
            if ((beams->f24 != -1 && (u8 *)h->tgt == D_L22_001DFD9C + (beams->f24 << 8)) ||
                (beams->f28 != -1 && (u8 *)h->tgt == D_L22_001DFD9C + (beams->f28 << 8))) {
                t1 = D_L22_001E9840.tgt;
            }
            if (t1 == 0) {
                qcopy_00351D20(&v40, &D_L22_001E9840.pos);
                if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, D_L22_001E9840.tgt) == 0) break;
                continue;
            }
            func_L04_00379CC0(t1, &v80);
            if (func_L04_0035A5B8(segment, &v80, &v80)) {
                qcopy_00351D20(&segment->b, &v80);
                beams->f8 = t1;
                func_L04_0037A5B8(t1, emitter, 1);
                beam_info->st = 3;
                break;
            }
            if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, t1) == 0) break;
            continue;
        }
        if (hp->fAA == 0x1860 || hp->fAA == 0x1751) {
            Ob_00351D20 *t2;
            s32 n2;
            t2 = 0;
            if (hp->fAA == 0x1860) {
                o2 = emitter->fB8;
                if (o2 != 0 && (n2 = *(s32 *)(o2->f68 + 0x13C)) != -1 &&
                    func_L01_0040E548(&o2->pos, D_L22_001DFE80 + (n2 << 7) + 0x30) > 1.6899998f) {
                    qcopy_00351D20(&v40, &h->pos);
                    if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, h->tgt) == 0) break;
                    continue;
                }
                if (beams->f30 != 0) {
                    t2 = beams->f30;
                } else if ((beams->f24 != -1 && (u8 *)D_L22_001E9840.tgt == D_L22_001DFD9C + (beams->f24 << 8)) ||
                           (beams->f28 != -1 && (u8 *)D_L22_001E9840.tgt == D_L22_001DFD9C + (beams->f28 << 8))) {
                    t2 = D_L22_001E9840.tgt;
                }
            } else {
                b68 = hp->f68;
                n2 = *(s32 *)(b68 + 0x13C);
                if (n2 != -1 && func_L01_0040E548(&hp->pos, D_L22_001DFE80 + (n2 << 7) + 0x30) > 1.6899998f) {
                    qcopy_00351D20(&v40, &h->pos);
                    if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, h->tgt) == 0) break;
                    continue;
                }
                t2 = 0;
                if ((beams->f24 != -1 && *(u8 **)(b68 + 0x12C) == D_L22_001DFD9C + (beams->f24 << 8)) ||
                    (beams->f28 != -1 && *(u8 **)(b68 + 0x12C) == D_L22_001DFD9C + (beams->f28 << 8))) {
                    t2 = *(Ob_00351D20 **)(b68 + 0x12C);
                }
            }
            if (t2 == 0) {
                qcopy_00351D20(&v40, &D_L22_001E9840.pos);
                if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, D_L22_001E9840.tgt) == 0) break;
                continue;
            }
            func_L04_00379CC0(t2, &v80);
            if (func_L04_0035A5B8(segment, &v80, &v80)) {
                qcopy_00351D20(&segment->b, &v80);
                beams->f8 = t2;
                func_L04_0037A5B8(t2, emitter, 1);
                beam_info->st = 3;
                break;
            }
            if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, t2) == 0) break;
            continue;
        }
        if (hp->fAA == 0x185F) {
            if (hp != beams->f4) {
                if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, hp) == 0) break;
                if (beam == 0 || beam == 2) {
                    blocked = 1;
                    qcopy_00351D20(&segment->b, &h->pos);
                    break;
                }
            }
            if (beams->f4 != 0 && (beam == 0 || beam == 1)) {
                beam_info->st = 4;
                qcopy_00351D20(&segment->b, &beams->f4->pos);
                break;
            }
            qcopy_00351D20(&v40, &D_L22_001E9840.pos);
            if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, D_L22_001E9840.tgt) == 0) break;
            continue;
        }
        if (!(hp->f34 & 0x4000)) {
            qcopy_00351D20(&segment->b, &h->pos);
            beam_info->st = 1;
            if (beams->f4 != 0 && d4) {
                if (beams->f1C != 0) {
                    if (emitter->fB0 != 0xFF) {
                        if (D_001BBC40[emitter->fB0 + (D_001D545C << 4)] & 0x80) break;
                    }
                    if (beams->f34 != -1) {
                        if (D_001BBB18[beams->f34 + (D_001D545C << 3)] != 0) break;
                    }
                }
                func_L04_003796C8(beams->f4);
            }
            break;
        }
        if (hp == D_001A4BE0.hero) {
            if (func_L01_00366FC8()) {
                qcopy_00351D20(&v40, &h->pos);
                if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, h->tgt) == 0) break;
                continue;
            }
            if (h->tgt == D_001A4BE0.hero) {
                if (func_L13_004A9378() != 0.0f) {
                    if (beam == 0 || beam == 2) {
                        blocked = 1;
                        qcopy_00351D20(&segment->b, &h->pos);
                        break;
                    }
                    qcopy_00351D20(&v40, &h->pos);
                    if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, h->tgt) == 0) break;
                    continue;
                }
            }
        }
        if (beam == 0 || beam == 2) {
            blocked = 1;
            qcopy_00351D20(&segment->b, &D_L22_001E9840.pos);
            break;
        }
        qcopy_00351D20(&v40, &D_L22_001E9840.pos);
        if (func_L04_0035A660(D_L22_001E1810, &D_L22_001DD408, D_L22_001E9840.tgt) == 0) break;
        if (D_L22_001E9840.tgt == D_001A4BE0.hero) {
            if (D_001A4BE0.f1DC >= 2) continue;
        } else if (func_003C4B50(D_L22_001E9840.tgt) != 0 || ((u2 = D_L22_001E9840.tgt->f24) != 0 && u2[0x46] == 0x16)) {
            if (D_L22_001E9840.tgt == beam_info->f8 && D_L22_001DF8C0 - beam_info->fC < 50) continue;
        } else {
            r2 = func_00382348(D_L22_001E9840.tgt);
            if (r2 == 0) {
                if (D_L22_001E9840.tgt == beam_info->f8 && D_L22_001DF8C0 - beam_info->fC < 50) continue;
            } else {
                if (r2->f18 == emitter && r2->f1C < 0x31) continue;
            }
        }
        beam_info->f8 = D_L22_001E9840.tgt;
        beam_info->fC = D_L22_001DF8C0;
        func_L01_004AAC98(2, 0, D_L22_001E9840.tgt, 0x1937);
    }
    if (redirect) {
        switch (beam) {
        case 1:
        case 3: {
            f32 a = func_0038CE68(&v10, &segment->b);
            if (a < func_0038CE68(&v10, &v60) + 0.01f) redirect = 0;
            break;
        }
        case 0:
        case 2:
            if (beam_info->st != 5 && beam_info->st != 6) redirect = 0;
            break;
        }
        if (redirect != 0 && beam == 0) {
            if (func_L04_0035B838(emitter, beams, 1)) {
                if (D_001D545C == 0x10) {
                    func_L01_00367430(emitter, 50.0f);
                } else {
                    func_L01_00367430(emitter, 2.0f);
                }
            }
        }
    }
    if (beam_info->st == 5 || beam_info->st == 6 || blocked) {
        if ((clip_result & 2) || blocked) {
            f2 = 1;
            if (beam == 0) beam = 1; else beam = 3;
            func_0038CE20(&beams->ent[beam], &v10, -0.01f);
            if (blocked != 0 || func_003D3CB0(&segment->b, &v70, 0, D_001A71A0[0], 0) != 0) {
                Ob_00351D20 *m = D_L22_001E9840.tgt;
                if (m == 0 || !((m->f34 & 0x4000) || m->fAA == 0x1BA8 || m->fAA == 0x1860 || m->fAA == 0x185F)) {
                    f2 = 0;
                } else {
                    vec_add_ba(&beams->ent[beam].a, &beams->ent[beam].a, &segment->b);
                }
            } else {
                vec_add_ba(&beams->ent[beam].a, &beams->ent[beam].a, &v70);
            }
            if (f2) {
                qcopy_00351D20(&beams->ent[beam].b, &v00);
                func_L22_00351D20(emitter, beams, beam, reflected);
            } else {
                qcopy_00351D20(&beams->ent[beam].b, &beams->ent[beam].a);
            }
        }
    }
    func_L04_0035A6A0(D_L22_001E1810, &D_L22_001DD408);
    if (beams->f4 != 0 && beam != 2 && beam != 3) {
        beams->f4->f34 |= 0x4000;
    }
    func_L01_003F3768(0);
}
/* localdecomp:end func_L22_00351D20 */
