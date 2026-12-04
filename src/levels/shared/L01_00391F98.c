#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} G391938A;
typedef struct {
    u8 pad0[336];
    s16 unk150;
    s16 unk152;
} G391938B;
typedef struct {
    u8 pad0[36];
    s32 unk24;
} V391938;
typedef struct {
    u8 pad0[104];
    V391938 *pVars;
} M391938;
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    f32 f[4];
} V_003919E0;
typedef struct { u8 pad0[48]; s32 id; u8 pad1[28]; } Ent_00312A80;
typedef struct {
    u8 pad0[52];
    f32 f34;
    u8 pad38[72 - 56];
    f32 f48;
    u8 pad4C[96 - 76];
    s32 w60;
    u8 pad64[104 - 100];
    s32 w68;
    u8 pad6C[112 - 108];
    s32 w70;
    u8 pad74[124 - 116];
    s32 w7C;
} S_393258;

/* localdecomp:start func_L01_00391F98 */
extern G391938B D_001CFEC0;
extern void func_0038AF30(s32, s32, s32, s32, s32);
extern f32 func_L01_004451A8(f32);
extern void func_L01_00391EC8(void *);
void func_L01_00391F98(u8 *a0) {
    s32 n = *(s32 *)(*(u8 **)(a0 + 0x68) + 4);

    if (n >= 0x58) {
        f32 t = func_L01_004451A8((f32)(n - 0x57) / 12.0f);
        s32 c = t * 128.0f;

        c = (c << 24) | 0xFFFFFF;
        ((void (*)(s32, s32, s32, s32, unsigned long))func_0038AF30)(0, D_001CFEC0.unk152, 0, D_001CFEC0.unk150, c);
    }
    func_L01_00391EC8(a0);
}
/* localdecomp:end func_L01_00391F98 */

/* localdecomp:start func_L01_00392040 */
void func_L01_00392040(u8 *p)
{
    *(unsigned long *)(p + 128) = 0xFF9000000260;
    *(unsigned long *)(p + 112) = 0;
    *(f32 *)(p + 80) = 0.0f;
    *(f32 *)(p + 84) = 0.0f;
    *(f32 *)(p + 88) = 1.0f;
    *(f32 *)(p + 92) = 0.0f;
    *(f32 *)(p + 96) = 0.0f;
    *(f32 *)(p + 100) = 1.0f;
    *(f32 *)(p + 104) = 1.0f;
    *(f32 *)(p + 108) = 1.0f;
    *(f32 *)(p + 8) = -1.0f;
    *(f32 *)(p + 24) = 1.0f;
    *(f32 *)(p + 40) = -1.0f;
    *(f32 *)(p + 56) = 1.0f;
    *(f32 *)(p + 4) = -1.0f;
    *(f32 *)(p + 36) = 1.0f;
    *(f32 *)(p + 52) = 1.0f;
    *(f32 *)(p + 0) = 0.0f;
    *(f32 *)(p + 16) = 0.0f;
    *(f32 *)(p + 32) = 0.0f;
    *(f32 *)(p + 48) = 0.0f;
    *(f32 *)(p + 12) = 1.0f;
    *(f32 *)(p + 28) = 1.0f;
    *(f32 *)(p + 20) = -1.0f;
    *(f32 *)(p + 44) = 1.0f;
    *(f32 *)(p + 60) = 1.0f;
}
/* localdecomp:end func_L01_00392040 */

/* localdecomp:start func_L01_003920C8 */
extern void func_0038CE20(f32 *, f32 *, f32);
void func_L01_003920C8(f32 *m, f32 s) {
    func_0038CE20(m, m, s);
    func_0038CE20(m + 4, m + 4, s);
    func_0038CE20(m + 8, m + 8, s);
    func_0038CE20(m + 12, m + 12, s);
}
/* localdecomp:end func_L01_003920C8 */

/* localdecomp:start func_L01_00392130 */
#include "vu0.h"
typedef struct { u8 pad[0x140]; f32 x_140, y_144, z_148, w_14C; } Camera_00392130;

extern Camera_00392130 D_L01_001E2880_00392130;
extern void func_L01_00392040_00392130(u8 *pkt);
extern unsigned long func_00389598(s32);
extern float func_0038D160(float a, float b);
extern f32 func_0038CF38(void *, void *);
extern void func_0038D328(float *matrix, float *quat);
extern void func_0038CF68(void *dst, void *src, f32 scale);
extern void func_003D2DA0(void *pkt, f32 *matrix, s32 mode);
extern void func_L01_003920C8(f32 *m, f32 s);

void func_L01_00392130(char *pos, int a1, int a2, s32 a3, int t0,
                       float fA, float fB, float fC)
{
    char pkt[144];
    float m[16];
    float quat[4];
    float off[4];
    long r;
    func_L01_00392040_00392130((u8 *)pkt);
    r = func_00389598(a3);
    *(long *)(pkt + 136) = ((long)t0 << 2) | 0x8000000040L;
    *(long *)(pkt + 128) = 0xFF9000000260L;
    *(int *)(pkt + 76) = a1 + (a2 << 24);
    *(int *)(pkt + 72) = a1 + (a2 << 24);
    *(int *)(pkt + 68) = a1 + (a2 << 24);
    *(int *)(pkt + 64) = a1 + (a2 << 24);
    *(long *)(pkt + 112) = 0L;
    *(long *)(pkt + 120) = r;
    quat[3] = 0.0f;
    quat[2] = func_0038D160(D_L01_001E2880_00392130.x_140 - *(float *)(pos + 0),
                           D_L01_001E2880_00392130.y_144 - *(float *)(pos + 4));
    quat[1] = -func_0038D160(func_0038CF38(pos, &D_L01_001E2880_00392130.x_140),
                             D_L01_001E2880_00392130.z_148 - *(float *)(pos + 8));
    quat[0] = fB;
    func_0038D328(m, quat);
    vec_sub_ba(off, &D_L01_001E2880_00392130.x_140, pos);
    func_0038CF68(off, off, fC);
    m[12] = *(float *)(pos + 0) + off[0];
    m[13] = *(float *)(pos + 4) + off[1];
    m[14] = *(float *)(pos + 8) + off[2];
    m[15] = 1.0f;
    func_L01_003920C8((f32 *)pkt, fA);
    func_003D2DA0(pkt, m, 0);
}
/* localdecomp:end func_L01_00392130 */

/* localdecomp:start func_L01_003922E0 */
s32 func_L01_003922E0(s32 n) {
    s32 a = 16;
    if (n % a != 0) {
        n = ((s32)((f32)n / (f32)a) + 1) * a;
    }
    return n;
}
/* localdecomp:end func_L01_003922E0 */

/* localdecomp:start func_L01_00392328 */
typedef struct {
    u8 p0[0x10];
    f32 f10;
    s32 f14;
    f32 f18;
    s32 f1C;
    u8 p20[4];
    s32 f24;
    s32 f28;
} St_392328;

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 p21[0x34 - 0x21];
    u16 h34;
    u8 p36[0x68 - 0x36];
    St_392328 *s;
    u8 p6C[0xAA - 0x6C];
    s16 hAA;
} Mb_392328;

typedef struct {
    u8 p0[0x30];
    s32 f30;
    u8 p34[4];
    s32 f38;
} G_392328;

typedef struct {
    u8 p0[0x7C];
    s32 f7C;
} Pt_392328;

typedef struct {
    vu0_v4 v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 p1C[4];
    s32 f20;
} Info_392328;

typedef struct {
    u8 p0[0x25C0];
    Mb_392328 *f25C0;
} H_392328;

typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 f28;
    s32 f2C;
} T_392328;

