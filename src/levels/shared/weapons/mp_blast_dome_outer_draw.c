#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} Local_51FC18;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* declared by functions of L39_0051F740.c, which this file was cut from */
extern void func_L39_005BC330(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L39_005203E0(char *);
extern void func_L39_00520630(char *);

/* localdecomp:start func_L39_005203E0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } V_005203E0 __attribute__((aligned(16)));
typedef struct {
    V_005203E0 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_005203E0;
extern s32 D_L39_0024A978;
extern s32 D_L39_0024A97C;
extern s32 D_L39_0024A980;
extern s32 D_L39_0024A984;
extern s32 D_L39_0024A988;
extern s32 D_L39_0024A98C;
extern s32 D_L39_0024A990;
extern f32 D_L39_0024A994;
__asm__(".extern D_L39_0024A978, 4");
__asm__(".extern D_L39_0024A97C, 4");
__asm__(".extern D_L39_0024A980, 4");
__asm__(".extern D_L39_0024A984, 4");
__asm__(".extern D_L39_0024A988, 4");
__asm__(".extern D_L39_0024A98C, 4");
__asm__(".extern D_L39_0024A990, 4");
__asm__(".extern D_L39_0024A994, 4");
extern s16 D_L39_0046FB30[][4][2];
extern V_005203E0 D_L39_0046F630_005203E0[];
extern f32 D_L39_0046FF30[][2];
extern unsigned long func_L39_00589890(int);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_003D2DA0(void *, void *, s32);
extern void func_L39_005BC330(void *, void *, s32);

/* Draws the outer shock dome of an explosion: 64 textured quads, scaled to twice the pvars
   radius, faded by the pvars alpha and aligned to the moby and the local up direction. */
void func_L39_005203E0(char *moby)
{
    S_005203E0 quad;
    V_005203E0 scale[3];
    V_005203E0 lift;
    char *pvars = *(char **)(moby + 0x68);
    s32 i;
    s32 j;
    s32 color;
    s32 k;

    quad.x78 = func_L39_00589890(D_L39_0024A98C);
    quad.x88 = D_L39_0024A978 | ((long)D_L39_0024A97C << 2) | ((long)D_L39_0024A980 << 4)
          | ((long)D_L39_0024A984 << 6) | ((long)D_L39_0024A988 << 32);
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 0;
    qzero(&scale[0]);
    qzero(&scale[1]);
    qzero(&scale[2]);
    scale[0].x = *(f32 *)(pvars + 0x10) * 2.0f;
    scale[1].y = *(f32 *)(pvars + 0x10) * 2.0f;
    scale[2].z = *(f32 *)(pvars + 0x10) * 0.25f;
    color = D_L39_0024A990 + (*(s32 *)(pvars + 0x24) << 24);
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    func_L39_005BC330(moby + 0x10, &lift, 1);
    func_0038CE20(&lift, &lift, 0.25f);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            k = D_L39_0046FB30[i][j][1];
            func_0038CE20(&quad.m[j], &D_L39_0046F630_005203E0[D_L39_0046FB30[i][j][0]], D_L39_0024A994);
            quad.uv[j][0] = D_L39_0046FF30[k][0];
            quad.uv[j][1] = D_L39_0046FF30[k][1];
            func_0038D000(&quad.m[j], &quad.m[j], scale);
            func_0038D000(&quad.m[j], &quad.m[j], moby + 0xC0);
            vec_add_ab(&quad.m[j], &quad.m[j], moby + 0x10);
            vec_add_ab(&quad.m[j], &quad.m[j], &lift);
        }
        func_003D2DA0(&quad, 0, 0);
    }
}
/* localdecomp:end func_L39_005203E0 */

/* localdecomp:start func_L39_00520630 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } V_00520630 __attribute__((aligned(16)));
typedef struct {
    V_00520630 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_00520630;
extern s32 D_L39_0024A978;
extern s32 D_L39_0024A97C;
extern s32 D_L39_0024A980;
extern s32 D_L39_0024A984;
extern s32 D_L39_0024A988;
extern s32 D_L39_0024A98C;
extern s32 D_L39_0024A990;
extern f32 D_L39_0024A994;
__asm__(".extern D_L39_0024A978, 4");
__asm__(".extern D_L39_0024A97C, 4");
__asm__(".extern D_L39_0024A980, 4");
__asm__(".extern D_L39_0024A984, 4");
__asm__(".extern D_L39_0024A988, 4");
__asm__(".extern D_L39_0024A98C, 4");
__asm__(".extern D_L39_0024A990, 4");
__asm__(".extern D_L39_0024A994, 4");
extern s16 D_L39_0046FB30[][4][2];
extern V_00520630 D_L39_0046F630[];
extern f32 D_L39_0046FF30[][2];
extern unsigned long func_L39_00589890(int);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_003D2DA0(void *, void *, s32);
extern void func_L39_005BC330(void *, void *, s32);

/* Draws the inner shock dome: like func_L39_005203E0, at half that width and a quarter of that
   height ratio. */
