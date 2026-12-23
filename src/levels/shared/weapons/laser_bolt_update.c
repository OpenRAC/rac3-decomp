#include "common.h"

/* localdecomp:start func_L07_003CAF20 */
#include "vu0.h"
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_L07_003CC1C0(void *);
extern void func_L05_003CAE70(void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L07_003CB1F8(void *);
extern u8 D_L07_001D66B0[8];
typedef struct { u8 *g; s32 pad; f32 v[4]; } S_003CAF20;
extern S_003CAF20 D_L07_001E8C18;

static __inline__ void step_003CAF20(vu0_v4 *out, u8 *pos, u8 *vel) {
    if (*(f32 *)(vel + 0x20) < func_0038CEA8(vel)) {
        vec_add_ab(out, pos, vel);
    } else {
        func_0038CF68(out, vel, *(f32 *)(vel + 0x20));
        vec_add_ab(out, out, pos);
    }
}

/* Update of the bolt: moves it, tests the path ahead for a hit (with damage and impact effects,
   timing its remaining life to the hit point), queues its ribbon draw and removes it when its
   time is up or it leaves the world. */
void func_L07_003CAF20(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 old;
    vu0_v4 next_pos;
    u8 damage[0x30] __attribute__((aligned(16)));
    void *owner;
    u8 *hit_moby;
    s32 hit;
    s32 frames;
    f32 travel_time;

    old = *(vu0_v4 *)(moby + 0x10);
    if (moby[0x20] == 0) {
        if (func_L01_004561B8(moby) == 0) {
            vec_add_ab(moby + 0x10, moby + 0x10, vars);
        }
        if (func_0038CAD0(vars + 0x24) != 0) {
            func_003C2880(moby);
            return;
        }
        if (*(s32 *)(vars + 0x30) == 0) {
            step_003CAF20(&next_pos, moby + 0x10, vars);
            func_L01_00446760(damage, moby, 0x10001, *(f32 *)(vars + 0x34), D_L07_001D66B0);
            *(s32 *)(damage + 0x28) = *(s32 *)(vars + 0x44);
            owner = *(void **)(moby + 0xB8);
            func_L01_004CB320();
            hit = func_003D3CB0(moby + 0x10, &next_pos, 0x10, owner, damage);
            if (hit != 0) {
                hit_moby = D_L07_001E8C18.g;
                if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                    hit_moby[0x20] = 4;
                }
            }
            func_L01_004CB358();
            if (hit != 0) {
                *(s32 *)(vars + 0x30) = 1;
                *(vu0_v4 *)(vars + 0x10) = *(vu0_v4 *)D_L07_001E8C18.v;
                travel_time = func_0038CF00(moby + 0x10, vars + 0x10) / func_0038CEA8(vars);
                frames = ((s32)travel_time * 5 + 2) / 6;
                *(s32 *)(vars + 0x24) = frames;
                *(f32 *)(vars + 0x28) = 1.0f / frames;
                if (D_L07_001E8C18.g == 0) {
                    func_L07_003CC1C0(moby);
                } else {
                    func_L05_003CAE70(vars + 0x10);
                }
            }
        }
        func_L01_00404A10(func_L07_003CB1F8, moby);
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10) ||
        *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14) ||
        *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L07_003CAF20 */

/* localdecomp:start func_L07_003CB1F8 */
#include "vu0.h"

typedef struct { f32 u, v; } UV_003CB1F8;
typedef struct { vu0_v4 p[4]; s32 c[4]; UV_003CB1F8 uv[4]; u8 p70[0x20]; } Q_003CB1F8;
typedef struct {
    vu0_v4 velocity;
    vu0_v4 hit_point;
    f32 len;
    s32 frames_left;
    f32 alpha_per_frame;
    f32 scroll;
    s32 has_hit;
} S_003CB1F8;
typedef struct {
    vu0_v4 pos;
    u8 pad[0x460 - 0x10];
} E_003CB1F8;

extern s32 D_L07_001D52F0;
__asm__(".extern D_L07_001D52F0, 16");
extern E_003CB1F8 D_L07_001E1EC0[];
__asm__(".extern D_L07_001DE668, 4");
__asm__(".extern D_L07_001DE66C, 4");
__asm__(".extern D_L07_001DE670, 4");
__asm__(".extern D_L07_001DE674, 4");
__asm__(".extern D_L07_001DE678, 4");
__asm__(".extern D_L07_001DE67C, 4");
__asm__(".extern D_L07_001DE680, 4");
__asm__(".extern D_L07_001DE684, 4");
__asm__(".extern D_L07_001DE688, 4");
extern s32 D_L07_001DE668;
extern s32 D_L07_001DE66C;
extern s32 D_L07_001DE670;
extern s32 D_L07_001DE674;
extern f32 D_L07_001DE678;
extern s32 D_L07_001DE67C;
extern s32 D_L07_001DE680;
extern s32 D_L07_001DE684;
extern s32 D_L07_001DE688;

extern void func_003D93B0(void *, s32, s32, s32);
extern void func_003D2DA0(void *, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);

/* Draw callback of the bolt: draws it as scrolling camera-facing ribbon quads in two layers,
   fading as its life runs out and ending at the hit point once it has hit. */
