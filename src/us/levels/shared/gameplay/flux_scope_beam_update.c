#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
/* NTSC-U counterpart of func_L01_0037DC70 (src/levels/shared/L01_0037C798.c): 5 -> 6, 0x16 -> 0x1A, 0x11 -> 0x14, 8 -> 10 (twice), 3 -> 4 */
/* localdecomp:start func_L01_0037CB68 */
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 p21[0x47]; u8 *p68; u8 p6C[0x3E]; u16 hAA;
} FluxBeamMoby;
typedef struct {
    vu0_v4 v0; vu0_v4 v10; u8 p20[0x14]; s32 w34; u8 p38[4]; f32 f3C; s32 w40; u8 p44[4]; s32 w48; s32 w4C;
} St_37DC70;
typedef struct { u8 p0[0xAA]; s16 hAA; } FluxHitMoby;
typedef struct { u8 p0[0x18]; FluxHitMoby *w18; u8 p1C[4]; vu0_v4 v20; } FluxCollisionResult;
typedef struct { vu0_v4 v; u8 p10[8]; u8 b18; u8 b19; u16 h1A; u8 p1C[0x14]; } FluxDamageRecord;
typedef struct { u8 p0; u8 b1; u8 p2[0xEE]; } FluxBeamWeaponRow;
extern FluxCollisionResult coll_result_us;
extern vu0_v4 coll_hit_point_us_l01;
extern vu0_v4 hero_aim_dir_us;
extern u8 item_weapon_rows_us[];
extern FluxBeamWeaponRow weapon_table_l01_us[];
extern s32 flux_scope_ring_timer_us;
extern f32 flux_scope_ring_scale_y_us;
extern f32 flux_scope_ring_scale_x_us;
typedef struct { s32 a; s32 b; } FluxScopeShotStatus;
extern FluxScopeShotStatus D_L01_001E1E10_0037CB68;
extern s32 D_L01_001DFBC0_0037CB68;
extern s32 D_L01_002B3B40[];
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 func_003D4D00_0037DC70(void *, s32, void *, void *, f32);
extern s32 func_0038CAD0(s32 *);
extern void func_003C2880(void *);
extern void func_L01_004026A0_0037CB68(void *, void *);
extern void flux_scope_beam_rings();
extern void flux_scope_beam_draw();
extern void flux_scope_beam_sparks_us();