extern void func_L01_004CAB30(void *, void *);
extern s32 func_L01_004572B0(void *, s32, void *);
extern char *func_L01_00457480(s32, s32);
extern void func_003C5180(void *, void *, s32);
extern void func_L01_0044BB30(void *, void *, f32, f32, s32);
extern void func_L01_00392A90_00392328(void *, void *);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_0038CAD0(void *);
extern void *func_00382348(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_0031B090(void *, s32, s32);
typedef struct { u8 pad[0x6C]; f32 damage; u8 pad70[0x80]; } Gun_392328;
extern Gun_392328 D_L01_002C5600_00392328[];
extern u8 D_001425C0_00392328[];
extern void func_L01_00446978(void *, void *);
extern void func_L01_00404A10_00392328(void *, void *);
extern void func_L01_00393DA8(s32);
extern s32 func_L01_00457458(s32, s32);
extern void func_L01_00392A80(void);
extern void func_003C2880(u8 *);
extern s32 func_L01_00459590(V_003919E0 *, s32, f32);
extern void func_L01_00392E28(u8 *);
extern void func_L01_00393C80(u8 *, s32, V_003919E0 *, V_003919E0 *, f32);

extern u8 *D_L01_001E2018_00392328_b;
extern G_392328 *D_L01_001E2018_00392328;
extern Pt_392328 *D_L01_001E201C_00392328;
extern s32 *D_L01_001E2020_00392328;
__asm__(".extern D_L01_001E2018_00392328_b, 4");
__asm__(".extern D_L01_001E2018_00392328, 16");
__asm__(".extern D_L01_001E201C_00392328, 16");
__asm__(".extern D_L01_001E2020_00392328, 16");
extern T_392328 D_L01_001E2A40_00392328;
extern Mb_392328 *D_L01_001EEA80_00392328[];
extern u8 D_001A4BE0[];
extern f32 D_L01_001DDFFC_00392328;
extern f32 D_L01_001DDFF8_00392328;
__asm__(".extern D_L01_001DDFFC_00392328, 4");
__asm__(".extern D_L01_001DDFF8_00392328, 4");

void func_L01_00392328(Mb_392328 *self) {
    St_392328 *s;
    u8 *v;
    u8 *q;
    u8 *ip;
    vu0_v4 vec;
    vu0_v4 d10;
    vu0_v4 vec2;
    vu0_v4 d30;
    Info_392328 info;
    s32 out;
    s32 *p;
    s32 n;
    s32 cnt;
    u16 t;
    s32 i;
    char *r;
    Mb_392328 **tbl;
    Pt_392328 *pp;

    s = self->s;
    if (self->b20 != 0) {
        if (func_L01_00457458(self->hAA, s->f28) == 0) {
            func_L01_00392A80();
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
        s->f10 = 0.0f;
        s->f14 = 0x11;
        s->f18 = 0.8000001f;
        s->f1C = 0x7F;
        s->f24 = 0x6F;
        s->f28 = func_L01_004572B0(self, 0, &out);
        r = func_L01_00457480(self->hAA, s->f28);
        D_L01_001E2018_00392328_b = (u8 *)r;
        D_L01_001E201C_00392328 = (Pt_392328 *)func_L01_003922E0((s32)(r + 0x50));
        D_L01_001E2020_00392328 = (s32 *)func_L01_003922E0((s32)D_L01_001E201C_00392328 + 0x9600);
        v = (u8 *)&vec2;
        for (i = 0; i < 0x90; i++) {
            D_L01_001E2020_00392328[i] = 0;
        }
        pp = D_L01_001E201C_00392328;
        for (i = 299; i >= 0; i--) {
            pp[i].f7C = 0;
        }
        D_L01_001E2018_00392328->f30 = 0;
        vec = self->pos;
        func_003C5180(q, &d10, 1);
        vec_add_ba(&vec, &self->pos, &d10);
        func_L01_0044BB30(self, &vec, 2.0f, 20.0f, -1);
        func_L01_00393C80(self, 0x11, q, s, 0.20000002f);
        func_L01_00392A90_00392328(self, q);
        vec2 = vec;
        vec2.w = 2.0f;
        if (func_L01_00459590((V_003919E0 *)v, 0, 100.0f) != -1) {
            D_L01_001E2A40_00392328.f20 = 0.45f;
            D_L01_001E2A40_00392328.f28 = 0x21;
            D_L01_001E2A40_00392328.f2C = 0;
        }
        /* fall through */
    case 1:
        s->f24 -= 5;
        if (s->f24 < 0) {
            s->f24 = 0;
        }
        p = &s->f14;
        s->f10 = s->f10 + s->f18;
        n = func_003D4D00(q, 0, self, 0, (1.0f - (f32)s->f14 / 17.0f) * 8.0f + 0.001f);
        if (n > 0) {
            tbl = D_L01_001EEA80_00392328;
            cnt = n;
            do {
                if ((func_00382348(*tbl) != 0 || ((*tbl)->h34 & 0x4000) != 0)
                    && *tbl != ((H_392328 *)D_001A4BE0)->f25C0
                    && (*tbl)->hAA != 0xA5A) {
                    vec_sub_ab(&d30, &(*tbl)->pos, &self->pos);
                    func_0038CF68(&d30, &d30, 1.0f);
                    ip = (u8 *)&info;
                    func_0038CF68(ip, ip, 2.0f);
                    func_L01_00446760(ip, self, 0x01030000, ((Gun_392328 *)((s32)D_L01_002C5600_00392328 + D_001425C0_00392328[0x57] * 240))->damage, &d30);
                    info.v = d30;
                    info.f20 = 1;
                    t = 3;
                    info.b19 = t;
                    info.v.w = 5627.925f;
                    info.b18 = 5;
                    t = (*tbl)->hAA;
                    info.h1A = t;
                    func_L01_00446978(*tbl, ip);
                    func_L01_0031B090(*tbl, 0x57, *(s32 *)((u8 *)self + 0xB8));
                }
                tbl++;
                cnt--;
            } while (cnt != 0);
        }
        if (func_0038CAD0(p) != 0) {
            self->b20 = 2;
            s->f14 = 0x21;
        }
        break;
    case 2:
        s->f10 = s->f10 + s->f18;
        {
            s32 cur = s->f14;
            f32 ratio = (f32)cur / 40.0f;
            if (cur == 0x14) {
                func_L01_00392A90_00392328(self, v);
            }
            if (func_0038CAD0(&s->f14) != 0) {
                if (s->f1C != 0) {
                    s->f1C = s->f1C - 1;
                } else {
                    s->f1C = 0;
                    self->b20 = 6;
                }
            } else {
                s->f1C = (s32)(ratio * 127.0f);
            }
        }
        break;
    case 6:
        s->f18 = s->f18 - 0.020000001f;
        if (s->f18 < 0.10000001f) {
            s->f18 = 0.10000001f;
        }
        s->f10 = s->f10 + s->f18;
        if (D_L01_001E2018_00392328->f38 == 0) {
            func_L01_00392A80();
            func_003C2880(self);
            return;
        }
        break;
    }
    D_L01_001DDFFC_00392328 = D_L01_001DDFFC_00392328 - 0.04f;
    if (D_L01_001DDFF8_00392328 < -8.0f) {
        D_L01_001DDFF8_00392328 = D_L01_001DDFF8_00392328 + 8.0f;
    }
    if (D_L01_001DDFFC_00392328 < -8.0f) {
        D_L01_001DDFFC_00392328 = D_L01_001DDFFC_00392328 + 8.0f;
    }
    func_L01_00393DA8((s32)self);
    func_L01_00404A10_00392328((void *)func_L01_00392E28, self);
}
/* localdecomp:end func_L01_00392328 */

/* localdecomp:start func_L01_00392908 */
typedef int u128_392908 __attribute__((mode(TI)));
typedef struct {
    u128_392908 origin;        /* 0x00 */
} DreadVars_392908;
typedef struct {
    u8 pad_0[0x10];
    u128_392908 position;      /* 0x10 */
    s8 state;                  /* 0x20 */
    u8 pad_21[0x30 - 0x21];
    u8 update_dist;            /* 0x30-0x32: names from Horizon Private Server's libuya */
    u8 drawn;
    u16 draw_dist;
    u16 mode_flags;            /* 0x34: 0x100 draw the matrix at +0xC0 as set */
    u8 pad_36[0x68 - 0x36];
    DreadVars_392908 *vars;    /* 0x68 */
    u8 pad_6C[0xC0 - 0x6C];
    u128_392908 matrix[3];     /* 0xC0 */
    u128_392908 rotation;      /* 0xF0 */
} Moby_392908;

/* The Dread blast now out; a new one removes it */
__asm__(".extern D_L01_001DE000, 4");
extern s32 D_L01_001DE000;
extern u8 *D_001A71A0[];
extern void *func_003C24B0(s32 class_id, s32 flags);
extern void func_0038D308(u8 *, u8 *);
extern void func_003C5180(void *position, void *normal, s32 flags);
extern void func_0038CF68(void *out, void *in, f32 length);
extern void func_0038CE90(f32 *, f32 *, f32 *);
extern f32 func_0038CE68(f32 *, f32 *);
extern f32 func_0038D0B0(f32 angle);
extern void func_0038CE20(f32 *, f32 *, f32);
extern f32 func_0038D098(f32);
extern void func_0038D810(void *quat, void *matrix);
extern void func_0038D5F0(void *a0, void *a1, void *a2);
extern void func_003C2880(u8 *);

/* dread_blast_spawn: spawns the Dread blast (class 0x188F), the Agents of Dread's end at V5,
   turned so its up lies along the ground's normal under it */
Moby_392908 *func_L01_00392908(u128_392908 *position, u128_392908 *origin) {
    f32 turn[4];
    f32 axis[4];
    f32 normal[4];
    u128_392908 rot[3];
    f32 half;
    Moby_392908 *blast = func_003C24B0(0x188F, 0x80);
    DreadVars_392908 *vars = blast->vars;

    if (blast != 0) {
        u128_392908 *centre = &blast->position;

        blast->mode_flags |= 0x100;
        blast->state = 0;
        blast->draw_dist = 0xFF;
        blast->update_dist = 0xFF;
        blast->position = *position;
        vars->origin = *origin;
        func_0038D308((u8 *)blast->matrix, D_001A71A0[0] + 0xF0);
        func_003C5180(centre, normal, 1);
        func_0038CF68(normal, normal, 1.0f);
        /* turn its z row toward the ground's normal: a quaternion about their cross product,
           from half their dot product through the two VU0 trig helpers */
        func_0038CE90(axis, (f32 *)&blast->matrix[2], normal);
        half = func_0038CE68((f32 *)&blast->matrix[2], normal) * 0.5f;
        func_0038CE20(turn, axis, func_0038D0B0(half));
        turn[3] = func_0038D098(half);
        func_0038D810(turn, rot);
        func_0038D5F0(blast->matrix, rot, blast->matrix);
        if (D_L01_001DE000 != 0) {
            func_003C2880((u8 *)D_L01_001DE000);
        }
        D_L01_001DE000 = (s32)blast;
    }
    return blast;
}
/* localdecomp:end func_L01_00392908 */

/* localdecomp:start func_L01_00392A78 */
extern s32 D_L01_001DE000;

void func_L01_00392A78(void) { D_L01_001DE000 = 0; }
/* localdecomp:end func_L01_00392A78 */

/* localdecomp:start func_L01_00392A80 */
extern u8 *D_L01_001E2018;

void func_L01_00392A80(void) {
    D_L01_001E2018 = 0;
    D_L01_001DE000 = 0;
}
/* localdecomp:end func_L01_00392A80 */

/* localdecomp:start func_L01_00392A90 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40;
void func_L01_00392A90(u8 *obj, vu0_v4 *position) {
    extern f32 func_0038CEA8_00392A90(void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_0040E6B8(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_003298C8(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *, f32, f32, f32);
    extern s32 func_0013D3E0(void);
    extern void func_0038D000(void *, void *, void *);
    vu0_v4 direction, velocity, random;
    f32 distance;
    s32 i;
    s32 kind;
    f32 a, b;
    vu0_v4 *d = &direction;
    vec_sub_ab(&direction, &D_L01_001E2A40, position);
    distance = func_0038CEA8_00392A90(d);
    *(vu0_q *)&random = 0;
    random.x = func_003824E0(-1.0f, 1.0f);
    random.y = func_003824E0(-1.0f, 1.0f);
    random.z = func_003824E0(-1.0f, 1.0f);
    direction.z += distance * 0.5f;
    velocity = random;
    func_0038CF68(&velocity, &velocity, distance / 5.0f * 0.020000001415610313f);
    func_0038CF68(d, d, distance * 2.0f * 0.020000001415610313f);
    vec_add_ab(&velocity, &velocity, &direction);
    func_L01_0040E6B8(&velocity, &velocity, 0.20000001788139343f);
    func_L01_003298C8(position, &velocity, func_00382498(50,75), 3, 0, 0x80808080, 0, 1, 50, 120, 1.6f, 14.6f);
    for (i = 6; i >= 0; --i) {
        a = func_003824E0(0.2617993950843811f, 1.3089969158172607f);
        b = func_00382538();
        func_00382760(&random, func_003824E0(8.0f, 12.0f) * 0.020000001415610313f, b, a);
        random.z += 0.06000000238418579f;
        if (func_0013D3E0() % 3 == 0) {
            kind = 1;
        } else {
            kind = 0;
        }
        func_0038D000(&random, &random, obj + 0xC0);
        func_L01_003298C8(position, &random, func_00382498(50,75), kind, 0, 0x80808080, 0, 1, 50, 120, 1.6f, 14.6f);
    }
}
/* localdecomp:end func_L01_00392A90 */

/* localdecomp:start func_L01_00392D80 */




extern G391938A D_001A1ED0;
extern G391938B D_001CFEC0;
extern void func_003A9440(s32, unsigned long);
extern void func_0038AF30(s32, s32, s32, s32, s32);

void func_L01_00392D80(M391938 *m) {
    V391938 *v = m->pVars;

    if (v->unk24 != 0) {
        func_003A9440(78, (long)((D_001A1ED0.unk8 >> 13) | 0x1000000) | 0x100000000);
        func_0038AF30(0, D_001CFEC0.unk152, 0, D_001CFEC0.unk150, (v->unk24 << 24) | 0xFFFFFF);
        func_003A9440(78, 0x1000000 | (D_001A1ED0.unk8 >> 13));
    }
}
/* localdecomp:end func_L01_00392D80 */

/* localdecomp:start func_L01_00392E28 */
extern void func_L01_00393E90(s32 id);
extern void func_L01_00392D80(M391938 *m);


extern s32 func_L01_00457458(s32, s32);
extern void func_L01_00392A80(void);
extern void func_003C2880(u8 *);
extern s32 func_L01_00459590(V_003919E0 *, s32, f32);
extern void func_L01_00392F08(u8 *);
extern void func_L01_00393150(u8 *);
extern void func_L01_00393390(u8 *);
extern void func_L01_003937E8(u8 *);

void func_L01_00392E28(u8 *a0) {
    u8 *v = *(u8 **)(a0 + 104);
    V_003919E0 t;
    if (a0 == 0) {
        return;
    }
    if (a0[32] == 254) {
        return;
    }
    if (a0[32] == 253) {
        return;
    }
    if (v == 0) {
        return;
    }
    if (func_L01_00457458(*(s16 *)(a0 + 170), *(s32 *)(v + 40)) == 0) {
        func_L01_00392A80();
        func_003C2880(a0);
        return;
    }
    t.q = *(s128 *)(a0 + 16);
    t.f[3] = 2.0f;
    if (func_L01_00459590(&t, 0, 100.0f) == -1) {
        return;
    }
    if (a0[32] != 6) {
        func_L01_00392F08(a0);
        func_L01_00393150(a0);
        ((void (*)(u8 *))func_L01_00392D80)(a0);
    }
    func_L01_00393390(a0);
    func_L01_003937E8(a0);
    ((void (*)(u8 *))func_L01_00393E90)(a0);
}
/* localdecomp:end func_L01_00392E28 */

/* localdecomp:start func_L01_00392F08 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_311DE8_00392F08;
extern unsigned long func_00389598(s32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CE20_00392F08(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, f32 *, s32);
extern s32 D_L01_001DE004_00392F08, D_L01_001DE008_00392F08, D_L01_001DE00C_00392F08, D_L01_001DE010_00392F08, D_L01_001DE014_00392F08, D_L01_001DE018_00392F08, D_L01_001DE01C_00392F08;
extern f32 D_L01_001DE020_00392F08;
__asm__(".extern D_L01_001DE004_00392F08, 4");
__asm__(".extern D_L01_001DE008_00392F08, 4");
__asm__(".extern D_L01_001DE00C_00392F08, 4");
__asm__(".extern D_L01_001DE010_00392F08, 4");
__asm__(".extern D_L01_001DE014_00392F08, 4");
__asm__(".extern D_L01_001DE018_00392F08, 4");
__asm__(".extern D_L01_001DE01C_00392F08, 4");
__asm__(".extern D_L01_001DE020_00392F08, 4");
extern s16 D_L01_002B7070_00392F08[][4][2];
extern vu0_v4 D_L01_002B6B70_00392F08[];
extern f32 D_L01_002B7470_00392F08[][2];

void func_L01_00392F08(u8 *o) {
    S_311DE8_00392F08 s;
    vu0_v4 mat[3];
    vu0_v4 v;
    u8 *m;
    s32 c;
    s32 i;
    s32 j;
    s32 a;
    s32 b;

    m = *(u8 **)(o + 0x68);
    s.x78 = func_00389598(D_L01_001DE018_00392F08);
    s.x88 = (long)D_L01_001DE004_00392F08 | ((long)D_L01_001DE008_00392F08 << 2) | ((long)D_L01_001DE00C_00392F08 << 4) |
            ((long)D_L01_001DE010_00392F08 << 6) | ((long)D_L01_001DE014_00392F08 << 32);
    s.x80 = 0xFF9000000260L;
    qzero(&mat[0]);
    qzero(&mat[1]);
    qzero(&mat[2]);
    s.x70 = 0;
    mat[0].x = *(f32 *)(m + 0x10) + *(f32 *)(m + 0x10);
    mat[1].y = *(f32 *)(m + 0x10) + *(f32 *)(m + 0x10);
    mat[2].z = *(f32 *)(m + 0x10) * 0.25f;
    c = D_L01_001DE01C_00392F08 + (*(s32 *)(m + 0x24) << 24);
    s.c4C = c;
    s.c48 = c;
    s.c44 = c;
    s.c40 = c;
    func_003C5180((o + 0x10), &v, 1);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            a = D_L01_002B7070_00392F08[i][j][0];
            b = D_L01_002B7070_00392F08[i][j][1];
            func_0038CE20_00392F08(&s.m[j], &D_L01_002B6B70_00392F08[a], D_L01_001DE020_00392F08);
            s.uv[j][0] = D_L01_002B7470_00392F08[b][0];
            s.uv[j][1] = D_L01_002B7470_00392F08[b][1];
            func_0038D000(&s.m[j], &s.m[j], mat);
            func_0038D000(&s.m[j], &s.m[j], (u8 *)o + 0xC0);
            vec_add_ab(&s.m[j], &s.m[j], (o + 0x10));
            func_0038CF68(&v, &v, 0.5f);
            vec_add_ab(&s.m[j], &s.m[j], &v);
        }
        func_003D2DA0(&s, 0, 0);
    }
}
/* localdecomp:end func_L01_00392F08 */

/* localdecomp:start func_L01_00393150 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_312030_00393150;
extern unsigned long func_00389598(s32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CE20_00393150(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, f32 *, s32);
extern s32 D_L01_001DE004_00393150, D_L01_001DE008_00393150, D_L01_001DE00C_00393150, D_L01_001DE010_00393150, D_L01_001DE014_00393150, D_L01_001DE018_00393150, D_L01_001DE01C_00393150;
extern f32 D_L01_001DE020_00393150;
__asm__(".extern D_L01_001DE004_00393150, 4");
__asm__(".extern D_L01_001DE008_00393150, 4");
__asm__(".extern D_L01_001DE00C_00393150, 4");
__asm__(".extern D_L01_001DE010_00393150, 4");
__asm__(".extern D_L01_001DE014_00393150, 4");
__asm__(".extern D_L01_001DE018_00393150, 4");
__asm__(".extern D_L01_001DE01C_00393150, 4");
__asm__(".extern D_L01_001DE020_00393150, 4");
extern s16 D_L01_002B7070_00393150[][4][2];
extern vu0_v4 D_L01_002B6B70_00393150[];
extern f32 D_L01_002B7470_00393150[][2];

void func_L01_00393150(u8 *o) {
    S_312030_00393150 s;
    vu0_v4 mat[3];
    vu0_v4 v;
    u8 *m;
    s32 c;
    s32 i;
    s32 j;
    s32 a;
    s32 b;

    m = *(u8 **)(o + 0x68);
    s.x78 = func_00389598(D_L01_001DE018_00393150);
    s.x88 = (long)D_L01_001DE004_00393150 | ((long)D_L01_001DE008_00393150 << 2) | ((long)D_L01_001DE00C_00393150 << 4) |
            ((long)D_L01_001DE010_00393150 << 6) | ((long)D_L01_001DE014_00393150 << 32);
    s.x80 = 0xFF9000000260L;
    qzero(&mat[0]);
    qzero(&mat[1]);
    qzero(&mat[2]);
    s.x70 = 0;
    mat[0].x = *(f32 *)(m + 0x10);
    mat[1].y = *(f32 *)(m + 0x10);
    mat[2].z = *(f32 *)(m + 0x10) * 0.125f;
    c = D_L01_001DE01C_00393150 + (*(s32 *)(m + 0x24) << 24);
    s.c4C = c;
    s.c48 = c;
    s.c44 = c;
    s.c40 = c;
    func_003C5180((o + 0x10), &v, 1);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            a = D_L01_002B7070_00393150[i][j][0];
            b = D_L01_002B7070_00393150[i][j][1];
            func_0038CE20_00393150(&s.m[j], &D_L01_002B6B70_00393150[a], D_L01_001DE020_00393150);
            s.uv[j][0] = D_L01_002B7470_00393150[b][0];
            s.uv[j][1] = D_L01_002B7470_00393150[b][1];
            func_0038D000(&s.m[j], &s.m[j], mat);
            func_0038D000(&s.m[j], &s.m[j], (u8 *)o + 0xC0);
            vec_add_ab(&s.m[j], &s.m[j], (o + 0x10));
            func_0038CF68(&v, &v, 0.5f);
            vec_add_ab(&s.m[j], &s.m[j], &v);
        }
        func_003D2DA0(&s, 0, 0);
    }
}
/* localdecomp:end func_L01_00393150 */

/* localdecomp:start func_L01_00393390 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_312270_00393390;
extern unsigned long func_00389598(s32);
extern void func_0038CE20_00393390(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, f32 *, s32);
extern f32 func_0038D098(f32);
extern void func_0038CE90_00393390(void *, void *, void *);
extern f32 func_0038CE68_00393390(void *, void *);
extern s32 D_L01_001DE024_00393390, D_L01_001DE028_00393390, D_L01_001DE02C_00393390, D_L01_001DE030_00393390, D_L01_001DE034_00393390, D_L01_001DE038_00393390, D_L01_001DE03C_00393390;
extern f32 D_L01_001DE040_00393390, D_L01_001DDFF8_00393390, D_L01_001DDFFC_00393390;
__asm__(".extern D_L01_001DE024_00393390, 4");
__asm__(".extern D_L01_001DE028_00393390, 4");
__asm__(".extern D_L01_001DE02C_00393390, 4");
__asm__(".extern D_L01_001DE030_00393390, 4");
__asm__(".extern D_L01_001DE034_00393390, 4");
__asm__(".extern D_L01_001DE038_00393390, 4");
__asm__(".extern D_L01_001DE03C_00393390, 4");
__asm__(".extern D_L01_001DE040_00393390, 4");
__asm__(".extern D_L01_001DDFF8_00393390, 4");
__asm__(".extern D_L01_001DDFFC_00393390, 4");
extern s16 D_L01_002B8400_00393390[][4][2];
extern vu0_v4 D_L01_002B7720_00393390[];
extern f32 D_L01_002B9180_00393390[][2];
extern vu0_v4 D_L01_001E2A40_00393390;

void func_L01_00393390(u8 *o) {
    S_312270_00393390 s;
    vu0_v4 mat[3];
    vu0_v4 dir;
    vu0_v4 ctr;
    vu0_v4 e1;
    vu0_v4 e2;
    vu0_v4 *p;
    u8 *m;
    s32 c;
    s32 i;
    s32 j;
    s32 a;
    s32 b;

    m = *(u8 **)(o + 0x68);
    s.x78 = func_00389598(D_L01_001DE038_00393390);
    s.x88 = (long)D_L01_001DE024_00393390 | ((long)D_L01_001DE028_00393390 << 2) | ((long)D_L01_001DE02C_00393390 << 4) |
            ((long)D_L01_001DE030_00393390 << 6) | ((long)D_L01_001DE034_00393390 << 32);
    s.x80 = 0xFF9000000260L;
    s.x70 = 0;
    c = D_L01_001DE03C_00393390 + (*(s32 *)(m + 0x1C) << 24);
    qzero(&mat[0]);
    qzero(&mat[1]);
    qzero(&mat[2]);
    mat[0].x = 1.0f;
    s.c[3] = c;
    s.c[2] = c;
    s.c[1] = c;
    s.c[0] = c;
    mat[1].y = 1.0f;
    mat[2].z = *(f32 *)(m + 0x10) * 0.865f;
    for (i = 0; i < 215; i++) {
        for (j = 0; j < 4; j++) {
            a = D_L01_002B8400_00393390[i][j][0];
            b = D_L01_002B8400_00393390[i][j][1];
            p = &D_L01_002B7720_00393390[a];
            func_0038CE20_00393390(&s.m[j], p, D_L01_001DE040_00393390);
            s.uv[j][0] = D_L01_002B9180_00393390[b][0] + D_L01_001DDFF8_00393390;
            s.uv[j][1] = D_L01_002B9180_00393390[b][1] + D_L01_001DDFFC_00393390;
            if (p->z == -0.001052f) {
                s.c[j] = D_L01_001DE03C_00393390;
            } else {
                s.c[j] = D_L01_001DE03C_00393390 | (*(s32 *)(m + 0x1C) << 24);
            }
        }
        func_0038D000(&s.m[0], &s.m[0], mat);
        func_0038D000(&s.m[1], &s.m[1], mat);
        func_0038D000(&s.m[2], &s.m[2], mat);
        func_0038D000(&s.m[3], &s.m[3], mat);
        qzero(&ctr);
        for (j = 0; j < 4; j++) {
            s.uv[j][0] -= s.m[j].z * 0.125f;
            s.m[j].x *= func_0038D098(s.m[j].z) + 2.0f;
            s.m[j].y *= func_0038D098(s.m[j].z) + 2.0f;
            func_0038D000(&s.m[j], &s.m[j], (u8 *)o + 0xC0);
            s.m[j].x += ((f32 *)(o + 0x10))[0];
            s.m[j].y += ((f32 *)(o + 0x10))[1];
            s.m[j].z += ((f32 *)(o + 0x10))[2];
            vec_add_ba(&ctr, &ctr, &s.m[j]);
        }
        func_0038CE20_00393390(&ctr, &ctr, 0.25f);
        vec_sub_ab(&dir, &ctr, &D_L01_001E2A40_00393390);
        func_0038CF68(&dir, &dir, 1.0f);
        vec_sub_ab(&e1, &s.m[2], &s.m[0]);
        vec_sub_ab(&e2, &s.m[2], &s.m[1]);
        func_0038CE90_00393390(&ctr, &e1, &e2);
        func_0038CF68(&ctr, &ctr, 1.0f);
        if (0.0f < func_0038CE68_00393390(&dir, &ctr)) {
            func_003D2DA0(&s, 0, 0);
        }
    }
}
/* localdecomp:end func_L01_00393390 */

/* localdecomp:start func_L01_003937E8 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_3126C8_003937E8;
extern unsigned long func_00389598(s32);
extern void func_0038CE20_003937E8(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, f32 *, s32);
extern f32 func_0038CED8(void *);
extern f32 func_L01_004451A8_003937E8(f32);
extern void func_0038CE90_003937E8(void *, void *, void *);
extern f32 func_0038CE68_003937E8(void *, void *);
extern u8 *func_L01_00393EF8_003937E8(s32, s32, f32, f32, void *);
extern s32 D_L01_001DE044_003937E8, D_L01_001DE048_003937E8, D_L01_001DE04C_003937E8, D_L01_001DE050_003937E8, D_L01_001DE054_003937E8, D_L01_001DE058_003937E8, D_L01_001DE05C_003937E8;
extern f32 D_L01_001DE060_003937E8, D_L01_001DDFFC_003937E8;
__asm__(".extern D_L01_001DE044_003937E8, 4");
__asm__(".extern D_L01_001DE048_003937E8, 4");
__asm__(".extern D_L01_001DE04C_003937E8, 4");
__asm__(".extern D_L01_001DE050_003937E8, 4");
__asm__(".extern D_L01_001DE054_003937E8, 4");
__asm__(".extern D_L01_001DE058_003937E8, 4");
__asm__(".extern D_L01_001DE05C_003937E8, 4");
__asm__(".extern D_L01_001DE060_003937E8, 4");
__asm__(".extern D_L01_001DDFFC_003937E8, 4");
extern s16 D_L01_002BA0E0_003937E8[][4][2];
extern vu0_v4 D_L01_002B9880_003937E8[];
extern f32 D_L01_002BA9E0_003937E8[][2];
extern vu0_v4 D_L01_001E2A40_003937E8;
extern s32 D_L01_001E2018_003937E8;
extern u8 **D_L01_001E2020_003937E8;

void func_L01_003937E8(u8 *o) {
    S_3126C8_003937E8 s;
    vu0_v4 mat[3];
    vu0_v4 dir;
    vu0_v4 ctr;
    vu0_v4 pos;
    vu0_v4 e1;
    vu0_v4 e2;
    u8 *m;
    u8 *q;
    f32 t;
    s32 c;
    s32 i;
    s32 j;
    s32 a;
    s32 b;

    m = *(u8 **)(o + 0x68);
    s.x78 = func_00389598(D_L01_001DE058_003937E8);
    qzero(&mat[0]);
    qzero(&mat[1]);
    qzero(&mat[2]);
    s.x80 = 0xFF9000000260L;
    s.x88 = (long)D_L01_001DE044_003937E8 | ((long)D_L01_001DE048_003937E8 << 2) | ((long)D_L01_001DE04C_003937E8 << 4) |
            ((long)D_L01_001DE050_003937E8 << 6) | ((long)D_L01_001DE054_003937E8 << 32);
    s.x70 = 0;
    mat[0].x = *(f32 *)(m + 0x10) * 0.0625f + 1.0f;
    mat[1].y = *(f32 *)(m + 0x10) * 0.0625f + 1.0f;
    mat[2].z = 1.0f;
    c = D_L01_001DE05C_003937E8 + (*(s32 *)(m + 0x1C) << 24);
    s.c[3] = c;
    s.c[2] = c;
    s.c[1] = c;
    s.c[0] = c;
    for (i = 0; i < 143; i++) {
        for (j = 0; j < 4; j++) {
            a = D_L01_002BA0E0_003937E8[i][j][0];
            b = D_L01_002BA0E0_003937E8[i][j][1];
            func_0038CE20_003937E8(&s.m[j], &D_L01_002B9880_003937E8[a], D_L01_001DE060_003937E8);
            s.uv[j][0] = D_L01_002BA9E0_003937E8[b][0];
            s.uv[j][1] = D_L01_002BA9E0_003937E8[b][1] - D_L01_001DDFFC_003937E8;
        }
        qzero(&ctr);
        for (j = 0; j < 4; j++) {
            func_0038D000(&s.m[j], &s.m[j], mat);
            t = 1.5f - func_0038CED8(&s.m[j]) / 1.5f;
            t = 0.0f < t ? t : 0.0f;
            s.m[j].z += func_L01_004451A8_003937E8(t / 1.5f) * 1.5f * *(f32 *)(m + 0x10) * 0.00825f;
            s.m[j].z += *(f32 *)(m + 0x10) * 0.15f;
            func_0038D000(&s.m[j], &s.m[j], (u8 *)o + 0xC0);
            s.m[j].x += ((f32 *)(o + 0x10))[0];
            s.m[j].y += ((f32 *)(o + 0x10))[1];
            s.m[j].z += ((f32 *)(o + 0x10))[2];
            vec_add_ba(&ctr, &ctr, &s.m[j]);
        }
        func_0038CE20_003937E8(&ctr, &ctr, 0.25f);
        pos = ctr;
        vec_sub_ba(&dir, &ctr, &D_L01_001E2A40_003937E8);
        func_0038CF68(&dir, &dir, 1.0f);
        vec_sub_ab(&e1, &s.m[2], &s.m[0]);
        vec_sub_ab(&e2, &s.m[2], &s.m[1]);
        func_0038CE90_003937E8(&ctr, &e1, &e2);
        func_0038CF68(&ctr, &ctr, 1.0f);
        if (0.0f < func_0038CE68_003937E8(&dir, &ctr)) {
            q = D_L01_001E2020_003937E8[i];
            if (q == 0) {
                if (o[0x20] != 6) {
                    D_L01_001E2020_003937E8[i] = func_L01_00393EF8_003937E8(D_L01_001E2018_003937E8, 1, 0.0f, 0.0f, &pos);
                }
            } else if (*(s32 *)(q + 0x7C) == 0) {
                if (o[0x20] != 6) {
                    D_L01_001E2020_003937E8[i] = func_L01_00393EF8_003937E8(D_L01_001E2018_003937E8, 1, 0.0f, 0.0f, &pos);
                } else {
                    D_L01_001E2020_003937E8[i] = 0;
                }
            }
            if (D_L01_001E2020_003937E8[i] != 0) {
                *(vu0_v4 *)D_L01_001E2020_003937E8[i] = pos;
            }
            func_003D2DA0(&s, 0, 0);
        }
    }
}
/* localdecomp:end func_L01_003937E8 */

/* localdecomp:start func_L01_00393C80 */
#include "vu0.h"
extern u8 *D_L01_001E2018;
void func_L01_00393C80(u8 *owner, s32 id, V_003919E0 *pos, V_003919E0 *vel, f32 scale) {
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern f32 func_00382538(void);
    extern u8 *func_L01_00393EF8(void *, s32, f32, f32, void *);
    extern f32 func_0038DAB8(f32, f32);
    V_003919E0 temp;
    u8 *base = D_L01_001E2018;
    s32 i = 0, j;
    f32 angle;
    for (i = 0; i <= 0; i++) {
        u8 *p = base + i * 0x50;
        if (*(u8 **)(p + 0x30) == 0) {
            *(u8 **)(p + 0x30) = owner;
            *(s32 *)(p + 0x34) = id;
            *(f32 *)(p + 0x3C) = scale;
            *(s32 *)(p + 0x38) = 0;
            *(s128 *)p = vel->q;
            *(s128 *)(p + 0x20) = pos->q;
            *(f32 *)(p + 0x28) = *(f32 *)(owner + 0x18);
            func_0038CF68(&temp, vel, 2.0f);
            vec_add_ab(&temp, &temp, p + 0x20);
            func_0038CE90((f32 *)(p + 0x10), (f32 *)(p + 0x20), temp.f);
            angle = func_00382538();
            for (j = 47; j >= 0; j--) {
                func_L01_00393EF8(p, 2, angle, 0.0f, 0);
                angle = func_0038DAB8(angle, 0.13368479907512665f);
            }
            *(s32 *)(p + 0x40) = 0;
            *(s32 *)(p + 0x44) = 0;
            return;
        }
    }
}
/* localdecomp:end func_L01_00393C80 */

/* localdecomp:start func_L01_00393DA8 */
extern u8 *D_L01_001E2018;
extern s32 func_0038CAD0(void *);
extern s32 func_0013D3E0(void);
extern u8 *func_L01_00393EF8(void *, s32, f32, f32, void *);
extern void func_L01_00394390(void *);

void func_L01_00393DA8(s32 a0) {
    s32 i;
    for (i = 0; i < 1; i++) {
        u8 *e = (u8 *)(i * 80 + (s32)D_L01_001E2018);
        if (*(s32 *)(e + 48) == a0) {
            if (func_0038CAD0(e + 52) != 0) {
                if (*(s32 *)(e + 56) == 0) {
                    *(s32 *)(e + 48) = 0;
                }
            } else if (!(func_0013D3E0() & 1)) {
                func_L01_00393EF8(e, 0, 0.0f, 0.0f, 0);
                func_L01_00393EF8(e, 0, 0.0f, 0.0f, 0);
            }
            func_L01_00394390(e);
        }
    }
}
/* localdecomp:end func_L01_00393DA8 */

/* localdecomp:start func_L01_00393E90 */
extern void func_L01_003946B8(s32 id);
extern u8 *D_L01_001E2018;
void func_L01_00393E90(s32 id) {
    s32 i;
    for (i = 0; i < 1; i++) {
        if ((*(Ent_00312A80 * *)&D_L01_001E2018)[i].id == id) ((void (*)(Ent_00312A80 *))func_L01_003946B8)(&(*(Ent_00312A80 * *)&D_L01_001E2018)[i]);
    }
}
/* localdecomp:end func_L01_00393E90 */

/* localdecomp:start func_L01_00393EF8 */
#include "vu0.h"
typedef vu0_v4 V_00393EF8;
typedef vu0_q Q_00393EF8;
typedef struct { V_00393EF8 axis,dir,pos; char p30[8]; int active; float size; int n0,n1; } Source_00393EF8;
typedef struct { V_00393EF8 pos,dir; float f20,f24,f28,f2c,f30,f34,f38,f3c,f40,f44,f48,f4c; int f50,f54,f58,f5c,f60,color64,color68,color6c,mode,f74,type; Source_00393EF8 *owner; } Particle_00393EF8;
extern Particle_00393EF8 *D_L01_001E201C_00393EF8;
__asm__(".extern D_L01_001E201C_00393EF8, 16");
extern int func_00382498(int,int);
extern float func_00382538(void),func_003824E0(float,float),func_L01_00443A18(float,float);
extern void func_0038D890(void *,void *,void *,float),func_0038CF68(void *,void *,float);

u8 *func_L01_00393EF8(void *source_,s32 type,f32 angle,f32 unused,void *point_) {
    Source_00393EF8 *source=source_;
    V_00393EF8 *point=point_;
    V_00393EF8 temp,temp2;
    int i,c0,c1,c2;
    Particle_00393EF8 *p;
    for(i=0;i<300;i++) {
        if(D_L01_001E201C_00393EF8[i].owner)continue;
        switch(type) {
        case 0:
            if(++source->n0==140) {source->n0--;return 0;}
            break;
        case 1:
            if(++source->n1==140) {source->n1--;return 0;}
            break;
        }
        p=&D_L01_001E201C_00393EF8[i];
        p->owner=source;
        source->active++;
        p->f5c=p->f60=func_00382498(95,127);p->type=type;
        if(type==0) {
            func_0038D890(&p->dir,&source->dir,&source->axis,func_00382538());
            p->f3c=p->f38=source->size*func_003824E0(0,1.25f);
            p->f40=0;
            c0=func_00382498(0,13);
            p->color6c=(c0<<16)+(c0<<8)+c0;
            p->f48=p->f44=func_003824E0(0.25f,0.35f);
            p->f4c=func_003824E0(0.75f,1);
            p->f24=0;
            p->f58=p->f54=func_00382498(83,100);
            *(Q_00393EF8*)&p->pos=*(Q_00393EF8*)&p->owner->pos;
            func_0038CF68(&temp,&p->dir,func_003824E0(0.15f,0.75f));
            vec_add_ab(&p->pos,&temp,&p->pos);
            p->mode=2;p->f30=0;
        } else if(type==1) {
            func_0038D890(&p->dir,&source->dir,&source->axis,func_00382538());
            p->f40=p->f3c=p->f38=0.0f;
            c1=func_00382498(0,13);
            p->color6c=(c1<<16)+(c1<<8)+c1;
            p->f48=p->f44=func_003824E0(0.25f,0.5f);
            p->f4c=func_003824E0(1,1.5f);
            p->f24=func_003824E0(0.080000006f,0.10000001f);
            p->f58=p->f54=func_00382498(83,100);
            *(Q_00393EF8*)&p->pos=*(Q_00393EF8*)point;p->mode=2;p->f30=0;
        } else if(type==2) {
            func_0038D890(&p->dir,&source->dir,&source->axis,angle);
            p->f40=p->f3c=p->f38=0.0f;
            c2=func_00382498(1,10);
            p->color6c=(c2<<16)+(c2<<8)+c2;
            p->f48=p->f44=func_003824E0(0.15f,0.25f)*0.5f;
            p->f4c=func_003824E0(0.5f,0.8f)*1.15f;
            p->f24=0.07000001f;
            p->f58=p->f54=75;
            func_0038CF68(&temp,p->owner,0.2f);
            vec_add_ba(&p->pos,&p->owner->pos,&temp);
            func_0038CF68(&temp2,&p->dir,0.75f);
            vec_add_ab(&p->pos,&temp2,&p->pos);
            p->f30=func_L01_00443A18(0.06283186f,0.12566371f);
            p->mode=type;
        }
        p->color68=p->color64=0x103080;
        p->f20=0.00080000004f;
        p->f2c=p->f28=func_L01_00443A18(0.37699115f,0.4276057f);
        p->f34=func_00382538();
        p->f74=0;
        return (u8 *)p;
    }
    return 0;
}
/* localdecomp:end func_L01_00393EF8 */

/* localdecomp:start func_L01_00394390 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos, velocity;
    f32 f20,scale,spin_start,spin,spin_end,angle,length_start,length,length_end,size_start,size,size_end;
    s32 f50,timer,duration,count_start,count,color_start,color,color_end,f70,state,mode;
    u8 *owner;
} Particle_00394390;
extern S_393258 *D_L01_001E201C;
void func_L01_00394390(void *owner) {
    extern f32 func_L01_004451A0(f32);
    extern f32 func_L01_004451A8(f32);
    extern void func_0038CF68(void *,void *,f32);
    extern s32 func_0038DBD8(s32,s32,f32);
    extern void func_003C5180(void *,void *,s32);
    extern f32 func_0038DAB8(f32,f32);
    extern s32 func_00382498(s32,s32);
    extern s32 func_0038CAD0(void *);
    vu0_v4 offset,normal,step;
    s32 i;

    qzero(&offset);
    for(i=0;i<300;i++) {
        Particle_00394390 *p=(Particle_00394390 *)((i<<7)+(s32)D_L01_001E201C);
        u8 *obj,*state;
        f32 t;
        s32 active;
        s32 one=1;
        if(p->owner!=owner) continue;
        t=1.0f-(f32)p->timer/(f32)p->duration;
        if(p->state==0) goto interpolate;
        else if(p->state==one) {
            p->count=(s32)((f32)p->count_start-(f32)p->count_start*func_L01_004451A0(t));
            if(p->mode==2) goto plain_scale;
interpolate:
            p->color=func_0038DBD8(p->color_start,p->color_end,t);
            p->spin=p->spin_start+(p->spin_end-p->spin_start)*t;
            p->length=p->length_start+(p->length_end-p->length_start)*t;
            p->size=p->size_start+(p->size_end-p->size_start)*t;
            { void *velocity=&p->velocity; f32 factor=func_L01_004451A8(t); func_0038CF68(&offset,velocity,p->scale*factor); }
            goto update;
plain_scale:
            func_0038CF68(&offset,&p->velocity,p->scale);
        }
update:
        func_003C5180(*(u8 **)((u8 *)owner+0x30)+0x10,&normal,1);
        active=1;
        func_0038CF68(&step,&normal,p->length);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(p->pos) : "m"(p->pos),"m"(step) : "vf1","vf2");
        if(p->mode!=1) {
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(p->pos) : "m"(offset),"m"(p->pos) : "vf1","vf2");
        }
        obj=*(u8 **)(p->owner+0x30);
        state=*(u8 **)(obj+0x68);
        p->angle=func_0038DAB8(p->angle,p->spin);
        if(obj[0x20]==2 && *(s32 *)(state+0x14)<32 && p->mode!=2) {
            s32 n;
            p->state=active;
            n=(func_00382498(30,45)*5+2)/6;
            p->size_start=p->size;
            p->color_start=p->color;
            p->length_start=p->length;
            p->count_start=p->count;
            p->spin_start=p->spin;
            p->timer=n; p->duration=n;
        }
        if(func_0038CAD0(&p->timer)) {
            if(p->state==0) {
                s32 n;
                p->state=one;
                if(p->mode==one) { p->duration=25;p->timer=25; }
                else { p->duration=46;p->timer=46; }
            } else if(p->count>0) {
                p->state=2;p->count--;
            } else {
                (*(s32 *)(p->owner+0x38))--;
                if(p->mode==0) goto dec0;
                if(p->mode==one) goto dec1;
                goto clear;
dec0:
                (*(s32 *)(p->owner+0x40))--;
                goto clear;
dec1:
                (*(s32 *)(p->owner+0x44))--;
clear:
                p->owner=0;
            }
        }
    }
}
/* localdecomp:end func_L01_00394390 */

/* localdecomp:start func_L01_003946B8 */

extern S_393258 *D_L01_001E201C;
extern void func_L01_00394828(S_393258 *a0, f32 f12, s32 a1, s32 a2, f32 f13, s32 a3, s32 t0, f32 f14);

void func_L01_003946B8(s32 id) {
    s32 i;
    S_393258 *p;
    for (i = 0; i < 300; i++) {
        if (D_L01_001E201C[i].w7C == id) {
            p = &D_L01_001E201C[i];
            func_L01_00394828(p, p->f48, p->w68, p->w60, p->f34, 46, p->w70, 0.25f);
        }
    }
}
/* localdecomp:end func_L01_003946B8 */

/* localdecomp:start func_L01_00394738 */
void func_L01_00394738(u8 *p)
{
    *(unsigned long *)(p + 128) = 0xFF9000000260;
    *(unsigned long *)(p + 112) = 0;
    *(f32 *)(p + 80) = 0.0f;
    *(f32 *)(p + 84) = 0.0f;
    *(f32 *)(p + 88) = 1.0f;
    *(f32 *)(p + 92) = 0.0f;
    *(f32 *)(p + 96) = 0.0f;
    *(f32 *)(p + 100) = 1.0f;
    *(f32 *)(p + 104) = 1.0f;
    *(f32 *)(p + 108) = 1.0f;
    *(f32 *)(p + 8) = -1.0f;
    *(f32 *)(p + 24) = 1.0f;
    *(f32 *)(p + 40) = -1.0f;
    *(f32 *)(p + 56) = 1.0f;
    *(f32 *)(p + 4) = -1.0f;
    *(f32 *)(p + 36) = 1.0f;
    *(f32 *)(p + 52) = 1.0f;
    *(f32 *)(p + 0) = 0.0f;
    *(f32 *)(p + 16) = 0.0f;
    *(f32 *)(p + 32) = 0.0f;
    *(f32 *)(p + 48) = 0.0f;
    *(f32 *)(p + 12) = 1.0f;
    *(f32 *)(p + 28) = 1.0f;
    *(f32 *)(p + 20) = -1.0f;
    *(f32 *)(p + 44) = 1.0f;
    *(f32 *)(p + 60) = 1.0f;
}
/* localdecomp:end func_L01_00394738 */

/* localdecomp:start func_L01_003947C0 */
extern void func_0038CE20(f32 *, f32 *, f32);
void func_L01_003947C0(f32 *m, f32 s) {
    func_0038CE20(m, m, s);
    func_0038CE20(m + 4, m + 4, s);
    func_0038CE20(m + 8, m + 8, s);
    func_0038CE20(m + 12, m + 12, s);
}
/* localdecomp:end func_L01_003947C0 */

/* localdecomp:start func_L01_00394828 */
#include "vu0.h"

typedef struct {
    f32 m[16];
    u32 c40[4];
    u8 pad50[0x70 - 0x50];
    unsigned long d70;
    unsigned long d78;
    unsigned long d80;
    unsigned long d88;
} Packet_00394828;

extern f32 D_L01_001E2A40_00394828[];
extern void func_L01_00394738_00394828(u8 *);
extern unsigned long func_00389598(s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_0038D328(f32 *, f32 *);
extern void func_0038CF68(void *dst, void *src, f32 s);
extern void func_L01_003947C0_00394828(f32 *m, f32 s);
extern void func_003D2DA0(void *, f32 *, s32);

void func_L01_00394828(S_393258 *a0, f32 f12, s32 a1, s32 a2, f32 f13, s32 a3, s32 t0, f32 f14) {
    Packet_00394828 s;
    f32 m[16];
    f32 r[4];
    vu0_v4 v;
    u32 c;
    f32 *p = (f32 *)a0;

    func_L01_00394738_00394828((u8 *)&s);
    s.d78 = func_00389598(a3);
    s.d80 = 0xFF9000000260L;
    s.d88 = ((long)t0 << 2) | 0x8000000040L;
    s.d70 = 0;
    c = a1 + (a2 << 24);
    s.c40[3] = c;
    s.c40[2] = c;
    s.c40[1] = c;
    s.c40[0] = c;
    r[3] = 0.0f;
    r[2] = func_0038D160(D_L01_001E2A40_00394828[0] - p[0], D_L01_001E2A40_00394828[1] - p[1]);
    r[1] = -func_0038D160(func_0038CF38(a0, D_L01_001E2A40_00394828), D_L01_001E2A40_00394828[2] - p[2]);
    r[0] = f13;
    func_0038D328(m, r);
    vec_sub_ba(&v, D_L01_001E2A40_00394828, a0);
    func_0038CF68(&v, &v, f14);
    m[12] = p[0] + v.x;
    m[13] = p[1] + v.y;
    m[14] = p[2] + v.z;
    m[15] = 1.0f;
    func_L01_003947C0_00394828(s.m, f12);
    func_003D2DA0(&s, m, 0);
}
/* localdecomp:end func_L01_00394828 */

/* localdecomp:start func_L01_003949E8 */
typedef struct { s128 direction; s128 origin; u8 pad20[0x10]; f32 random; s32 timer; s32 owner; f32 value; s32 kind; s32 zero44; s32 zero48; s32 effect; } Vars_003949E8;
typedef struct { u8 pad0[0x10]; s128 position; u8 state; u8 pad21[0xf]; u8 update; u8 pad31; u16 distance; u16 flags; u8 pad36[0x32]; Vars_003949E8 *vars; u8 pad6c[0x2c]; s32 zero98; } Moby_003949E8;
extern void *func_003C24B0(s32 class_id, s32 flags);
extern f32 func_00382538(void);
extern s32 func_L01_004C85C8(void *moby, void *a1, f32 a2, f32 a3, f32 a4);
extern void func_L01_004AA7E8(void *, s32);
Moby_003949E8 *func_L01_003949E8(s32 owner, s128 *position, s128 *direction, f32 value, s32 kind, s32 unused) {
    Moby_003949E8 *m = func_003C24B0(0x1890, 0x80);

    if (m) {
        Vars_003949E8 *v;

        m->state = 0;
        m->distance = 255;
        m->update = 255;
        v = m->vars;
        m->position = *position;
        v->direction = *direction;
        v->kind = kind;
        v->owner = owner;
        v->random = func_00382538();
        v->value = value;
        v->timer = 0;
        v->zero44 = 0;
        v->zero48 = 0;
        v->origin = *position;
        v->effect = func_L01_004C85C8(m, 0, 1.0f, 1.0f, 1.0f);
        m->zero98 = 0;
        m->flags |= 0x41;
        m->flags &= 0xefff;
        func_L01_004AA7E8(m, 1);
    }
    return m;
}
/* localdecomp:end func_L01_003949E8 */

/* localdecomp:start func_L01_00394AF0 */
#include "vu0.h"
extern s32 D_L01_001DFB40;
extern u8 D_0014263F[];
extern u8 D_L01_002C5600_00394AF0[][240];
typedef struct { u8 pad[0x20]; f32 strength; s32 pad24; s32 frames, timer; } Effect_00394AF0;
extern Effect_00394AF0 D_L01_001E2A40_00394AF0;
extern s32 D_L01_001D673C;
extern vu0_q D_L01_001EAA20;
void func_L01_00394AF0(u8 *m) {
    extern s32 func_L01_004CB2D8(void *);
    extern void func_L01_004CAB30(void *, void *);
    extern void func_L01_004C8688(s32, void *, s32);
    extern void func_L01_004C8668(s32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_004C7D98(void *, void *);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern void func_L01_00395020(void *);
    extern void func_L01_003303B8_00394AF0(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void func_L01_00446780_00394AF0(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern s32 func_003D5630(void);
    extern void func_L01_00395288(void *, s32);
    extern f32 func_003824E0(f32, f32);
    extern u8 *func_L01_003016B0(void *, s32, f32, f32);
    extern void func_L01_0043B9E8(void *, s32, s32, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern void func_003C2880(u8 *);
    vu0_v4 ray, delta, origin;
    vu0_q impact;
    u8 *p = *(u8 **)(m + 0x68);
    s32 old, kind, cheap, small, surface, rest, next;
    u8 (*rows)[0xF0];
    vu0_v4 *position;
    u8 *spawned;
    if (func_L01_004CB2D8(m)) func_L01_004CAB30(m + 0x10, m + 0x10);
    switch (m[0x20]) {
    case 0:
        func_L01_004C8688(*(s32 *)(p + 0x4C), p, 0);
        vec_add_ab((vu0_v4 *)(m + 0x10), p, m + 0x10);
        rest = D_L01_001DFB40 % 3;
        position = (vu0_v4 *)(m + 0x10);
        old = *(s32 *)(p + 0x34);
        next = old + 1;
        *(s32 *)(p + 0x34) = next;
        if (rest == 0 && next >= 9) {
            if ((u32)(old - 9) < 2) {
                D_L01_001E2A40_00394AF0.strength = 0.45f;
                D_L01_001E2A40_00394AF0.frames = 21;
                D_L01_001E2A40_00394AF0.timer = 0;
            }
            rows = D_L01_002C5600_00394AF0;
            kind = rows[D_0014263F[0]][1];
            func_L01_004C7D98(position, &ray);
            func_0038CF68(&ray, &ray, -10.0f);
            func_0038CF68(&delta, p, -6.0f);
            vec_add_ba(&origin, &delta, m + 0x10);
            vec_add_ab(&ray, &ray, &origin);
            if (func_003D3CB0(&origin, &ray, 0, m, 0)) {
                impact = D_L01_001EAA20;
                small = kind < 4;
                cheap = D_L01_001D673C == 0;
                if (!small) {
                    func_L01_00395020(&impact);
                    func_L01_003303B8_00394AF0(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    func_L01_00446780_00394AF0(m, &impact, 0x210000, 0, 1, 0, 2.0f, *(f32 *)(p + 0x3C) * 0.5f, 0.5f);
                } else {
                    func_L01_003303B8_00394AF0(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    func_L01_00446780_00394AF0(m, &impact, 0x210000, 0, 1, 0, 2.0f, *(f32 *)(p + 0x3C) * 0.5f, 0.5f);
                }
                surface = func_003D5630();
                if ((u32)surface >= 2 && surface != 11) func_L01_00395288(&impact, !small);
                spawned = func_L01_003016B0(&impact, 5, func_003824E0(3.5f, 4.5f), 1.04f);
                if (spawned) {
                    if (!small) func_L01_0043B9E8(spawned, 64, 16, 255);
                    else func_L01_0043B9E8(spawned, 16, 16, 255);
                }
            }
        }
        if (*(s32 *)(p + 0x34) >= 34 || *(f32 *)(m + 0x10) < 2.0f || *(f32 *)(m + 0x10) > 1021.0f ||
            *(f32 *)(m + 0x14) < 2.0f || *(f32 *)(m + 0x14) > 1021.0f ||
            *(f32 *)(m + 0x18) < 2.0f || *(f32 *)(m + 0x18) > 1021.0f) {
            func_L01_004450F0(m, 1, -1);
        }
        break;
    case 1:
        func_L01_004C8668(*(s32 *)(p + 0x4C));
        func_003C2880(m);
        break;
    }
}
/* localdecomp:end func_L01_00394AF0 */

/* localdecomp:start func_L01_00395020 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_395020;
typedef struct { u8 pad0[0xD4]; u8 *puff_tex; u8 pad1[0x184 - 0xD8]; u8 *rock_tex; } S_221098_395020;
extern f32 D_L01_001DE088;
__asm__(".extern D_L01_001DE088, 4");
extern f32 D_L01_001DE08C;
__asm__(".extern D_L01_001DE08C, 4");
extern S_221098_395020 D_L01_00221098_00395020;
extern s32 D_001D545C;
extern void func_L01_00443B88(V4_395020 *v, f32 a, f32 b);
extern f32 func_003824E0(f32 a, f32 b);
extern f32 func_L01_00443A18(f32 a, f32 b);
extern s32 func_00382468(s32 a);
extern u8 *func_L01_004713C8(void *pos, V4_395020 *vel, s32 life, s32 col, s32 d, s32 e, s32 f, f32 a, f32 b, f32 c, s32 g);

/* whip_wave_dark_puffs: four casts of black then violet puffs from the V5 shock wave */
void func_L01_00395020(void *pos) {
    V4_395020 vel;
    f32 up, size, scale;
    s32 i, d;
    u8 *p;

    for (i = 3; i >= 0; i--) {
        func_L01_00443B88(&vel, 0.0300000012f, 0.0800000057f);
        up = vel.z;
        up = fabs_asm(up);
        up += func_003824E0(1.0f, 3.0f) * 0.0200000014156f;
        vel.z = up;
        size = func_003824E0(D_L01_001DE088, D_L01_001DE08C);
        func_00382468(3);
        switch (D_001D545C) {
        case 0x29: func_00382468(3); break;
        case 0x2A: func_00382468(3); break;
        }
        scale = 1.25f;
        d = (s32)func_L01_00443A18(2.0f, 3.0f);
        p = func_L01_004713C8(pos, &vel, 0x32, 0, d, 0x7F, 0x7F,
                              func_003824E0(0.800000011921f, scale) * 210000.0f * size, size * 2100.0f, 0.00624000048f, 6);
        if (p != 0) {
            p[3] = 0x44;
            p[2] = D_L01_00221098_00395020.puff_tex[0];
        }
        d = (s32)func_L01_00443A18(2.0f, 3.0f);
        p = func_L01_004713C8(pos, &vel, 0x32, 0x7C0030, d, 0x30, 0x30,
                              func_003824E0(0.800000011921f, scale) * 210000.0f * scale * size, size * 4200.0f, 0.00624000048f, 0);
        if (p != 0) {
            p[3] = 0x44;
            p[2] = D_L01_00221098_00395020.puff_tex[0];
        }
    }
}
/* localdecomp:end func_L01_00395020 */

/* localdecomp:start func_L01_00395288 */
extern S_221098_395020 D_L01_00221098_00395288;
extern s32 D_L01_001DE090;
__asm__(".extern D_L01_001DE090, 4");
extern f32 D_L01_001DE094;
__asm__(".extern D_L01_001DE094, 4");
extern f32 D_L01_001DE098;
__asm__(".extern D_L01_001DE098, 4");
extern f32 D_L01_001DE09C;
__asm__(".extern D_L01_001DE09C, 4");
extern s32 func_00382498(s32 a, s32 b);

/* whip_wave_rocks: two 0x61 rocks thrown up where the whip's V4 shock wave casts onto some ground materials */
void func_L01_00395288(void *pos, s32 high) {
    V4_395020 vel;
    f32 size;
    s32 i, col_a, col_b, pick;
    u8 *p;

    for (i = 0; i < D_L01_001DE090; i++) {
        if (high == 0) {
            func_L01_00443B88(&vel, 0.0200000014156f, D_L01_001DE094 * 0.0200000014156f);
            vel.z = fabs_asm(vel.z) + func_003824E0(D_L01_001DE098, D_L01_001DE09C) * 0.0200000014156f;
        } else {
            func_L01_00443B88(&vel, 0.0200000014156f, 0.0500000044703f);
            vel.z = fabs_asm(vel.z) + func_003824E0(7.0f, 10.5f) * 0.0200000014156f;
        }
        size = func_003824E0(0.0599999986589f, 0.219999998808f);
        func_00382468(3);
        if (D_001D545C == 0x29) {
            pick = func_00382468(3);
            col_a = 0x5A523E; col_b = 0x605129;
        } else {
            pick = func_00382468(3);
            col_a = 0x273538; col_b = 0x263438;
        }
        if (pick != 0) col_a = col_b;
        p = func_L01_004713C8(pos, &vel, (func_00382498(90, 150) * 5 + 2) / 6, col_a, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.00624000048f, 0);
        if (p != 0) {
            u8 tex = D_L01_00221098_00395288.rock_tex[func_00382468(3) + 10];
            p[3] = 0x44;
            p[2] = tex;
        }
    }
}
/* localdecomp:end func_L01_00395288 */

LINKER_REMNANT("asm/levels", func_L01_00395480);

/* localdecomp:start func_L01_00395498 */
s32 func_L01_00395498(s32 n) {
    s32 a = 16;
    if (n % a != 0) {
        n = ((s32)((f32)n / (f32)a) + 1) * a;
    }
    return n;
}
/* localdecomp:end func_L01_00395498 */

/* localdecomp:start func_L01_003954E0 */
#include "vu0.h"
typedef struct {
    vu0_v4 vel;                 /* 0x00 */
    vu0_v4 trail[3];            /* 0x10 */
    vu0_v4 normal;              /* 0x40 */
    s32 timer;                  /* 0x50 */
    f32 f54;                    /* 0x54 */
    f32 f58;                    /* 0x58 */
    s32 f5C;
    s32 f60;                    /* 0x60 */
    s32 f64;                    /* 0x64 */
    s32 effect;                 /* 0x68 */
    s32 stuck;                  /* 0x6C */
    s32 mode;                   /* 0x70 */
    void *target;               /* 0x74 */
} St_3954E0;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;                 /* 0x10 */
    u8 state;                   /* 0x20 */
    u8 pad21[0x2C - 0x21];
    f32 f2C;                    /* 0x2C */
    u8 pad30[4];
    u16 flags;                  /* 0x34 */
    u8 pad36[0x68 - 0x36];
    St_3954E0 *vars;            /* 0x68 */
    u8 pad6C[0x78 - 0x6C];
    s32 color;                  /* 0x78 */
    u8 pad7C[0xB8 - 0x7C];
    s32 fB8;                    /* 0xB8 */
    u8 padBC[4];
    u8 fC0[0x10];               /* 0xC0 */
} M_3954E0;
typedef struct {
    u8 pad0[0x18];
    u8 *obj;                    /* 0x18 */
    u8 pad1C[4];
    vu0_v4 pos;                 /* 0x20 */
    u8 pad30[0x10];
    vu0_v4 normal;              /* 0x40 */
} Hit_3954E0;
typedef struct { u8 pad0[0x6C]; f32 damage; u8 pad70[0xF0 - 0x70]; } Dmg_3954E0;
typedef struct {
    vu0_v4 dir;                 /* 0x00 */
    u8 f10[0x18 - 0x10];
    s8 kind;                    /* 0x18 */
    u8 one;                     /* 0x19 */
    u16 type;                   /* 0x1A */
    u8 pad1C[4];
    s32 f20;                    /* 0x20 */
} HitInfo_3954E0;
extern Hit_3954E0 D_L01_001EAA00;
extern Dmg_3954E0 D_L01_002C5600[];
extern u8 D_001425C0[];
extern u8 D_L01_001D66B0;
extern f32 D_L01_001DE0C4;
__asm__(".extern D_L01_001DE0C4, 4");
extern void func_L01_00396E08(void *);
extern void func_L01_004C8688(s32, void *, s32);
extern void func_L01_004CB128(void *, void *, s32);
extern void func_L01_004C7D40(void *, void *, f32);
extern void func_L01_004CAC78(void *, void *, f32, f32, f32);
extern void func_L01_004C8668(s32);
extern void func_L01_00404A10(void *, void *);
extern f32 func_0038CEA8();
extern void func_0038CDF8(void *, void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
typedef struct { u8 pad0[0x16B0]; s32 f16B0; } G_3954E0;
extern G_3954E0 D_001A4BE0_003954E0;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_L01_00446780(void *, void *, f32, f32, f32, s32, s32, s32, s32);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00466F50(void *, void *, s32, f32, f32);
extern void func_L01_00396B78(void *, s32, void *, void *, f32);
extern u8 *func_L01_004669B0(void *, s32, void *, u32, f32, f32, f32, f32, s32);
extern void func_L01_004729D8(void *, void *, void *, s32, s32, s32, s32, s32, f32, s32, s32);
extern void func_L01_00397278(void *, u32, f32, s32, f32, s32, s32, void *);

void func_L01_003954E0(M_3954E0 *self) {
    St_3954E0 *st = self->vars;
    u8 *obj;
    vu0_v4 *pos2;
    vu0_v4 old;         /* 0x90 */
    vu0_v4 to;          /* 0xA0 */
    vu0_v4 step;        /* 0xB0 */
    union { vu0_v4 v; s32 i[4]; } c0;  /* 0xC0 */
    vu0_v4 d0;          /* 0xD0 */
    HitInfo_3954E0 info;/* 0xE0 */
    vu0_v4 v110;        /* 0x110 */
    s32 i, k, n, g, hitp;
    f32 f;
    u8 *p, *q;

    if (self->state != 0) {
        func_L01_004CAB30(&self->pos, &self->pos);
        for (i = 0; i < 3; i++) {
            func_L01_004CAB30(&st->trail[i], &st->trail[i]);
        }
    }

    switch (self->state) {
    case 0:
        for (i = 0; i < 3; i++) {
            *(vu0_q *)&st->trail[i] = *(vu0_q *)&self->pos;
        }
        self->state = 1;
        if (D_001A4BE0_003954E0.f16B0 != 0) {
            func_L01_004CAC78(st, &self->pos, func_0038CEA8(st), 30.0f, 1.39626336f);
        }
    case 1:

        {
            vu0_v4 *pos = &self->pos;
            old = *pos;
        }
        func_L01_004C8688(st->effect, st, 0);
        vec_add_ab(&self->pos, &self->pos, &st->vel);
        if (st->target != 0) {
            func_L01_004CB128(&c0.v, st->target, 0);
            vec_sub_ba(&to, &c0.v, &self->pos);
            func_0038CF68(&step, &to, 0.300000012f);
            vec_add_ab(&self->pos, &self->pos, &step);
        }
        func_L01_004CAB30(&self->pos, &self->pos);
        func_L01_004C7D40(&self->pos, st, D_L01_001DE0C4 * 0.000400000019f);
        for (i = 2; i > 0; i--) {
            func_0038CDF8(&st->trail[i], &st->trail[i], &st->trail[i - 1], 0.200000003f);
        }
        *(vu0_q *)&st->trail[0] = *(vu0_q *)&self->pos;
        st->f54 = func_0038DAB8(st->f54, st->f58);
        qzero(&to);
        to.y = st->f54 * 0.5f;
        to.x = st->f54 * 0.25f;
        to.z = st->f54 * 0.375f;
        func_0038D308(self->fC0, (u8 *)&to);
        g = func_00382498(0x7F, 0xFF);
        self->color = ((g << 16) + (g << 8) + g) | 0x7F000000;
        func_0038CE20((f32 *)&step, (f32 *)st, -0.125f);
        if (func_0013D3E0() % 10 == 0) {
            qzero(&d0);
            c0.v.x = self->pos.x + func_003824E0(-0.150000006f, 0.150000006f);
            c0.v.y = self->pos.y + func_003824E0(-0.150000006f, 0.150000006f);
            c0.v.z = self->pos.z + func_003824E0(-0.150000006f, 0.150000006f);
            d0.x = func_003824E0(-0.0250000004f, 0.0250000004f);
            d0.y = func_003824E0(-0.0250000004f, 0.0250000004f);
            d0.z = func_003824E0(0.0f, 0.0250000004f);
            func_0038CF68(&d0, &d0, 0.0500000007f);
            func_L01_00466F50(&c0.v, &d0, 0, -1.0f, 0.0f);
        }
        if (func_0038CAD0(&st->timer) != 0) {
            goto destroy;
        }
        if (func_003D3CB0(&old, &self->pos, 0, self, 0) != 0) {
            hitp = 1;
        } else {
            hitp = func_L01_003FB640(&self->pos, 0, self, 0.0500000007f) != 0;
        }
        if (hitp) {
            obj = D_L01_001EAA00.obj;
            if (obj != 0) {
                if ((*(unsigned long *)(obj + 0x30) & 0x500000000000UL) && obj != D_001A71A0[0]
                    && *(s16 *)(obj + 0xAA) != 0x5C9) {
                    vec_sub_ba(&c0.v, obj + 0x10, D_001A71A0[0] + 0x10);
                    func_0038CF68(&c0.v, &c0.v, 1.0f);
                    func_0038CF68(&info, &info, 1.0f);
                    func_L01_00446760(&info, self, 0x1110000, (D_L01_002C5600 + D_001425C0[0x87])->damage, &c0.v);
                    *(vu0_q *)&info.dir = *(vu0_q *)&c0.v;
                    info.dir.w = 5627.9248f;
                    info.kind = 5;
                    info.f20 = 1;
                    info.one = 1;
                    info.type = *(u16 *)(D_L01_001EAA00.obj + 0xAA);
                    func_L01_00446978(D_L01_001EAA00.obj, &info);
                    func_L01_0031B090(D_L01_001EAA00.obj, 0x87, self->fB8);
                    *(vu0_q *)&d0 = *(vu0_q *)(D_L01_001EAA00.obj + 0x10);
                    *(vu0_q *)&self->pos = *(vu0_q *)&D_L01_001EAA00.pos;
                    self->state = 2;
                    d0.z += 5.0f;
                    *(vu0_q *)&c0.v = *(vu0_q *)&d0;
                    c0.v.z -= 10.0f;
                    if (st->mode != 0) {
                        func_L01_00446780(self, &self->pos, 2.0f, (D_L01_002C5600 + D_001425C0[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                        func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    } else {
                        func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (D_L01_002C5600 + D_001425C0[0x87])->damage, 3.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    self->flags |= 0x41;
                    *(vu0_q *)&st->normal = *(vu0_q *)&D_L01_001EAA00.normal;
                    st->stuck = 1;
                    for (i = 0; i < 3; i++) {
                        func_0038CF68(&v110, &D_L01_001EAA00.normal, func_003824E0(0.200000018f, 0.400000036f));
                        v110.x += func_003824E0(-0.150000006f, 0.150000006f);
                        v110.y += func_003824E0(-0.150000006f, 0.150000006f);
                        v110.z += func_003824E0(-0.150000006f, 0.150000006f);
                        func_0038CF68(&v110, &v110, func_003824E0(0.0400000028f, 0.120000005f));
                        func_L01_00466F50(&self->pos, &v110, 0, -1.0f, 0.0f);
                    }
                } else {
                    *(vu0_q *)&self->pos = *(vu0_q *)&D_L01_001EAA00.pos;
                    self->state = 2;
                    if (st->mode != 0) {
                        func_L01_00446780(self, &self->pos, 2.0f, (D_L01_002C5600 + D_001425C0[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                        func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    } else {
                        func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (D_L01_002C5600 + D_001425C0[0x8B])->damage, 3.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    self->flags |= 0x41;
                    *(vu0_q *)&st->normal = *(vu0_q *)&D_L01_001EAA00.normal;
                    for (i = 0; i < 6; i++) {
                        func_0038CF68(&c0.v, &D_L01_001EAA00.normal, func_003824E0(0.200000018f, 0.400000036f));
                        c0.v.x += func_003824E0(-0.150000006f, 0.150000006f);
                        c0.v.y += func_003824E0(-0.150000006f, 0.150000006f);
                        c0.v.z += func_003824E0(-0.150000006f, 0.150000006f);
                        func_0038CF68(&c0.v, &c0.v, func_003824E0(0.0400000028f, 0.120000005f));
                        func_L01_00466F50(&self->pos, &c0.v, 0, -1.0f, 0.0f);
                    }
                }
            } else {
                *(vu0_q *)&self->pos = *(vu0_q *)&D_L01_001EAA00.pos;
                self->state = 2;
                if (st->mode != 0) {
                    func_L01_00446780(self, &self->pos, 2.0f, (D_L01_002C5600 + D_001425C0[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                    func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                        1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                } else {
                    func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (D_L01_002C5600 + D_001425C0[0x8B])->damage, 3.0f,
                        1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
                self->flags |= 0x41;
                *(vu0_q *)&st->normal = *(vu0_q *)&D_L01_001EAA00.normal;
                for (i = 0; i < 6; i++) {
                    func_0038CF68(&c0.v, &D_L01_001EAA00.normal, func_003824E0(0.200000018f, 0.400000036f));
                    c0.v.x += func_003824E0(-0.150000006f, 0.150000006f);
                    c0.v.y += func_003824E0(-0.150000006f, 0.150000006f);
                    c0.v.z += func_003824E0(-0.150000006f, 0.150000006f);
                    func_0038CF68(&c0.v, &c0.v, func_003824E0(0.0400000028f, 0.120000005f));
                    func_L01_00466F50(&self->pos, &c0.v, 0, -1.0f, 0.0f);
                }
            }
            st->timer = 12;
            func_L01_00396B78(self, 12, &self->pos, &D_L01_001EAA00.normal, 0.100000009f);
        }
        break;
    case 2: {
        f32 f1, f2, f3, f4;
        c0.i[0] = 0x44;
        c0.i[1] = 0x48;
        func_0038CF68(&d0, st, 3.0f);
        pos2 = &self->pos;
        vec_add_ab(&d0, &d0, pos2);
        func_0038CE90((f32 *)&info, (f32 *)pos2, (f32 *)&d0);
        func_0038CF68(&info, &info, 2.0f);
        func_0038D890(&info, &info, st, func_00382538());
        f1 = func_003824E0(0.0100000007f, 0.0600000024f);
        func_L01_004729D8(pos2, st, &info, c0.i[func_0013D3E0() % 2], func_00382498(0x19, 0x2A), 0, 0, 0, f1, 0, 0);
        f2 = func_003824E0(0.75f, 1.20000005f);
        func_L01_00397278(pos2, 0x103080, f2, func_00382498(0x3F, 0x5F), func_00382538(), 11, 2, st);
        f3 = func_003824E0(0.75f, 1.20000005f) * 0.75f;
        func_L01_00397278(pos2, 0x103080, f3, func_00382498(0x4F, 0x6F), func_00382538(), 11, 2, st);
        f4 = func_003824E0(0.75f, 1.20000005f) * 0.5f;
        func_L01_00397278(pos2, 0x103080, f4, func_00382498(0x5F, 0x7F), func_00382538(), 11, 2, st);
        if (func_0038CAD0(&st->timer) != 0) {
            goto destroy;
        }
        if (st->stuck == 0) {
            for (i = 2; i > 0; i--) {
                func_0038CDF8(&st->trail[i], &st->trail[i], &st->trail[i - 1], 0.200000003f);
            }
        } else {
            for (i = 2; i > 0; i--) {
                func_0038CDF8(&st->trail[i], &st->trail[i], &st->trail[i - 1], 0.5f);
            }
        }
        *(vu0_q *)&st->trail[0] = *(vu0_q *)&self->pos;
        self->f2C += 0.000500000024f;
        }
        break;
    case 5:
        goto destroy;
    }

    if (self->state == 1) {
        for (k = 0; k < 4; k++) {
            n = func_00382468(5);
            p = func_L01_004669B0(&self->pos, func_00382468(2) == 0 ? n : -n, &D_L01_001D66B0, 0x7F204080, 0.200000003f, 1.0f, 0.899999976f, 210000.0f, 1);
            q = p + 0x20;
            if (p != 0) {
                *(s16 *)(p + 0xA) = 4;
                p[9] = 0x44;
                *(s32 *)(q + 4) = 2;
                q[0xA] = 0x30;
                q[0xB] = p[0xA];
            }
        }
        for (k = 0; k < 3; k++) {
            n = func_00382468(3);
            p = func_L01_004669B0(&self->pos, func_00382468(2) == 0 ? n : -n, &D_L01_001D66B0, 0x7F4080FF, 0.0500000007f, 1.0f, 0.899999976f, 157500.0f, 1);
            q = p + 0x20;
            if (p != 0) {
                *(s16 *)(p + 0xA) = 2;
                p[9] = 0x44;
                *(s32 *)(q + 4) = 2;
                q[0xA] = 0x40;
                q[0xB] = p[0xA];
            }
        }
        for (k = 0; k < 2; k++) {
            n = func_00382468(3);
            p = func_L01_004669B0(&self->pos, func_00382468(2) == 0 ? n : -n, &D_L01_001D66B0, 0x7FFFFFFF, 0.0500000007f, 1.0f, 0.899999976f, 105000.0f, 1);
            q = p + 0x20;
            if (p != 0) {
                *(s16 *)(p + 0xA) = 2;
                p[9] = 0x44;
                *(s32 *)(q + 4) = 2;
                q[0xA] = 0x60;
                q[0xB] = p[0xA];
            }
        }
    }
    if (func_L01_00457458(st->f64, st->f60) == 0) {
destroy:
        func_L01_004C8668(st->effect);
        func_003C2880((u8 *)self);
    } else {
        func_L01_00404A10(func_L01_00396E08, self);
    }
}
/* localdecomp:end func_L01_003954E0 */

/* localdecomp:start func_L01_003968E8 */
void func_L01_003968E8(u8 *a) {
    a[0x20] = 5;
}
/* localdecomp:end func_L01_003968E8 */

/* localdecomp:start func_L01_003968F8 */
typedef int u128_t_396 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3968F8;
typedef struct {
    u8 pad0[0x10];
    u128_t_396 pos;                /* 0x10 */
    s8 state;                      /* 0x20 */
    u8 pad21[2];
    u8 opacity;                    /* 0x23 */
    u8 pad24[8];
    f32 scale;                     /* 0x2C */
    u8 x30;
    u8 pad31;
    s16 draw_dist;                 /* 0x32 */
    u16 flags;                     /* 0x34 */
    u8 pad36[0x68 - 0x36];
    u8 *pvar;                      /* 0x68 */
    u8 pad6c[0x78 - 0x6c];
    u32 colour;                    /* 0x78 */
} M_3968F8;
typedef struct { u8 pad0[0xBD8]; void *lock_target; } H_3968F8;
extern s32 D_L01_001DE0B0;
__asm__(".extern D_L01_001DE0B0, 4");
extern f32 D_L01_001DE0B4;
__asm__(".extern D_L01_001DE0B4, 4");
extern f32 D_L01_001DE0B8;
__asm__(".extern D_L01_001DE0B8, 4");
extern s32 D_L01_001E2030;
__asm__(".extern D_L01_001E2030, 4");
extern s32 D_L01_001E2034;
__asm__(".extern D_L01_001E2034, 4");
extern s32 D_L01_001E2038;
__asm__(".extern D_L01_001E2038, 4");
extern H_3968F8 D_001A4BE0_003968F8;
extern void *func_003C24B0(s32 class_id, s32 flags);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32 a, f32 b);
extern f32 func_0038CEA8(V4_3968F8 *v);
extern void func_L01_00457588(void *target, void *from, f32 s, V4_3968F8 *v);
extern void func_0038CF68(void *dst, void *src, f32 s);
extern s32 func_L01_00395498(s32 n);
extern s32 func_L01_004C85C8(void *moby, void *a1, f32 a2, f32 a3, f32 a4);

/* from rac2-decomp's func_L00_003DBF50 */
/* agent_comet_spawn: the agents' comet (class 0x1893), scale 0.025 */
M_3968F8 *func_L01_003968F8(M_3968F8 *owner, s32 a1, u128_t_396 *pos, V4_3968F8 *dir, s32 a4, s32 a5) {
    M_3968F8 *m;
    u8 *pv;
    V4_3968F8 v;
    f32 len;
    s32 s, a, b;

    m = (M_3968F8 *)func_003C24B0(0x1893, 0x80);
    if (m != 0) {
        m->state = 0;
        pv = m->pvar;
        m->x30 = 0xFF;
        m->draw_dist = 0xFF;
        *(f32 *)(pv + 0x54) = func_00382538();
        *(f32 *)(pv + 0x58) = func_003824E0(0.446804314852f, 0.753982305527f);
        *(s32 *)(pv + 0x64) = *(s16 *)((u8 *)owner + 0xAA);
        *(s32 *)(pv + 0x6C) = 0;
        *(s32 *)(pv + 0x74) = a5;
        *(u128_t_396 *)((u8 *)m + 0x10) = *pos;
        m->opacity = 0x50;
        m->flags |= 0x100;
        m->scale = 0.0250000003725f;
        m->colour = 0x7F4080FF;
        *(s32 *)(pv + 0x70) = a4;
        *(s32 *)(pv + 0x60) = a1;
        {
            u8 *ps = owner->pvar;

            if (D_L01_001DE0B0 == 0) {
                s = *(s32 *)(ps + 8);
                D_L01_001E2030 = s;
                a = func_L01_00395498(s + 0x100);
                D_L01_001E2034 = a;
                b = func_L01_00395498(a + 0x4B00);
                D_L01_001E2038 = b;
                func_L01_00395498(b + 0xA0);
                D_L01_001DE0B0 = 1;
            }
        }
        if (D_001A4BE0_003968F8.lock_target != 0) {
            len = func_0038CEA8(dir);
            if (len == 0.0f) len = 1.0f;
            func_L01_00457588(D_001A4BE0_003968F8.lock_target, pos, len, dir);
            *(u128_t_396 *)pv = *(u128_t_396 *)dir;
        } else {
            *(u128_t_396 *)pv = *(u128_t_396 *)dir;
        }
        v = *dir;
        v.x += func_003824E0(-0.150000005960f, 0.150000005960f);
        v.y += func_003824E0(-0.150000005960f, 0.150000005960f);
        func_0038CF68(&v, &v, func_003824E0(D_L01_001DE0B8 * 0.0200000014156f, D_L01_001DE0B4 * 0.0200000014156f) * 0.5f);
        *(s32 *)(pv + 0x5C) = 0x60;
        *(s32 *)(pv + 0x50) = 0x237;
        *(s32 *)(pv + 0x68) = ((s32 (*)(void *, f32, f32, f32, s32))func_L01_004C85C8)(m, 1.0f, 1.0f, 1.0f, 0);
    }
    return m;
}
/* localdecomp:end func_L01_003968F8 */

LINKER_REMNANT("asm/levels", func_L01_00396B68);
