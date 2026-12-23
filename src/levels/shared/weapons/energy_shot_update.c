#include "common.h"

/* localdecomp:start func_L07_0035DFD0 */
/* from func_L01_0035B710 (level 01) and func_L07_003E40D0 */
#include "vu0.h"
typedef struct {
    u8 p0[0x20]; u8 b20; u8 p21[0x89]; s16 hAA;
} H_35DFD0;
typedef struct {
    vu0_v4 vel; u8 p10[4]; s32 age; s32 light; void *owner; u8 p20[4]; f32 damage_amount; s32 w28;
} P_35DFD0;
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 p21[0x47]; P_35DFD0 *p68; u8 p6C[0x3E]; u16 hAA;
} M_35DFD0;
typedef struct { u8 p0[0x18]; H_35DFD0 *w18; u8 p1C[4]; vu0_v4 v20; } T_35DFD0;
typedef struct { vu0_v4 v; u8 p10[8]; u8 b18; u8 b19; u16 h1A; u8 p1C[0x14]; } S_35DFD0;
typedef struct { f32 r; f32 g; f32 b; f32 x; vu0_v4 pos; } L_35DFD0;
extern T_35DFD0 D_L07_001E8C00;
extern L_35DFD0 D_L07_001EFD40[];
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern void func_003C2880(void *);
extern s32 func_0038DC20(void *, f32);
extern void func_L01_00404A10_0035DFD0(void *, void *);
extern void func_L01_00424D88(s32);
extern s32 func_L01_00424CB0(void *, f32, f32, f32, f32, f32);
extern void func_L07_0035E490(u8 *);
extern void func_L07_0035E618(void *, vu0_v4 *, vu0_v4 *);

/* Update of an energy shot: flies, damaging what it hits, keeps a light on itself, and ends in
   an explosion after a hit or when it leaves the world or gets too old. */
void func_L07_0035DFD0(M_35DFD0 *moby) {
    s32 state = moby->b20;
    P_35DFD0 *vars = moby->p68;
    vu0_v4 prev_pos;
    vu0_v4 vA0;
    S_35DFD0 damage;
    switch (state) {
    case 0: {
        s32 hit;
        vu0_v4 *prev_pos_ptr = &prev_pos;
        *prev_pos_ptr = moby->pos;
        vec_add_ba(&moby->pos, &vars->vel, &moby->pos);
        if (moby->pos.x < 2.0f || 1021.0f < moby->pos.x || moby->pos.y < 2.0f || 1021.0f < moby->pos.y ||
            moby->pos.z < 2.0f || 1021.0f < moby->pos.z) {
            if (vars->light != -1) func_L01_00424D88(vars->light);
            vars->light = -1;
            func_003C2880(moby);
            return;
        }
        vars->age++;
        func_L01_004CB320();
        hit = func_003D3CB0(prev_pos_ptr, &moby->pos, 0, moby, 0);
        if (hit) {
            H_35DFD0 *hit_moby = D_L07_001E8C00.w18;
            if (hit_moby != 0 && hit_moby->hAA == 0x186D && hit_moby->b20 != 2 && hit_moby->b20 != 5) hit_moby->b20 = 4;
        }
        func_L01_004CB358();
        if (hit) {
            T_35DFD0 *collision = &D_L07_001E8C00;
            if (collision->w18 == 0 || collision->w18 != vars->owner) {
                vu0_v4 *tv;
                tv = &collision->v20;
                moby->pos = *tv;
                moby->b20 = 1;
                vA0 = vars->vel;
                func_0038CE20(&vA0, &vA0, 2.0f);
                vA0.w = 5627.925f;
                func_L01_00446760(&damage, moby, vars->w28, vars->damage_amount, &vA0);
                damage.b19 = 1;
                damage.h1A = moby->hAA;
                damage.b18 = 0;
                if (collision->w18 != 0) {
                    if (collision->w18 != vars->owner) func_003D4D00(tv, 0, moby, &damage, 4.0f);
                } else {
                    func_003D4D00(tv, 0, moby, &damage, 4.0f);
                }
            }
        }
        if (vars->light == -1) {
            vars->light = func_L01_00424CB0(&moby->pos, 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            L_35DFD0 *l = &D_L07_001EFD40[vars->light];
            l->pos = moby->pos;
            l->pos.z = l->pos.z + 1.0f;
            l->pos.w = 5.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->x = 0.0f;
        }
        if (vars->age < 0x97) break;
        if (vars->light != -1) func_L01_00424D88(vars->light);
        vars->light = -1;
        func_003C2880(moby);
        return;
    }
    case 1:
        func_0038CF68(&vA0, vars, -0.5f);
        vec_add_ba(&vA0, &moby->pos, &vA0);
        func_L01_003303B8(&vA0, 0, 15, 12, 12, 12, 12, 1, 1.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1, 1, 0, 1,
                          0x210000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                          0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        if (vars->light != -1) func_L01_00424D88(vars->light);
        vars->light = -1;
        func_003C2880(moby);
        return;
    }
    vA0 = moby->pos;
    vA0.w = 0.5f;
    if (func_0038DC20(&vA0, 96.0f) > 0) {
        func_L01_00404A10_0035DFD0(func_L07_0035E490, moby);
        damage.v = moby->pos;
        func_L07_0035E618(moby, &damage.v, &prev_pos);
    }
}
/* localdecomp:end func_L07_0035DFD0 */