void flux_scope_beam_update(FluxBeamMoby *m) {
    s32 *p;
    vu0_v4 old;
    vu0_v4 v10;
    vu0_v4 vA0;
    FluxDamageRecord sB0;
    vu0_v4 v60;
    FluxBeamMoby *hit;
    s32 i;
    s32 off;

    p = (s32 *)m->p68;
    if (m->b20 != 0) {
        return;
    }
    old = m->pos;
    if (p[18] != 0) {
        vec_add_ab(&m->pos, &m->pos, (p + 4));
    } else {
        vec_add_ab(&m->pos, &m->pos, p);
    }
    p[13]++;
    if (((FluxBeamWeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x6F] * 0xF0))->b1 == 0) {
        if (p[19] == 0) {
            if (!(m->pos.x < 2.0f || 1021.0f < m->pos.x || m->pos.y < 2.0f || 1021.0f < m->pos.y ||
                  m->pos.z < 2.0f || 1021.0f < m->pos.z)) {
                if (func_003D3CB0(&old, &m->pos, 0, m, 0)) {
                    p[19] = 1;
                    v10 = coll_hit_point_us_l01;
                    vA0 = hero_aim_dir_us;
                    func_0038CE20(&vA0, &vA0, 1.0f);
                    vA0.w = 5627.925f;
                    damage_info_fill(&sB0, m, p[16], ((f32 *)p)[15], &vA0);
                    sB0.b19 = 1;
                    sB0.h1A = m->hAA;
                    sB0.b18 = 0;
                    func_003D4D00_0037DC70(&v10, 0, m, &sB0, 0.6f);
                    if (p[18] != 0) {
                        func_0038CF68((p + 4), (p + 4), -0.2f);
                        vec_add_ab(&v60, &v10, (p + 4));
                    } else {
                        func_0038CF68(p, p, -0.2f);
                        vec_add_ab(&v60, &v10, p);
                    }
                }
            }
        }
    } else {
        hit = 0;
        for (i = 0; i < 6; i++) {
            if (m->pos.x < 2.0f || 1021.0f < m->pos.x || m->pos.y < 2.0f || 1021.0f < m->pos.y ||
                m->pos.z < 2.0f || 1021.0f < m->pos.z) {
                continue;
            }
            if (func_003D3CB0(&old, &m->pos, 0, hit, 0)) {
                FluxCollisionResult *t = &coll_result_us;
                if (t->w18 != 0 && t->w18->hAA == 0x1CF7) {
                    break;
                }
                v10 = t->v20;
                hit = (FluxBeamMoby *)t->w18;
                vA0 = hero_aim_dir_us;
                func_0038CE20(&vA0, &vA0, 1.75f);
                vA0.w = 5627.925f;
                damage_info_fill(&sB0, m, p[16], ((f32 *)p)[15], &vA0);
                sB0.b18 = 0;
                sB0.h1A = m->hAA;
                sB0.b19 = 1;
                off = item_weapon_rows_us[0x6F] * 0xF0;
                if (((FluxBeamWeaponRow *)((u8 *)weapon_table_l01_us + off))->b1 >= 3) {
                    func_003D4D00_0037DC70(&v10, 0, m, &sB0, 2.5f);
                } else {
                    func_003D4D00_0037DC70(&v10, 0, m, &sB0, 0.8f);
                }
                if (p[18] != 0) {
                    func_0038CF68((p + 4), (p + 4), -0.2f);
                    vec_add_ab(&v60, &v10, (p + 4));
                } else {
                    func_0038CF68(p, p, -0.2f);
                    vec_add_ab(&v60, &v10, p);
                }
            }
        }
    }
    if (func_0038CAD0(&flux_scope_ring_timer_us) == 0 && ((FluxBeamWeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x6F] * 0xF0))->b1 >= 3) {
        if (flux_scope_ring_timer_us >= 6) {
            flux_scope_ring_scale_y_us += 0.05f;
            flux_scope_ring_scale_x_us += 0.05f;
        } else {
            flux_scope_ring_scale_y_us -= 0.05f;
            flux_scope_ring_scale_x_us -= 0.05f;
        }
        func_L01_004026A0_0037CB68(flux_scope_beam_rings, m);
    }
    if (p[13] >= 0x1A) {
        func_003C2880(m);
        return;
    }
    if (p[18] != 0) {
        if (p[13] < 0x14) {
            func_L01_004026A0_0037CB68(flux_scope_beam_draw, m);
            func_L01_004026A0_0037CB68(flux_scope_beam_sparks_us, m);
        }
        if (p[13] == 10) {
            D_L01_001E1E10_0037CB68.a = 2;
            D_L01_001E1E10_0037CB68.b = D_L01_001DFBC0_0037CB68;
        }
    } else {
        if (p[13] < 10) {
            func_L01_004026A0_0037CB68(flux_scope_beam_draw, m);
            func_L01_004026A0_0037CB68(flux_scope_beam_sparks_us, m);
        }
        if (p[13] == 4) {
            D_L01_001E1E10_0037CB68.a = 2;
            D_L01_001E1E10_0037CB68.b = D_L01_001DFBC0_0037CB68;
        }
        D_L01_002B3B40[3] = ((0xBF - p[13] * 15) << 24) | 0x808080;
        D_L01_002B3B40[4] = ((0xBF - p[13] * 15) << 24) | 0x8080B4;
    }
}
