#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00350750 (src/levels/shared/L01_003500B8.c): frame counts not scaled by 5/6; 8 -> 10, 250 -> 300 */
typedef struct S_351E18o {
    u8 pad0[0x10];
    s32 x10;
} S_351E18o;
typedef struct S_351E18m {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
    f32 x18;
    u8 pad1c[4];
    u8 x20;
    u8 pad21[3];
    S_351E18o *x24;
    u8 pad28[8];
    u8 x30;
    u8 x31;
    u8 pad32[2];
    u8 x34;
    u8 pad35[0x33];
    struct S_351E18v *x68;
    u8 pad6c[3];
    u8 x6F;
    u8 pad70[0x25];
    u8 x95;
    u8 pad96[2];
    s32 x98;
    u8 pad9c[0x16];
    s16 xB2;
} S_351E18m;
typedef struct S_351E18v {
    u8 pad0[0x30];
    f32 x30;
    u8 pad34[0x0A];
    u8 x3E;
    u8 pad3f[0x1F];
    u8 x5E;
    u8 x5F;
    u8 pad60[0x1E0];
    s32 x240;
    u8 pad244[0x8C];
    s32 x2D0;
    f32 x2D4;
    s32 x2D8;
    f32 x2DC;
    u8 pad2e0[0x30];
    u8 x310[0x30];
    unsigned long x340;
    u8 pad348[0x9C];
    s32 x3E4;
    u8 pad3e8[8];
    S_351E18m *x3F0[8];
    u8 pad410[0x1D4];
    s32 x5E4;
} S_351E18v;
typedef struct {
    u8 p0[0xAA];
    s16 h170;
} TyhrranoidKillTarget;
typedef struct {
    u8 p0[0x47];
    u8 b71;
    TyhrranoidKillTarget *target;
    u8 p4C[0x430];
    s32 w1148;
} TyhrranoidKilledVars;
typedef struct {
    u8 p0[0x68];
    TyhrranoidKilledVars *pVar;
} TyhrranoidKilledMoby;
typedef struct {
    u8 pad0[0x2E8];
    s32 x2E8;
    u8 pad2EC[0x2F8 - 0x2EC];
    s32 x2F8;
} TyhrranoidGroupVars;
typedef struct {
    u8 pad0[33];
    u8 x21;
    u8 pad22[104 - 34];
    TyhrranoidGroupVars *x68;
    u8 pad6C[170 - 108];
    s16 xAA;
} TyhrranoidGroupMember;
typedef struct {
    void (*f0)(u8 *);
    void (*f4)(u8 *);
} Class19E1Interface;

typedef struct { char pad[0x20]; unsigned char flag; char pad2[0x47]; char *p; } S;

#include "vu0.h"
typedef struct { f32 f[4]; } F4_3500C8;
typedef struct { f32 f[2]; } F2_3500C8;
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 p20[3]; u8 b23; u8 p24[0x10]; u16 h34; u8 p36[0x62]; s32 w98;
} FadeTargetMoby;
typedef struct {
    u8 p0[0x31]; u8 b31;
} M31_3500C8;
typedef struct {
    f32 f0; s32 w4; FadeTargetMoby *w8; u8 bC; u8 bD; s8 bE; u8 bF;
} MobyFadeEffectVars;
extern s32 fe_func_00382468(s32);
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 fe_func_003824E0(f32, f32);
typedef struct {
    u8 pad0[0x68];
    u8 *p68;
} S_00350590;
typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[4];
    s32 w2C;
} Sm_00350590;
typedef struct {
    u8 pad0[0x1210];
    s32 w1210;
    u8 pad1214[0x25ED - 0x1214];
    u8 b25ED;
} Sh_00350590;

