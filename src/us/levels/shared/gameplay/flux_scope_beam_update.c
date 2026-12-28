#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
/*
 * NTSC-U version of `flux_scope_beam_update` in src/levels/shared/gameplay/points_extend_last.c.
 * Constants changed from PAL to NTSC-U: 5 -> 6, 0x16 -> 0x1A, 0x11 -> 0x14, 8 -> 10 (twice), 3 ->
 * 4.
 */
/* localdecomp:start func_L01_0037CB68 */
typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x14];
} FluxDamageRecord;
extern struct CollResult coll_result_us;
extern vu0_v4 coll_hit_point_us_l01;
extern vu0_v4 hero_aim_dir_us;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern s32 flux_scope_ring_timer_us;
extern f32 flux_scope_ring_scale_y_us;
extern f32 flux_scope_ring_scale_x_us;
extern FluxScopeShotStatus D_L01_001E1E10_0037CB68;
extern s32 D_L01_001DFBC0_0037CB68;
extern s32 D_L01_002B3B40[];
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 func_003D4D00_0037DC70(void *, s32, void *, void *, f32);
extern s32 text_fit_scale_forward_us(s32 *);
extern void moby_remove_us(void *);
extern void func_L01_004026A0_0037CB68(void *, void *);
extern void flux_scope_beam_rings();
extern void flux_scope_beam_draw();
extern void flux_scope_beam_sparks_us();

/* Per-frame update of a Flux Rifle beam: moves it, tests the step for hits and damages what it
   touches, queues its draw callbacks and removes it after 26 frames. At V1 it stops testing after
   the first hit; from V2 it makes up to six line tests a frame, each skipping the last moby hit,
   so it pierces. */
void flux_scope_beam_update_us(struct Moby *m) {
    struct FluxScopeBeamRecord *p;
    vu0_v4 old;
    vu0_v4 v10;
    vu0_v4 vA0;
    FluxDamageRecord sB0;
    vu0_v4 v60;
    struct Moby *hit;
    s32 i;
    s32 off;

    p = (struct FluxScopeBeamRecord *)m->pvar;
    if (m->state != 0) {
        return;
    }
    old = m->position;
    if (p->scoped != 0) {
        vec_add_ab(&m->position, &m->position, (&p->alt_velocity));
    } else {
        vec_add_ab(&m->position, &m->position, p);
    }
    p->counter++;
    if (((struct WeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x6F] * 0xF0))->level == 0) {
        if (p->unk_4C == 0) {
            if (!(m->position.x < 2.0f || 1021.0f < m->position.x || m->position.y < 2.0f || 1021.0f < m->position.y ||
                  m->position.z < 2.0f || 1021.0f < m->position.z)) {
                if (coll_line_us(&old, &m->position, 0, m, 0)) {
                    p->unk_4C = 1;
                    v10 = coll_hit_point_us_l01;
                    vA0 = hero_aim_dir_us;
                    func_0038CE20(&vA0, &vA0, 1.0f);
                    vA0.w = 5627.925f;
                    damage_info_fill(&sB0, m, p->flags, p->damage, &vA0);
                    sB0.unk_19 = 1;
                    sB0.unk_1A = m->oclass;
                    sB0.unk_18 = 0;
                    func_003D4D00_0037DC70(&v10, 0, m, &sB0, 0.6f);
                    if (p->scoped != 0) {
                        vec_set_length_us((&p->alt_velocity), (&p->alt_velocity), -0.2f);
                        vec_add_ab(&v60, &v10, (&p->alt_velocity));
                    } else {
                        vec_set_length_us(p, p, -0.2f);
                        vec_add_ab(&v60, &v10, p);
                    }
                }
            }
        }
    } else {
        hit = 0;
        for (i = 0; i < 6; i++) {
#ifdef VERSION_KR
            if ((m->position.x >= 2.0f) == 0 || (m->position.x <= 1021.0f) == 0 || (m->position.y >= 2.0f) == 0 || (m->position.y <= 1021.0f) == 0 ||
                (m->position.z >= 2.0f) == 0 || (m->position.z <= 1021.0f) == 0) {
#else
            if (m->position.x < 2.0f || 1021.0f < m->position.x || m->position.y < 2.0f || 1021.0f < m->position.y ||
                m->position.z < 2.0f || 1021.0f < m->position.z) {
#endif
                continue;
            }
            if (coll_line_us(&old, &m->position, 0, hit, 0)) {
                struct CollResult *t = &coll_result_us;
                if (t->moby != 0 && t->moby->oclass == 0x1CF7) {
                    break;
                }
                v10 = t->pos;
                hit = (struct Moby *)t->moby;
                vA0 = hero_aim_dir_us;
                func_0038CE20(&vA0, &vA0, 1.75f);
                vA0.w = 5627.925f;
                damage_info_fill(&sB0, m, p->flags, p->damage, &vA0);
                sB0.unk_18 = 0;
                sB0.unk_1A = m->oclass;
                sB0.unk_19 = 1;
                off = item_weapon_rows_us[0x6F] * 0xF0;
                if (((struct WeaponRow *)((u8 *)weapon_table_l01_us + off))->level >= 3) {
                    func_003D4D00_0037DC70(&v10, 0, m, &sB0, 2.5f);
                } else {
                    func_003D4D00_0037DC70(&v10, 0, m, &sB0, 0.8f);
                }
                if (p->scoped != 0) {
                    vec_set_length_us((&p->alt_velocity), (&p->alt_velocity), -0.2f);
                    vec_add_ab(&v60, &v10, (&p->alt_velocity));
                } else {
                    vec_set_length_us(p, p, -0.2f);
                    vec_add_ab(&v60, &v10, p);
                }
            }
        }
    }
    if (text_fit_scale_forward_us(&flux_scope_ring_timer_us) == 0 && ((struct WeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x6F] * 0xF0))->level >= 3) {
        if (flux_scope_ring_timer_us >= 6) {
            flux_scope_ring_scale_y_us += 0.05f;
            flux_scope_ring_scale_x_us += 0.05f;
        } else {
            flux_scope_ring_scale_y_us -= 0.05f;
            flux_scope_ring_scale_x_us -= 0.05f;
        }
        func_L01_004026A0_0037CB68(flux_scope_beam_rings, m);
    }
    if (p->counter >= 0x1A) {
        moby_remove_us(m);
        return;
    }
    if (p->scoped != 0) {
        if (p->counter < 0x14) {
            func_L01_004026A0_0037CB68(flux_scope_beam_draw, m);
            func_L01_004026A0_0037CB68(flux_scope_beam_sparks_us, m);
        }
        if (p->counter == 10) {
            D_L01_001E1E10_0037CB68.a = 2;
            D_L01_001E1E10_0037CB68.b = D_L01_001DFBC0_0037CB68;
        }
    } else {
        if (p->counter < 10) {
            func_L01_004026A0_0037CB68(flux_scope_beam_draw, m);
            func_L01_004026A0_0037CB68(flux_scope_beam_sparks_us, m);
        }
        if (p->counter == 4) {
            D_L01_001E1E10_0037CB68.a = 2;
            D_L01_001E1E10_0037CB68.b = D_L01_001DFBC0_0037CB68;
        }
        D_L01_002B3B40[3] = ((0xBF - p->counter * 15) << 24) | 0x808080;
        D_L01_002B3B40[4] = ((0xBF - p->counter * 15) << 24) | 0x8080B4;
    }
}
