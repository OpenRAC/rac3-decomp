#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_0032A4D8 */
typedef struct {
    s32 n;
    u8 pad4[0xC];
    vu0_v4 pts[1];
} Path_0032A4D8;
typedef struct {
    u8 pad0[0x90];
    s32 t90[4];
    u8 padA0[0x15C - 0xA0];
    s32 i15C;
    s32 i160;
    f32 f164;
    f32 f168;
    u8 pad16C[4];
    f32 f170;
    f32 f174;
    f32 f178;
    u8 pad17C[4];
    vu0_v4 v180;
    vu0_v4 v190;
} S_0032A4D8;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0xC0 - 0x20];
    u8 mC0[0x30];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} O_0032A4D8;
typedef struct {
    u8 pad0[0x70];
    vu0_v4 r70;
} T_0032A4D8;
extern Path_0032A4D8 *D_L05_0021ED80[];
extern u8 *D_L05_001DFC80;
__asm__(".extern D_L05_001DC8B4, 4");
extern f32 D_L05_001DC8B4;
__asm__(".extern D_L05_001DC8B8, 4");
extern f32 D_L05_001DC8B8;
__asm__(".extern D_L05_001DC8C0, 4");
extern f32 D_L05_001DC8C0;
__asm__(".extern D_L05_001DC8C4, 4");
extern f32 D_L05_001DC8C4;
__asm__(".extern D_L05_001DC8C8, 4");
extern f32 D_L05_001DC8C8;
extern f32 func_L01_00477ED0(s32, s32, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern f32 func_L05_0032A238(S_0032A4D8 *, Path_0032A4D8 *, s32 *, f32, f32);
extern void func_L05_0032A360(S_0032A4D8 *, Path_0032A4D8 *, s32, void *, f32);
extern void func_L01_003ABF48(O_0032A4D8 *, S_0032A4D8 *, void *, f32 *, f32 *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern f32 func_0038DBA0(f32, f32);

s32 func_L05_0032A4D8(O_0032A4D8 *o, S_0032A4D8 *s) {
    vu0_v4 dir;
    vu0_v4 pos = o->pos;
    vu0_v4 rot;
    vu0_v4 tgt;
    vu0_v4 d2;
    f32 tmp;
    s32 seg;
    Path_0032A4D8 *path = D_L05_0021ED80[s->i160];
    T_0032A4D8 *t = (T_0032A4D8 *)(D_L05_001DFC80 + (s->t90[s->i15C] << 7));
    f32 f = func_L01_00477ED0(s->i160, 1, s->v180.w, s->f164, 20.0f);
    f32 g;
    f32 h;
    f32 dot;
    f32 lim;
    /* Dead initialiser (sp is set again from dot below). It is the only use of the 20.0 after the
     * call, so cse gives the call's argument and this compare one pseudo that crosses the call:
     * retail's 20.0 in the saved $f20 (mov.s $f14,$f20). Flow drops the dead stores, jump2 the
     * leftover branch and its compare. Precedent: rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c
     * gives a constant a second use with a dead store (velocity[2] = 0.0f) so it stays in a saved
     * register. No live form exists: retail deletes the compare in flow2, after reload. */
    f32 sp = (f < 20.0f) ? f : 20.0f;
    f32 u;
    s32 r;
    s32 end;

    if (s->f164 < 0.0f) {
        vec_sub_ba(&dir, &path->pts[0], &s->v180);
    } else {
        seg = s->f164;
        if (seg == path->n - 1) {
            vec_sub_ba(&dir, &s->v190, &path->pts[seg]);
        } else {
            vec_sub_ba(&dir, &path->pts[seg + 1], &path->pts[seg]);
        }
    }
    func_0038CF68(&dir, &dir, 1.0f);
    dot = func_0038CE68(&dir, o->mC0);
    if (dot <= 0.0f) {
        sp = D_L05_001DC8B8;
    } else {
        dot = dot * D_L05_001DC8B4;
        if (1.0f < dot) {
            dot = 1.0f;
        }
        sp = D_L05_001DC8B8 + (20.0f - D_L05_001DC8B8) * dot;
    }
    tmp = 0.0f;
    func_003C41A0(&tmp, &s->f168, f, 0.0032000002f, 0.0032000002f, sp * 0.020000001f);
    r = 0;
    g = func_L05_0032A238(s, path, &seg, s->f164, s->f168);
    s->f164 = g;
    end = 0;
    if (seg >= path->n - 1) {
        seg = path->n - 1;
        end = 1;
    }
    u = g - seg;
    if (end && 1.0f <= u) {
        u = 1.0f;
        r = 1;
        s->f164 = g - s->f168 / path->pts[seg].w;
    }
    func_L05_0032A360(s, path, seg, &o->pos, u);
    rot.x = 0.0f;
    if ((rot.x < s->v180.w && seg == -1) || (s->v180.w < rot.x && seg == 0)) {
        func_L01_003ABF48(o, s, &pos, &rot.x, &rot.y);
        rot.x = func_0038DAB8(rot.x, t->r70.x);
        if (0.43633232f < rot.y) {
            rot.y = 0.43633232f;
        } else if (rot.y < -0.43633232f) {
            rot.y = -0.43633232f;
        }
        rot.y = func_0038DAB8(rot.y, t->r70.y);
        rot.z = o->fF8;
    } else if (seg >= path->n - 2) {
        func_L01_003ABF48(o, s, &pos, &rot.x, &rot.y);
        rot.x = -rot.x;
        rot.y = -rot.y;
        rot.x = func_0038DAB8(rot.x, t->r70.x);
        if (0.43633232f < rot.y) {
            rot.y = 0.43633232f;
        } else if (rot.y < -0.43633232f) {
            rot.y = -0.43633232f;
        }
        rot.y = func_0038DAB8(rot.y, t->r70.y);
        rot.z = t->r70.z;
    } else {
        lim = s->f168 * D_L05_001DC8C0;
        if (D_L05_001DC8C4 < lim) {
            lim = D_L05_001DC8C4;
        } else if (lim < D_L05_001DC8C8) {
            lim = D_L05_001DC8C8;
        }
        h = func_L05_0032A238(s, path, &seg, s->f164, lim);
        seg = h;
        func_L05_0032A360(s, path, seg, &tgt, h - seg);
        vec_sub_ab(&d2, &tgt, &o->pos);
        rot.y = -func_0038D160(func_0038CED8(&d2), d2.z);
        if (0.43633232f < rot.y) {
            rot.y = 0.43633232f;
        } else if (rot.y < -0.43633232f) {
            rot.y = -0.43633232f;
        }
        rot.z = func_0038D160(d2.x, d2.y);
    }
    func_L01_00448890(&o->fF4, rot.y, &s->f174, 0.00069813174f, 0.00069813174f, 0.10471976f, 0);
    func_L01_00448890(&o->fF8, rot.z, &s->f178, 0.0010471976f, 0.0010471976f, 0.10471976f, 0);
    rot.x = func_0038DAB8(rot.x, s->f178 * s->f168 * -50.0f);
    if (0.43633232f < rot.x) {
        rot.x = 0.43633232f;
    } else if (rot.x < -0.43633232f) {
        rot.x = -0.43633232f;
    }
    func_L01_00448890(&o->fF0, rot.x, &s->f170, 0.00069813174f, 0.00069813174f, 0.10471976f, 0);
    rot = t->r70;
    if (0.01f < __builtin_fabsf(func_0038DBA0(o->fF0, rot.x))
        || 0.01f < __builtin_fabsf(func_0038DBA0(o->fF4, rot.y))
        || 0.01f < __builtin_fabsf(func_0038DBA0(o->fF8, rot.z))) {
        r = 0;
    }
    return r ^ 1;
}
/* localdecomp:end func_L05_0032A4D8 */

/* localdecomp:start func_L05_0032AB50 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_0032AB50;
typedef struct {
    u8 p0[0x70];
    s32 f70;
    u8 p74[0x80 - 0x74];
    s32 f80;
    u8 p84[4];
    s32 f88;
    s32 f8C;
    s32 t90[4];
    s32 tA0[4];
    s32 tB0[4];
    u8 pC0[0xE0 - 0xC0];
    s32 tE0[4];
    s32 tF0[4];
    u8 p100[0x130 - 0x100];
    s32 t130[8];
    f32 f150;
    f32 f154;
    f32 f158;
    s32 f15C;
    u8 p160[0x16C - 0x160];
    s32 f16C;
} S_0032AB50;
extern u8 *D_L05_001DFC80;
extern void func_L01_00477BC0(s32, s32);
extern void func_L05_00328E98(void *obj, Vec4_0032AB50 a, Vec4_0032AB50 b);
extern void func_L05_00328EC0(void *obj, void *target, Vec4_0032AB50 a, Vec4_0032AB50 b);
extern f32 func_003824E0(f32, f32);
extern void func_L05_00328F00(u8 *, S_0032AB50 *);
extern void func_L05_00329618(u8 *, S_0032AB50 *);
extern void func_L05_003298C0(u8 *, S_0032AB50 *);
extern s32 func_L05_00329DA8(u8 *, S_0032AB50 *);
extern void func_L01_004450F0(void *, s32, s32);

void func_L05_0032AB50(u8 *a0, S_0032AB50 *s) {
    s32 i;
    s32 k;
    s32 j;
    s32 idx;
    u8 *e;
    Vec4_0032AB50 va;
    Vec4_0032AB50 vb;

    for (i = 0; i < 4; i++) {
        if (s->t90[i] != -1) {
            func_L01_00477BC0(s->tA0[i], 0);
            if (s->tB0[i] != -1) {
                func_L01_00477BC0(s->tB0[i], 0);
            }
        }
    }
    for (k = 0; k < 4; k++) {
        if (s->tE0[k] != -1) {
            func_L01_00477BC0(s->tF0[k], 0);
        }
    }
    *(u16 *)(a0 + 0x32) = 0x80;
    a0[0x30] = 0xFF;
    s->f16C = -1;
    s->f80 = 0;
    s->f8C = 0;
    va = *(Vec4_0032AB50 *)(a0 + 0x10);
    vb = *(Vec4_0032AB50 *)(a0 + 0xF0);
    func_L05_00328E98(s, va, vb);
    s->f150 = func_003824E0(-0.2f, 0.2f);
    s->f154 = func_003824E0(0.0f, 3.1415927f);
    s->f158 = func_003824E0(0.0f, 3.1415927f);
    s->f88 = 0;
    for (j = 7; j >= 0; j--) {
        s->t130[j] = 0;
    }
    if (s->f70 == 0) {
        func_L05_00328F00(a0, s);
    }
    func_L05_00329618(a0, s);
    func_L05_003298C0(a0, s);
    if (s->f70 != 0) {
        func_L01_004450F0(a0, 2, -1);
        idx = func_L05_00329DA8(a0, s);
        s->f15C = idx;
        e = D_L05_001DFC80 + (s->t90[idx] << 7);
        va = *(Vec4_0032AB50 *)(e + 0x30);
        vb = *(Vec4_0032AB50 *)(e + 0x70);
        func_L05_00328EC0(a0, s, va, vb);
    } else {
        s->f15C = -1;
        func_L01_004450F0(a0, 1, -1);
        *(u16 *)(a0 + 0x34) |= 1;
        *(s32 *)(a0 + 0x98) = 0;
    }
}
/* localdecomp:end func_L05_0032AB50 */