void func_L39_00520630(char *moby)
{
    S_00520630 quad;
    V_00520630 scale[3];
    V_00520630 lift;
    char *pvars = *(char **)(moby + 0x68);
    s32 i;
    s32 j;
    s32 color;
    s32 k;

    quad.x78 = func_L39_00589890(D_L39_0024A98C);
    quad.x88 = D_L39_0024A978 | ((long)D_L39_0024A97C << 2) | ((long)D_L39_0024A980 << 4)
          | ((long)D_L39_0024A984 << 6) | ((long)D_L39_0024A988 << 32);
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 0;
    qzero(&scale[0]);
    qzero(&scale[1]);
    qzero(&scale[2]);
    scale[0].x = *(f32 *)(pvars + 0x10);
    scale[1].y = *(f32 *)(pvars + 0x10);
    scale[2].z = *(f32 *)(pvars + 0x10) * 0.125f;
    color = D_L39_0024A990 + (*(s32 *)(pvars + 0x24) << 24);
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    func_L39_005BC330(moby + 0x10, &lift, 1);
    func_0038CE20(&lift, &lift, 0.25f);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            k = D_L39_0046FB30[i][j][1];
            func_0038CE20(&quad.m[j], &D_L39_0046F630[D_L39_0046FB30[i][j][0]], D_L39_0024A994);
            quad.uv[j][0] = D_L39_0046FF30[k][0];
            quad.uv[j][1] = D_L39_0046FF30[k][1];
            func_0038D000(&quad.m[j], &quad.m[j], scale);
            func_0038D000(&quad.m[j], &quad.m[j], moby + 0xC0);
            vec_add_ab(&quad.m[j], &quad.m[j], moby + 0x10);
            vec_add_ab(&quad.m[j], &quad.m[j], &lift);
        }
        func_003D2DA0(&quad, 0, 0);
    }
}
/* localdecomp:end func_L39_00520630 */

/* localdecomp:start func_L39_00520870 */
#include "vu0.h"

typedef struct {
    u8 p0[0x18];
    u8 *hit;
    s32 n1C;
    vu0_v4 pos;
    u8 p30[0x10];
    vu0_v4 nrm;
} C_00520870;

typedef struct {
    vu0_v4 dir;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 f1C;
    s32 w20;
    u8 p24[4];
    s32 w28;
} Q_00520870;

extern C_00520870 D_L39_0025F740;

