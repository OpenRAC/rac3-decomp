#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L05_00369D58 */

extern struct Hero hero_us;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_daxx_us[];
extern u8 *coll_query_moby_list_daxx_us[];
extern vu0_q collision_hit_point_us;
extern u8 D_L05_0028DE80[];
extern void arc_burst_draw(u8 *);
extern s32 timer_tick_us(void *);
extern void arc_burst_spawn_effects_us(struct Moby *);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void gravity_up(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void arc_add_us(struct Moby *, u8 *, s32);
extern void weapon_shock_mod_us(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void arcs_update();
extern void func_L01_004026A0_00369D58(void *, void *);
extern void moby_remove_us(void *);


/* Update for a short-lived electric burst: each frame it damages the mobys within 10 units and
   sends lightning arcs to those it can hurt and to one random spot. When its timer runs out it
   frees its arcs and removes itself. */
void arc_burst_update_us(struct Moby *o) {
    struct ArcBurstSpawnEffectsVars *p;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 b;
    ArcBurstDamageInfo cc;
    s32 n;
    s32 i;
    u8 **ps;
    f32 r1;
    f32 sc;

    p = o->pvar;
    if (timer_tick_us(p) == 0) {
        arc_burst_spawn_effects_us(o);
        n = ball_damage_us(&o->position, 1, o, 0, 10.0f);
        if (n != 0 && weapon_table_daxx_us[item_weapon_rows_us[0x3F]].level != 0 && n > 0) {
            ps = coll_query_moby_list_daxx_us;
            for (i = n; i != 0; i--, ps++) {
                struct DamageRecord *t = moby_damage_record_us(*ps);
                if (t == 0) {
                    continue;
                }
                if ((((struct ArcBurstRecord *)*ps)->mode_flags & 0x4000) == 0) {
                    continue;
                }
                if (*ps == (u8 *)hero_us.body_moby) {
                    continue;
                }
                gravity_up(&o->position, &c);
                vec_set_length_us(&c, &c, t->aim_height);
                vec_add_ba(&a, *ps + 0x10, &c);
                arc_add_us(o, (u8 *)&a, 5);
                if (p->timer == 0x1D) {
                    if (weapon_table_daxx_us[item_weapon_rows_us[0x3F]].level >= 2) {
                        weapon_shock_mod_us(*ps, 0x3F, p->gun);
                    }
                }
                vec_sub_ba(&b, *ps + 0x10, &o->position);
                vec_set_length_us(&b, &b, 1.5f);
                vec_set_length_us(&cc, &cc, 2.0f);
                {
                    struct WeaponRow *r = &weapon_table_daxx_us[item_weapon_rows_us[0x3F]];
                    sc = r->damage * 0.001f;
                }
                if (p->unk_08 != 0) {
                    damage_info_fill(&cc, o, 0x110000, sc, &b);
                } else {
                    damage_info_fill(&cc, o, 0x210000, sc, &b);
                }
                cc.push = b;
                cc.unk_20 = 1;
                cc.push.w = 5627.925f;
                *(cc.unk_18) = 5;
                *(cc.unk_19) = 3;
                cc.unk_1A = ((struct ArcBurstRecord *)*ps)->oclass;
                damage_queue(*ps, &cc);
            }
        }
        r1 = rand_angle_us();
        dir_from_angles_us(&a, 7.0f, r1, rand_angle_us());
        vec_add_ab(&a, &a, &o->position);
        if (coll_line_us(&o->position, &a, 0, o, 0) != 0) {
            *(vu0_q *)&a = collision_hit_point_us;
        }
        arc_add_us(o, (u8 *)&a, 5);
        arcs_update(o);
        func_L01_004026A0_00369D58(arc_burst_draw, o);
    } else {
        s32 j;
        for (j = 15; j >= 0; j--) {
            ArcBurstUpdateData *e = D_L05_0028DE80 + j * 0xB0;
            e->unk_9C = 0;
        }
        moby_remove_us(o);
    }
}
/* localdecomp:end func_L05_00369D58 */
