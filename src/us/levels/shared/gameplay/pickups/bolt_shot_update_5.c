#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"

typedef struct {
    u8 pad0[0x18];
    u8 unk_18;
    u8 unk_19;
    u16 oclass;
    u8 pad1C[0x30 - 0x1C];
} ShotDamageRecord;


extern void moby_remove_us(s32);
extern void vec_set_length_us(f32 *, void *, f32);
typedef struct {
    u8 pad0[0x1C];
    f32 unk_1C;
    struct Hero *tgt;
    s32 unk_24;
} V_3CCED8;
extern void damage_info_fill(ShotDamageRecord *, struct Hero *, int, f32, f32 *);
extern int coll_line_us(int, void *, int, struct Hero *, ShotDamageRecord *);
typedef struct {
    f32 unk_00[4];
    u8 pad10[4];
    f32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    f32 unk_20;
    f32 unk_24;
} V_3CE3D0;


/* localdecomp:start func_L01_003CD580 */
extern struct Hero hero_us;
extern u8 cheat_big_clank_us[8];
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
__asm__(".extern D_001D5470, 16");
__asm__(".extern D_L01_001DF298, 4");
__asm__(".extern D_L01_001DF2A0, 4");
__asm__(".extern D_L01_001D6694, 4");
extern f32 wrench_blade_scale_us;
extern s32 wrench_blade_trail_length_us;
extern s32 game_mode_current_us;
extern void moby_sounds_stop(void *, s32);
extern s32 hero_camera_allowed(void);
extern void mat3_normalize_columns(void *);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void moby_point_position_us(u8 *, s32, f32 *);
extern void copy_matrix_rows3_us(void *, void *);
extern void approach_float_us(void *, f32, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void wrench_blade_draw(u8 *);
extern void wrench_blade_record_trail(u8 *);

/* Update of the moby held for hero item 9, probably a blade weapon: follows the hero's hand and
   hides it when the game mode or hero state calls for it, removing it once the hand item changes.
   */
void wrench_blade_update_us(struct Moby *a0) {
    BoltShotUpdateWrenchBladeVars *v = (BoltShotUpdateWrenchBladeVars *)*(struct Moby **)&a0->pvar;
    s32 flag = 1;
    vu0_v4 m[4];
    ShotDamageRecord t;
    struct WeaponRow *row;
    vu0_v4 *p1, *p3, *p70, *p80, *p90;
    ShotDamageRecord *tp;
    f32 rf;
    s32 n2;
    vu0_v4 q70;
    vu0_v4 q80;
    vu0_v4 q90;
    s32 i;
    u8 *p22;

    if (a0->state == 0) {
        a0->update_dist = 0xFF;
        hero_us.unk_25E6 = 1;
        if (hero_us.item_slots[0].item != 9) {
            a0->collision = 0;
            a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            if ((struct Moby *)*(struct Moby **)&hero_us.pending != a0) {
                a0->state_time = 0;
            } else {
                *(struct Moby **)&hero_us.pending = 0;
                moby_remove_us((s32)a0);
                return;
            }
        } else {
            ((struct Moby **)&(*(struct Hero *)&hero_us))[0x480]->mode_flags |= 0x80;
            a0->state = 1;
            a0->mode_flags |= 0x100;
            a0->scale = ((f32 *)*(struct Moby **)&a0->pclass)[0x9] * 0.3f * wrench_blade_scale_us;
            v->unk_610 = 0x4096006B;
            v->unk_614 = 0x450030;
            v->unk_604 = 2.0f;
            v->unk_608 = 2.0f;
            a0->state_time = 0;
        }
    }
    if (a0->state != 1) {
        return;
    }
    if (a0->state_time < 200) {
        a0->state_time = a0->state_time + 1;
    }
    if (hero_us.item_slots[0].item != 9) {
        a0->collision = 0;
        a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(a0, 1);
        if ((struct Moby *)*(struct Moby **)&hero_us.pending == a0) {
            *(struct Moby **)&hero_us.pending = 0;
            moby_remove_us((s32)a0);
            return;
        }
    } else {
        if (hero_us.body_kind == 1 || game_mode_current_us == 2 || (hero_us.no_firing != 0 && hero_us.state != 0x37)) {
            a0->collision = 0;
            a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            return;
        }
        if ((hero_camera_allowed() == 2 || hero_us.state == 1 || hero_us.state == 0x1D) && hero_us.item_slots[0].thrown == 0) {
            a0->collision = 0;
            a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            flag = 0;
        } else {
            if (hero_us.body_kind == 3) {
                a0->collision = 0;
                a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(a0, 1);
                return;
            }
            if (cheat_big_clank_us[9] == 0) {
                a0->collision = 0;
                a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(a0, 1);
                ((struct Moby **)&(*(struct Hero *)&hero_us))[0x480]->mode_flags &= 0xFF7F;
                if ((struct Moby *)*(struct Moby **)&hero_us.pending == a0) {
                    *(struct Moby **)&hero_us.pending = 0;
                    moby_remove_us((s32)a0);
                    return;
                }
            } else {
                ((struct Moby **)&(*(struct Hero *)&hero_us))[0x480]->mode_flags |= 0x80;
                for (i = 0; i < 4; i++) {
                    if (((struct Moby **)&(*(struct Hero *)&hero_us))[0x1E00 / 4 + i] != 0) {
                        ((struct Moby **)&(*(struct Hero *)&hero_us))[0x1E00 / 4 + i]->mode_flags |= 0x80;
                    }
                }
                a0->mode_flags &= 0xFFBE;
                a0->mode_flags |= ((u16 *)*(struct Moby **)&a0->pclass)[0x22] & 0x1000;
                a0->collision = ((s32 *)*(struct Moby **)&a0->pclass)[0x4];
            }
        }
    }
    if (v->unk_620 < 6) {
        v->unk_620 = v->unk_620 + 1;
    }
    if (hero_us.item_slots[0].item == 9) {
        *(vu0_q *)&a0->position.x = *(vu0_q *)&((struct Moby **)&(*(struct Hero *)&hero_us))[0x480]->position.x;
        *(vu0_q *)&a0->matrix[0].x = *(vu0_q *)&((struct Moby **)&(*(struct Hero *)&hero_us))[0x480]->matrix[0].x;
        *(vu0_q *)&a0->matrix[1].x = *(vu0_q *)&((struct Moby **)&(*(struct Hero *)&hero_us))[0x480]->matrix[1].x;
        *(vu0_q *)&a0->matrix[2].x = *(vu0_q *)&((struct Moby **)&(*(struct Hero *)&hero_us))[0x480]->matrix[2].x;
        *(vu0_q *)&a0->rotation.x = *(vu0_q *)&((struct Moby **)&(*(struct Hero *)&hero_us))[0x480]->rotation.x;
        mat3_normalize_columns(&*(u8 *)&a0->matrix[0].x);
        refresh_moby_spatial_bounds_from_basis_us(a0);
    } else {
        moby_joint_matrix_us(*(struct Moby **)&hero_us.body_moby, 0, m);
        *(vu0_q *)&a0->position.x = *(vu0_q *)&m[3];
        copy_matrix_rows3_us(&*(u8 *)&a0->matrix[0].x, m);
        mat3_normalize_columns(&*(u8 *)&a0->matrix[0].x);
        refresh_moby_spatial_bounds_from_basis_us(a0);
    }
    if ((hero_us.state - 0x13 < 2U || hero_us.item_slots[0].thrown != 0) && a0->state_time >= 11) {
        approach_float_us(&v->unk_604, 3.5f, 0.100000009f);
        approach_float_us(&v->unk_608, 1.5f, 0.100000009f);
        moby_point_position_us((u8 *)a0, 2, (f32 *)&m[0]);
        p1 = &m[1];
        moby_point_position_us((u8 *)a0, 3, (f32 *)p1);
        vec_sub_ba(&m[2], &m[0], &m[1]);
        vec_set_length_us((f32 *)&m[2], &m[2], v->unk_608);
        vec_add_ba(&m[1], &m[2], &m[0]);
        p3 = &m[3];
        n2 = wrench_blade_trail_length_us - 2;
        p22 = (u8 *)(((v->unk_60C + n2) % wrench_blade_trail_length_us) * 16) + (s32)v;
        vec_sub_ab(&m[3], &((u8 *)v)[v->unk_60C * 16], p22);
        vec_set_length_us((f32 *)p3, p3, 2.5f);
        m[3].z = 1.0f;
        m[3].w = 5627.9248f;
        row = &weapon_table_l01_us[item_weapon_rows_us[9]];
        rf = row->damage;
        if (hero_us.state == 0x14) {
            rf = row->damage_more[0];
        }
        tp = &t;
        damage_info_fill(tp, (struct Hero *)a0, 0x10000, rf, (f32 *)p3);
        t.unk_19 = 1;
        t.oclass = a0->oclass;
        t.unk_18 = 0;
        coll_line_us((int)&m[0], p1, 9, (struct Hero *)a0, tp);
        p80 = &q80;
        p90 = &q90;
        p70 = &q70;
        vec_sub_ba(&q90, p22, &*(u8 *)&hero_us.pos.x);
        vec_sub_ba(&q70, &m[1], &*(u8 *)&hero_us.pos.x);
        dir_turn_towards(p80, p90, p70, 0, 0.2f);
        vec_add_ab(&q80, &q80, &*(u8 *)&hero_us.pos.x);
        coll_line_us((int)&m[0], p80, 9, (u8 *)hero_us.body_moby, tp);
        dir_turn_towards(p80, p90, p70, 0, 0.4f);
        vec_add_ab(&q80, &q80, &*(u8 *)&hero_us.pos.x);
        coll_line_us((int)&m[0], p80, 9, (u8 *)hero_us.body_moby, tp);
        dir_turn_towards(p80, p90, p70, 0, 0.6f);
        vec_add_ab(&q80, &q80, &*(u8 *)&hero_us.pos.x);
        coll_line_us((int)&m[0], p80, 9, (u8 *)hero_us.body_moby, tp);
        dir_turn_towards(p80, p90, p70, 0, 0.8f);
        vec_add_ba(&q80, &q80, &*(u8 *)&hero_us.pos.x);
        coll_line_us((int)&m[0], p80, 9, (u8 *)hero_us.body_moby, tp);
        coll_line_us((int)&m[0], p22, 9, (u8 *)hero_us.body_moby, tp);
    } else {
        approach_float_us(&v->unk_604, 1.75f, 0.100000009f);
        approach_float_us(&v->unk_608, 2.0f, 0.100000009f);
    }
    if (hero_us.item_slots[0].item == 9 && flag != 0) {
        draw_callback2_add(wrench_blade_draw, a0);
    }
    wrench_blade_record_trail((u8 *)a0);
}
/* localdecomp:end func_L01_003CD580 */
