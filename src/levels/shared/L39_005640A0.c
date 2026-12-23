#include "common.h"

/* declared by functions of L39_00563DB8.c, which this file was cut from */
extern void func_L39_005640A0(u8 *);
extern void func_L39_00564498(u8 *);

/* localdecomp:start func_L39_005640A0 */
#include "vu0.h"
#include "structs/camera.h"

typedef struct { vu0_v4 v[4]; s32 col[4]; f32 uv[8]; unsigned long tag[4]; } P_5640A0;
typedef struct { f32 x, y, z; } V3_5640A0;
typedef struct { f32 s, t; } UV_5640A0;

__asm__(".extern D_L39_0024B500, 4");
__asm__(".extern D_L39_0024B504, 4");
__asm__(".extern D_L39_0024B508, 4");
__asm__(".extern D_L39_0024B50C, 4");
__asm__(".extern D_L39_0024B510, 4");
extern s32 D_L39_0024B500;
extern f32 D_L39_0024B504;
extern f32 D_L39_0024B508;
extern f32 D_L39_0024B50C;
extern s32 D_L39_0024B510;
extern s32 D_L39_00241118;
__asm__(".extern D_L39_00241118, 16");
extern struct GameCamera D_L39_0024DE80[];
extern V3_5640A0 D_L39_003CD7A0[];
extern vu0_v4 D_L39_00472610[];
extern UV_5640A0 D_L39_00473830[];
extern vu0_v4 D_L39_00474140[];
extern s16 D_L39_00474740[][4];

extern long func_L39_00589890(s32);
extern void func_003A9440(s32, unsigned long);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038C750(void);
extern void func_0038D028(void *, void *, void *);
extern void func_003D3A24(s32, void *, void *, void *, s32);
extern void func_003D2DA0(void *, void *, s32);

/* Draws the shield's sphere: transforms 290 vertices by a basis facing the camera and draws them
   as three strips, then draws 32 quads of a second layer. */
void func_L39_005640A0(u8 *moby)
{
    P_5640A0 s;
    vu0_v4 basis[4];
    vu0_v4 to_camera;
    vu0_v4 e;
    vu0_v4 out;
    s32 colors[290];
    u8 *pvars;
    s32 i;
    s32 j;
    s32 color;
    s32 ring_color;
    s32 k;
    V3_5640A0 *pv = D_L39_003CD7A0;
    V3_5640A0 *pv2;
    UV_5640A0 *puv;
    vu0_v4 *src;
    f32 inner_radius;
    f32 outer_radius;

    pvars = *(u8 **)(moby + 0x68);
    s.tag[1] = func_L39_00589890(D_L39_0024B500);
    s.tag[2] = 0xFF9000000260;
    s.tag[3] = 0x8000000044;
    s.tag[0] = 0;
    func_003A9440(0x47, 0x53001);
    basis[3] = *(vu0_v4 *)(pvars + 0x30);
    basis[3].w = 1.0f;
    vec_sub_ba(&to_camera, &D_L39_0024DE80[D_L39_00241118].position, &basis[3]);
    func_0038CF68(&basis[0], &to_camera, 1.0f);
    func_0038CE20(&e, *(u8 **)(pvars + 0x40) + 0x250, -1.0f);
    func_0038CE90(&basis[1], &basis[0], &e);
    func_0038CF68(&basis[1], &basis[1], 1.0f);
    func_0038CE90(&basis[2], &basis[1], &basis[0]);
    func_0038CE20(&basis[0], &basis[0], D_L39_0024B504);
    func_0038CE20(&basis[1], &basis[1], D_L39_0024B504);
    func_0038CE20(&basis[2], &basis[2], D_L39_0024B504);
    color = D_L39_0024B510 | *(s32 *)(pvars + 8);
    s.col[3] = color;
    s.col[2] = color;
    s.col[1] = color;
    s.col[0] = color;
    func_003A9440(6, func_L39_00589890(D_L39_0024B500));
    func_003A9440(0x42, 0x8000000044);
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260);
    func_003A9440(0x4A, 0);
    func_0038C750();
    src = D_L39_00472610;
    for (j = 0; j < 290; j++) {
        f32 x, y, z;
        func_0038D028(&out, src, basis);
        src++;
        x = out.x;
        y = out.y;
        z = out.z;
        pv->x = x;
        pv->y = y;
        pv->z = z;
        pv++;
        colors[j] = s.col[0];
    }
    pv2 = D_L39_003CD7A0;
    puv = D_L39_00473830;
    func_003D3A24(0x94, &pv2[0], &colors[0], &puv[0], 1);
    func_003D3A24(0x6D, &pv2[0x92], &colors[0x92], &puv[0x92], 1);
    func_003D3A24(0x24, &pv2[0xFE], &colors[0xFE], &puv[0xFE], 1);
    s.tag[1] = func_L39_00589890(0xB);
    s.tag[3] = 0x8000000048;
    inner_radius = D_L39_0024B508;
    outer_radius = inner_radius * D_L39_0024B50C;
    ring_color = *(s32 *)(pvars + 8) | 0x40000000;
    s.col[3] = 0;
    s.col[1] = ring_color;
    s.col[0] = ring_color;
    s.col[2] = 0;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 4; j++) {
            k = D_L39_00474740[i][j];
            if (j >= 2) {
                func_0038CE20(&s.v[j], &D_L39_00474140[k], outer_radius);
            } else {
                func_0038CE20(&s.v[j], &D_L39_00474140[k], inner_radius);
            }
        }
        s.uv[0] = 0.5f;
        s.uv[1] = 0.5f;
        s.uv[2] = 0.5f;
        s.uv[3] = 0.5f;
        s.uv[4] = 0.5f;
        s.uv[5] = 1.0f;
        s.uv[6] = 0.5f;
        s.uv[7] = 1.0f;
        func_003D2DA0(&s, basis, 0);
    }
}
/* localdecomp:end func_L39_005640A0 */

