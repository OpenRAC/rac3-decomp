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

/* Draws a ribbon through a list of points as two camera-facing strips: a continuous core of
   half-width w0 and, over it, one separate glow quad per segment of half-width w1, stretched
   past both ends by the fraction k. a1 and a2 are their alphas; both fade out at the ends. */
void func_L01_00340670(void *points, s32 core_alpha, s32 glow_alpha, s32 count, f32 core_half_width, f32 glow_half_width, f32 stretch) {
    Q_00340670 core_quad;
    Q_00340670 glow_quad;
    vu0_v4 side;
    vu0_v4 glow_side;
    vu0_v4 from_camera;
    vu0_v4 segment;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 t;
    vu0_v4 u;
    vu0_v4 to_camera;
    vu0_v4 overlap;
    vu0_v4 *p = points;
    s32 core_color;
    s32 glow_color;
    f32 len;
    f32 m0;
    f32 m1;
    f32 l0;
    f32 l1;
    s32 i;

    core_quad.x78 = func_00389598(D_L01_001DD160);
    core_color = D_L01_001DD130 | (core_alpha << 24);
    core_quad.x88 = 0x8000000048L;
    core_quad.x80 = 0xFF9000000260L;
    core_quad.x70 = 0;
    core_quad.col[0] = core_quad.col[1] = core_quad.col[2] = core_quad.col[3] = core_color;
    glow_quad.x78 = func_00389598(D_L01_001DD164);
    glow_quad.x88 = core_quad.x88;
    glow_quad.x80 = core_quad.x80;
    glow_quad.x70 = core_quad.x70;
    glow_color = D_L01_001DD134 | (glow_alpha << 24);
    glow_quad.col[0] = glow_quad.col[1] = glow_quad.col[2] = glow_quad.col[3] = glow_color;
    glow_quad.uv[0] = 0.0f;
    glow_quad.uv[1] = 0.0f;
    glow_quad.uv[2] = 0.0f;
    glow_quad.uv[3] = 1.0f;
    glow_quad.uv[4] = 1.0f;
    glow_quad.uv[5] = 0.0f;
    glow_quad.uv[6] = 1.0f;
    glow_quad.uv[7] = 1.0f;
    core_quad.uv[0] = 0.0f;
    core_quad.uv[1] = 0.0f;
    core_quad.uv[2] = 0.0f;
    core_quad.uv[3] = 1.0f;
    core_quad.uv[4] = 1.0f;
    core_quad.uv[5] = 0.0f;
    core_quad.uv[6] = 1.0f;
    core_quad.uv[7] = 1.0f;

    vec_sub_ab(&from_camera, &p[0], &D_L01_001E29C0);
    vec_sub_ab(&segment, &p[1], &p[0]);
    func_0038CE90(&side, &segment, &from_camera);
    m0 = func_0038CEA8(&side);
    if (m0 != 0.0f) {
        m0 = 1.0f / m0;
    }
    func_0038CE20(&side, &side, core_half_width * m0);
    vec_add_ba(&core_quad.m[0], &p[0], &side);
    vec_sub_ab(&core_quad.m[1], &p[0], &side);

    for (i = 1; i < count - 1; i++) {
        vec_sub_ab(&from_camera, &p[i], &D_L01_001E29C0);
        vec_sub_ab(&segment, &p[i + 1], &p[i]);
        func_0038CE90(&side, &segment, &from_camera);
        m1 = func_0038CEA8(&side);
        if (m1 != 0.0f) {
            m1 = 1.0f / m1;
        }
        func_0038CE20(&side, &side, core_half_width * m1);
        vec_add_ba(&core_quad.m[2], &p[i], &side);
        vec_sub_ab(&core_quad.m[3], &p[i], &side);
        if (i == 1) {
            core_quad.col[0] = core_quad.col[1] = D_L01_001DD130;
        } else if (i == count - 2) {
            core_quad.col[2] = core_quad.col[3] = D_L01_001DD130;
        } else if (i == 2) {
            core_quad.col[0] = core_quad.col[1] = core_color;
        }
        func_003D2DA0(&core_quad, 0, 0);
        core_quad.m[0] = core_quad.m[2];
        core_quad.m[1] = core_quad.m[3];
    }

    for (i = 0; i < count - 1; i++) {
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
        vec_sub_ba(&segment, &w, &v);
        func_0038CE20(&overlap, &segment, stretch);
        vec_sub_ab(&v, &v, &overlap);
        vec_add_ab(&w, &w, &overlap);
        vec_sub_ab(&to_camera, &D_L01_001E29C0, &v);
        func_0038CE90(&side, &to_camera, &segment);
        len = func_0038CEA8(&side);
        if (len != 0.0f) {
            len = 1.0f / len;
        }
        func_0038CE20(&glow_side, &side, glow_half_width * len);
        vec_add_ba(&glow_quad.m[0], &v, &glow_side);
        vec_sub_ab(&glow_quad.m[1], &v, &glow_side);
        vec_add_ba(&glow_quad.m[2], &w, &glow_side);
        vec_sub_ab(&glow_quad.m[3], &w, &glow_side);
        if (i == 0) {
            glow_quad.col[0] = glow_quad.col[1] = D_L01_001DD134;
        } else if (i == count - 2) {
            glow_quad.col[2] = glow_quad.col[3] = D_L01_001DD134;
        } else if (i == 1) {
            glow_quad.col[0] = glow_quad.col[1] = glow_color;
        }
        func_003D2DA0(&glow_quad, 0, 0);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00340670 */

/* localdecomp:start func_L01_00340C48 */
extern u8 D_L01_001DD180[8];
__asm__(".extern D_L01_001DD180, 8");
/* When a1 is 0, stores 4 in *a2 and returns the table at D_L01_001DD180; otherwise returns null. */
u8 *func_L01_00340C48(void *a0, s32 a1, s32 *count_out) {
    if (a1 == 0) {
        *count_out = 4;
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

/* Update of a materialize effect. A glow quad grows first; then a burst of particles is thrown
   and the hidden mobys scale and fade into view. When done it restores their mode flags and
   colors and removes itself. */
void func_L01_00340C68(char *effect)
{
    char *vars = *(char **)(effect + 0x68);
    char **mobys;
    int count;
    float one;
    switch (*(unsigned char *)(effect + 0x20)) {
    case 0:
        func_L01_004450F0(effect, 1, -1);
        break;
    case 1:
        one = 1.0f;
        if (*(float *)(vars + 8) < one) {
            func_003C4138((float *)(vars + 8), one, D_L01_001DD178 * 0.020000001f);
        } else {
            mobys = (char **)(vars + 0x10);
            if (!(*(float *)(vars + 12) < one))
                goto cleanup;
            if (*(int *)(vars + 4) == 0) {
                *(int *)(vars + 4) = 1;
                func_L01_00340FB0(effect);
            }
            func_L01_00340DC0(effect);
            func_003C4138((float *)(vars + 12), one, D_L01_001DD17C * 0.020000001f);
        }
        goto update;
    cleanup:
        count = 3;
        vars += 0x30;
        do {
            if (*mobys) {
                *(unsigned short *)(*mobys + 0x34) = *(unsigned short *)(vars - 0x10);
                func_L01_0044E820(*mobys, *(int *)vars);
            }
            vars += 4;
            count--;
            mobys++;
        } while (count >= 0);
        func_003C2880((Obj *)effect);
        break;
    update:
        func_L01_00404808(func_L01_003411A8, effect);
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
/* Throws 32 pairs of drifting particles outward in a ring from half a unit above the moby, with
   random speed, color and lifetime. */
void func_L01_00340FB0(char *effect) {
    vu0_v4 pos;
    s32 i;
    s32 lifetime, color;
    f32 angle = 0.0f;
    f32 r;
    pos = *(vu0_v4 *)(effect + 0x10);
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
typedef struct { u8 pad[0x10]; u8 *mobys[4]; s32 flags[4]; s32 colors[4]; } Vars_003413D0;
/* Spawns a materialize effect (class 0x9BB) for a moby and up to three attached ones: records
   their mode flags, colors and offsets from the first, moves the first to the given position and
   rotation and hides them all. Returns 1, or 0 if no moby slot was free. */
s32 func_L01_003413D0(u8 *target, vu0_q *pos, vu0_q *rot, u8 **attachments, s32 count) {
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
    u8 *effect = func_003C24B0(0x9BB, 0x80);
    Vars_003413D0 *vars;
    s32 i;
    if (effect) {
    *(u8 **)(effect + 0xB8) = target;
    effect[0x30] = 0xFF;
    vars = *(Vars_003413D0 **)(effect + 0x68);
    *(vu0_q *)(effect + 0x10) = *pos;
    vars->mobys[0] = target;
    vars->flags[0] = *(u16 *)(target + 0x34);
    vars->colors[0] = func_L01_0044E7D8(target);
    func_0038D5B0(matrix, target + 0xC0);
    for (i = 0; i < count && i < 3; i++) {
        if (attachments[i]) {
            vars->mobys[i + 1] = attachments[i];
            vars->flags[i + 1] = *(u16 *)(attachments[i] + 0x34);
            vars->colors[i + 1] = func_L01_0044E7D8(attachments[i]);
            vec_sub_ba(&delta, attachments[i] + 0x10, target + 0x10);
            func_0038D000(&delta, &delta, matrix);
            func_003C4E80(&delta, (u8 *)vars + 0x40 + (i << 2));
            func_0038D5F0(transform, matrix, attachments[i] + 0xC0);
            func_003C48A8(transform, &angles);
            func_003C4E80(&angles, (u8 *)vars + 0x4C + (i << 2));
            *(u16 *)(attachments[i] + 0x34) |= 0x102;
            *(u16 *)(attachments[i] + 0x34) |= 1;
            attachments[i][0x31] = 0;
            *(s32 *)(attachments[i] + 0x98) = 0;
        }
    }
    *(vu0_q *)(target + 0x10) = *pos;
    *(vu0_q *)(target + 0xF0) = *rot;
    func_0038D308(target + 0xC0, target + 0xF0);
    *(s32 *)(target + 0x98) = 0;
    target[0x31] = 0;
    *(u16 *)(target + 0x34) |= 0x103;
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
/* Raises the shield: if none is up and a round of ammo can be taken, spawns the shield moby
   (class 0x1192 from level 4, else 0xA5C), initializes its arcs, trails and points, and returns
   it. With a shield already up, or no ammo, plays a refusal sound and returns 0. */
u8 *func_L01_003415F8(s32 level) {
    extern s32 func_L01_005118D0(s32, s32);
    extern void func_003A4FF8(void *, s32, s32, void *, s32);
    extern u8 *func_003C24B0(s32, s32);
    extern void func_0038D308(void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_L01_004C93E0(s32);
    extern f32 func_L01_004C93D8_003415F8(void);
    extern void func_003A52A0(s32, s32, void *);
    u8 *shield, *vars;
    s32 i;
    s32 j, k, n, t;
    void *y, *z;
    vu0_v4 *vectors, *sum;
    s16 *short_timers;
    s32 *counts;
    s32 shield_class;
    if (D_L01_001DD298) {
        func_003A4FF8(*(u8 **)((u8 *)D_L01_001FD180[D_L01_001FE62C[0]] + 0x28) + 0x80, 0, 0, &D_001A4C60, 0x400);
        return 0;
    } else if (!func_L01_005118D0(0x16, 1)) {
        func_003A4FF8(*(u8 **)((u8 *)D_L01_001FD180[D_L01_001FE62C[0]] + 0x28), 0, 0, &D_001A4C60, 0x400);
        return 0;
    }
    shield_class = (level >= 4) ? 0x1192 : 0xA5C;
    shield = func_003C24B0(shield_class, 0x80);
    if (shield) {
        vu0_v4 *dst = &D_L01_001E1900[1];

        vars = ((Moby_003415F8 *)shield)->vars;
        D_L01_001DD298 = (s32)shield;
        ((Moby_003415F8 *)shield)->flags |= 0x41;
        ((Moby_003415F8 *)shield)->alpha = 0xFF;
        ((Moby_003415F8 *)shield)->state = 1;
        func_0038D308(shield + 0xC0, shield + 0xF0);
        z = shield + 0xE0;
        y = shield + 0xD0;
        for (i = 3; i >= 0; i--) D_L01_001E1940[i] = 0;
        vectors = &D_L01_00278F80[0][0];
        sum = vectors + 60;
        short_timers = (s16 *)(vars + 0x18);
        func_0038CF68(vectors, shield + 0xC0, D_L01_001DD260);
        counts = (s32 *)(vars + 0x20);
        *(vu0_q *)&D_L01_001E1900[0] = *(vu0_q *)(shield + 0xE0);
        func_0038CF68(vectors + 20, y, D_L01_001DD260);
        *(vu0_q *)dst = *(vu0_q *)(shield + 0xC0);
        func_0038CF68(vectors + 40, z, D_L01_001DD260);
        *(vu0_q *)&D_L01_001E1900[2] = *(vu0_q *)(shield + 0xD0);
        vec_add_ba(sum, shield + 0xC0, shield + 0xE0);
        func_0038CF68(sum, sum, D_L01_001DD260);
        func_0038CE90(&D_L01_001E1900[3], sum, y);
        for (j=7; j>=0; j--) D_L01_001E1950[j] = 0;
        for (k=4; k>=0; k--) D_L01_001E1990[k] = 0;
        D_L01_001E19D4 = 1.0f;
        func_L01_004C93E0(level);
        *(f32 *)vars = func_L01_004C93D8_003415F8();
        *(vu0_q *)(shield + 0x10) = D_001A4C60;
        *(s32 *)(vars + 0xC) = -1;
        *(s32 *)(vars + 0x10) = 0;
        *(s32 *)(vars + 0x14) = 0x19;
        for (n=3; n>=0; n--) short_timers[n] = 0;
        for (t=3; t>=0; t--) counts[t] = 0;
        func_003A52A0(1, 0, shield);
    }
    return shield;
}
/* localdecomp:end func_L01_003415F8 */

/* localdecomp:start func_L01_00341910 */
typedef struct {
    f32 last_points;
    s16 flash_frames;
    s16 pad6;
    s32 color;
    s32 sound_slot;
    f32 zap_cooldown;
    s32 bolt_cooldown;
    s16 target_timers[4];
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
/* Stops the shield's looping sound if its slot still belongs to the shield and is in use, and
   forgets the slot. */
static __inline__ void stop_00341910(u8 *self, Vars_00341910 *vars) {
    extern void func_003A4F28(s32);
    if (vars->sound_slot != -1) {
        u8 *slot_record = D_001A30B0 + (vars->sound_slot << 7);
        if (*(u8 **)(slot_record + 0xDC) == self && slot_record[0xD0] != 0)
            func_003A4F28(vars->sound_slot);
    }
    vars->sound_slot = -1;
}
/* Update of the shield: keeps it on the hero, runs its hum, turns lost shield points into weapon
   XP and a color flash, and removes it when it runs out. It damages enemies that touch it below
   level 4 and fires lightning bolts at nearby ones from level 4, and refreshes its sparkles and
   arcs. */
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
    Vars_00341910 *vars;
    s32 gun_level, j, free_timer, sparkle_color;
    f32 t;
    u8 *hero_base;

    vars = *(Vars_00341910 **)(self + 0x68);
    if (D_L01_001D6694 != 0) return;
    *(vu0_q *)(self + 0x10) = D_001A4C60;
    func_L01_004C93B0();
    if (D_L01_001D6694 == 0 && *(s32 *)((u8 *)&D_001A4C60 + 0x2544) != 0x74) {
        if (func_L01_004AA710(self, vars->sound_slot) == 0)
            vars->sound_slot = func_003A52A0(3, 4, self);
    } else if (func_L01_004AA710(self, vars->sound_slot) != 0) {
        stop_00341910(self, vars);
    }
    gun_level = (D_L01_002C5600 + D_001425C0[0x16])->b;
    if (gun_level >= 4 && *(s16 *)(self + 0xAA) == 0xA5C && func_L01_004C93D8() == 0.0f) {
        s32 saved_shield = D_L01_001DD298;
        D_L01_001DD298 = 0;
        if (func_L01_003415F8(gun_level)) {
            stop_00341910(self, vars);
            func_003A52A0(2, 0, self);
            D_L01_001DD298 = 0;
            func_003C2880((Obj *)self);
            return;
        }
        D_L01_001DD298 = saved_shield;
    }
    t = func_L01_004C93D8();
    if (func_L01_00343850(t) == 0 || D_L01_001DD25C == 0x28) {
        stop_00341910(self, vars);
        D_L01_001DD25C = 0;
        func_L01_004C94B0();
        func_003A52A0(2, 0, self);
        D_L01_001DD298 = 0;
        func_003C2880((Obj *)self);
        return;
    }
    if (t != vars->last_points) {
        u8 *pd = D_00142DE0;
        *(s32 *)(pd + 0x58) += (s32)fabs_asm(vars->last_points - t) << 5;
        vars->last_points = t;
        vars->flash_frames = (D_L01_001DD294 * 5 + 2) / 6;
    }
    {
        f32 ratio = (f32)vars->flash_frames / (f32)((D_L01_001DD294 * 5 + 2) / 6);
        /* one func_0038DBD8 call per arm, as rac2's ctx->colour = FastTweenColor(...) in each arm; cross-jumping
           merges them into retail's single call. */
        if (gun_level >= 4) {
            vars->color = func_0038DBD8(0xA06565, 0x3030A0, ratio);
        } else if (gun_level == 3) {
            vars->color = func_0038DBD8(0x905020, 0x2040A0, ratio);
        } else if (gun_level == 2) {
            vars->color = func_0038DBD8(0x205020, 0x3030A0, ratio);
        } else if (gun_level == 1) {
            vars->color = func_0038DBD8(0x204090, 0xA04020, ratio);
        } else {
            vars->color = func_0038DBD8(0x202090, 0xA02020, ratio);
        }
    }
    func_0038CB00(&vars->flash_frames);
    sparkle_color = 0x4080FF;
    {
        hero_base = D_001A4BE0;
        func_0038CE20(&tmp, *(u8 **)(hero_base + 0x25C0) + 0xE0, 0.75f);
        vec_add_ab(self + 0x10, hero_base + 0x80, &tmp);
        func_003C2F58(*(s32 *)(hero_base + 0x25C0), 10, &v10);
    }
    if (gun_level >= 2) sparkle_color = 0xFF8040;
    for (j = 0; j < 8; j++) {
        if (D_L01_001E1950[j] == 0) {
            s32 life;
            Part_00341910 *o;
            life = (func_00382498(D_L01_001DD278, D_L01_001DD27C) * 5 + 2) / 6;
            func_00382760((f32 *)&p, D_L01_001DD260, func_00382538(), func_00382538());
            vec_add_ab(&p, &p, &v10);
            o = (Part_00341910 *)(D_L01_001E1950[j] = (s32)func_L01_0046CA28(&p, life, 2, 1));
            if (o) {
                Q_00341910 *hit_pos = &o->q;
                hit_pos->off[0] = o->pos[0] - *(f32 *)(self + 0x10);
                hit_pos->off[1] = o->pos[1] - *(f32 *)(self + 0x14);
                hit_pos->off[2] = o->pos[2] - *(f32 *)(self + 0x18);
                hit_pos->p4 = self;
                o->c4 = D_L01_001DD284 | sparkle_color;
                o->fC = D_L01_001DD280 * 210000.0f;
                o->b2 = D_L01_00221098[D_L01_001DD288][1];
                D_L01_001E1970[j] = life;
            }
            o = func_L01_0046CA28(&p, life, 2, 1);
            if (o) {
                Q_00341910 *hit_pos = &o->q;
                hit_pos->off[0] = o->pos[0] - *(f32 *)(self + 0x10);
                hit_pos->off[1] = o->pos[1] - *(f32 *)(self + 0x14);
                hit_pos->off[2] = o->pos[2] - *(f32 *)(self + 0x18);
                hit_pos->p4 = self;
                o->c4 = 0x307F7F7F;
                o->fC = D_L01_001DD280 * 210000.0f * 0.3f;
                o->b2 = D_L01_00221098[D_L01_001DD288][1];
            }
        } else if (func_0038CAD0(&D_L01_001E1970[j])) {
            D_L01_001E1950[j] = 0;
        }
    }
    func_0038CAD0(&vars->bolt_cooldown);
    free_timer = 0;
    {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (func_0038CB00(&vars->target_timers[i])) {
                vars->targets[i] = 0;
                free_timer = i;
            }
        }
    }
    if (func_L01_0040E050(&vars->zap_cooldown) && gun_level < 4) {
        Hit_00341910 dmg;
        vu0_v4 tmp2, hit_pos;
        s32 i, n;
        u8 *target;
        f32 *damage_record;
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
                target = D_L01_001EEA80[i];
                if (target[0x31] == 0 || target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD
                    || *(u8 **)(target + 0x24) == 0 || (*(u8 **)(target + 0x24))[0x46] != 5)
                    continue;
                damage_record = func_00382348(target);
                if (damage_record != 0) {
                    if (*damage_record <= 0.0f) continue;
                    func_0038CE20(&tmp2, self + 0xE0, damage_record[4]);
                    vec_add_ab(&p, target + 0x10, &tmp2);
                } else {
                    *(vu0_q *)&p = *(vu0_q *)(target + 0x10);
                }
                vec_sub_ab(&dmg, &p, self + 0x10);
                func_0038CF68(&dmg, &dmg, 1.0f);
                func_L01_00446978(target, &dmg);
                func_0038CE20(&tmp2, &dmg, D_L01_001DD248 * 0.3f);
                vec_add_ba(&hit_pos, self + 0x10, &tmp2);
                func_L01_00343658((vu0_q *)&hit_pos, vars->color);
                vars->zap_cooldown = 0.5f;
            }
        }
    }
    if (D_L01_001D6694 == 0 && gun_level >= 4 && vars->bolt_cooldown == 0) {
      hero_base = D_001A4BE0;
      if (hero_base[0x25ED] == 0 && *(s32 *)(hero_base + 0x1220) >= 0x13) {
        s32 i, n;
        u8 *target;
        f32 *damage_record;
        n = func_003D4D00(D_L01_001DD258, self + 0x10, 1, *(void **)(hero_base + 0x25C0), 0);
        if (n)
        for (i = 0; i < n; i++) {
            s32 free_index;
            s32 k;
            target = D_L01_001EEA80[i];
            if (target[0x31] == 0 || target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD
                || *(u8 **)(target + 0x24) == 0 || (*(u8 **)(target + 0x24))[0x46] != 5)
                continue;
            damage_record = func_00382348(target);
            if (damage_record != 0 && *damage_record <= 0.0f) continue;
            free_index = -1;
            /* v->targets[k] through the byte offset k << 2, as rac2's func_PAL_L00_003C7B10 (retail forms v + (k << 2) first). */
            for (k = 0; k < 4 && D_L01_001EEA80[i] != ((u8 **)((char *)vars + (k << 2)))[8]; k++) {
                if (((u8 **)((char *)vars + (k << 2)))[8] == 0) free_index = k;
            }
            if (k != 4) continue;
            if (free_index < 0) break;
            vars->targets[free_index] = D_L01_001EEA80[i];
            if (func_L01_0034E558(vars->targets[free_index], D_L01_001DD240, D_L01_001D66B0, 0, 0)) {
                D_L01_001DD25C++;
                func_003A52A0(5, 0, self);
                vars->target_timers[free_timer] = (func_00382498(0x14, 0x3C) * 5 + 2) / 6;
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
    if (v->sound_slot != -1) {
        u8 *rec = D_001A30B0 + (v->sound_slot << 7);
        if (*(u8 **)(rec + 0xDC) == self && rec[0xD0] != 0)
            func_003A4F28(v->sound_slot);
    }
    v->sound_slot = -1;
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
    Vars_00341910 *vars;
    s32 gun_level, j, free_timer, sparkle_color;
    f32 t;
    u8 *hero_base;

    vars = *(Vars_00341910 **)(self + 0x68);
    if (D_L01_001D6694 != 0) return;
    *(vu0_q *)(self + 0x10) = D_001A4C60;
    func_L01_004C93B0();
    if (D_L01_001D6694 == 0 && *(s32 *)((u8 *)&D_001A4C60 + 0x2544) != 0x74) {
        if (func_L01_004AA710(self, vars->sound_slot) == 0)
            vars->sound_slot = func_003A52A0(3, 4, self);
    } else if (func_L01_004AA710(self, vars->sound_slot) != 0) {
        stop_0033A4A8(self, vars);
    }
    gun_level = (D_L01_002C5600 + D_001425C0[0x16])->b;
    if (gun_level >= 4 && *(s16 *)(self + 0xAA) == 0xA5C && func_L13_004A9378() == 0.0f) {
        s32 saved_shield = D_L01_001DD298;
        D_L01_001DD298 = 0;
        if (func_L01_003415F8(gun_level)) {
            stop_0033A4A8(self, vars);
            func_003A52A0(2, 0, self);
            D_L01_001DD298 = 0;
            func_003C2880((Obj *)self);
            return;
        }
        D_L01_001DD298 = saved_shield;
    }
    t = func_L13_004A9378();
    if (func_L01_00343850(t) == 0 || D_L01_001DD25C == 0x28) {
        stop_0033A4A8(self, vars);
        D_L01_001DD25C = 0;
        func_L01_004C94B0();
        func_003A52A0(2, 0, self);
        D_L01_001DD298 = 0;
        func_003C2880((Obj *)self);
        return;
    }
    if (t != vars->last_points) {
        u8 *pd = D_00142DE0;
        *(s32 *)(pd + 0x58) += (s32)fabs_asm(vars->last_points - t) << 5;
        vars->last_points = t;
        vars->flash_frames = (D_L01_001DD294 * 5 + 2) / 6;
    }
    {
        f32 ratio = (f32)vars->flash_frames / (f32)((D_L01_001DD294 * 5 + 2) / 6);
        /* one func_0038DBD8 call per arm, as rac2's ctx->colour = FastTweenColor(...) in each arm; cross-jumping
           merges them into retail's single call. */
        if (gun_level >= 4) {
            vars->color = func_0038DBD8(0xA06565, 0x3030A0, ratio);
        } else if (gun_level == 3) {
            vars->color = func_0038DBD8(0x905020, 0x2040A0, ratio);
        } else if (gun_level == 2) {
            vars->color = func_0038DBD8(0x205020, 0x3030A0, ratio);
        } else if (gun_level == 1) {
            vars->color = func_0038DBD8(0x204090, 0xA04020, ratio);
        } else {
            vars->color = func_0038DBD8(0x202090, 0xA02020, ratio);
        }
    }
    func_0038CB00(&vars->flash_frames);
    sparkle_color = 0x4080FF;
    {
        hero_base = D_001A4BE0;
        func_0038CE20(&tmp, *(u8 **)(hero_base + 0x25C0) + 0xE0, 0.75f);
        vec_add_ab(self + 0x10, hero_base + 0x80, &tmp);
        func_003C2F58(*(s32 *)(hero_base + 0x25C0), 10, &v10);
    }
    if (gun_level >= 2) sparkle_color = 0xFF8040;
    for (j = 0; j < 8; j++) {
        if (D_L01_001E1950[j] == 0) {
            s32 life;
            Part_00341910 *o;
            life = (func_00382498(D_L01_001DD278, D_L01_001DD27C) * 5 + 2) / 6;
            func_00382760((f32 *)&p, D_L01_001DD260, func_00382538(), func_00382538());
            vec_add_ab(&p, &p, &v10);
            o = (Part_00341910 *)(D_L01_001E1950[j] = (s32)func_L01_0046CA28(&p, life, 2, 1));
            if (o) {
                Q_00341910 *hit_pos = &o->q;
                hit_pos->off[0] = o->pos[0] - *(f32 *)(self + 0x10);
                hit_pos->off[1] = o->pos[1] - *(f32 *)(self + 0x14);
                hit_pos->off[2] = o->pos[2] - *(f32 *)(self + 0x18);
                hit_pos->p4 = self;
                o->c4 = D_L01_001DD284 | sparkle_color;
                o->fC = D_L01_001DD280 * 210000.0f;
                o->b2 = D_L01_00221098[D_L01_001DD288][1];
                D_L01_001E1970[j] = life;
            }
            o = func_L01_0046CA28(&p, life, 2, 1);
            if (o) {
                Q_00341910 *hit_pos = &o->q;
                hit_pos->off[0] = o->pos[0] - *(f32 *)(self + 0x10);
                hit_pos->off[1] = o->pos[1] - *(f32 *)(self + 0x14);
                hit_pos->off[2] = o->pos[2] - *(f32 *)(self + 0x18);
                hit_pos->p4 = self;
                o->c4 = 0x307F7F7F;
                o->fC = D_L01_001DD280 * 210000.0f * 0.3f;
                o->b2 = D_L01_00221098[D_L01_001DD288][1];
            }
        } else if (func_0038CAD0(&D_L01_001E1970[j])) {
            D_L01_001E1950[j] = 0;
        }
    }
    func_0038CAD0(&vars->bolt_cooldown);
    free_timer = 0;
    {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (func_0038CB00(&vars->target_timers[i])) {
                vars->targets[i] = 0;
                free_timer = i;
            }
        }
    }
    if (func_L01_0040E050(&vars->zap_cooldown) && gun_level < 4) {
        Hit_00341910 dmg;
        vu0_v4 tmp2, hit_pos;
        s32 i, n;
        u8 *target;
        f32 *damage_record;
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
                target = D_L01_001EEA80[i];
                if (target[0x31] == 0 || target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD
                    || *(u8 **)(target + 0x24) == 0 || (*(u8 **)(target + 0x24))[0x46] != 5)
                    continue;
                damage_record = func_00382348(target);
                if (damage_record != 0) {
                    if (*damage_record <= 0.0f) continue;
                    func_0038CE20(&tmp2, self + 0xE0, damage_record[4]);
                    vec_add_ab(&p, target + 0x10, &tmp2);
                } else {
                    *(vu0_q *)&p = *(vu0_q *)(target + 0x10);
                }
                vec_sub_ab(&dmg, &p, self + 0x10);
                func_0038CF68(&dmg, &dmg, 1.0f);
                func_L01_00446978(target, &dmg);
                func_0038CE20(&tmp2, &dmg, D_L01_001DD248 * 0.3f);
                vec_add_ba(&hit_pos, self + 0x10, &tmp2);
                func_L01_00343658((vu0_q *)&hit_pos, vars->color);
                vars->zap_cooldown = 0.5f;
            }
        }
    }
    if (D_L01_001D6694 == 0 && gun_level >= 4 && vars->bolt_cooldown == 0) {
      hero_base = D_001A4BE0;
      if (hero_base[0x25ED] == 0 && *(s32 *)(hero_base + 0x1220) >= 0x13) {
        s32 i, n;
        u8 *target;
        f32 *damage_record;
        n = func_003D4D00(D_L01_001DD258, self + 0x10, 1, *(void **)(hero_base + 0x25C0), 0);
        if (n)
        for (i = 0; i < n; i++) {
            s32 free_index;
            s32 k;
            target = D_L01_001EEA80[i];
            if (target[0x31] == 0 || target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD
                || *(u8 **)(target + 0x24) == 0 || (*(u8 **)(target + 0x24))[0x46] != 5)
                continue;
            damage_record = func_00382348(target);
            if (damage_record != 0 && *damage_record <= 0.0f) continue;
            free_index = -1;
            /* v->targets[k] through the byte offset k << 2, as rac2's func_PAL_L00_003C7B10 (retail forms v + (k << 2) first). */
            for (k = 0; k < 4 && D_L01_001EEA80[i] != ((u8 **)((char *)vars + (k << 2)))[8]; k++) {
                if (((u8 **)((char *)vars + (k << 2)))[8] == 0) free_index = k;
            }
            if (k != 4) continue;
            if (free_index < 0) break;
            vars->targets[free_index] = D_L01_001EEA80[i];
            if (func_L01_0034E558(vars->targets[free_index], D_L01_001DD240, D_L01_001D66B0, 0, 0)) {
                D_L01_001DD25C++;
                func_003A52A0(5, 0, self);
                vars->target_timers[free_timer] = (func_00382498(0x14, 0x3C) * 5 + 2) / 6;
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

/* Draw callback of the shield: draws its arcs, shell and trails, and from level 2 a scrolling
   ring fan around it. */
void func_L01_003424B0(u8 *self) {
    V_00341C10 matrix[4];
    V_00341C10 down;
    u8 *vars;
    u8 *hero_base;
    f32 scroll;

    if (D_L01_001D6694 != 0) {
        return;
    }
    vars = *(u8 **)(self + 104);
    if (func_L01_00343850(func_L01_004C93D8_003424B0()) == 0) {
        return;
    }
    if (D_L01_001DD25C == 40) {
        return;
    }
    hero_base = D_001A4BE0;
    func_003C2F58(*(s32 *)(hero_base + 9664), 10, vars + 48);
    func_L01_00342640(self);
    func_L01_00342938(self);
    func_L01_00342D18(self);
    if ((D_001425D6[0] + D_L01_002C5600)->b < 2) {
        return;
    }
    scroll = *(f32 *)(vars + 64) + 0.1f;
    *(f32 *)(vars + 64) = scroll;
    if (7.0f <= scroll) {
        *(f32 *)(vars + 64) = scroll - 7.0f;
    }
    matrix[3].q = *(s128_00341C10 *)(vars + 48);
    matrix[3].f[3] = 1.0f;
    matrix[0].q = *(s128_00341C10 *)(*(u8 **)(hero_base + 9664) + 192);
    func_0038CE20(&down, hero_base + 736, -1.0f);
    func_0038CE90(&matrix[1], &matrix[0], &down);
    func_0038CF68(&matrix[1], &matrix[1], 1.0f);
    func_0038CE90(&matrix[2], &matrix[1], &matrix[0]);
    func_003D9740(matrix, 23, *(s32 *)(vars + 8) | 0x1F000000, 10, 1, *(f32 *)(vars + 64));
}
/* localdecomp:end func_L01_003424B0 */
