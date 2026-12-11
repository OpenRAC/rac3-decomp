#include "common.h"
#include "vu0.h"

typedef int s128_00341C10 __attribute__((mode(TI)));
typedef union {
    s128_00341C10 q;
    f32 f[4];
} V_00341C10;
typedef struct {
    u8 a;
    u8 b;
    u8 pad[238];
} S_00341C10;
typedef struct {
    u8 pad0[16];
    u8 pos[20];
    s32 active;
    s32 visible;
    s32 target;
} Vars3462F0;
typedef struct {
    char pad0[0x20];
    unsigned char b32;
} Obj;
extern void func_003C2880(Obj *);
typedef struct { u8 pad[0x1A]; s16 x1A; } V_347888;
typedef struct { u8 pad[0x68]; V_347888 *x68; } O_347888;

typedef struct {
    u8 pad0[0x170];
    f32 f170;
    u8 pad1[0x109C];
    s32 f1210;
    u8 pad2[0x13B0];
    s32 f25C4;
    u8 pad3[0x25];
    u8 b25ED;
    u8 pad4[0x2CE];
    s32 f28BC;
} G_00346998;

/* localdecomp:start func_L01_00340670 */
extern vu0_v4 D_L01_001E29C0;
extern s32 D_L01_001DD160;
__asm__(".extern D_L01_001DD160, 4");
extern s32 D_L01_001DD164;
__asm__(".extern D_L01_001DD164, 4");
extern s32 D_L01_001DD130;
__asm__(".extern D_L01_001DD130, 4");
extern s32 D_L01_001DD134;
__asm__(".extern D_L01_001DD134, 4");
typedef struct {
    vu0_v4 m[4];
    s32 col[4];
    f32 uv[8];
    long x70, x78, x80, x88;
} __attribute__((aligned(16))) Q_00340670;

extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, void *, s32);
extern long func_00389598(s32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_003A9440(s32, unsigned long);

void func_L01_00340670(void *pv, s32 a1, s32 a2, s32 n, f32 w0, f32 w1, f32 k) {
    Q_00340670 q1;
    Q_00340670 q2;
    vu0_v4 perp;
    vu0_v4 r;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 t;
    vu0_v4 u;
    vu0_v4 c;
    vu0_v4 s;
    vu0_v4 *p = pv;
    s32 col0;
    s32 col1;
    f32 len;
    f32 m0;
    f32 m1;
    f32 l0;
    f32 l1;
    s32 i;

    q1.x78 = func_00389598(D_L01_001DD160);
    col0 = D_L01_001DD130 | (a1 << 24);
    q1.x88 = 0x8000000048L;
    q1.x80 = 0xFF9000000260L;
    q1.x70 = 0;
    q1.col[0] = q1.col[1] = q1.col[2] = q1.col[3] = col0;
    q2.x78 = func_00389598(D_L01_001DD164);
    q2.x88 = q1.x88;
    q2.x80 = q1.x80;
    q2.x70 = q1.x70;
    col1 = D_L01_001DD134 | (a2 << 24);
    q2.col[0] = q2.col[1] = q2.col[2] = q2.col[3] = col1;
    q2.uv[0] = 0.0f;
    q2.uv[1] = 0.0f;
    q2.uv[2] = 0.0f;
    q2.uv[3] = 1.0f;
    q2.uv[4] = 1.0f;
    q2.uv[5] = 0.0f;
    q2.uv[6] = 1.0f;
    q2.uv[7] = 1.0f;
    q1.uv[0] = 0.0f;
    q1.uv[1] = 0.0f;
    q1.uv[2] = 0.0f;
    q1.uv[3] = 1.0f;
    q1.uv[4] = 1.0f;
    q1.uv[5] = 0.0f;
    q1.uv[6] = 1.0f;
    q1.uv[7] = 1.0f;

    vec_sub_ab(&a, &p[0], &D_L01_001E29C0);
    vec_sub_ab(&b, &p[1], &p[0]);
    func_0038CE90(&perp, &b, &a);
    m0 = func_0038CEA8(&perp);
    if (m0 != 0.0f) {
        m0 = 1.0f / m0;
    }
    func_0038CE20(&perp, &perp, w0 * m0);
    vec_add_ba(&q1.m[0], &p[0], &perp);
    vec_sub_ab(&q1.m[1], &p[0], &perp);

    for (i = 1; i < n - 1; i++) {
        vec_sub_ab(&a, &p[i], &D_L01_001E29C0);
        vec_sub_ab(&b, &p[i + 1], &p[i]);
        func_0038CE90(&perp, &b, &a);
        m1 = func_0038CEA8(&perp);
        if (m1 != 0.0f) {
            m1 = 1.0f / m1;
        }
        func_0038CE20(&perp, &perp, w0 * m1);
        vec_add_ba(&q1.m[2], &p[i], &perp);
        vec_sub_ab(&q1.m[3], &p[i], &perp);
        if (i == 1) {
            q1.col[0] = q1.col[1] = D_L01_001DD130;
        } else if (i == n - 2) {
            q1.col[2] = q1.col[3] = D_L01_001DD130;
        } else if (i == 2) {
            q1.col[0] = q1.col[1] = col0;
        }
        func_003D2DA0(&q1, 0, 0);
        q1.m[0] = q1.m[2];
        q1.m[1] = q1.m[3];
    }

    for (i = 0; i < n - 1; i++) {
        vec_sub_ab(&t, &p[i], &D_L01_001E29C0);
        vec_sub_ab(&u, &p[i + 1], &D_L01_001E29C0);
        l0 = func_0038CEA8(&t);
        l1 = func_0038CEA8(&u);
        if (l1 < l0) {
            if (l1 == 0.0f) {
                u = t;
            } else {
                func_0038CE20(&u, &u, l0 / l1);
            }
        } else {
            if (l0 == 0.0f) {
                t = u;
            } else {
                func_0038CE20(&t, &t, l1 / l0);
            }
        }
        vec_add_ba(&v, &D_L01_001E29C0, &t);
        vec_add_ab(&w, &D_L01_001E29C0, &u);
        vec_sub_ba(&b, &w, &v);
        func_0038CE20(&s, &b, k);
        vec_sub_ab(&v, &v, &s);
        vec_add_ab(&w, &w, &s);
        vec_sub_ab(&c, &D_L01_001E29C0, &v);
        func_0038CE90(&perp, &c, &b);
        len = func_0038CEA8(&perp);
        if (len != 0.0f) {
            len = 1.0f / len;
        }
        func_0038CE20(&r, &perp, w1 * len);
        vec_add_ba(&q2.m[0], &v, &r);
        vec_sub_ab(&q2.m[1], &v, &r);
        vec_add_ba(&q2.m[2], &w, &r);
        vec_sub_ab(&q2.m[3], &w, &r);
        if (i == 0) {
            q2.col[0] = q2.col[1] = D_L01_001DD134;
        } else if (i == n - 2) {
            q2.col[2] = q2.col[3] = D_L01_001DD134;
        } else if (i == 1) {
            q2.col[0] = q2.col[1] = col1;
        }
        func_003D2DA0(&q2, 0, 0);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00340670 */

/* localdecomp:start func_L01_00340C48 */
extern u8 D_L01_001DD180[8];
__asm__(".extern D_L01_001DD180, 8");
u8 *func_L01_00340C48(void *a0, s32 a1, s32 *a2) {
    if (a1 == 0) {
        *a2 = 4;
        return D_L01_001DD180;
    }
    return 0;
}
/* localdecomp:end func_L01_00340C48 */

/* localdecomp:start func_L01_00340C68 */
extern f32 D_L01_001DD178;
extern f32 D_L01_001DD17C;
extern void func_L01_004450F0(char *, s32, s32);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_00340FB0(char *);
extern void func_L01_00340DC0(char *);
extern void func_L01_003411A8(char *);
extern void func_L01_00404808(void (*)(void), char *);
extern void func_L01_0044E820(char *, s32);

void func_L01_00340C68(char *obj)
{
    char *sub = *(char **)(obj + 0x68);
    char **list;
    int count;
    float one;
    switch (*(unsigned char *)(obj + 0x20)) {
    case 0:
        func_L01_004450F0(obj, 1, -1);
        break;
    case 1:
        one = 1.0f;
        if (*(float *)(sub + 8) < one) {
            func_003C4138((float *)(sub + 8), one, D_L01_001DD178 * 0.020000001f);
        } else {
            list = (char **)(sub + 0x10);
            if (!(*(float *)(sub + 12) < one))
                goto cleanup;
            if (*(int *)(sub + 4) == 0) {
                *(int *)(sub + 4) = 1;
                func_L01_00340FB0(obj);
            }
            func_L01_00340DC0(obj);
            func_003C4138((float *)(sub + 12), one, D_L01_001DD17C * 0.020000001f);
        }
        goto update;
    cleanup:
        count = 3;
        sub += 0x30;
        do {
            if (*list) {
                *(unsigned short *)(*list + 0x34) = *(unsigned short *)(sub - 0x10);
                func_L01_0044E820(*list, *(int *)sub);
            }
            sub += 4;
            count--;
            list++;
        } while (count >= 0);
        func_003C2880((Obj *)obj);
        break;
    update:
        func_L01_00404808(func_L01_003411A8, obj);
        break;
    }
}
/* localdecomp:end func_L01_00340C68 */

/* localdecomp:start func_L01_00340DC0 */
typedef struct {
    u8 pad0[0xC];
    f32 scale;
    u8 *moby[4];
    u8 pad20[0x10];
    s32 color[4];
    u8 offset[3][4];
    u8 angle[3][4];
} Vars_00340DC0;
/* Updates the effect's mobys: moby[0] is scaled by vars->scale and coloured, mobys 1..3 are
   placed at their packed offsets and angles in moby[0]'s frame and coloured the same way. */
void func_L01_00340DC0(char *self) {
    extern void func_0038D308(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_0038DBD8(u32, s32, f32);
    extern void func_L01_0044E820(char *, s32);
    extern void func_003C7DD8(void *);
    extern void func_L01_0044E130(void *, void *);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038D5F0(void *, void *, void *);
    vu0_v4 offset;
    vu0_v4 angles;
    Vars_00340DC0 *vars = *(Vars_00340DC0 **)(self + 0x68);
    s32 i;
    if (*(void **)(vars->moby[0] + 0x24)) {
        *(u16 *)(vars->moby[0] + 0x34) &= 0xFFFE;
        vars->moby[0][0x31] = 1;
        *(s32 *)(vars->moby[0] + 0x98) = *(s32 *)(*(u8 **)(vars->moby[0] + 0x24) + 0x10);
    }
    func_0038D308(vars->moby[0] + 0xC0, vars->moby[0] + 0xF0);
    func_0038CE20(vars->moby[0] + 0xC0, vars->moby[0] + 0xC0, vars->scale);
    func_0038CE20(vars->moby[0] + 0xD0, vars->moby[0] + 0xD0, vars->scale);
    func_L01_0044E820(vars->moby[0], func_0038DBD8(0x80FF8000, vars->color[0], vars->scale));
    func_003C7DD8(vars->moby[0]);
    for (i = 1; i < 4; i++) {
        if (vars->moby[i]) {
            if (*(void **)(vars->moby[i] + 0x24)) {
                *(u16 *)(vars->moby[i] + 0x34) &= 0xFFFE;
                vars->moby[i][0x31] = 1;
                *(s32 *)(vars->moby[i] + 0x98) = *(s32 *)(*(u8 **)(vars->moby[i] + 0x24) + 0x10);
            }
            func_L01_0044E130(&offset, vars->offset[i - 1]);
            func_0038D000(&offset, &offset, vars->moby[0] + 0xC0);
            vec_add_ba(vars->moby[i] + 0x10, vars->moby[0] + 0x10, &offset);
            func_L01_0044E130(&angles, vars->angle[i - 1]);
            func_0038D308(vars->moby[i] + 0xC0, &angles);
            func_0038D5F0(vars->moby[i] + 0xC0, vars->moby[0] + 0xC0, vars->moby[i] + 0xC0);
            func_L01_0044E820(vars->moby[i], func_0038DBD8(0x80FF8000, vars->color[i], vars->scale));
            func_003C7DD8(vars->moby[i]);
        }
    }
}
/* localdecomp:end func_L01_00340DC0 */

/* localdecomp:start func_L01_00340FB0 */
#include "vu0.h"
typedef struct { f32 lo, hi; } PairF_00340FB0;
typedef struct { s32 lo, hi; } PairI_00340FB0;
__asm__(".extern D_L01_001DD188, 8");
__asm__(".extern D_L01_001DD190, 8");
__asm__(".extern D_L01_001DD198, 8");
__asm__(".extern D_L01_001DD1A0, 8");
extern PairF_00340FB0 D_L01_001DD188;
extern PairI_00340FB0 D_L01_001DD190;
extern PairI_00340FB0 D_L01_001DD198;
extern PairF_00340FB0 D_L01_001DD1A0;
extern PairF_00340FB0 D_L01_001DD1A8[];
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_00382468(s32);
extern void func_L01_0046C470(void *, void *, s32, s32, u8, s32, s32, s32, f32);
extern void func_0038CE20(void *, void *, f32);
void func_L01_00340FB0(char *obj) {
    vu0_v4 pos;
    s32 i;
    s32 lifetime, color;
    f32 angle = 0.0f;
    f32 r;
    pos = *(vu0_v4 *)(obj + 0x10);
    pos.z += 0.5f;
    {
    PairF_00340FB0 radius = { D_L01_001DD188.lo * 0.020000001f, D_L01_001DD188.hi * 0.020000001f };
    PairF_00340FB0 angleRange = D_L01_001DD1A8[0];
    vu0_v4 vel;
    i = 31;
    do {
        i--;
        lifetime = (func_00382498(D_L01_001DD190.lo, D_L01_001DD190.hi) * 5 + 2) / 6;
        color = func_0038DBD8(D_L01_001DD198.lo, D_L01_001DD198.hi, func_003824E0(0.0f, 1.0f));
        r = func_003824E0(radius.lo, radius.hi);
        vel.x = func_0038D098(angle) * r;
        vel.y = func_0038D0B0(angle) * r;
        vel.z = 0.0f;
        angle = func_0038DAB8(angle, func_003824E0(angleRange.lo, angleRange.hi));
        func_L01_0046C470(&pos, &vel, color, lifetime, func_00382468(255), 0, 64, 0, D_L01_001DD1A0.lo);
        func_0038CE20(&vel, &vel, 0.8f);
        func_L01_0046C470(&pos, &vel, color, lifetime, func_00382468(255), 0, 64, 0, D_L01_001DD1A0.hi);
    } while (i >= 0);
    }
}
/* localdecomp:end func_L01_00340FB0 */

/* localdecomp:start func_L01_003411A8 */
#include "vu0.h"
typedef struct {
    vu0_q vertex[4];
    s32 color[4];
    f32 uv[4][2];
    long mode, texture, alpha, bits;
} Packet_003411A8;
extern f32 D_L01_001E29D8[];
extern f32 D_L01_001DD22C, D_L01_001DD230;
extern s32 D_L01_001DD220[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DD22C, 4");
__asm__(".extern D_L01_001DD230, 4");
__asm__(".extern D_L01_001DD220, 4");
__asm__(".extern D_L01_001DD1B4, 4");
__asm__(".extern D_L01_001DD1B8_003411A8, 4");
__asm__(".extern D_L01_001DD1C0, 4");
__asm__(".extern D_L01_001DD1E0, 4");
extern f32 D_L01_001DD1C0[] __attribute__((section(".sdata")));
extern f32 D_L01_001DD1C4[2];
extern vu0_q D_L01_001DD1E0[] __attribute__((section(".sdata")));
extern s32 D_L01_001DD1B0, D_L01_001DD1B4, D_L01_001DD1B8_003411A8;
/* DrawEffectQuad: the shield charger's glow quad, scaled by its charge (vars+8) and pulse (vars+12),
   drawn twice. The colour pair is D_L01_001DD220[0..1] while charging and [1..2] when full: the
   [1] and [2] accesses are symbol+offset loads, which gcc never puts in a delay slot.
   Defined under an alias because block 00340C68 declares it as a void(void) callback. */
void func_L01_003411A8_003411A8(u8 *obj) __asm__("func_L01_003411A8");
void func_L01_003411A8_003411A8(u8 *obj)
{
    extern void func_0038D328(f32 *, f32 *);
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern long func_00389598(s32);
    extern void func_003D2DA0(void *, void *, s32);
    Packet_003411A8 packet;
    f32 matrix[4][4];
    vu0_v4 angles, zero;
    u8 *vars;
    f32 width, height, extra;
    s32 color, i;
    *(vu0_q *)&zero = 0;
    vars = *(u8 **)(obj+0x68);
    zero.z = D_L01_001E29D8[0];
    *(vu0_q *)&angles = *(vu0_q *)&zero;
    func_0038D328(matrix[0], (f32 *)&angles);
    width = *(f32 *)(vars+8);
    height = (1.0f-width)*D_L01_001DD22C+1.0f;
    extra = D_L01_001DD230 * *(f32 *)(vars+12);
    width += extra;
    height += extra;
    func_0038CE20(matrix[0],matrix[0],width);
    func_0038CE20(matrix[1],matrix[1],width);
    func_0038CE20(matrix[2],matrix[2],height);
    *(vu0_q *)matrix[3] = *(vu0_q *)(obj+0x10);
    matrix[3][2] -= D_L01_001DD230 * *(f32 *)(vars+12) * 0.5f;
    matrix[3][3] = 1.0f;
    {
        f32 w = *(f32 *)(vars+8);
        if (w < 1.0f)
            color = func_0038DBD8(D_L01_001DD220[0],D_L01_001DD220[1],w);
        else color = func_0038DBD8(D_L01_001DD220[1],D_L01_001DD220[2],*(f32 *)(vars+12));
    }
    for (i=0;i<4;i++) {
        packet.color[i] = color;
        packet.uv[i][0] = D_L01_001DD1C0[i*2];
        packet.uv[i][1] = D_L01_001DD1C4[i*2];
        packet.vertex[i] = D_L01_001DD1E0[i];
    }
    packet.texture = func_00389598(D_L01_001DD1B0);
    packet.bits = ((long)D_L01_001DD1B4 << 2) | ((long)D_L01_001DD1B8_003411A8 << 6) | 0x8000000000L;
    packet.alpha = 0xFF9000000260L;
    packet.mode = 5;
    func_003D2DA0(&packet,matrix,1);
    func_003D2DA0(&packet,matrix,1);
}
/* localdecomp:end func_L01_003411A8 */

/* localdecomp:start func_L01_003413D0 */
#include "vu0.h"
typedef struct { u8 pad[0x10]; u8 *objects[4]; s32 flags[4]; s32 states[4]; } Vars_003413D0;
s32 func_L01_003413D0(u8 *self, vu0_q *pos, vu0_q *rot, u8 **list, s32 count) {
    extern u8 *func_003C24B0(s32, s32);
    extern s32 func_L01_0044E7D8(void *);
    extern void func_0038D5B0(void *, void *);
    extern void func_0038D000(void *, void *, void *);
    extern void func_003C4E80(void *, void *);
    extern void func_0038D5F0(void *, void *, void *);
    extern void func_003C48A8(void *, void *);
    extern void func_0038D308(void *, void *);
    vu0_q matrix[4];
    vu0_q delta[1];
    vu0_q transform[3];
    vu0_q angles;
    u8 *object = func_003C24B0(0x9BB, 0x80);
    Vars_003413D0 *vars;
    s32 i;
    if (object) {
    *(u8 **)(object + 0xB8) = self;
    object[0x30] = 0xFF;
    vars = *(Vars_003413D0 **)(object + 0x68);
    *(vu0_q *)(object + 0x10) = *pos;
    vars->objects[0] = self;
    vars->flags[0] = *(u16 *)(self + 0x34);
    vars->states[0] = func_L01_0044E7D8(self);
    func_0038D5B0(matrix, self + 0xC0);
    for (i = 0; i < count && i < 3; i++) {
        if (list[i]) {
            vars->objects[i + 1] = list[i];
            vars->flags[i + 1] = *(u16 *)(list[i] + 0x34);
            vars->states[i + 1] = func_L01_0044E7D8(list[i]);
            vec_sub_ba(&delta, list[i] + 0x10, self + 0x10);
            func_0038D000(&delta, &delta, matrix);
            func_003C4E80(&delta, (u8 *)vars + 0x40 + (i << 2));
            func_0038D5F0(transform, matrix, list[i] + 0xC0);
            func_003C48A8(transform, &angles);
            func_003C4E80(&angles, (u8 *)vars + 0x4C + (i << 2));
            *(u16 *)(list[i] + 0x34) |= 0x102;
            *(u16 *)(list[i] + 0x34) |= 1;
            list[i][0x31] = 0;
            *(s32 *)(list[i] + 0x98) = 0;
        }
    }
    *(vu0_q *)(self + 0x10) = *pos;
    *(vu0_q *)(self + 0xF0) = *rot;
    func_0038D308(self + 0xC0, self + 0xF0);
    *(s32 *)(self + 0x98) = 0;
    self[0x31] = 0;
    *(u16 *)(self + 0x34) |= 0x103;
    return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003413D0 */

/* localdecomp:start func_L01_003415F8 */
__asm__(".extern D_L01_001DD298, 4");
extern s32 D_L01_001DD298;
__asm__(".extern D_L01_001DD260, 4");
extern f32 D_L01_001DD260;
__asm__(".extern D_L01_001E19D4, 4");
extern f32 D_L01_001E19D4;
extern u8 D_L01_001FE62C[];
extern s32 D_L01_001FD180[];
extern vu0_q D_001A4C60;
extern s32 D_L01_001E1940[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1950[] __attribute__((section(".sdata")));
extern s16 D_L01_001E1990[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_00278F80[][20];
extern vu0_v4 D_L01_001E1900[] __attribute__((section(".sdata")));
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xF];
    u8 alpha;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
} Moby_003415F8;
u8 *func_L01_003415F8(s32 kind) {
    extern s32 func_L01_005118D0(s32, s32);
    extern void func_003A4FF8(void *, s32, s32, void *, s32);
    extern u8 *func_003C24B0(s32, s32);
    extern void func_0038D308(void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_L01_004C93E0(s32);
    extern f32 func_L01_004C93D8_003415F8(void);
    extern void func_003A52A0(s32, s32, void *);
    u8 *obj, *p;
    s32 i;
    s32 j, k, n, t;
    void *y, *z;
    vu0_v4 *vectors, *sum;
    s16 *small;
    s32 *counts;
    s32 class_id;
    if (D_L01_001DD298) {
        func_003A4FF8(*(u8 **)((u8 *)D_L01_001FD180[D_L01_001FE62C[0]] + 0x28) + 0x80, 0, 0, &D_001A4C60, 0x400);
        return 0;
    } else if (!func_L01_005118D0(0x16, 1)) {
        func_003A4FF8(*(u8 **)((u8 *)D_L01_001FD180[D_L01_001FE62C[0]] + 0x28), 0, 0, &D_001A4C60, 0x400);
        return 0;
    }
    class_id = (kind >= 4) ? 0x1192 : 0xA5C;
    obj = func_003C24B0(class_id, 0x80);
    if (obj) {
        vu0_v4 *dst = &D_L01_001E1900[1];

        p = ((Moby_003415F8 *)obj)->vars;
        D_L01_001DD298 = (s32)obj;
        ((Moby_003415F8 *)obj)->flags |= 0x41;
        ((Moby_003415F8 *)obj)->alpha = 0xFF;
        ((Moby_003415F8 *)obj)->state = 1;
        func_0038D308(obj + 0xC0, obj + 0xF0);
        z = obj + 0xE0;
        y = obj + 0xD0;
        for (i = 3; i >= 0; i--) D_L01_001E1940[i] = 0;
        vectors = &D_L01_00278F80[0][0];
        sum = vectors + 60;
        small = (s16 *)(p + 0x18);
        func_0038CF68(vectors, obj + 0xC0, D_L01_001DD260);
        counts = (s32 *)(p + 0x20);
        *(vu0_q *)&D_L01_001E1900[0] = *(vu0_q *)(obj + 0xE0);
        func_0038CF68(vectors + 20, y, D_L01_001DD260);
        *(vu0_q *)dst = *(vu0_q *)(obj + 0xC0);
        func_0038CF68(vectors + 40, z, D_L01_001DD260);
        *(vu0_q *)&D_L01_001E1900[2] = *(vu0_q *)(obj + 0xD0);
        vec_add_ba(sum, obj + 0xC0, obj + 0xE0);
        func_0038CF68(sum, sum, D_L01_001DD260);
        func_0038CE90(&D_L01_001E1900[3], sum, y);
        for (j=7; j>=0; j--) D_L01_001E1950[j] = 0;
        for (k=4; k>=0; k--) D_L01_001E1990[k] = 0;
        D_L01_001E19D4 = 1.0f;
        func_L01_004C93E0(kind);
        *(f32 *)p = func_L01_004C93D8_003415F8();
        *(vu0_q *)(obj + 0x10) = D_001A4C60;
        *(s32 *)(p + 0xC) = -1;
        *(s32 *)(p + 0x10) = 0;
        *(s32 *)(p + 0x14) = 0x19;
        for (n=3; n>=0; n--) small[n] = 0;
        for (t=3; t>=0; t--) counts[t] = 0;
        func_003A52A0(1, 0, obj);
    }
    return obj;
}
/* localdecomp:end func_L01_003415F8 */

/* localdecomp:start func_L01_00341910 */
typedef struct {
    f32 last;
    s16 age;
    s16 pad6;
    s32 color;
    s32 slot;
    f32 f10;
    s32 flag14;
    s16 timers[4];
    u8 *targets[4];
} Vars_00341910;
typedef struct { s16 h0; u8 b2, b3; u8 *p4; u8 pad8[8]; f32 off[3]; } Q_00341910;
typedef struct { u8 b0, b1, b2, b3; u32 c4; u8 b8, b9; s16 hA; f32 fC; f32 pos[4]; Q_00341910 q; } Part_00341910;
typedef struct { u8 a, b; u8 pad2[0x6A]; f32 damage; } Rec_00341910;
typedef struct { vu0_v4 dir; u8 *source; s32 flags; u8 kind; u8 sub; u16 id; f32 damage; s32 one; } Hit_00341910;
__asm__(".extern D_L01_001DD240, 4");
__asm__(".extern D_L01_001DD248, 4");
__asm__(".extern D_L01_001DD258, 4");
__asm__(".extern D_L01_001DD25C, 4");
__asm__(".extern D_L01_001DD260, 4");
__asm__(".extern D_L01_001DD278, 4");
__asm__(".extern D_L01_001DD27C, 4");
__asm__(".extern D_L01_001DD280, 4");
__asm__(".extern D_L01_001DD284, 4");
__asm__(".extern D_L01_001DD288, 4");
__asm__(".extern D_L01_001DD28C, 4");
__asm__(".extern D_L01_001DD294, 4");
__asm__(".extern D_L01_001DD298, 4");
extern s32 D_L01_001D6694;
extern s32 D_L01_001DD240;
extern f32 D_L01_001DD248;
extern f32 D_L01_001DD258;
extern s32 D_L01_001DD25C;
extern f32 D_L01_001DD260;
extern s32 D_L01_001DD278;
extern s32 D_L01_001DD27C;
extern f32 D_L01_001DD280;
extern u32 D_L01_001DD284;
extern s32 D_L01_001DD288;
extern f32 D_L01_001DD28C;
extern s32 D_L01_001DD294;
extern s32 D_L01_001DD298;
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern S_00341C10 D_L01_002C5600[];
extern u8 D_001A30B0[];
extern u8 D_00142DE0[];
/* .sdata: rac2's MACRO_ADDR (retail's unsplit la), as this file's D_L01_001E1950. */
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
extern u8 *D_L01_001EEA80[];
extern s32 D_L01_001E1950[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1970[] __attribute__((section(".sdata")));
extern s16 D_L01_001E1990[] __attribute__((section(".sdata")));
extern s16 D_L01_001E19A0[] __attribute__((section(".sdata")));
extern s16 D_L01_001E19B0[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_00279480[][10];
/* the head copy as an inline helper, as the matched L39 sibling's vcopy_005635D0. */
static __inline__ void vcopy_00341910(vu0_v4 *d, vu0_v4 *v)
{
    *d = *v;
}
void func_L01_003424B0(u8 *self);
static __inline__ void stop_00341910(u8 *self, Vars_00341910 *v) {
    extern void func_003A4F28(s32);
    if (v->slot != -1) {
        u8 *rec = D_001A30B0 + (v->slot << 7);
        if (*(u8 **)(rec + 0xDC) == self && rec[0xD0] != 0)
            func_003A4F28(v->slot);
    }
    v->slot = -1;
}
void func_L01_00341910(u8 *self) {
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_004C93B0(void);
    extern void func_L01_004C94B0(void);
    extern s32 func_L01_004AA710(u8 *, s32);
    extern f32 func_L01_004C93D8(void);
    extern s32 func_L01_00343850(f32 t);
    extern s32 func_0038CB00(void *);
    extern s32 func_0038CAD0(void *);
    extern void func_003C2F58(s32 a, s32 b, void *c);
    extern f32 func_00382538(void);
    extern void func_00382760(f32 *out, f32 length, f32 a, f32 b);
    extern Part_00341910 *func_L01_0046CA28(void *, s32, s32, s32);
    extern s32 func_L01_0040E050(void *);
    extern s32 func_003D4D00(f32, void *, s32, void *, s32);
    extern f32 *func_00382348(void *);
    extern void func_0038CF68(void *out, void *in, f32 s);
    extern void func_L01_00446978(void *, void *);
    extern void func_L01_00343658(vu0_q *at, s32 colour);
    extern s32 func_L01_0034E558(void *, s32, void *, s32, s32);
    extern void func_00382580(void *, f32, f32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern u8 *D_L01_00221098[];
    vu0_v4 tmp, v10, p;
    Vars_00341910 *v;
    s32 level, j, last, col;
    f32 t;
    u8 *base;

    v = *(Vars_00341910 **)(self + 0x68);
    if (D_L01_001D6694 != 0) return;
    *(vu0_q *)(self + 0x10) = D_001A4C60;
    func_L01_004C93B0();
    if (D_L01_001D6694 == 0 && *(s32 *)((u8 *)&D_001A4C60 + 0x2544) != 0x74) {
        if (func_L01_004AA710(self, v->slot) == 0)
            v->slot = func_003A52A0(3, 4, self);
    } else if (func_L01_004AA710(self, v->slot) != 0) {
        stop_00341910(self, v);
    }
    level = (D_L01_002C5600 + D_001425C0[0x16])->b;
    if (level >= 4 && *(s16 *)(self + 0xAA) == 0xA5C && func_L01_004C93D8() == 0.0f) {
        s32 saved = D_L01_001DD298;
        D_L01_001DD298 = 0;
        if (func_L01_003415F8(level)) {
            stop_00341910(self, v);
            func_003A52A0(2, 0, self);
            D_L01_001DD298 = 0;
            func_003C2880((Obj *)self);
            return;
        }
        D_L01_001DD298 = saved;
    }
    t = func_L01_004C93D8();
    if (func_L01_00343850(t) == 0 || D_L01_001DD25C == 0x28) {
        stop_00341910(self, v);
        D_L01_001DD25C = 0;
        func_L01_004C94B0();
        func_003A52A0(2, 0, self);
        D_L01_001DD298 = 0;
        func_003C2880((Obj *)self);
        return;
    }
    if (t != v->last) {
        u8 *pd = D_00142DE0;
        *(s32 *)(pd + 0x58) += (s32)fabs_asm(v->last - t) << 5;
        v->last = t;
        v->age = (D_L01_001DD294 * 5 + 2) / 6;
    }
    {
        f32 ratio = (f32)v->age / (f32)((D_L01_001DD294 * 5 + 2) / 6);
        /* one func_0038DBD8 call per arm, as rac2's ctx->colour = FastTweenColor(...) in each arm; cross-jumping
           merges them into retail's single call. */
        if (level >= 4) {
            v->color = func_0038DBD8(0xA06565, 0x3030A0, ratio);
        } else if (level == 3) {
            v->color = func_0038DBD8(0x905020, 0x2040A0, ratio);
        } else if (level == 2) {
            v->color = func_0038DBD8(0x205020, 0x3030A0, ratio);
        } else if (level == 1) {
            v->color = func_0038DBD8(0x204090, 0xA04020, ratio);
        } else {
            v->color = func_0038DBD8(0x202090, 0xA02020, ratio);
        }
    }
    func_0038CB00(&v->age);
    col = 0x4080FF;
    {
        base = D_001A4BE0;
        func_0038CE20(&tmp, *(u8 **)(base + 0x25C0) + 0xE0, 0.75f);
        vec_add_ab(self + 0x10, base + 0x80, &tmp);
        func_003C2F58(*(s32 *)(base + 0x25C0), 10, &v10);
    }
    if (level >= 2) col = 0xFF8040;
    for (j = 0; j < 8; j++) {
        if (D_L01_001E1950[j] == 0) {
            s32 life;
            Part_00341910 *o;
            life = (func_00382498(D_L01_001DD278, D_L01_001DD27C) * 5 + 2) / 6;
            func_00382760((f32 *)&p, D_L01_001DD260, func_00382538(), func_00382538());
            vec_add_ab(&p, &p, &v10);
            o = (Part_00341910 *)(D_L01_001E1950[j] = (s32)func_L01_0046CA28(&p, life, 2, 1));
            if (o) {
                Q_00341910 *q = &o->q;
                q->off[0] = o->pos[0] - *(f32 *)(self + 0x10);
                q->off[1] = o->pos[1] - *(f32 *)(self + 0x14);
                q->off[2] = o->pos[2] - *(f32 *)(self + 0x18);
                q->p4 = self;
                o->c4 = D_L01_001DD284 | col;
                o->fC = D_L01_001DD280 * 210000.0f;
                o->b2 = D_L01_00221098[D_L01_001DD288][1];
                D_L01_001E1970[j] = life;
            }
            o = func_L01_0046CA28(&p, life, 2, 1);
            if (o) {
                Q_00341910 *q = &o->q;
                q->off[0] = o->pos[0] - *(f32 *)(self + 0x10);
                q->off[1] = o->pos[1] - *(f32 *)(self + 0x14);
                q->off[2] = o->pos[2] - *(f32 *)(self + 0x18);
                q->p4 = self;
                o->c4 = 0x307F7F7F;
                o->fC = D_L01_001DD280 * 210000.0f * 0.3f;
                o->b2 = D_L01_00221098[D_L01_001DD288][1];
            }
        } else if (func_0038CAD0(&D_L01_001E1970[j])) {
            D_L01_001E1950[j] = 0;
        }
    }
    func_0038CAD0(&v->flag14);
    last = 0;
    {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (func_0038CB00(&v->timers[i])) {
                v->targets[i] = 0;
                last = i;
            }
        }
    }
    if (func_L01_0040E050(&v->f10) && level < 4) {
        Hit_00341910 dmg;
        vu0_v4 tmp2, q;
        s32 i, n;
        u8 *obj;
        f32 *r;
        u8 *cam = D_001A4BE0;
        n = func_003D4D00(D_L01_001DD248 * 0.3f, self + 0x10, 1, *(void **)(cam + 0x25C0), 0);
        if (n) {
            dmg.flags = 0x10000;
            dmg.one = 1;
            dmg.dir.w = 5627.9248f;
            dmg.kind = 3;
            dmg.damage = ((Rec_00341910 *)(D_L01_002C5600 + D_001425C0[0x16]))->damage;
            dmg.sub = 2;
            dmg.id = *(u16 *)(self + 0xAA);
            dmg.source = self;
            for (i = 0; i < n; i++) {
                obj = D_L01_001EEA80[i];
                if (obj[0x31] == 0 || obj == 0 || obj[0x20] == 0xFE || obj[0x20] == 0xFD
                    || *(u8 **)(obj + 0x24) == 0 || (*(u8 **)(obj + 0x24))[0x46] != 5)
                    continue;
                r = func_00382348(obj);
                if (r != 0) {
                    if (*r <= 0.0f) continue;
                    func_0038CE20(&tmp2, self + 0xE0, r[4]);
                    vec_add_ab(&p, obj + 0x10, &tmp2);
                } else {
                    *(vu0_q *)&p = *(vu0_q *)(obj + 0x10);
                }
                vec_sub_ab(&dmg, &p, self + 0x10);
                func_0038CF68(&dmg, &dmg, 1.0f);
                func_L01_00446978(obj, &dmg);
                func_0038CE20(&tmp2, &dmg, D_L01_001DD248 * 0.3f);
                vec_add_ba(&q, self + 0x10, &tmp2);
                func_L01_00343658((vu0_q *)&q, v->color);
                v->f10 = 0.5f;
            }
        }
    }
    if (D_L01_001D6694 == 0 && level >= 4 && v->flag14 == 0) {
      base = D_001A4BE0;
      if (base[0x25ED] == 0 && *(s32 *)(base + 0x1220) >= 0x13) {
        s32 i, n;
        u8 *obj;
        f32 *r;
        n = func_003D4D00(D_L01_001DD258, self + 0x10, 1, *(void **)(base + 0x25C0), 0);
        if (n)
        for (i = 0; i < n; i++) {
            s32 idx;
            s32 k;
            obj = D_L01_001EEA80[i];
            if (obj[0x31] == 0 || obj == 0 || obj[0x20] == 0xFE || obj[0x20] == 0xFD
                || *(u8 **)(obj + 0x24) == 0 || (*(u8 **)(obj + 0x24))[0x46] != 5)
                continue;
            r = func_00382348(obj);
            if (r != 0 && *r <= 0.0f) continue;
            idx = -1;
            /* v->targets[k] through the byte offset k << 2, as rac2's func_PAL_L00_003C7B10 (retail forms v + (k << 2) first). */
            for (k = 0; k < 4 && D_L01_001EEA80[i] != ((u8 **)((char *)v + (k << 2)))[8]; k++) {
                if (((u8 **)((char *)v + (k << 2)))[8] == 0) idx = k;
            }
            if (k != 4) continue;
            if (idx < 0) break;
            v->targets[idx] = D_L01_001EEA80[i];
            if (func_L01_0034E558(v->targets[idx], D_L01_001DD240, D_L01_001D66B0, 0, 0)) {
                D_L01_001DD25C++;
                func_003A52A0(5, 0, self);
                v->timers[last] = (func_00382498(0x14, 0x3C) * 5 + 2) / 6;
            }
            break;
        }
    }
    }
    p = v10;
    {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (func_0038CB00(&D_L01_001E1990[i])) D_L01_001E1990[i] = 0;
        if (D_L01_001E1990[i] == 0) {
            vu0_v4 dir, rel;
            s32 j, life;
            f32 sign;
            life = (func_00382498(3, 0x2D) * 5 + 2) / 6;
            sign = 1.0f;
            D_L01_001E1990[i] = life;
            D_L01_001E19B0[i] = life;
            D_L01_001E19A0[i] = 0x40;
            func_00382580(&dir, D_L01_001DD28C, D_L01_001DD28C);
            vcopy_00341910(&D_L01_00279480[i][0], &p);
            D_L01_00279480[i][0].w = 0.04f;
            for (j = 1; j < 10; j++) {
                vec_sub_ab(&rel, &D_L01_00279480[i][j - 1], &D_L01_001E29C0);
                func_0038D890(&dir, &dir, &rel, func_003824E0(0.08726646f, 1.3089969f) * sign);
                sign = -sign;
                vec_add_ab(&D_L01_00279480[i][j], &D_L01_00279480[i][j - 1], &dir);
                D_L01_00279480[i][j].w = 0.04f;
            }
        }
    }
    }
    func_L01_00404808(func_L01_003424B0, (char *)self);
}
/* localdecomp:end func_L01_00341910 */

/* func_L01_00341910 as levels 13, 16, 18, 22 and 26 have it: it calls their own copy of func_L01_004C93D8,
   func_L13_004A9378 (config/levels/split_places.tsv). */
/* localdecomp:start func_L13_0033A4A8 */
__asm__(".extern D_L01_001DD240, 4");
__asm__(".extern D_L01_001DD248, 4");
__asm__(".extern D_L01_001DD258, 4");
__asm__(".extern D_L01_001DD25C, 4");
__asm__(".extern D_L01_001DD260, 4");
__asm__(".extern D_L01_001DD278, 4");
__asm__(".extern D_L01_001DD27C, 4");
__asm__(".extern D_L01_001DD280, 4");
__asm__(".extern D_L01_001DD284, 4");
__asm__(".extern D_L01_001DD288, 4");
__asm__(".extern D_L01_001DD28C, 4");
__asm__(".extern D_L01_001DD294, 4");
__asm__(".extern D_L01_001DD298, 4");
/* this block's own copies of func_L01_00341910's inline helpers: the two functions never share a
   level, so a level's generated unit holds only one of the two blocks (tools/level_tree.py) */
static __inline__ void vcopy_0033A4A8(vu0_v4 *d, vu0_v4 *v)
{
    *d = *v;
}
static __inline__ void stop_0033A4A8(u8 *self, Vars_00341910 *v) {
    extern void func_003A4F28(s32);
    if (v->slot != -1) {
        u8 *rec = D_001A30B0 + (v->slot << 7);
        if (*(u8 **)(rec + 0xDC) == self && rec[0xD0] != 0)
            func_003A4F28(v->slot);
    }
    v->slot = -1;
}
void func_L13_0033A4A8(u8 *self) {
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_004C93B0(void);
    extern void func_L01_004C94B0(void);
    extern s32 func_L01_004AA710(u8 *, s32);
    extern f32 func_L13_004A9378(void);
    extern s32 func_L01_00343850(f32 t);
    extern s32 func_0038CB00(void *);
    extern s32 func_0038CAD0(void *);
    extern void func_003C2F58(s32 a, s32 b, void *c);
    extern f32 func_00382538(void);
    extern void func_00382760(f32 *out, f32 length, f32 a, f32 b);
    extern Part_00341910 *func_L01_0046CA28(void *, s32, s32, s32);
    extern s32 func_L01_0040E050(void *);
    extern s32 func_003D4D00(f32, void *, s32, void *, s32);
    extern f32 *func_00382348(void *);
    extern void func_0038CF68(void *out, void *in, f32 s);
    extern void func_L01_00446978(void *, void *);
    extern void func_L01_00343658(vu0_q *at, s32 colour);
    extern s32 func_L01_0034E558(void *, s32, void *, s32, s32);
    extern void func_00382580(void *, f32, f32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern u8 *D_L01_00221098[];
    vu0_v4 tmp, v10, p;
    Vars_00341910 *v;
    s32 level, j, last, col;
    f32 t;
    u8 *base;

    v = *(Vars_00341910 **)(self + 0x68);
    if (D_L01_001D6694 != 0) return;
    *(vu0_q *)(self + 0x10) = D_001A4C60;
    func_L01_004C93B0();
    if (D_L01_001D6694 == 0 && *(s32 *)((u8 *)&D_001A4C60 + 0x2544) != 0x74) {
        if (func_L01_004AA710(self, v->slot) == 0)
            v->slot = func_003A52A0(3, 4, self);
    } else if (func_L01_004AA710(self, v->slot) != 0) {
        stop_0033A4A8(self, v);
    }
    level = (D_L01_002C5600 + D_001425C0[0x16])->b;
    if (level >= 4 && *(s16 *)(self + 0xAA) == 0xA5C && func_L13_004A9378() == 0.0f) {
        s32 saved = D_L01_001DD298;
        D_L01_001DD298 = 0;
        if (func_L01_003415F8(level)) {
            stop_0033A4A8(self, v);
            func_003A52A0(2, 0, self);
            D_L01_001DD298 = 0;
            func_003C2880((Obj *)self);
            return;
        }
        D_L01_001DD298 = saved;
    }
    t = func_L13_004A9378();
    if (func_L01_00343850(t) == 0 || D_L01_001DD25C == 0x28) {
        stop_0033A4A8(self, v);
        D_L01_001DD25C = 0;
        func_L01_004C94B0();
        func_003A52A0(2, 0, self);
        D_L01_001DD298 = 0;
        func_003C2880((Obj *)self);
        return;
    }
    if (t != v->last) {
        u8 *pd = D_00142DE0;
        *(s32 *)(pd + 0x58) += (s32)fabs_asm(v->last - t) << 5;
        v->last = t;
        v->age = (D_L01_001DD294 * 5 + 2) / 6;
    }
    {
        f32 ratio = (f32)v->age / (f32)((D_L01_001DD294 * 5 + 2) / 6);
        /* one func_0038DBD8 call per arm, as rac2's ctx->colour = FastTweenColor(...) in each arm; cross-jumping
           merges them into retail's single call. */
        if (level >= 4) {
            v->color = func_0038DBD8(0xA06565, 0x3030A0, ratio);
        } else if (level == 3) {
            v->color = func_0038DBD8(0x905020, 0x2040A0, ratio);
        } else if (level == 2) {
            v->color = func_0038DBD8(0x205020, 0x3030A0, ratio);
        } else if (level == 1) {
            v->color = func_0038DBD8(0x204090, 0xA04020, ratio);
        } else {
            v->color = func_0038DBD8(0x202090, 0xA02020, ratio);
        }
    }
    func_0038CB00(&v->age);
    col = 0x4080FF;
    {
        base = D_001A4BE0;
        func_0038CE20(&tmp, *(u8 **)(base + 0x25C0) + 0xE0, 0.75f);
        vec_add_ab(self + 0x10, base + 0x80, &tmp);
        func_003C2F58(*(s32 *)(base + 0x25C0), 10, &v10);
    }
    if (level >= 2) col = 0xFF8040;
    for (j = 0; j < 8; j++) {
        if (D_L01_001E1950[j] == 0) {
            s32 life;
            Part_00341910 *o;
            life = (func_00382498(D_L01_001DD278, D_L01_001DD27C) * 5 + 2) / 6;
            func_00382760((f32 *)&p, D_L01_001DD260, func_00382538(), func_00382538());
            vec_add_ab(&p, &p, &v10);
            o = (Part_00341910 *)(D_L01_001E1950[j] = (s32)func_L01_0046CA28(&p, life, 2, 1));
            if (o) {
                Q_00341910 *q = &o->q;
                q->off[0] = o->pos[0] - *(f32 *)(self + 0x10);
                q->off[1] = o->pos[1] - *(f32 *)(self + 0x14);
                q->off[2] = o->pos[2] - *(f32 *)(self + 0x18);
                q->p4 = self;
                o->c4 = D_L01_001DD284 | col;
                o->fC = D_L01_001DD280 * 210000.0f;
                o->b2 = D_L01_00221098[D_L01_001DD288][1];
                D_L01_001E1970[j] = life;
            }
            o = func_L01_0046CA28(&p, life, 2, 1);
            if (o) {
                Q_00341910 *q = &o->q;
                q->off[0] = o->pos[0] - *(f32 *)(self + 0x10);
                q->off[1] = o->pos[1] - *(f32 *)(self + 0x14);
                q->off[2] = o->pos[2] - *(f32 *)(self + 0x18);
                q->p4 = self;
                o->c4 = 0x307F7F7F;
                o->fC = D_L01_001DD280 * 210000.0f * 0.3f;
                o->b2 = D_L01_00221098[D_L01_001DD288][1];
            }
        } else if (func_0038CAD0(&D_L01_001E1970[j])) {
            D_L01_001E1950[j] = 0;
        }
    }
    func_0038CAD0(&v->flag14);
    last = 0;
    {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (func_0038CB00(&v->timers[i])) {
                v->targets[i] = 0;
                last = i;
            }
        }
    }
    if (func_L01_0040E050(&v->f10) && level < 4) {
        Hit_00341910 dmg;
        vu0_v4 tmp2, q;
        s32 i, n;
        u8 *obj;
        f32 *r;
        u8 *cam = D_001A4BE0;
        n = func_003D4D00(D_L01_001DD248 * 0.3f, self + 0x10, 1, *(void **)(cam + 0x25C0), 0);
        if (n) {
            dmg.flags = 0x10000;
            dmg.one = 1;
            dmg.dir.w = 5627.9248f;
            dmg.kind = 3;
            dmg.damage = ((Rec_00341910 *)(D_L01_002C5600 + D_001425C0[0x16]))->damage;
            dmg.sub = 2;
            dmg.id = *(u16 *)(self + 0xAA);
            dmg.source = self;
            for (i = 0; i < n; i++) {
                obj = D_L01_001EEA80[i];
                if (obj[0x31] == 0 || obj == 0 || obj[0x20] == 0xFE || obj[0x20] == 0xFD
                    || *(u8 **)(obj + 0x24) == 0 || (*(u8 **)(obj + 0x24))[0x46] != 5)
                    continue;
                r = func_00382348(obj);
                if (r != 0) {
                    if (*r <= 0.0f) continue;
                    func_0038CE20(&tmp2, self + 0xE0, r[4]);
                    vec_add_ab(&p, obj + 0x10, &tmp2);
                } else {
                    *(vu0_q *)&p = *(vu0_q *)(obj + 0x10);
                }
                vec_sub_ab(&dmg, &p, self + 0x10);
                func_0038CF68(&dmg, &dmg, 1.0f);
                func_L01_00446978(obj, &dmg);
                func_0038CE20(&tmp2, &dmg, D_L01_001DD248 * 0.3f);
                vec_add_ba(&q, self + 0x10, &tmp2);
                func_L01_00343658((vu0_q *)&q, v->color);
                v->f10 = 0.5f;
            }
        }
    }
    if (D_L01_001D6694 == 0 && level >= 4 && v->flag14 == 0) {
      base = D_001A4BE0;
      if (base[0x25ED] == 0 && *(s32 *)(base + 0x1220) >= 0x13) {
        s32 i, n;
        u8 *obj;
        f32 *r;
        n = func_003D4D00(D_L01_001DD258, self + 0x10, 1, *(void **)(base + 0x25C0), 0);
        if (n)
        for (i = 0; i < n; i++) {
            s32 idx;
            s32 k;
            obj = D_L01_001EEA80[i];
            if (obj[0x31] == 0 || obj == 0 || obj[0x20] == 0xFE || obj[0x20] == 0xFD
                || *(u8 **)(obj + 0x24) == 0 || (*(u8 **)(obj + 0x24))[0x46] != 5)
                continue;
            r = func_00382348(obj);
            if (r != 0 && *r <= 0.0f) continue;
            idx = -1;
            /* v->targets[k] through the byte offset k << 2, as rac2's func_PAL_L00_003C7B10 (retail forms v + (k << 2) first). */
            for (k = 0; k < 4 && D_L01_001EEA80[i] != ((u8 **)((char *)v + (k << 2)))[8]; k++) {
                if (((u8 **)((char *)v + (k << 2)))[8] == 0) idx = k;
            }
            if (k != 4) continue;
            if (idx < 0) break;
            v->targets[idx] = D_L01_001EEA80[i];
            if (func_L01_0034E558(v->targets[idx], D_L01_001DD240, D_L01_001D66B0, 0, 0)) {
                D_L01_001DD25C++;
                func_003A52A0(5, 0, self);
                v->timers[last] = (func_00382498(0x14, 0x3C) * 5 + 2) / 6;
            }
            break;
        }
    }
    }
    p = v10;
    {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (func_0038CB00(&D_L01_001E1990[i])) D_L01_001E1990[i] = 0;
        if (D_L01_001E1990[i] == 0) {
            vu0_v4 dir, rel;
            s32 j, life;
            f32 sign;
            life = (func_00382498(3, 0x2D) * 5 + 2) / 6;
            sign = 1.0f;
            D_L01_001E1990[i] = life;
            D_L01_001E19B0[i] = life;
            D_L01_001E19A0[i] = 0x40;
            func_00382580(&dir, D_L01_001DD28C, D_L01_001DD28C);
            vcopy_0033A4A8(&D_L01_00279480[i][0], &p);
            D_L01_00279480[i][0].w = 0.04f;
            for (j = 1; j < 10; j++) {
                vec_sub_ab(&rel, &D_L01_00279480[i][j - 1], &D_L01_001E29C0);
                func_0038D890(&dir, &dir, &rel, func_003824E0(0.08726646f, 1.3089969f) * sign);
                sign = -sign;
                vec_add_ab(&D_L01_00279480[i][j], &D_L01_00279480[i][j - 1], &dir);
                D_L01_00279480[i][j].w = 0.04f;
            }
        }
    }
    }
    func_L01_00404808(func_L01_003424B0, (char *)self);
}
/* localdecomp:end func_L13_0033A4A8 */


/* localdecomp:start func_L01_003424B0 */



extern s32 D_L01_001D6694;
extern s32 D_L01_001DD25C;
extern u8 D_001A4BE0[];
extern u8 D_001425D6[];
extern S_00341C10 D_L01_002C5600[];
extern f32 func_L01_004C93D8_003424B0(void);
extern s32 func_L01_00343850(f32 t);
extern void func_003C2F58(s32 a, s32 b, void *c);
extern void func_L01_00342640(u8 *self);
extern void func_L01_00342938(u8 *self);
extern void func_L01_00342D18(u8 *self);
extern void func_0038CE20(void *out, void *in, f32 s);
extern void func_0038CE90(void *out, void *a, void *b);
extern void func_0038CF68(void *out, void *in, f32 s);
extern void func_003D9740(void *v, s32 a, s32 b, s32 c, s32 d, f32 e);

void func_L01_003424B0(u8 *self) {
    V_00341C10 arr[4];
    V_00341C10 tmp;
    u8 *v;
    u8 *base;
    f32 t;

    if (D_L01_001D6694 != 0) {
        return;
    }
    v = *(u8 **)(self + 104);
    if (func_L01_00343850(func_L01_004C93D8_003424B0()) == 0) {
        return;
    }
    if (D_L01_001DD25C == 40) {
        return;
    }
    base = D_001A4BE0;
    func_003C2F58(*(s32 *)(base + 9664), 10, v + 48);
    func_L01_00342640(self);
    func_L01_00342938(self);
    func_L01_00342D18(self);
    if ((D_001425D6[0] + D_L01_002C5600)->b < 2) {
        return;
    }
    t = *(f32 *)(v + 64) + 0.1f;
    *(f32 *)(v + 64) = t;
    if (7.0f <= t) {
        *(f32 *)(v + 64) = t - 7.0f;
    }
    arr[3].q = *(s128_00341C10 *)(v + 48);
    arr[3].f[3] = 1.0f;
    arr[0].q = *(s128_00341C10 *)(*(u8 **)(base + 9664) + 192);
    func_0038CE20(&tmp, base + 736, -1.0f);
    func_0038CE90(&arr[1], &arr[0], &tmp);
    func_0038CF68(&arr[1], &arr[1], 1.0f);
    func_0038CE90(&arr[2], &arr[1], &arr[0]);
    func_003D9740(arr, 23, *(s32 *)(v + 8) | 0x1F000000, 10, 1, *(f32 *)(v + 64));
}
/* localdecomp:end func_L01_003424B0 */
