#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L07_003E40D0 */
typedef struct {
    f32 x, y, z, w;
    f32 f10;
    f32 f14;
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[4];
    u8 pad20[16];
} __attribute__((aligned(16))) Ev_003E22E0;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    u8 pad0C[8];
    s32 age;
    s32 light_slot;
    s32 owner;
    u8 pad20[4];
    f32 damage;
    s32 damage_flags;
    s32 lifetime;
    s32 w30;
    f32 gravity;
    s32 coll_mask;
    u8 pad3C[4];
    vu0_v4 hist[4];
} Priv_003E22E0;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    s32 w0C;
    vu0_v4 v10;
} Rec_003E22E0;

typedef struct {
    u8 pad00[0x18];
    u8 *p18;
    u8 pad1C[4];
    vu0_v4 v20;
} Glob_003E22E0;

typedef struct {
    u8 pad00[0x5C];
    u8 *p5C;
} Tab_003E22E0;

extern u8 D_L07_001D66B0[8];
__asm__(".extern D_L07_001D66B0, 16");
extern Glob_003E22E0 D_L07_001E8C00;
extern Rec_003E22E0 D_L07_001EFD40[];
extern Tab_003E22E0 D_L07_0021EC98;
extern void func_L07_003E4048(u8 *);
extern void func_L01_00424D88(s32);
extern void func_003C2880(void *);
extern void func_L01_004CB320(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_004CB358(void);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D4D00(void *, s32, s32, void *, f32);
extern s32 func_L01_00424CB0(void *, f32, f32, f32, f32, f32);
extern void func_L07_003E3DA8(void *, void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L01_00404A10_003E40D0(void *, void *);

/* Update of the shot: falls under its gravity, damages what it hits, keeps a light on itself,
   faces its velocity, leaves embers and a short position history, and explodes on a hit, after
   its lifetime or on request. */
void func_L07_003E40D0(u8 *moby) {
    vu0_v4 prev_pos;
    vu0_v4 v10;
    Ev_003E22E0 damage;
    Priv_003E22E0 *vars;
    u8 *particle;
    u8 *hit_moby;
    Rec_003E22E0 *light;
    s32 hit;
    vu0_v4 *hp;
    s32 r;
    s32 i;
    f32 f;
    f32 g;

    vars = *(Priv_003E22E0 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        *(vu0_q *)&prev_pos = *(vu0_q *)(moby + 0x10);
        vars->f08 = vars->f08 + vars->gravity;
        vec_add_ab(moby + 0x10, vars, moby + 0x10);
        if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f || *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f || *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
            if (vars->light_slot != -1) {
                func_L01_00424D88(vars->light_slot);
            }
            vars->light_slot = -1;
            func_003C2880(moby);
            return;
        }
        vars->age = vars->age + 1;
        r = vars->coll_mask;
        func_L01_004CB320();
        hit = func_003D3CB0(&prev_pos, moby + 0x10, r, moby, 0);
        if (hit != 0) {
            hit_moby = D_L07_001E8C00.p18;
            if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
        }
        func_L01_004CB358();
        if (hit != 0) {
            if (!(D_L07_001E8C00.p18 != 0 && ((s32)D_L07_001E8C00.p18 == vars->owner || *(s16 *)(D_L07_001E8C00.p18 + 0xAA) == 0x199B || *(s16 *)(D_L07_001E8C00.p18 + 0xAA) == 0x199C || *(s16 *)(D_L07_001E8C00.p18 + 0xAA) == 0x199A) && D_L07_001E8C00.p18 != 0)) {
                *(vu0_q *)(moby + 0x10) = *(vu0_q *)&D_L07_001E8C00.v20;
                moby[0x20] = 1;
                *(vu0_q *)&v10 = *(vu0_q *)vars;
                func_0038CE20(&v10, &v10, 2.0f);
                v10.w = 5627.925f;
                func_L01_00446760(&damage, moby, vars->damage_flags, vars->damage, &v10);
                damage.b18 = 0;
                damage.b19 = 1;
                damage.h1A = *(u16 *)(moby + 0xAA);
                if (D_L07_001E8C00.p18 != 0) {
                    if ((s32)D_L07_001E8C00.p18 != vars->owner) {
                        func_003D4D00(&D_L07_001E8C00.v20, 0, vars->owner, &damage, *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f);
                    }
                } else {
                    func_003D4D00(&D_L07_001E8C00.v20, 0, vars->owner, &damage, *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f);
                }
            }
        }
        if (vars->light_slot == -1) {
            vars->light_slot = func_L01_00424CB0(moby + 0x10, 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            light = &D_L07_001EFD40[vars->light_slot];
            light->v10 = *(vu0_v4 *)(moby + 0x10);
            light->v10.z = light->v10.z + 1.0f;
            light->v10.w = 5.0f;
            light->f00 = 0.45f;
            light->f04 = 0.2f;
            light->f08 = 1.0f;
            light->w0C = 0;
        }
        if (vars->age > vars->lifetime) {
            func_L07_003E3DA8(moby, vars);
        }
        break;
    case 1:
        func_L07_003E3DA8(moby, vars);
        break;
    }
    *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CED8(vars), vars->f08);
    *(f32 *)(moby + 0xF8) = func_0038D160(vars->f00, vars->f04);
    *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), 0.13962635f);
    func_003C2F58(moby, 0, &v10);
    r = func_00382468(0x28);
    f = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.6f * 210000.0f;
    g = func_003824E0(500.0f, 1500.0f);
    particle = func_L01_0046A610(&v10, D_L07_001D66B0, 0x11, 0x60, 0x101010, r, f, g, 1.0f, 0.0f, 0.0f);
    if (particle != 0) {
        particle[2] = *D_L07_0021EC98.p5C;
        particle[3] = 0x44;
    }
    *(vu0_q *)&damage = *(vu0_q *)&v10;
    i = 3;
    hp = &vars->hist[2];
    for (; i > 0; i--) {
        hp[1] = hp[0];
        hp--;
    }
    vars->hist[0] = *(vu0_v4 *)&damage;
    vars->w30 = vars->w30 + 1;
    if (vars->w30 >= 4) {
        func_L01_00404A10_003E40D0(func_L07_003E4048, moby);
    }
}
/* localdecomp:end func_L07_003E40D0 */
