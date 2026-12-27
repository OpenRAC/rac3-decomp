#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
#include "structs/globals_gameplay.h"

/* NTSC-U version of `energy_shot_update`: the lifetime is 0xB5 frames (60 Hz), not 0x97. */
/* localdecomp:start func_L07_0035D0F0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 counter;
    /* 0x18 */ s32 light;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ f32 damage;
    /* 0x28 */ s32 flags;
} EnergyShotVars;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ EnergyShotVars *unk_68;
    /* 0x6C */ u8 unk_6C[0x3E];
    /* 0xAA */ u16 unk_AA;
} EnergyShotMoby;
extern struct CollLineResult coll_line_result_us;
extern struct LightSlots light_slots_l07_us[];
extern void explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage_us(void *, s32, void *, void *, f32);
extern void moby_remove_us(void *);
extern s32 sphere_frustum_classify_us(void *, f32);
extern void func_L01_004026A0_0035D0F0(void *, void *);
extern void light_remove(s32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void energy_shot_draw(u8 *);
extern void energy_shot_trail_us(void *, vu0_v4 *, vu0_v4 *);

/* Update of an energy shot: flies, damaging what it hits, keeps a light on itself, and ends in an
   explosion after a hit or when it leaves the world or gets too old. */
void energy_shot_update_us(EnergyShotMoby *m) {
    s32 st = m->unk_20;
    EnergyShotVars *p = m->unk_68;
    vu0_v4 v90;
    vu0_v4 vA0;
    EnergyShotDamage sB0;
    switch (st) {
    case 0: {
        s32 hit;
        vu0_v4 *pv = &v90;
        *pv = m->pos;
        vec_add_ba(&m->pos, &p->vel, &m->pos);
        if (m->pos.x < 2.0f || 1021.0f < m->pos.x || m->pos.y < 2.0f || 1021.0f < m->pos.y ||
            m->pos.z < 2.0f || 1021.0f < m->pos.z) {
            if (p->light != -1) light_remove(p->light);
            p->light = -1;
            moby_remove_us(m);
            return;
        }
        p->counter++;
        moby_list_coll_on();
        hit = coll_line_us(pv, &m->pos, 0, m, 0);
        if (hit) {
            struct Moby *h = coll_line_result_us.moby;
            if (h != 0 && h->oclass == 0x186D && h->state != 2 && h->state != 5) h->state = 4;
        }
        moby_list_coll_off();
        if (hit) {
            struct CollLineResult *t = &coll_line_result_us;
            if (t->moby == 0 || t->moby != p->unk_1C) {
                vu0_v4 *tv;
                tv = &t->position;
                m->pos = *tv;
                m->unk_20 = 1;
                vA0 = p->vel;
                vec_scale_us(&vA0, &vA0, 2.0f);
                vA0.w = 5627.925f;
                damage_info_fill(&sB0, m, p->flags, p->damage, &vA0);
                sB0.unk_19 = 1;
                sB0.unk_1A = m->unk_AA;
                sB0.unk_18 = 0;
                if (t->moby != 0) {
                    if (t->moby != p->unk_1C) ball_damage_us(tv, 0, m, &sB0, 4.0f);
                } else {
                    ball_damage_us(tv, 0, m, &sB0, 4.0f);
                }
            }
        }
        if (p->light == -1) {
            p->light = light_add_floats(&m->pos, 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            struct LightSlots *l = &light_slots_l07_us[p->light];
            *(vu0_v4 *)&l->pos = m->pos;
            l->z = l->z + 1.0f;
            l->w = 5.0f;
            l->red = 0.45f;
            l->green = 0.2f;
            l->blue = 1.0f;
            *(f32 *)&l->x = 0.0f;
        }
        if (p->counter < 0xB5) break;
        if (p->light != -1) light_remove(p->light);
        p->light = -1;
        moby_remove_us(m);
        return;
    }
    case 1:
        vec_set_length_us(&vA0, p, -0.5f);
        vec_add_ba(&vA0, &m->pos, &vA0);
        explosion_spawn_us(&vA0, 0, 15, 12, 12, 12, 12, 1, 1.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1, 1, 0, 1,
                          0x210000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                          0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        if (p->light != -1) light_remove(p->light);
        p->light = -1;
        moby_remove_us(m);
        return;
    }
    vA0 = m->pos;
    vA0.w = 0.5f;
    if (sphere_frustum_classify_us(&vA0, 96.0f) > 0) {
        func_L01_004026A0_0035D0F0(energy_shot_draw, m);
        sB0.pos = m->pos;
        energy_shot_trail_us(m, &sB0.pos, &v90);
    }
}
/* localdecomp:end func_L07_0035D0F0 */