/* localdecomp:start func_L39_00564498 */
#include "vu0.h"
extern vu0_v4 D_L39_003CCF80_00564498[4][20];
extern s32 D_L39_0024D680_00564498[] __attribute__((section(".sdata")));
extern vu0_v4 D_L39_0024D640_00564498[] __attribute__((section(".sdata")));
extern u8 D_L39_00296818[];
__asm__(".extern D_L39_0024B518_00564498, 4");
extern f32 D_L39_0024B518_00564498;
__asm__(".extern D_L39_0024B51C_00564498, 4");
extern s32 D_L39_0024B51C_00564498;
__asm__(".extern D_L39_0024B520_00564498, 4");
extern s32 D_L39_0024B520_00564498;
__asm__(".extern D_L39_0024B524_00564498, 4");
extern s32 D_L39_0024B524_00564498;
__asm__(".extern D_L39_0024B528_00564498, 4");
extern f32 D_L39_0024B528_00564498;
__asm__(".extern D_L39_0024B52C_00564498, 4");
extern f32 D_L39_0024B52C_00564498;
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern void func_003C4C18(void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_0046CA28(void *, s32, s32, s32);
extern void func_L39_00564800(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Advances and draws the shield's four trails: each keeps up to 20 points, rotates and jitters
   its head with the length held near the shield radius, spawns sparkles at its tail and draws a
   ribbon. */
void func_L39_00564498(u8 *moby) {
    u8 *pvars;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    vu0_v4 *v;
    vu0_v4 *e;
    u8 *particle;
    f32 length;
    f32 limit;
    vu0_v4 trail[20];
    vu0_v4 center;
    vu0_v4 rotation;

    pvars = *(u8 **)(moby + 0x68);
    center = *(vu0_v4 *)(pvars + 0x30);
    for (i = 0; i < 4; i++) {
        D_L39_0024D680_00564498[i]++;
        if (D_L39_0024D680_00564498[i] >= 20) {
            D_L39_0024D680_00564498[i] = 20;
        }
        n = D_L39_0024D680_00564498[i] - 1;
        for (j = n; j > 0; j--) {
            D_L39_003CCF80_00564498[i][j] = D_L39_003CCF80_00564498[i][j - 1];
            vec_add_ab(&trail[n - j], &center, &D_L39_003CCF80_00564498[i][j]);
            trail[n - j].w = 0.05f;
        }
        v = D_L39_003CCF80_00564498[i];
        func_003C4840(&rotation, &D_L39_0024D640_00564498[i], 0.10471976f);
        func_0038D850(v, v, &rotation);
        func_003C4C18(v, 0.025f);
        length = func_0038CEA8(v);
        limit = D_L39_0024B518_00564498 * 1.1f;
        if (limit < length) {
            func_0038CE20(v, v, limit / length);
        } else {
            limit = D_L39_0024B518_00564498 * 0.9f;
            if (length < limit) {
                func_0038CE20(v, v, limit / length);
            }
        }
        vec_add_ab(&trail[n], &center, &D_L39_003CCF80_00564498[i][0]);
        trail[n].w = 0.05f;
        k = D_L39_0024D680_00564498[i] - 1;
        e = &trail[k];
        particle = func_L01_0046CA28(e, 2, 0, 1);
        if (particle != 0) {
            u8 *g;
            f32 t = D_L39_0024B528_00564498 * 210000.0f;
            *(s32 *)(particle + 4) = D_L39_0024B51C_00564498 | *(s32 *)(pvars + 8);
            *(f32 *)(particle + 0xC) = t;
            g = D_L39_00296818;
            particle[2] = *(*(u8 **)(g + 0xF8) + 1);
        }
        particle = func_L01_0046CA28(e, 2, 0, 1);
        if (particle != 0) {
            *(f32 *)(particle + 0xC) = D_L39_0024B528_00564498 * 0.15f * 210000.0f;
            *(s32 *)(particle + 4) = 0x407F7F7F;
        }
        func_L39_00564800(trail, 20, 14, 14, D_L39_0024B520_00564498, D_L39_0024B520_00564498 & 0xFFFFFF, D_L39_0024B524_00564498 | *(s32 *)(pvars + 8), D_L39_0024B524_00564498, 0, D_L39_0024D680_00564498[i] - 1, D_L39_0024D680_00564498[i], 0.02f, 0.07f, D_L39_0024B52C_00564498);
    }
}
/* localdecomp:end func_L39_00564498 */