void func_L07_003CB1F8(void *moby_ptr)
{
    u8 *moby = moby_ptr;
    S_003CB1F8 *vars = *(S_003CB1F8 **)(moby + 0x68);
    Q_003CB1F8 quad;
    vu0_v4 start;
    vu0_v4 tip;
    vu0_v4 along;
    vu0_v4 t0, t1, t2, t3, t4, t5, t6, t7;
    vu0_v4 from_camera;
    vu0_v4 side;
    vu0_v4 g;
    vu0_v4 h;
    vu0_v4 k;
    f32 alpha;
    s32 i;

    if (moby == 0) return;
    if (moby[0x20] == 0xFE) return;
    if (moby[0x20] == 0xFD) return;
    if (vars == 0) return;

    start = *(vu0_v4 *)(moby + 0x10);
    if (vars->has_hit != 0) {
        tip = vars->hit_point;
        vec_sub_ab(&along, &tip, &start);
    } else {
        func_0038CF68(&along, vars, vars->len);
        vec_add_ab(&tip, &start, &along);
    }

    alpha = vars->frames_left * vars->alpha_per_frame;
    func_003D93B0(&quad, 0x17, 0, 0x80);
    quad.c[1] = ((s32)(alpha * 64.0f) << 24) | 0x108080;
    quad.c[0] = ((s32)(alpha * 64.0f) << 24) | 0x108080;
    quad.c[3] = ((s32)(alpha * 64.0f) << 24) | 0x101080;
    quad.c[2] = ((s32)(alpha * 64.0f) << 24) | 0x101080;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= vars->scroll;
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vars->scroll += 0.1f;
    if (4.0f <= vars->scroll) {
        vars->scroll -= 4.0f;
    }

    vec_sub_ab(&from_camera, moby + 0x10, &D_L07_001E1EC0[D_L07_001D52F0]);
    func_0038CE90(&side, &from_camera, &along);
    func_0038CF68(&side, &side, 0.1f);
    func_0038CE20(&g, &along, D_L07_001DE678);
    func_0038CE20(&h, &along, 1.0f - D_L07_001DE678);
    func_0038CE20(&k, &along, 0.5f);
    vec_add_ba(&g, &g, &start);
    vec_add_ab(&h, &h, &start);
    vec_add_ab(&k, &k, &start);
    vec_add_ab(&t0, &start, &side);
    vec_sub_ba(&t1, &start, &side);
    vec_add_ab(&t2, &g, &side);
    vec_sub_ba(&t3, &g, &side);
    vec_add_ab(&t4, &h, &side);
    vec_sub_ba(&t5, &h, &side);
    vec_add_ab(&t6, &tip, &side);
    vec_sub_ba(&t7, &tip, &side);

    quad.p[0] = t0;
    quad.p[1] = t1;
    quad.p[2] = t2;
    quad.p[3] = t3;
    quad.c[0] = (D_L07_001DE670 << 16) | (D_L07_001DE66C << 8) | D_L07_001DE668;
    quad.c[1] = (D_L07_001DE670 << 16) | (D_L07_001DE66C << 8) | D_L07_001DE668;
    quad.c[2] = (D_L07_001DE674 << 24) | (D_L07_001DE670 << 16) | (D_L07_001DE66C << 8) | D_L07_001DE668;
    quad.c[3] = (D_L07_001DE674 << 24) | (D_L07_001DE670 << 16) | (D_L07_001DE66C << 8) | D_L07_001DE668;
    func_003D2DA0(&quad, 0, 0);

    quad.p[0] = t4;
    quad.p[1] = t5;
    quad.c[0] = (D_L07_001DE674 << 24) | (D_L07_001DE670 << 16) | (D_L07_001DE66C << 8) | D_L07_001DE668;
    quad.c[1] = (D_L07_001DE674 << 24) | (D_L07_001DE670 << 16) | (D_L07_001DE66C << 8) | D_L07_001DE668;
    func_003D2DA0(&quad, 0, 0);

    quad.p[2] = t6;
    quad.p[3] = t7;
    quad.c[2] = (D_L07_001DE670 << 16) | (D_L07_001DE66C << 8) | D_L07_001DE668;
    quad.c[3] = (D_L07_001DE670 << 16) | (D_L07_001DE66C << 8) | D_L07_001DE668;
    func_003D2DA0(&quad, 0, 0);

    func_003D93B0(&quad, 0xE, 1, 0x80);
    quad.c[3] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.c[2] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.c[1] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.c[0] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    func_0038CF68(&side, &side, 0.6f);
    vec_add_ba(&t0, &start, &side);
    vec_sub_ba(&t1, &start, &side);
    vec_add_ba(&t2, &k, &side);
    vec_sub_ba(&t3, &k, &side);
    vec_add_ba(&t4, &tip, &side);
    vec_sub_ab(&t5, &tip, &side);

    quad.p[0] = t0;
    quad.p[1] = t1;
    quad.p[2] = t2;
    quad.p[3] = t3;
    quad.c[0] = (D_L07_001DE684 << 16) | (D_L07_001DE680 << 8) | D_L07_001DE67C;
    quad.c[1] = (D_L07_001DE684 << 16) | (D_L07_001DE680 << 8) | D_L07_001DE67C;
    quad.c[2] = (D_L07_001DE688 << 24) | (D_L07_001DE684 << 16) | (D_L07_001DE680 << 8) | D_L07_001DE67C;
    quad.c[3] = (D_L07_001DE688 << 24) | (D_L07_001DE684 << 16) | (D_L07_001DE680 << 8) | D_L07_001DE67C;
    func_003D2DA0(&quad, 0, 0);

    quad.p[0] = t4;
    quad.p[1] = t5;
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L07_003CB1F8 */