/* localdecomp:start func_L01_0034FC70 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } Hero_350750;
typedef union { u8 b[0x600]; s8 c[0x600]; s16 h[0x300]; u16 uh[0x300]; s32 i[0x180]; u32 u[0x180]; f32 f[0x180]; u8 *ptr[0x180]; u128_t q[0x60]; } Obj_350750;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_350750;

extern Hero_350750 D_001A4BE0_00350750;
extern u8 progress_flags_us[];
extern u8 annihilation_alt_scale_flag_us[];
extern u8 D_0014275C[];
extern s32 level_current_us;
extern s32 D_L01_001D6694_00350750;
extern u8 zero_vector_us_l01[8];
extern u8 D_L01_001E2A40_0034FC70[];
extern u8 *moby_array_base_veldin_us;
extern Obj_350750 *coll_hit_moby_us[];
extern f32 challenge_health_scales_us[];
extern f32 challenge_damage_scales_us[];
extern f32 challenge_health_scale_alt_us;
extern f32 challenge_damage_scale_alt_us;
extern s32 D_L01_001DD5E4_0034FC70;
__asm__(".extern D_L01_001DD5E4_0034FC70, 4");
extern f32 tyhrranoid_leap_grow_rate_us;
__asm__(".extern D_L01_001DD504, 4");
extern f32 tyhrranoid_warp_fall_speed_limit_us;
__asm__(".extern D_L01_001DD50C, 4");
extern f32 tyhrranoid_warp_fall_acceleration_us;
__asm__(".extern D_L01_001DD510, 4");
extern f32 D_L01_001DD514;
__asm__(".extern D_L01_001DD514, 4");
extern s32 D_L01_001DD518;
__asm__(".extern D_L01_001DD518, 4");
extern void func_L01_00353880_00350750(s32);

extern f32 fe_func_003824E0(f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern s32 fe_func_00382468(s32);
extern f32 fe_func_00382538(void);
extern f32 *fe_func_00382348(void *);
extern s32 fe_func_0038CAD0_00350750(void *);
extern s32 fe_func_0038CB00_00350750(void *);
extern f32 fe_func_0038CEA8(void *);
extern f32 fe_func_0038CF38(void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038DBA0(f32, f32);
extern void fe_func_003C2880_00350750(Obj_350750 *);
extern void fe_func_003C2EC0(Obj_350750 *, s32, void *);
extern void fe_func_003C3A10_00350750(Obj_350750 *, s32, s32, s32);
extern f32 fe_func_003C3D30(void *, s32, s32, f32);
extern void fe_func_003C4098(void *, void *, void *, f32);
extern void fe_func_003C41A0(void *, f32, f32, f32, f32, void *);
extern void fe_func_003C7C38_00350750(Obj_350750 *);
extern void func_L01_00315900_00350750(Obj_350750 *, s32, void *);
extern s32 func_L01_00352950_00350750(Obj_350750 *);
extern void func_L01_003534C0_00350750(Obj_350750 *);
extern void func_L01_003535F0_00350750(Obj_350750 *);
extern void func_L01_003537A0_00350750(Obj_350750 *, s32);
extern void func_L01_00353A88_00350750(Obj_350750 *, void *, f32);
extern s32 func_L01_00353DC8_00350750(Obj_350750 *, void *);
extern s32 coll_sphere_push(void *, s32, Obj_350750 *, f32);
extern void teleport_fade_start(Obj_350750 *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 challenge_mode_active(void);
extern f32 moby_anim_frame_number(Obj_350750 *);
extern f32 rand_range_signed(f32, f32);
extern void func_L01_004450F0_00350750(Obj_350750 *, s32, s32);
extern s32 moby_class_change(Obj_350750 *, s32, s32);
extern s32 ball_damage_pushed(Obj_350750 *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void ball_damage_pushed_at_joint(Obj_350750 *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void damage_queue_add(Obj_350750 *, Obj_350750 *, s32, void *, void *, f32);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern void initialize_moby_transform_history(Obj_350750 *, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void update_moby_transform_history(void *, s32);
extern void clear_moby_transform_history(void *);
extern s32 enemy_knockback_update(Obj_350750 *, void *);
extern s32 moby_state_entered(Obj_350750 *);
extern s32 moby_substate_entered(Obj_350750 *);
extern void func_L01_00456230_00350750(Obj_350750 *, s32);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_goal_update_us(Obj_350750 *, void *, s32, s32);
extern void nav_goal_set_moby(Obj_350750 *, void *, void *);
extern void nav_goal_set_point(Obj_350750 *, void *, void *);
extern u8 *path_node_nearest(Obj_350750 *, void *, s32, void *);
extern u8 *path_node_next(Obj_350750 *, void *, void *, void *, void *);
extern void walker_step_facing_point(Obj_350750 *, void *);
extern void walker_step(void *, void *, f32);
extern s32 walker_step_in_place(Obj_350750 *);
extern s32 walker_step_in_place_yaw(Obj_350750 *, f32);
extern s32 walker_move_by(Obj_350750 *, void *);
extern void func_L01_0045BD78_00350750(Obj_350750 *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(Obj_350750 *, s32);
extern void func_L01_004AA7E8_00350750(Obj_350750 *, s32);
extern void level_l01_sound_play(s32, s32, Obj_350750 *, s32);

void tyhrranoid_one_eyed_update_us(Obj_350750 *m) {
    V4_350750 s10, s20, s30, s40, s50, s60, s70, s80;
    Obj_350750 *pv;

    pv = (Obj_350750 *)m->ptr[0x68 / 4];
    if (pv->i[0x5D8 / 4] != 0 && (progress_flags_us[m->b[0xB0] + level_current_us * 0x10] & 0x80) && m->b[0x31] == 0) {
        fe_func_003C2880_00350750(m);
        return;
    }
    if (pv->i[0x5D0 / 4] != -1 && m->b[0x95] != 7 && m->b[0x20] != 0) {
        if (point_in_shape_group(D_L01_001E2A40_0034FC70, pv->i[0x5D0 / 4]) == 0) {
            m->i[0x98 / 4] = 0;
            m->uh[0x34 / 2] = (m->uh[0x34 / 2] | 0x41) & ~0x1000;
            func_L01_004AA7E8_00350750(m, 1);
            return;
        } else {
            Obj_350750 *c = (Obj_350750 *)m->ptr[0x24 / 4];
            m->uh[0x34 / 2] &= 0xFFBE;
            m->uh[0x34 / 2] |= c->uh[0x44 / 2] & 0x1000;
            m->i[0x98 / 4] = c->i[0x10 / 4];
        }
    }
    if ((D_L01_001DD5E4_0034FC70 != 0 || D_0014275C[0] != 0) && pv->i[0x5E0 / 4] == 0) {
        if (moby_class_change(m, 0x1BA0, 0x16BD) != 0) {
            if (level_current_us == 0x10 || level_current_us == 4 || level_current_us == 9) {
                pv->h[0x34 / 2] = 6;
                pv->b[0x44] = 0x19;
                if (challenge_mode_active() != 0) {
                    pv->h[0x34 / 2] = (f32)pv->h[0x34 / 2] * (level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0 ? challenge_health_scale_alt_us : challenge_health_scales_us[level_current_us]);
                    pv->b[0x44] = (f32)pv->b[0x44] * (level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0 ? challenge_damage_scale_alt_us : challenge_damage_scales_us[level_current_us]);
                }
                pv->b[0x45] = pv->b[0x44];
                pv->b[0x46] = pv->b[0x44];
                pv->f[0x30 / 4] = pv->h[0x34 / 2];
            }
            m->h[0xAA / 2] = 0x16BD;
            pv->i[0x5E0 / 4] = 1;
            m->uh[0x34 / 2] |= 0x1000;
            ((Obj_350750 *)m->ptr[0x24 / 4])->b[0x46] = 5;
        }
    } else if ((level_current_us == 0xD || level_current_us == 0x10 || level_current_us == 0x1D || level_current_us == 0xC)
               && pv->i[0x5EC / 4] == 0 && D_0014275C[0] == 0) {
        pv->i[0x5EC / 4] = 1;
        moby_class_change(m, 0x1ED8, 0x16BD);
        m->h[0xAA / 2] = 0x16BD;
        m->uh[0x34 / 2] |= 0x1000;
        ((Obj_350750 *)m->ptr[0x24 / 4])->b[0x46] = 5;
    }
    if (m->b[0x95] != 4 && pv->f[0x30 / 4] <= 0.0f) {
        m->i[0x98 / 4] = ((Obj_350750 *)m->ptr[0x24 / 4])->i[0x10 / 4];
        fe_func_003C7C38_00350750(m);
        *(u128_t *)&s10 = *(u128_t *)zero_vector_us_l01;
        damage_queue_add(m, m, 0x10000, &m->q[1], zero_vector_us_l01, 100.0f);
    }
    if (m->b[0x20] != 0x13) {
        m->f[0x2C / 4] = ((Obj_350750 *)m->ptr[0x24 / 4])->f[0x24 / 4] * pv->f[0x5D4 / 4];
    }
    if (func_L01_00352950_00350750(m) != 0) {
        func_L01_003537A0_00350750(m, 1);
        return;
    }
    *(u128_t *)&s10 = m->q[1];
    if (pv->h[0x234 / 2] == 1 && ((Obj_350750 *)pv->ptr[0x230 / 4])->h[0xAA / 2] == 0x173B) {
        pv->h[0x234 / 2] = 0;
    }
    if (D_L01_001D6694_00350750 == 2) {
        if ((m->b[0x34] ^ 1) & 1) {
            m->i[0x98 / 4] = 0;
            m->uh[0x34 / 2] = (m->uh[0x34 / 2] | 0x41) & ~0x1000;
            func_L01_004AA7E8_00350750(m, 1);
            pv->i[0x5E8 / 4] = 1;
        }
        return;
    }
    if (pv->i[0x5E8 / 4] != 0) {
        Obj_350750 *c = (Obj_350750 *)m->ptr[0x24 / 4];
        m->uh[0x34 / 2] &= 0xFFBE;
        m->uh[0x34 / 2] |= c->uh[0x44 / 2] & 0x1000;
        m->i[0x98 / 4] = c->i[0x10 / 4];
        pv->i[0x5E8 / 4] = 0;
    }

    switch (m->b[0x95]) {
    case 0: {
        u8 *e = moby_array_base_veldin_us + (pv->i[0x334 / 4] << 8);
        if (pv->h[0x346 / 2] == 0 && pv->i[0x2E8 / 4] != 0) {
            m->i[0x98 / 4] = ((Obj_350750 *)m->ptr[0x24 / 4])->i[0x10 / 4];
            func_L01_00353A88_00350750(m, &m->q[1], pv->f[0x350 / 4]);
        } else if (moby_is_triggered(e) != 0) {
            func_L01_004450F0_00350750(m, 4, 1);
            if (m->b[0x43] != 3) {
                fe_func_003C3A10_00350750(m, 3, fe_func_00382498(0, 0xA), 0);
            }
        }
        break;
    }
    case 1: {
        s32 found;

        if (moby_substate_entered(m) != 0 && pv->h[0x2E6 / 2] == 0) {
            pv->h[0x2E6 / 2] = fe_func_00382498(0, 0x28);
        }
        found = 0;
        if (pv->i[0x3E0 / 4] == -1) {
            found = 1;
        } else {
            u8 *e = moby_array_base_veldin_us + (pv->i[0x3E0 / 4] << 8);
            f32 *q = fe_func_00382348(e);
            if (e == 0 || e[0x20] == 0xFE) {
                found = 1;
            } else if (e[0x20] == 0xFD) {
                found = 1;
            } else if (q != 0 && *q <= 0.0f) {
                found = 1;
            }
        }
        if (pv->h[0x234 / 2] == 1 && fe_func_0038CB00_00350750(&pv->h[0x2E6 / 2]) != 0 && found) {
            if (m->b[0x43] != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 0xA);
            }
            func_L01_004450F0_00350750(m, 8, 3);
            if (pv->i[0x338 / 4] != -1) {
                func_L01_004450F0_00350750(m, 6, -1);
            }
        } else if (pv->i[0x2E8 / 4] != 0 && fe_func_0038CB00_00350750(&pv->h[0x2E6 / 2]) != 0) {
            func_L01_004450F0_00350750(m, m->b[0x20], 2);
            pv->i[0x2E8 / 4] = 0;
            if (pv->i[0x2E0 / 4] < 0x12C) {
                pv->i[0x2E0 / 4] = fe_func_00382498(0x1E0, 0x258);
            }
        }
        if (func_L01_00353DC8_00350750(m, pv->ptr[0x230 / 4]) != 0) {
            func_L01_004450F0_00350750(m, 0x15, 8);
        }
        break;
    }
    case 2:
        if (pv->h[0x234 / 2] == 1) {
            if (m->b[0x43] != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 0xA);
            }
            func_L01_004450F0_00350750(m, 8, 3);
        } else if (pv->i[0x2E0 / 4] == 0) {
            func_L01_004450F0_00350750(m, m->b[0x20], 1);
        }
        if (func_L01_00353DC8_00350750(m, pv->ptr[0x230 / 4]) != 0) {
            func_L01_004450F0_00350750(m, 0x15, 8);
        }
        break;
    case 3:
        if (pv->h[0x234 / 2] != 1 && moby_substate_entered(m) == 0 && fe_func_00382468(0x1E) == 0) {
            func_L01_004450F0_00350750(m, 4, 2);
            if (m->b[0x43] != 3) {
                fe_func_003C3A10_00350750(m, 3, fe_func_00382468(3), fe_func_00382498(8, 0xC));
            }
            pv->i[0x2E0 / 4] = fe_func_00382498(0x30C, 0x384);
        }
        break;
    case 4: {
        s32 r = enemy_knockback_update(m, &pv->b[0x160]);
        if (r & 1) {
            func_L01_003534C0_00350750(m);
            func_L01_00315900_00350750(m, 0, func_L01_00353880_00350750);
            return;
        }
        if (r & 2) {
            if (pv->h[0x234 / 2] == 1) {
                if (m->b[0x43] != 4) {
                    fe_func_003C3A10_00350750(m, 4, 0, 0xA);
                }
                func_L01_004450F0_00350750(m, 8, 3);
            } else {
                if (m->b[0x43] != 0) {
                    fe_func_003C3A10_00350750(m, 0, 0, 0xA);
                }
                func_L01_004450F0_00350750(m, 7, 2);
                pv->i[0x2E0 / 4] = fe_func_00382498(0x244, 0x258);
            }
        }
        break;
    }
    case 7:
        if (pv->h[0x346 / 2] != 0
            && ((pv->i[0x334 / 4] != -1 && moby_is_triggered(moby_array_base_veldin_us + (pv->i[0x334 / 4] << 8)) != 0 && fe_func_0038CB00_00350750(&pv->h[0x2E6 / 2]) != 0)
                || (pv->h[0x234 / 2] == 1 && fe_func_0038CB00_00350750(&pv->h[0x2E6 / 2]) != 0))) {
            Obj_350750 *c;
            if (m->b[0x43] != 0) {
                fe_func_003C3A10_00350750(m, 0, fe_func_00382498(0, 0xA), 0);
            }
            func_L01_00456230_00350750(m, 1);
            m->f[0x18 / 4] = fe_func_003C3D30(&m->q[1], 0, 0, 0.5f);
            if (m->b[0x95] == 9) {
                func_L01_004450F0_00350750(m, 0x18, -1);
            } else {
                func_L01_004450F0_00350750(m, 2, 1);
            }
            c = (Obj_350750 *)m->ptr[0x24 / 4];
            m->uh[0x34 / 2] &= 0xFFBE;
            m->uh[0x34 / 2] |= c->uh[0x44 / 2] & 0x1000;
            m->i[0x98 / 4] = c->i[0x10 / 4];
            m->b[0x31] = 0;
            m->uh[0x34 / 2] |= 1;
            teleport_fade_start(m, &m->q[1], &m->b[0xF0], 0, 2, 3, 0x2D, 0x2D, 0x80FF40, 0x108F10);
        }
        break;
    case 8:
        if (pv->h[0x234 / 2] == 1) {
            func_L01_004450F0_00350750(m, 2, 1);
        }
        break;
    }

    switch (m->b[0x20]) {
    case 1:
        break;
    case 2:
        walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
        if ((m->b[0x60] & 2) && pv->i[0x340 / 4] == 0) {
            func_L01_004450F0_00350750(m, 4, -1);
            if (m->b[0x43] != 3) {
                fe_func_003C3A10_00350750(m, 3, 0, 0xA);
            }
        }
        break;
    case 3:
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 0xA);
            }
            func_L01_004450F0_00350750(m, 8, 3);
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            f32 a = fe_func_00382538();
            f32 r = fe_func_003824E0(2.0f, 6.0f);
            qzero(&pv->b[0x320]);
            pv->f[0x320 / 4] = fe_func_0038D098(a) * r;
            pv->f[0x324 / 4] = fe_func_0038D0B0(a) * r;
            vec_add_ab(&pv->b[0x320], &pv->b[0x320], &pv->b[0x310]);
            if (pv->i[0x33C / 4] != -1 && point_in_shape_group(&pv->b[0x320], pv->i[0x33C / 4]) == 0) {
                pv->q[0x320 / 16] = pv->q[0x310 / 16];
            }
            pv->i[0x330 / 4] = fe_func_00382498(0x12C, 0x212);
            func_L01_0045BD78_00350750(m, 0.00152777787f, 0.0250000022f, 0.00126051565f, 0.104719765f);
        }
        walker_step(m, &pv->b[0x320], m->f[0xF8 / 4]);
        angle_approach(&m->f[0xF8 / 4], fe_func_0038D160(pv->f[0x320 / 4] - m->f[0x10 / 4], pv->f[0x324 / 4] - m->f[0x14 / 4]),
                          0.00126051565f, 0.00126051565f, 0.0290888231f, &pv->b[0x30C], 0);
        if (fe_func_0038CF38(&m->q[1], &pv->b[0x320]) < 0.75f) {
            f32 a = fe_func_00382538();
            f32 r = fe_func_003824E0(2.0f, 6.0f);
            qzero(&pv->b[0x320]);
            pv->f[0x320 / 4] = fe_func_0038D098(a) * r;
            pv->f[0x324 / 4] = fe_func_0038D0B0(a) * r;
            vec_add_ab(&pv->b[0x320], &pv->b[0x320], &pv->b[0x310]);
            if (pv->i[0x33C / 4] != -1 && point_in_shape_group(&pv->b[0x320], pv->i[0x33C / 4]) == 0) {
                pv->q[0x320 / 16] = pv->q[0x310 / 16];
            }
        }
        if (fe_func_0038CAD0_00350750(&pv->b[0x330]) != 0) {
            if (m->b[0x43] != fe_func_00382468(2) + 1) {
                fe_func_003C3A10_00350750(m, fe_func_00382468(2) + 1, 0, 0xA);
            }
            func_L01_004450F0_00350750(m, 2, -1);
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            f32 a = fe_func_0038DAB8(m->f[0xF8 / 4], rand_range_signed(60.0f, 80.0f) * 0.0174532924f);
            f32 r = fe_func_003824E0(3.0f, 4.0f);
            qzero(&pv->b[0x2F0]);
            pv->f[0x2F0 / 4] = fe_func_0038D098(a) * r;
            pv->f[0x2F4 / 4] = fe_func_0038D0B0(a) * r;
            vec_add_ab(&pv->b[0x2F0], &m->q[1], &pv->b[0x2F0]);
            func_L01_0045BD78_00350750(m, 0.00152777787f, 0.0250000022f, 0.00126051565f, 0.104719765f);
        }
        walker_step(m, &pv->b[0x2F0], m->f[0xF8 / 4]);
        angle_approach(&m->f[0xF8 / 4], fe_func_0038D160(pv->f[0x2F0 / 4] - m->f[0x10 / 4], pv->f[0x2F4 / 4] - m->f[0x14 / 4]),
                          0.00126051565f, 0.00126051565f, 0.0290888231f, &pv->b[0x30C], 0);
        if (fe_func_0038CF38(&m->q[1], &pv->b[0x2F0]) < 0.75f) {
            f32 a = fe_func_0038DAB8(m->f[0xF8 / 4], rand_range_signed(60.0f, 80.0f) * 0.0174532924f);
            f32 r = fe_func_003824E0(3.0f, 4.0f);
            qzero(&pv->b[0x2F0]);
            pv->f[0x2F0 / 4] = fe_func_0038D098(a) * r;
            pv->f[0x2F4 / 4] = fe_func_0038D0B0(a) * r;
            vec_add_ab(&pv->b[0x2F0], &m->q[1], &pv->b[0x2F0]);
        }
        if (pv->h[0x234 / 2] == 1
            && (fe_func_0038DBA0(m->f[0xF8 / 4], fe_func_0038D160(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 1.91986215f
                || D_001A4BE0_00350750.f[0x174 / 4] > 0.0250000022f)) {
            if (m->b[0x43] != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 6);
            }
            func_L01_004450F0_00350750(m, 8, -1);
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0) {
            func_L01_0045BD78_00350750(m, 0.00333333341f, 0.0666666701f, 0.00698131742f, 0.209439531f);
        }
        func_L01_0045BD78_00350750(m, 0.00333333341f, 0.0666666701f, 0.00698131742f, 0.209439531f);
        if (walker_follow_path_by_index(m, pv->i[0x338 / 4]) != 0 || fe_func_0038CF38(&m->q[1], &pv->b[0x220]) < 6.0f) {
            func_L01_004450F0_00350750(m, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            pv->f[0x308 / 4] = rand_range_signed(0.0f, 15.0f) * 0.0174532924f;
            nav_goal_set_moby(m, pv->ptr[0x230 / 4], &pv->b[0x360]);
            func_L01_0045BD78_00350750(m, 0.00333333341f, 0.0666666701f, 0.00698131742f, 0.209439531f);
        }
        if (pv->ptr[0x230 / 4] != pv->ptr[0x3B0 / 4]) {
            nav_goal_set_moby(m, pv->ptr[0x230 / 4], &pv->b[0x360]);
        }
        nav_goal_update_us(m, &pv->b[0x360], 0, 0);
        walker_step_facing_point(m, &pv->b[0x360]);
        if (pv->f[0x120 / 4] < pv->f[0x98 / 4] * 0.8f) {
            pv->i[0x3A0 / 4]++;
        }
        *(u128_t *)&s20 = m->q[1];
        s20.z += 0.600000024f;
        if (D_001A4BE0_00350750.i[0x25CC / 4] != 0x12 && fe_func_0038CF38(&m->q[1], &pv->b[0x220]) < 1.0f
            && fe_func_0038DBA0(m->f[0xF8 / 4], fe_func_0038D160(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 0.436332315f) {
            func_L01_004450F0_00350750(m, 0xA, -1);
            if (m->b[0x43] != 0xC) {
                fe_func_003C3A10_00350750(m, 0xC, 0, 0xA);
            }
        }
        if (coll_sphere_push(&s20, 1, m, 0.600000024f) != 0 && coll_hit_moby_us[0] != 0
            && coll_hit_moby_us[0] == (Obj_350750 *)pv->ptr[0x230 / 4] && (u8 *)coll_hit_moby_us[0] != D_001A4BE0_00350750.ptr[0x25C0 / 4]) {
            func_L01_004450F0_00350750(m, 0xA, -1);
            if (m->b[0x43] != 0xC) {
                fe_func_003C3A10_00350750(m, 0xC, 0, 0xA);
            }
        }
        if (fe_func_0038CF38(&m->q[1], &pv->b[0x220]) < 2.5f) {
            pv->f[0x308 / 4] = 0.0f;
        }
        if (fabs_asm(m->f[0x18 / 4] - pv->f[0x228 / 4]) > 4.0f && D_001A4BE0_00350750.i[0x360 / 4] != 0 && pv->i[0x478 / 4] != 0) {
            if (m->b[0x43] != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 0xA);
            }
            func_L01_004450F0_00350750(m, 0xF, -1);
        }
        break;
    case 15:
        if (moby_state_entered(m) != 0) {
            u8 *n;
            pv->i[0x474 / 4] = 0;
            pv->i[0x470 / 4] = 0;
            n = path_node_nearest(m, &pv->b[0x410], pv->i[0x3E8 / 4], &pv->b[0x440]);
            pv->ptr[0x3EC / 4] = n;
            *(u128_t *)&s20 = *(u128_t *)(n + 0x10);
            nav_goal_set_point(m, &s20, &pv->b[0x360]);
            func_L01_0045BD78_00350750(m, 0.00333333341f, 0.0666666701f, 0.00698131742f, 0.209439531f);
        }
        if (pv->i[0x474 / 4] == 0) {
            nav_goal_update_us(m, &pv->b[0x360], 0, 0);
            walker_step_facing_point(m, &pv->b[0x360]);
        } else {
            if (pv->i[0x3A0 / 4] >= 0xB) {
                func_L01_004450F0_00350750(m, 8, -1);
                if (m->b[0x43] != 4) {
                    fe_func_003C3A10_00350750(m, 4, 0, 0xA);
                }
            }
            walker_step_facing_point(m, pv->ptr[0x3EC / 4] + 0x10);
        }
        if (fe_func_0038CF38(&m->q[1], pv->ptr[0x3EC / 4] + 0x10) <= 1.5f) {
            pv->i[0x474 / 4] = 1;
            *(u128_t *)&s20 = pv->q[0x220 / 16];
            pv->ptr[0x3EC / 4] = path_node_next(m, pv->ptr[0x3EC / 4], &pv->b[0x440], &pv->b[0x470], &s20);
            if (pv->ptr[0x3EC / 4] == 0) {
                func_L01_004450F0_00350750(m, 8, -1);
                if (m->b[0x43] != 4) {
                    fe_func_003C3A10_00350750(m, 4, 0, 0xA);
                }
            }
        }
        break;
    case 10: {
        f32 t = moby_anim_frame_number(m);
        if (t > 6.0f && t < 10.0f && m->b[0x42] == 0xC) {
            *(u128_t *)&s20 = m->q[1];
            if (pv->b[0x5F] != 0) {
                ball_damage_pushed_at_joint(m, 0.5f, (f32)pv->b[0x44], 0.75f, 1, 0x10000, 0, 1, 0);
            } else {
                ball_damage_pushed_at_joint(m, 0.5f, (f32)pv->b[0x44], 0.75f, 1, 1, 0, 1, 0);
            }
        }
        if (m->b[0x60] & 2) {
            func_L01_004450F0_00350750(m, 0xC, -1);
            if (m->b[0x43] != 6) {
                fe_func_003C3A10_00350750(m, 6, 1, 4);
            }
        }
        break;
    }
    case 12:
        if (moby_state_entered(m) != 0) {
            pv->f[0x2F8 / 4] = m->f[0x18 / 4];
        }
        if (m->b[0x42] == 6) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f && t < 18.0f) {
                fe_func_0038CF68(&s40, &m->b[0xC0], -0.0843750015f);
                vec_add_ba(&s20, &m->q[1], &s40);
            }
            if (t > 2.0f && t < 12.0f) {
                fe_func_003C41A0(&s20.z, pv->f[0x2F8 / 4] + 1.0f, 0.1f, 0.2f, 0.1f, &pv->b[0x300]);
            }
            if (t == 12.0f) {
                pv->f[0x300 / 4] = 0.0f;
            }
            if (t > 12.0f && t < 18.0f) {
                fe_func_003C41A0(&s20.z, fe_func_003C3D30(&m->q[1], 0, 0, 0.5f), 0.027777778f, 0.333333343f, 0.25f, &pv->b[0x300]);
            }
            if (t > 2.0f && t < 18.0f) {
                vec_sub_ab(&s30, &s20, &m->q[1]);
                walker_move_by(m, &s30);
            } else {
                walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
            }
            if (m->b[0x60] & 2) {
                if (fe_func_00382468(0xA) == 0) {
                    if (m->b[0x43] != 9) {
                        fe_func_003C3A10_00350750(m, 9, 0, 8);
                    }
                    func_L01_004450F0_00350750(m, 0xD, -1);
                } else {
                    func_L01_004450F0_00350750(m, 8, -1);
                    if (m->b[0x43] != 4) {
                        fe_func_003C3A10_00350750(m, 4, 0, 6);
                    }
                }
            }
        }
        break;
    case 13:
        walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
        if (m->b[0x60] & 2) {
            func_L01_004450F0_00350750(m, 8, -1);
            if (m->b[0x43] != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 6);
            }
        }
        break;
    case 11:
        if (moby_state_entered(m) != 0) {
            pv->h[0x2E6 / 2] = 0;
        }
        walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
        if (m->b[0x42] == 1) {
            f32 a;
            fe_func_003C2EC0(m, 0, &s50);
            a = fe_func_0038D160(s70.x, s70.y);
            if (fe_func_0038DBA0(a, fe_func_0038D160(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 0.436332315f) {
                pv->h[0x2E6 / 2] = m->uh[0x96 / 2] + 5;
            }
            if ((pv->h[0x2E6 / 2] != 0 && m->uh[0x96 / 2] == pv->h[0x2E6 / 2]) || D_001A4BE0_00350750.f[0x174 / 4] > 0.0333333351f) {
                if (m->b[0x43] != 4) {
                    fe_func_003C3A10_00350750(m, 4, 0, 6);
                }
                func_L01_004450F0_00350750(m, 8, -1);
            }
        }
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 2) {
                fe_func_003C3A10_00350750(m, 2, 0, 6);
            }
            func_L01_004450F0_00350750(m, 0xE, -1);
        }
        /* falls through: no break in the original */
    case 14:
        if (moby_state_entered(m) != 0) {
            pv->h[0x2E6 / 2] = 0;
        }
        walker_step_in_place_yaw(m, m->f[0xF8 / 4]);
        if (m->b[0x42] == 2) {
            f32 a;
            fe_func_003C2EC0(m, 0, &s20);
            a = fe_func_0038D160(s40.x, s40.y);
            if (fe_func_0038DBA0(a, fe_func_0038D160(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 0.436332315f) {
                pv->h[0x2E6 / 2] = m->uh[0x96 / 2] + 5;
            }
            if (pv->h[0x234 / 2] == 1
                && ((pv->h[0x2E6 / 2] != 0 && m->uh[0x96 / 2] == pv->h[0x2E6 / 2]) || D_001A4BE0_00350750.f[0x174 / 4] > 0.0333333351f)) {
                if (m->b[0x43] != 4) {
                    fe_func_003C3A10_00350750(m, 4, 0, 6);
                }
                func_L01_004450F0_00350750(m, 8, -1);
            }
        }
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 3) {
                fe_func_003C3A10_00350750(m, 3, 0, 4);
            }
            func_L01_004450F0_00350750(m, 5, -1);
        }
        break;
    case 21:
        if (moby_state_entered(m) != 0 && m->b[0x43] != 0) {
            fe_func_003C3A10_00350750(m, 0, 0, 0xA);
        }
        walker_step_in_place_yaw(m, fe_func_0038D160(((Obj_350750 *)pv->ptr[0x230 / 4])->f[0x10 / 4] - m->f[0x10 / 4], ((Obj_350750 *)pv->ptr[0x230 / 4])->f[0x14 / 4] - m->f[0x14 / 4]));
        if (func_L01_00353DC8_00350750(m, pv->ptr[0x230 / 4]) == 0) {
            func_L01_004450F0_00350750(m, 0x16, -1);
        }
        break;
    case 22: {
        Obj_350750 *t;
        if (m->b[0x43] != 9) {
            fe_func_003C3A10_00350750(m, 9, 0, 0xA);
        }
        t = (Obj_350750 *)pv->ptr[0x230 / 4];
        walker_step_in_place_yaw(m, fe_func_0038D160(t->f[0x10 / 4] - m->f[0x10 / 4], t->f[0x14 / 4] - m->f[0x14 / 4]));
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 0) {
                fe_func_003C3A10_00350750(m, 0, 0, 6);
            }
            func_L01_004450F0_00350750(m, 0x17, -1);
        }
        break;
    }
    case 23:
        func_L01_004450F0_00350750(m, 2, 1);
        break;
    case 19: {
        Obj_350750 *o;
        if (moby_state_entered(m) != 0) {
            pv->i[0xA8 / 4] |= 0x400;
        }
        if (pv->f[0x34C / 4] < 1.0f) {
            pv->f[0x34C / 4] += tyhrranoid_leap_grow_rate_us;
            if (pv->f[0x34C / 4] > 1.0f) {
                pv->f[0x34C / 4] = 1.0f;
            }
            m->f[0x2C / 4] = ((Obj_350750 *)m->ptr[0x24 / 4])->f[0x24 / 4] * pv->f[0x34C / 4] * pv->f[0x5D4 / 4];
        }
        pv->f[0x118 / 4] -= 0.00272222236f;
        pv->f[0x110 / 4] *= 0.99000001f;
        pv->f[0x114 / 4] *= 0.99000001f;
        if (pv->f[0x118 / 4] < -0.450000018f) {
            pv->f[0x118 / 4] = -0.450000018f;
        }
        if (pv->ptr[0x348 / 4] != 0) {
            ((Obj_350750 *)pv->ptr[0x348 / 4])->i[0x98 / 4] = 0;
        }
        walker_move_by(m, &pv->b[0x110]);
        if ((o = (Obj_350750 *)pv->ptr[0x348 / 4]) != 0) {
            o->i[0x98 / 4] = ((Obj_350750 *)o->ptr[0x24 / 4])->i[0x10 / 4];
        }
        if (m->f[0x18 / 4] - fe_func_003C3D30(&m->q[1], 0, 0, 0.5f) < 0.25f) {
            walker_step_in_place(m);
            func_L01_004450F0_00350750(m, 0x14, -1);
        }
        break;
    }
    case 20:
        if (moby_state_entered(m) != 0) {
            if (m->b[0x43] != 5) {
                fe_func_003C3A10_00350750(m, 5, 0, 0xA);
            }
            pv->i[0xA8 / 4] &= ~0x400;
        }
        walker_step_in_place(m);
        if (m->b[0x60] & 2) {
            func_L01_004450F0_00350750(m, 8, 3);
            if (m->b[0x43] != 4) {
                fe_func_003C3A10_00350750(m, 4, fe_func_00382498(0, 0xA), 0);
            }
        }
        break;
    case 24: {
        f32 t;
        if (moby_state_entered(m) != 0) {
            if (m->b[0x43] != 4) {
                fe_func_003C3A10_00350750(m, 4, 0, 6);
            }
            pv->f[0x300 / 4] = 0.0666666701f;
        }
        pv->f[0x300 / 4] += tyhrranoid_warp_fall_acceleration_us;
        t = 1.0f - (pv->f[0x300 / 4] + 0.0666666701f) / 0.13333334f;
        *(u128_t *)&s30 = pv->q[0x2F0 / 16];
        *(u128_t *)&s40 = pv->q[0x320 / 16];
        fe_func_003C4098(&s20, &s30, &s40, t);
        s20.z = m->f[0x18 / 4] + pv->f[0x300 / 4];
        m->f[0xF4 / 4] = t * 1.57079637f;
        vec_sub_ab(&s30, &s20, &m->q[1]);
        walker_move_by(m, &s30);
        if (t >= 1.0f) {
            func_L01_004450F0_00350750(m, 0x19, -1);
        }
        break;
    }
    case 25:
        if (moby_state_entered(m) != 0) {
            m->q[1] = pv->q[0x320 / 16];
            m->f[0xF4 / 4] = 1.57079637f;
            if (fe_func_00382468(0xA) == 0) {
                if (m->b[0x43] != 9) {
                    fe_func_003C3A10_00350750(m, 9, 0, 6);
                }
            } else if (m->b[0x43] != 0xB) {
                fe_func_003C3A10_00350750(m, 0xB, 0, 6);
            }
            pv->f[0x328 / 4] = fe_func_003C3D30(&pv->b[0x320], 0, 0, 0.5f);
            initialize_moby_transform_history(m, &pv->b[0x480]);
            moby_trail_add(&pv->b[0x480], 0x20, 1, D_L01_001DD514);
            moby_trail_add(&pv->b[0x480], 0x18, 2, D_L01_001DD514);
            moby_trail_add(&pv->b[0x480], 0x10, 3, D_L01_001DD514);
            moby_trail_add(&pv->b[0x480], 8, 4, D_L01_001DD514);
            if (level_current_us == 0xD) {
                level_l01_sound_play(0x13, 0, m, 0);
            }
        }
        pv->f[0x300 / 4] += tyhrranoid_warp_fall_acceleration_us;
        if (pv->f[0x300 / 4] < tyhrranoid_warp_fall_speed_limit_us) {
            pv->f[0x300 / 4] = tyhrranoid_warp_fall_speed_limit_us;
        }
        qzero(&s20);
        s20.z = pv->f[0x300 / 4];
        walker_move_by(m, &s20);
        update_moby_transform_history(&pv->b[0x480], D_L01_001DD518);
        s30.x = fe_func_0038D098(m->f[0xF8 / 4]) * 0.5f;
        s30.y = fe_func_0038D0B0(m->f[0xF8 / 4]) * 0.5f;
        s30.z = 0.0f;
        vec_add_ba(&s30, &s30, &m->q[1]);
        if (ball_damage_pushed(m, 0.5f, &s30, 0x2000001, 1.0f, 1.0f, 0, 1, 0) != 0
            && (u8 *)coll_hit_moby_us[0] == D_001A4BE0_00350750.ptr[0x25C0 / 4]) {
            D_001A4BE0_00350750.h[0x1DE / 2] = 0x3C;
        }
        if (m->f[0x18 / 4] <= pv->f[0x328 / 4]) {
            func_L01_004450F0_00350750(m, 0x1A, -1);
        }
        break;
    case 26:
        if (moby_state_entered(m) != 0) {
            clear_moby_transform_history(&pv->b[0x480]);
            func_L01_00315900_00350750(m, 0, func_L01_00353880_00350750);
        }
        break;
    }
    vec_sub_ab(&s20, &s10, &m->q[1]);
    if (fe_func_0038CEA8(&s20) < pv->f[0x98 / 4] * 0.5f) {
        pv->i[0x3A0 / 4]++;
    } else {
        pv->i[0x3A0 / 4]--;
    }
    func_L01_003535F0_00350750(m);
}
/* localdecomp:end func_L01_0034FC70 */
