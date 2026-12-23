#include "common.h"

/* localdecomp:start func_L39_0054FE80 */
extern s32 *D_L39_00241120;
extern s32 D_L39_00240300;
extern s32 D_L39_00240304;
__asm__(".extern D_L39_00240300, 16");
__asm__(".extern D_L39_00240304, 16");
extern s32 D_001FC450[];
extern s32 D_L39_0024B0E8;
extern s32 D_L39_0024B0EC;
/* These PAL address names also occur in a native NTSC-U file for different data.
   The caller suffix distinguishes their relocations in that edition. */
extern s32 D_L39_0024B0F0_0054FE80;
extern s32 D_L39_0024B0F4_0054FE80;
extern s32 D_L39_0024B0F8_0054FE80;
extern s32 D_L39_0024B0FC_0054FE80;
extern s32 D_L39_0024B100_0054FE80;
extern s32 D_L39_0024B104_0054FE80;
extern s32 D_L39_0024B108_0054FE80;
extern s32 D_L39_0024B10C_0054FE80;
extern s32 D_L39_0024B110_0054FE80;
extern s32 D_L39_0024B114_0054FE80;
extern s32 D_L39_0024B118_0054FE80;
__asm__(".extern D_L39_0024B0E8, 4");
__asm__(".extern D_L39_0024B0EC, 4");
__asm__(".extern D_L39_0024B0F0_0054FE80, 4");
__asm__(".extern D_L39_0024B0F4_0054FE80, 4");
__asm__(".extern D_L39_0024B0F8_0054FE80, 4");
__asm__(".extern D_L39_0024B0FC_0054FE80, 4");
__asm__(".extern D_L39_0024B100_0054FE80, 4");
__asm__(".extern D_L39_0024B104_0054FE80, 4");
__asm__(".extern D_L39_0024B108_0054FE80, 4");
__asm__(".extern D_L39_0024B10C_0054FE80, 4");
__asm__(".extern D_L39_0024B110_0054FE80, 4");
__asm__(".extern D_L39_0024B114_0054FE80, 4");
__asm__(".extern D_L39_0024B118_0054FE80, 4");
extern void func_L01_00346668(f32 *, f32, f32, f32, f32);
extern void func_L01_004C5E28(void);
extern void func_003A9440(s32, unsigned long);
extern void func_003D1030(void);
extern long func_L39_00589890(s32);
extern void func_0038B4D0(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;

/* Draws the weapon scope overlay: with one local player it hands over to flux_scope_draw with
   the same point and four floats, and otherwise draws texture 0x46 mirrored into the four
   quarters of the screen. The second argument is unused. */
void func_L39_0054FE80(Vec4 *pos, s32 unused, f32 x, f32 y, f32 z, f32 w) {
    long tex0;

    if (*D_L39_00241120 == 1) {
        func_L01_00346668(pos->v, x, y, z, w);
        return;
    }
    func_L01_004C5E28();
    func_003A9440(0x4E, (long)(D_001FC450[2] >> 13) | 0x1000000L | 0x100000000L);
    func_0038B4D0(0, 0, (s32)(D_L39_00240300 * 0.5f), (s32)(D_L39_00240304 * 0.5f), 0, 0, 0x7F, 0x7F, 0x2F202020, func_L39_00589890(0x46));
    func_0038B4D0(D_L39_00240300, 0, -(s32)(D_L39_00240300 * 0.5f), (s32)(D_L39_00240304 * 0.5f), 0, 0, 0x7F, 0x7F, 0x2F202020, func_L39_00589890(0x46));
    func_0038B4D0(0, D_L39_00240304, (s32)(D_L39_00240300 * 0.5f), -(s32)(D_L39_00240304 * 0.5f), 0, 0, 0x7F, 0x7F, 0x2F202020, func_L39_00589890(0x46));
    func_0038B4D0(D_L39_00240300, D_L39_00240304, -(s32)(D_L39_00240300 * 0.5f), -(s32)(D_L39_00240304 * 0.5f), 0, 0, 0x7F, 0x7F, 0x2F202020, func_L39_00589890(0x46));
    if (*D_L39_00241120 == 1) {
        func_003A9440(0x42, (long)D_L39_0024B0F4_0054FE80 | ((long)D_L39_0024B0F8_0054FE80 << 2) | ((long)D_L39_0024B0FC_0054FE80 << 4) |
                                ((long)D_L39_0024B100_0054FE80 << 6) | 0x8000000000L);
        func_003D1030();
        tex0 = func_L39_00589890(D_L39_0024B0E8);
        func_0038B4D0(0, 0, (s32)(D_L39_00240300 * 0.5f), (s32)(D_L39_00240304 * 0.5f), 0, 0, 0xFF, 0xFF, D_L39_0024B0EC, tex0);
        func_0038B4D0(D_L39_00240300, 0, -(s32)(D_L39_00240300 * 0.5f), (s32)(D_L39_00240304 * 0.5f), 0, 0, 0xFF, 0xFF, D_L39_0024B0EC, tex0);
        func_0038B4D0(0, D_L39_00240304, (s32)(D_L39_00240300 * 0.5f), -(s32)(D_L39_00240304 * 0.5f), 0, 0, 0xFF, 0xFF, D_L39_0024B0EC, tex0);
        func_0038B4D0(D_L39_00240300, D_L39_00240304, -(s32)(D_L39_00240300 * 0.5f), -(s32)(D_L39_00240304 * 0.5f), 0, 0, 0xFF, 0xFF, D_L39_0024B0EC, tex0);
        func_003A9440(0x42, (long)D_L39_0024B0F4_0054FE80 | ((long)D_L39_0024B0F8_0054FE80 << 2) | ((long)D_L39_0024B0FC_0054FE80 << 4) |
                                ((long)D_L39_0024B100_0054FE80 << 6) | 0x8000000000L);
        func_003A9440(0x42, (long)D_L39_0024B104_0054FE80 | ((long)D_L39_0024B108_0054FE80 << 2) | ((long)D_L39_0024B10C_0054FE80 << 4) |
                                ((long)D_L39_0024B110_0054FE80 << 6) | 0x8000000000L);
        func_0038B4D0(0, 0, D_L39_00240300, D_L39_00240304, D_L39_0024B114_0054FE80, D_L39_0024B118_0054FE80,
                      D_L39_00240300 - 20, D_L39_00240304 - 20, D_L39_0024B0F0_0054FE80, func_L39_00589890(-7));
    }
    func_003A9440(0x4E, (long)(D_001FC450[2] >> 13) | 0x1000000L);
}
/* localdecomp:end func_L39_0054FE80 */

/* localdecomp:start func_L39_00550358 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00550358;

typedef struct {
    f32 x, y, z;
} V3_00550358;

typedef struct {
    u8 pad0[2];
    u8 flags;
    u8 kind;
    s32 w4;
    u32 target_uid;
    V3_00550358 pos;
    V3_00550358 dir;
} Out_00550358;

typedef struct {
    u8 pad0[0x3B0];
    V4_00550358 v3B0;
    u8 pad3C0[0x1180 - 0x3C0];
    V4_00550358 v1180;
    u8 pad1190[0x11A0 - 0x1190];
    V4_00550358 v11A0;
    u8 pad11B0[0x11C0 - 0x11B0];
    V4_00550358 v11C0;
    u8 pad11D0[0x122C - 0x11D0];
    s32 w122C;
    u8 pad1230[0x1250 - 0x1230];
    f32 f1250;
    u8 pad1254[0x12B0 - 0x1254];
    V4_00550358 v12B0;
    u8 pad12C0[0x1310 - 0x12C0];
    s32 w1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 b19E4;
    u8 pad19E5[0x1A08 - 0x19E5];
    u8 b1A08;
} G_00550358;

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    u8 pad34[0x3C - 0x34];
    G_00550358 *g;
} H_00550358;

typedef struct {
    u8 pad0[0x68];
    H_00550358 *h;
    u8 pad6C[0xD0 - 0x6C];
    V4_00550358 vD0;
} Obj_00550358;

extern u8 D_L39_004997E0[];
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern u32 *func_L39_0061D7B0(s32);

/* Fills a shot message of kind 8: the target UID (all ones for none), the start position and the
   aim direction of the shooter's shot. When the decoded hero byte is not 0x1D the position comes
   from the hero's vectors at +0x1180, +0x11A0 and +0x11C0 and flag 0x80 is set; otherwise it is
   point 0 of the moby. */
void func_L39_00550358(Obj_00550358 *moby, Out_00550358 *msg) {
    H_00550358 *pvars;
    G_00550358 *hero;
    V4_00550358 start;
    V4_00550358 tmp;
    s32 x;
    V3_00550358 *out_pos;

    pvars = moby->h;
    msg->target_uid = 0xFFFFFFFF;
    msg->w4 = -1;
    msg->flags |= 0x40;
    if (msg->kind != 8)
        return;
    if (pvars->g != 0 && ({
            u8 *p = &pvars->g->b19E4;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 i;

            if (*p == 0) {
                x = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)&tmp;
                for (i = 0; i < 40; i += 5) {
                    *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                }
                ((u32 *)&tmp)[0] ^= (u32)p;
                ((u32 *)&tmp)[1] ^= ((u32 *)&tmp)[0];
                x = ((u32 *)&tmp)[1];
            }
            x ^ 0x1D;
        }) == 0) {
        V4_00550358 b __attribute__((aligned(16)));
        V4_00550358 *q;

        start = pvars->g->v1180;
        hero = pvars->g;
        q = &hero->v11A0;
        func_0038CE20(&tmp, &hero->v11C0, -0.2f);
        func_0038CE20(&b, q, 0.1f);
        vec_add_ba(&start, &start, &b);
        vec_add_ab(&start, &start, &tmp);
        msg->flags |= 0x80;
    } else {
        func_003C2F58(moby, 0, &start);
    }
    out_pos = &msg->pos;
    out_pos->x = start.x;
    out_pos->y = start.y;
    out_pos->z = start.z;
    {
        G_00550358 *gg = pvars->g;

        if (gg != 0 && gg->b1A08 != 0) {
            func_0038CF68(&tmp, &moby->vD0, -1.0f);
            {
                V3_00550358 *dp = &msg->dir;

                dp->x = tmp.x;
                dp->y = tmp.y;
                dp->z = tmp.z;
            }
        } else if (gg != 0 && gg->w1310 != 0) {
            if (gg->w122C != 0) {
                u32 *e = func_L39_0061D7B0(pvars->w30);
                if (e != 0 && 1.0f <= pvars->g->f1250)
                    msg->target_uid = *e;
            }
            vec_sub_ba(&tmp, &pvars->g->v12B0, &start);
            func_0038CF68(&tmp, &tmp, 1.0f);
            if (func_0038CE68(&tmp, &pvars->g->v3B0) < 0.5f) {
                V4_00550358 *v = &pvars->g->v3B0;
                V3_00550358 *dp = &msg->dir;

                dp->x = v->x;
                dp->y = v->y;
                dp->z = v->z;
            } else {
                V3_00550358 *dp = &msg->dir;

                dp->x = tmp.x;
                dp->y = tmp.y;
                dp->z = tmp.z;
            }
        } else {
            func_0038CE20(&tmp, &moby->vD0, -1.0f);
            {
                V3_00550358 *dp = &msg->dir;

                dp->x = tmp.x;
                dp->y = tmp.y;
                dp->z = tmp.z;
            }
        }
    }
}
/* localdecomp:end func_L39_00550358 */