extern f32 func_0038D160(f32, f32);
extern f32 func_L18_00457C10(f32, f32, f32 *, f32, f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038CEA8(void *);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern void *func_L39_005C5FC8(void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038D328(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CFB8(void *, void *, f32);
extern void func_L01_0040E790(void *, void *, void *);
extern void func_L39_005B8978(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern s32 func_0019D510(void);

/* Update of a homing projectile: steers its yaw and pitch towards the target point, flies with a
   random wobble and a smoke trail, and slides closer along its path when blocked. It explodes on
   a moby or surface and is removed when its time runs out or it leaves the world. Port of
   func_L18_00320C30 (src/levels/shared/L18_00320C30.c), the same code in level 18. */
void func_L39_00520870(u8 *moby) {
    u8 *pvars;
    vu0_v4 prev_pos;
    vu0_v4 bounce;
    vu0_v4 tmp;
    vu0_v4 forward;
    vu0_v4 to_target;
    s32 blocked;
    f32 dist;

    if (moby == 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    if (pvars == 0) {
        return;
    }
    bounce = (vu0_v4){0};
    bounce.z = 0.16000001f;
    *(f32 *)(moby + 0x2C) += (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) - *(f32 *)(moby + 0x2C)) * 0.060000002f;
    *(f32 *)(pvars + 0x38) += (1.2f - *(f32 *)(pvars + 0x38)) * 0.120000005f * 1.44f;
    vec_sub_ab(&to_target, pvars + 0x10, moby + 0x10);
    if (*(s32 *)(pvars + 0x34) < 0xCC) {
        f32 len;

        *(f32 *)(moby + 0xF8) = func_L18_00457C10(*(f32 *)(moby + 0xF8), func_0038D160(to_target.x, to_target.y), (f32 *)(pvars + 0x3C),
                                               0.037699115f, 0.0f, 0.0f);
        len = func_0038CED8(&to_target);
        *(f32 *)(moby + 0xF4) = func_L18_00457C10(*(f32 *)(moby + 0xF4), -func_0038D160(len, to_target.z), (f32 *)(pvars + 0x40),
                                               0.037699115f, 0.0f, 0.0f);
        vec_sub_ab(&to_target, pvars + 0x10, pvars + 0x20);
        len = func_0038CEA8(&to_target);
        if (len < 6.0f) {
            *(f32 *)(pvars + 0x44) *= len / 6.0f;
        } else {
            *(f32 *)(pvars + 0x44) += 0.120000005f;
        }
    }
    {
        {
            vu0_v4 q;
            vu0_v4 r;
            f32 h[16];

            func_00382760(&forward, *(f32 *)(pvars + 0x38), *(f32 *)(moby + 0xF8), -*(f32 *)(moby + 0xF4));
            r = (vu0_v4){0};
            r.x = func_L39_005B4410(-1.0f, 1.0f);
            r.y = func_L39_005B4410(-1.0f, 1.0f);
            r.z = func_L39_005B4410(-1.0f, 1.0f);
            q = r;
            func_0038CF68(&q, &q, func_L39_005B4410(0.1f, 0.2f) * 0.020000001f);
            func_0038CF68(&tmp, &forward, -func_L39_005B4410(0.002f, 0.020000001f));
            vec_add_ba(&q, &q, &tmp);
            func_0038CF68(&tmp, &forward, func_L39_005B4410(0.0f, 1.0f) * *(f32 *)(pvars + 0x38));
            vec_add_ab(&tmp, &tmp, moby + 0x10);
            {
                s32 life = (func_L39_005B43C8(0x1C, 0x28) * 5 + 2) / 6;

                func_L39_005C5FC8(&tmp, &q, 0x6F00AFFF, 0x100000FF, life, 0x28, func_L39_005B43C8(0x28, 0x46), 1);
            }
            prev_pos = *(vu0_v4 *)(moby + 0x10);
            vec_add_ba(pvars + 0x20, pvars + 0x20, &forward);
            *(f32 *)(pvars + 0x48) = func_0038DAB8(*(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x50));
            *(f32 *)(pvars + 0x4C) = func_0038DAB8(*(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x54));
            *(f32 *)(pvars + 0x48) = func_0038DAB8(*(f32 *)(pvars + 0x48), func_0038D0B0(*(f32 *)(pvars + 0x4C)) * 0.075f);
            if (0.7f < *(f32 *)(pvars + 0x44)) {
                *(f32 *)(pvars + 0x44) = 0.7f;
            }
            blocked = 0;
            for (;;) {
                q.y = *(f32 *)(pvars + 0x44) * func_0038D0B0(*(f32 *)(pvars + 0x48)) * func_0038D098(*(f32 *)(pvars + 0x4C));
                q.z = *(f32 *)(pvars + 0x44) * func_0038D098(*(f32 *)(pvars + 0x48)) * func_0038D098(*(f32 *)(pvars + 0x4C));
                q.x = q.w = 0.0f;
                func_0038D328(h, moby + 0xF0);
                func_0038D028(&q, &q, h);
                vec_add_ba(moby + 0x10, pvars + 0x20, &q);
                if (func_003D3CB0(&prev_pos, moby + 0x10, 6, *(void **)(pvars + 0x30), 0) != 0) {
                    dist = *(f32 *)(pvars + 0x44) * 0.7f;
                    *(f32 *)(pvars + 0x44) = dist;
                    blocked = 1;
                } else {
                    break;
                }
                if (!(0.1f < dist)) {
                    break;
                }
            }
            if (blocked) {
                *(f32 *)(moby + 0xF8) = func_0038D160(*(f32 *)(moby + 0x10) - prev_pos.x, *(f32 *)(moby + 0x14) - prev_pos.y);
                *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CF38(&prev_pos, moby + 0x10), *(f32 *)(moby + 0x18) - prev_pos.z);
                *(s32 *)(pvars + 0x3C) = 0;
                *(s32 *)(pvars + 0x40) = 0;
            }
        }
    }
    if (*(f32 *)(moby + 0x10) < 0.0f || *(f32 *)(moby + 0x14) < 0.0f || *(f32 *)(moby + 0x18) < 0.0f) {
        func_003C2880(moby);
        return;
    }
    {
        Q_00520870 rec;

        rec.owner = *(void **)(pvars + 0x30);
        rec.flags = 0x1030001;
        rec.f1C = *(f32 *)(pvars + 0x5C);
        rec.dir = forward;
        rec.w20 = 1;
        func_0038CFB8(&rec, &rec, 1.0f);
        rec.dir.z = 1.0f;
        rec.dir.w = 5627.9248f;
        rec.b18 = 3;
        rec.b19 = 3;
        rec.oclass = *(u16 *)(moby + 0xAA);
        rec.w28 = *(s32 *)(pvars + 0x60);
        if (func_003D3CB0(&prev_pos, moby + 0x10, 0, *(void **)(pvars + 0x30), &rec) != 0) {
            C_00520870 *cr = &D_L39_0025F740;

            if (cr->hit != 0) {
                if (cr->hit != *(u8 **)(pvars + 0x30) && *(s16 *)(cr->hit + 0xAA) != 0x1092) {
                    moby[0xBC] = 2;
                    *(vu0_v4 *)(moby + 0x10) = cr->pos;
                    func_L01_0040E790(&bounce, &forward, &cr->nrm);
                    func_0038CF68(&bounce, &bounce, 0.040000003f);
                    func_L39_005B8978(moby, &bounce, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 0, 15.0f, 1, 1, -1, 0,
                                      0x1010001);
                    func_003C2880(moby);
                    return;
                }
            } else if (cr->n1C > 0) {
                moby[0xBC] = 1;
                *(vu0_v4 *)(moby + 0x10) = cr->pos;
                func_L01_0040E790(&bounce, &forward, &cr->nrm);
                func_0038CF68(&bounce, &bounce, 0.040000003f);
                func_L39_005B8978(moby, &bounce, 0, 0.0f, *(f32 *)(pvars + 0x5C), 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 0, 15.0f, 1, 1,
                                  -1, 0, 0x1010001);
                func_003C2880(moby);
                return;
            }
        } else if (func_0038CAD0(pvars + 0x34) != 0) {
            func_003C2880(moby);
            return;
        }
    }
    if (*(s32 *)(pvars + 0x34) % 0x1B == 0) {
        if (func_0019D510() & 1) {
            *(f32 *)(pvars + 0x50) *= func_L39_005B4410(-0.7f, -1.5f);
        }
        if (func_0019D510() & 1) {
            *(f32 *)(pvars + 0x54) *= func_L39_005B4410(-0.6f, -1.6f);
        }
    }
}
/* localdecomp:end func_L39_00520870 */

#include "structs/moby.h"
/* localdecomp:start func_L39_005210A0 */
typedef struct Player_005210A0 Player_005210A0;
typedef union { vu0_v4 v; u32 w[4]; u8 b[16]; } Buf_005210A0;
typedef struct {
    u8 pad0[0x10];
    struct Moby *(*object)(void *);
    u8 pad14[0x20];
    void (*set)(void *,s32,s32,s32,s32);
} VTable_005210A0;
struct Player_005210A0 {
    u8 pad0[0x14];
    VTable_005210A0 *vtable;
    u8 pad18[0x2F4];
    s32 f30C;
    u8 pad310[0xA0];
    vu0_v4 v3B0;
    u8 pad3C0[0x64];
    s32 f424;
    u8 pad428[0x48];
    s32 f470;
    u8 pad474[0xDB8];
    struct Moby *target;
    u8 pad1230[0x10];
    vu0_v4 v1240;
    f32 f1250;
    u8 pad1254[0x5C];
    vu0_v4 v12B0;
    u8 pad12C0[0x50];
    s32 f1310;
    u8 pad1314[0x24];
    s32 f1338, f133C;
    u8 pad1340[0x6A4];
    u8 key;
    u8 pad19E5[0x22];
    u8 b1A07, b1A08;
    u8 pad1A09[0xB];
    u8 b1A14;
    u8 pad1A15[0x2B];
    u8 a1A40[0x10];
    u8 pad1A50[0xA79];
    u8 b24C9;
    u8 pad24CA[0x66];
    u8 *camera; void *sound;
};
typedef struct {
    vu0_v4 origin[2], direction;
    u8 pad30[0x10];
    vu0_v4 target_pos;
    s16 h50,h52;
    s32 sound;
    Player_005210A0 *player;
    u32 target_id;
    s16 h60,h62,h64,h66;
    s32 f68,counter;
    struct Moby *target;
} P_005210A0;
typedef struct {
    u8 pad0[0x2C];
    u32 target_id;
    f32 point[3], normal[3];
    u8 pad48[8];
} Hit_005210A0;
typedef struct { u8 pad0[0x21]; s8 b21; u8 pad22[0x30 - 0x22]; f32 f30; u8 pad34[0x80 - 0x34]; } Cfg_005210A0;
extern u8 D_L39_004997E0[];
extern u8 D_L39_004701E0[];
extern Cfg_005210A0 D_L39_0049C890[];
extern vu0_v4 D_L39_0025F760;
extern f32 D_L39_0024A9A0,D_L39_0024A9B0;
__asm__(".extern D_L39_0024A9A0, 4");
__asm__(".extern D_L39_0024A9B0, 4");
extern void func_L39_0061C4D0(void *,void *);
extern void func_L01_00444F38(void *,s32,s32,s32,s32);
extern void func_0038D000(void *,void *,void *);
extern void func_0038CF68(void *,void *,f32);
extern void func_0038CE20(void *,void *,f32);
extern void func_0038CC88(void *,void *,s32);
extern s32 func_L39_005FFD20(void *,void *,s32,f32);
extern void func_L01_003F6F20(s32,void *,u32,void *,s32,s32,s32,f32,f32,f32,f32,f32,f32,f32);
extern f32 func_0038CE68(void *,void *);
extern struct Moby *func_L39_006472D0(void *,void *,void *,f32,f32,f32,f32,f32,s32);
extern u8 *func_00382348(void *);
extern s32 func_L39_00639D90(void *);
extern u32 func_0038DBD8(u32,u32,f32);
extern f32 func_0038CF00(void *,void *);
extern u32 func_L39_0061D780(void *);
extern s32 func_L39_006732D0(void *,s32,s32,void *);
extern s32 func_L39_00673498(void *,s32);
extern void func_L39_00621D60(void *,s32);
extern void func_003C3A10(void *,s32,s32,s32);
extern s32 func_L01_003F2058(void *,void *);
extern void *func_L39_0061D1D8(u32);
extern void func_L39_005F33E0(s32,s32,void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_0038CEA8(void *);
extern s32 func_L39_00648AE0(void *,s32);
extern void func_L39_00533790(void *,void *,void *,void *,s32,s32,f32);
extern void func_L39_00521FE0(void *);
extern void func_L01_00404A10(void (*)(void *),void *);
extern void func_L39_00521BC0();
extern void func_L39_00622288(void *);
extern void func_L01_003F2278(s32,void *);
extern s32 func_L01_003F1FC0(s32,void *);
#define DECODE_005210A0(out, keyp, buf) DECODE_TO_005210A0(out, keyp, buf, (buf).b)
#define DECODE_TO_005210A0(out, keyp, buf, dst) { \
    u8 *key = (keyp); u8 *dst_; s32 n_, k_, m_, i_; \
    if (*(key) == 0) out = 0; \
    else { \
        n_ = *(key); m_ = n_ + 1; k_ = ((s32)(key) - n_) & 7; \
        dst_ = (dst); \
        for (i_ = 0; i_ < 40; i_ += 5) *dst_++ = D_L39_004997E0[m_ + ((k_ + i_) & 7) * 255]; \
        (buf).w[0] ^= (u32)(key); \
        (buf).w[1] ^= (buf).w[0]; \
        out = (buf).w[1]; \
    } }

/* Returns the table entry for weapon id, or the entry it links to when the player has that
   weapon upgraded. */
static __inline__ Cfg_005210A0 *cfg_005210A0(void *player, s32 id) {
    return func_L39_00648AE0(player, id) ? &D_L39_0049C890[D_L39_0049C890[id].b21] : &D_L39_0049C890[id];
}

/* Adds a reticle marker for the player, if he is local. */
static __inline__ void sprite_005210A0(Player_005210A0 *player, void *self, u32 color, void *pos, s32 id, f32 scale) {
    if (player->b1A14) func_L01_003F6F20(player->b24C9, self, color, pos, id, -1, 4, scale, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
}

/* Update of a twin-barreled multiplayer gun held by a player: aims from the stick or the lock-on
   target, draws the reticle, and on the fire input shoots from alternate barrels with rumble,
   sound and muzzle flash. */
void func_L39_005210A0(struct Moby *moby) {
    Buf_005210A0 a;
    vu0_v4 muzzle_b;
    Buf_005210A0 c;
    Hit_005210A0 hit;
    vu0_v4 muzzle_pos, aim;
    struct Moby *target;
    struct Moby *hit_moby;
    u8 *target_data;
    void *handle;
    s32 fire_state;
    s32 locked;
    s32 eight;
    vu0_v4 *direction;
    vu0_v4 *direction2;
    u8 *cb;
    vu0_v4 *second;
    Vec4f *right;
    P_005210A0 *pvars = moby->pvar;
    Player_005210A0 *player;
    u32 decoded;
    f32 lock_blend;
    f32 f;
    f32 d;
    if ((u8)moby->state == 0) {
        moby->pad_30[0] = 0xFF;
        pvars->sound = -1;
        pvars->h52 = 0;
        moby->state = 1;
        func_L39_0061C4D0(moby, &pvars->player);
        pvars->h66 = 1;
    }
    player = pvars->player;
    DECODE_005210A0(decoded, &player->key, a);
    second = &pvars->origin[1];
    right = &moby->matrix[1];
    if ((decoded ^ 1) == 0) player->vtable->set(player, 0x1D, 1, 0, 1);
    if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) func_L01_00444F38(moby, 1, 0, 2, 0);
    target = 0;
    func_0038D000(&a.v, &D_L39_0024A9A0, moby->matrix);
    vec_add_ab(&a.v, &a.v, &moby->position);
    pvars->origin[0] = a.v;
    func_0038D000(&muzzle_b, &D_L39_0024A9B0, moby->matrix);
    eight = 8; /* FAKEMATCH: stand-in operand for the constant 8 in the status and counter tests (permuter) */
    vec_add_ab(&muzzle_b, &muzzle_b, &moby->position);
    pvars->origin[1] = muzzle_b;
    direction = &pvars->direction;
    func_0038CF68(direction, right, -1.0f);
    if (player->f1310) {
        func_0038CC88(&c.v, pvars->h64 ? second : &pvars->origin[0], 0x10);
        vec_sub_ab(&pvars->direction, &player->v12B0, &c.v);
        if (player->f1250 > 0.8f) {
            sprite_005210A0(player, moby, func_L39_005FFD20(&player->f1338, &player->f133C, 1, 150.0f), 0, 0x56, 0.7f);
            target = player->target;
        } else {
            sprite_005210A0(player, moby, func_L39_005FFD20(&player->f1338, &player->f133C, 0, 150.0f), 0, 0x56, 0.7f);
            if (func_0038CE68(direction, right) > 0.0f) func_0038CF68(direction, player->camera + 0x200, 20.0f);
            else func_0038CF68(direction, direction, 20.0f);
        }
    } else {
        direction2 = direction; /* FAKEMATCH: second name for direction, read before the store (permuter) */
        pvars->direction = player->v3B0;
        func_0038CF68(direction2, direction, 20.0f);
        target = func_L39_006472D0(player, pvars, direction, 0.05235988f, 0.05235988f, 35.0f, 0.7853982f, 0.6108652353286743f, 1);
    }
    if (player->b1A08) {
        func_0038CF68(direction, right, -20.0f);
        target = 0;
    }
    if (target) {
        pvars->target_pos = *(vu0_v4 *)&target->position;
        target_data = func_00382348(target);
        cb = c.b; /* FAKEMATCH: decode destination taken before the target_data test (permuter) */
        if (target_data) {
            func_0038CE20(&c.v, &target->matrix[2], *(f32 *)(target_data + 0x10));
            vec_add_ab(&pvars->target_pos, &pvars->target_pos, &c.v);
        }
        DECODE_TO_005210A0(decoded, &player->key, c, cb);
        if ((decoded ^ 0x1D) != 0) {
            lock_blend = (player->f1250 - 0.8f) / 0.19999999f;
            if (lock_blend > 1.0f) lock_blend = 1.0f;
            else if (lock_blend < 0.0f) lock_blend = 0.0f;
            locked = func_L39_00639D90(player);
            {
            register s32 col __asm__("$16");
            register void *tpos __asm__("$22");
            register void *arg __asm__("$5");
            if (locked) col = func_0038DBD8(0xFF0FFFFF, 0xFF0F0FFF, lock_blend);
            else col = 0xFF0F0FFF;
            arg = &pvars->target_pos;
            tpos = arg;
            /* FAKEMATCH: tpos (not arg) as the argument: arg is already $5, so passing it emits a dead $5 = $5 copy;
             * that one extra insn grows gcse's expression hash table (371 -> 373 buckets) and rotates the spill slots */
            f = func_0038CF00(player->camera, tpos) / 150.0f;
            sprite_005210A0(player, moby, col, tpos, 0x26, fabs_asm(0.9f - f * 0.65f));
            }
            if (locked) {
                if (target_data) {
                d = func_0038CF00(pvars, &pvars->target_pos);
                func_0038CE20(&c.v, &player->v1240, (d / 1.4000001f) * 0.8f);
                vec_add_ab(&pvars->target_pos, &pvars->target_pos, &c.v);
            }
                func_0038CC88(&c.v, pvars->h64 ? second : &pvars->origin[0], 0x10);
                vec_sub_ba(&pvars->direction, &pvars->target_pos, &c.v);
                func_0038CF68(&pvars->direction, &pvars->direction, 20.0f);
                pvars->target_id = func_L39_0061D780(target);
                pvars->target = target;
            } else {
                if (target_data) {
                d = func_0038CF00(pvars, &pvars->target_pos);
                func_0038CE20(&c.v, &player->v1240, (d / 1.4000001f) * 0.8f);
                vec_add_ab(&pvars->target_pos, &pvars->target_pos, &c.v);
            }
                func_0038CC88(&c.v, pvars->h64 ? second : &pvars->origin[0], 0x10);
                vec_sub_ba(&pvars->direction, &pvars->target_pos, &c.v);
                func_0038CF68(&pvars->direction, &pvars->direction, 20.0f);
                pvars->target_id = func_L39_0061D780(target);
                pvars->target = target;
            }
        } else {
            func_0038CC88(&c.v, pvars->h64 ? second : &pvars->origin[0], 0x10);
            vec_sub_ba(&pvars->direction, &pvars->target_pos, &c.v);
            func_0038CF68(&pvars->direction, &pvars->direction, 20.0f);
            pvars->target_id = func_L39_0061D780(target);
            pvars->target = target;
        }
    } else {
        pvars->target = 0;
        pvars->target_id = 0xFFFFFFFF;
    }
    /* FAKEMATCH: colour (dead here) reused for the status result, a stand-in for a separate local (permuter) */
    fire_state = func_L39_006732D0(player->a1A40, 0, 1, &hit);
    if (((u8)func_L39_00673498(player->a1A40, 0) && player->f470 >= 19) || fire_state == eight || fire_state == 4) {
        /* FAKEMATCH: 17 pinned to $a0 (statement-expression pin), as in retail */
        pvars->h50 = ({ register s32 k __asm__("$4") = 17; k; });
        /* FAKEMATCH: h52 loaded into a $v1 pin (block scope; costs no extra insn) */
        { register s16 t __asm__("$3") = pvars->h52; pvars->h52 = t + 1; }
        /* FAKEMATCH: barrier keeps sh 0x52 before sw 0x6c, so the 0x6c store goes into the bne delay slot */
        __asm__ volatile("");
        pvars->counter = 0;
        if (fire_state == eight) {
            func_L39_00621D60(player, -1);
            moby->anim_speed = 3.0f;
            if (moby->cur_seq != 2) func_003C3A10(moby, 2, 0, 0);
            moby->anim_speed = 3.0f;
            pvars->h66 = 1;
            pvars->sound = func_L01_003F2058(D_L39_004701E0, player->sound);
            hit_moby = 0;
            if (hit.target_id != 0xFFFFFFFF) {
                handle = func_L39_0061D1D8(hit.target_id);
                if (handle) hit_moby = (*(VTable_005210A0 **)((u8 *)handle + 0x14))->object(handle);
            }
            func_0038CC88(&muzzle_pos, pvars->h64 ? second : &pvars->origin[0], 0x10);
            pvars->h64 = !pvars->h64;
            if (hit_moby) {
                aim.x = hit.point[0]; aim.y = hit.point[1]; aim.z = hit.point[2]; aim.w = 0.0f;
                vec_add_ab(&aim, &aim, &hit_moby->position);
                vec_sub_ab(&c.v, &aim, &muzzle_pos);
                func_0038CF68(&c.v, &c.v, 1.4000001f);
            } else {
                c.v.x = hit.normal[0]; c.v.y = hit.normal[1]; c.v.z = hit.normal[2]; c.v.w = 0.0f;
                func_0038CE20(&aim, right, -1.0f);
                func_0038CF68(&c.v, &c.v, 1.0f);
                if (func_0038CE68(&c.v, &aim) < 0.866f) c.v = aim;
                func_0038CE20(&c.v, &c.v, 1.4000001f);
            }
            func_L39_005F33E0(3, 0, moby);
            if (func_003D3CB0(&moby->position, &muzzle_pos, 0, (void *)({ register Player_005210A0 *pl __asm__("$3") = pvars->player; pl->f424; }), 0)) {
                vec_sub_ba(&aim, &D_L39_0025F760, &moby->position);
                f = func_0038CEA8(&aim);
                func_0038CF68(&aim, &aim, f - 0.05f);
                vec_add_ab(&muzzle_pos, &aim, &moby->position);
                func_0038CF68(&c.v, right, -1.4000001f);
            }
            func_L39_00533790(moby, player, &muzzle_pos, &c.v, 0x10001, 1, cfg_005210A0(player, 1)->f30);
            func_L01_00404A10(func_L39_00521FE0, moby);
            func_L39_00521BC0(moby);
        } else if (fire_state == 4 && pvars->h66 == 1) {
            func_L39_005F33E0(4, 0, moby);
            pvars->h66 = 0;
        }
    } else {
        pvars->counter++;
        if (player->f30C >= 13 && pvars->counter >= eight) func_L39_00622288(player);
        if (pvars->counter >= 18) pvars->h66 = 1;
        if (pvars->h50 <= 0) pvars->h52 = 0;
    }
    if (fire_state != eight || !player->b1A07) {
        if (pvars->sound >= 0) {
            func_L01_003F2278(pvars->sound, player->sound);
            pvars->sound = -1;
        }
    }
    if (pvars->sound > 0 && !func_L01_003F1FC0(pvars->sound - 1, player->sound)) pvars->sound = -1;
}
/* localdecomp:end func_L39_005210A0 */

/* localdecomp:start func_L39_00521BC0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00521BC0;
typedef struct {
    V4_00521BC0 v0;
    V4_00521BC0 v10;
    u8 pad20[0x44];
    s16 s64;
} D_00521BC0;
typedef struct {
    u8 pad0[0x68];
    D_00521BC0 *p68;
    u8 pad6C[0x64];
    V4_00521BC0 vD0;
    V4_00521BC0 vE0;
} O_00521BC0;
typedef struct {
    u8 pad0[0xD4];
    u8 *pD4;
} G_00521BC0;
extern f32 func_L39_005B4468(f32, f32);
extern s32 func_L39_005B4398(s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern G_00521BC0 D_L39_00296818;
extern u8 D_L39_00242930[] __attribute__((section(".sdata")));

/* Sets d to s plus a random offset on each axis, between lo and 0.15. */
static __inline__ void jitter_00521BC0(V4_00521BC0 *out, V4_00521BC0 *base, f32 low) {
    out->x = base->x + func_L39_005B4468(low, 0.15f);
    out->y = base->y + func_L39_005B4468(low, 0.15f);
    out->z = base->z + func_L39_005B4468(low, 0.15f);
}

/* Spawns the muzzle flash of the twin gun: nine pairs of flame particles stepping along the
   barrel that fired. */
void func_L39_00521BC0(O_00521BC0 *moby) {
    D_00521BC0 *pvars = moby->p68;
    V4_00521BC0 pos;
    V4_00521BC0 offset;
    V4_00521BC0 step;
    V4_00521BC0 pt;
    f32 size;
    f32 big;
    f32 glow;
    f32 zero;
    s32 i;
    s32 c;
    u8 *particle;

    if (pvars->s64 != 0) {
        pos = pvars->v0;
    } else {
        pos = pvars->v10;
    }
    size = 0.2f;
    func_0038CE20(&offset, &moby->vD0, -0.1f);
    vec_add_ab(&pos, &pos, &offset);
    func_0038CE20(&step, &moby->vE0, 0.15f);
    vec_add_ab(&pos, &pos, &step);
    func_0038CE20(&step, &moby->vE0, -0.033333335f);
    for (i = 8; i >= 0; i--) {
        zero = 0.0f;
        glow = 262500.0f;
        big = 210000.0f;
        jitter_00521BC0(&pt, &pos, zero);
        c = func_L39_005B4398(0xFF);
        func_L01_0046FB40(&pt, D_L39_00242930, 3, 0x808080, c, 0x7F, 0x7F, size * big, size * big, zero, 1);
        particle = func_L01_0046FB40(&pos, D_L39_00242930, 3, 0x203080, c, 0x10, 0x10, glow, glow, zero, 1);
        if (particle != 0) {
            particle[2] = *D_L39_00296818.pD4;
        }
        vec_add_ab(&pos, &pos, &step);
    }
}
/* localdecomp:end func_L39_00521BC0 */

/* localdecomp:start func_L39_00521DE8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00521DE8;
typedef struct {
    u8 pad0[0x23A0];
    V4_00521DE8 v23A0;
} T_00521DE8;
typedef struct {
    V4_00521DE8 v0;
    V4_00521DE8 v10;
    u8 pad20[0x38];
    T_00521DE8 *p58;
    u8 pad5C[8];
    s16 s64;
} D_00521DE8;
typedef struct {
    u8 pad0[0x10];
    V4_00521DE8 v10;
    u8 pad20[0x48];
    D_00521DE8 *p68;
    u8 pad6C[0x54];
    V4_00521DE8 mC0;
    V4_00521DE8 vD0;
} O_00521DE8;
typedef struct {
    V4_00521DE8 v[4];
    s32 c[4];
    s32 f50;
    s32 f54;
    s32 f58;
    f32 f5C;
    f32 f60;
    s32 f64;
    f32 f68;
    f32 f6C;
    u8 pad70[0x20];
    V4_00521DE8 v90;
} P_00521DE8;
extern f32 func_L39_005B4410(f32, f32);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038D000(void *, void *, void *);
extern void func_003D2DA0(void *, void *, s32);

/* Draws a flash quad at the barrel that fired, facing the player's point at +0x23A0 (probably
   the camera) with a random size. */
void func_L39_00521DE8(void *moby_ptr) {
    O_00521DE8 *moby = moby_ptr;
    D_00521DE8 *pvars = moby->p68;
    T_00521DE8 *player = pvars->p58;
    V4_00521DE8 matrix[4];
    P_00521DE8 quad;
    f32 width, length;
    s32 i;
    vu0_q qa, qb;

    width = func_L39_005B4410(0.75f, 0.95f);
    length = func_L39_005B4410(2.0f, 2.5f);
    matrix[0] = moby->vD0;
    vec_sub_ba(&matrix[1], &player->v23A0, &moby->v10);
    func_0038CE90(&matrix[2], &matrix[1], &matrix[0]);
    func_0038CF68(&matrix[2], &matrix[2], width);
    func_0038CF68(&matrix[0], &matrix[0], length);
    matrix[0].w = 0.0f;
    matrix[1].w = 0.0f;
    matrix[2].w = 0.0f;
    func_003D93B0(&quad, 0x3F, 1, 0x80);
    quad.f50 = 0;
    quad.f54 = 0;
    quad.f58 = 0;
    quad.f5C = 1.0f;
    quad.f60 = 1.0f;
    quad.f64 = 0;
    quad.f68 = 1.0f;
    quad.f6C = 1.0f;
    for (i = 0; i < 4; i++) {
        qzero(&quad.v[i]);
        if (i < 2) {
            quad.v[i].x = 0.0f;
        } else {
            quad.v[i].x = 1.0f;
        }
        quad.v[i].y = 0.0f;
        if (i & 1) {
            quad.v[i].z = 1.0f;
        } else {
            quad.v[i].z = -1.0f;
        }
        quad.v[i].w = 1.0f;
        quad.c[i] = 0x7FFFFFFF;
    }
    *(u128_t *)&quad.v90 = 0;
    quad.v90.y = -2.0f;
    func_0038D000(&matrix[3], &quad.v90, &moby->mC0);
    if (pvars->s64 != 0) {
        __asm__ __volatile__("lqc2 $vf2, %0" : : "m"(pvars->v0));
    } else {
        __asm__ __volatile__("lqc2 $vf2, %0" : : "m"(pvars->v10));
    }
    __asm__ __volatile__(
        "lqc2 $vf1, %0\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, %0\n"
        : : "m"(matrix[3]) : "memory");
    matrix[3].w = 1.0f;
    func_003D2DA0(&quad, matrix, 0);
}
/* localdecomp:end func_L39_00521DE8 */
