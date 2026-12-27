#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/aquatos_records.h"
#include "structs/gameplay_types.h"

/* NTSC-U version of `energy_bolt_update`: the lifetime limit is 120 frames (60 Hz). */
/* localdecomp:start func_L04_00354138 */

extern u8 *coll_hit_moby_marcadia_us[];
extern u8 *coll_hit_result_marcadia_us[];
extern void energy_bolt_draw(u8 *);
extern void energy_bolt_burst_us(f32, void *, u32, u32, u32, u32, u32);
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 ball_damage_us(s32, s32, f32, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_remove_us(void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void draw_callback_add(void *, void *);


/* Update of an energy bolt: moves it, damages what its path hits, and after 100 frames blows up
   whatever is around it. State 1 spawns the impact burst and removes the moby; while flying it
   queues the trail draw. */
void energy_bolt_update_us(struct Moby *p) {
    struct EnergyBoltVars *st;
    u8 *t;
    struct Moby *h;
    u8 *g;
    vu0_v4 np;
    u8 info[0x30];
    vu0_v4 dir;
    u8 info2[0x30];
    s32 hit;

    st = p->pvar;
    t = p;
    if (st->skip_source != 0xFFFFFFFF) {
        t = (u8 *)st->source;
    }
    st->counter++;
    if (st->counter >= 0x79) {
        ball_damage_pushed((s32)p, 0.6f, (s32)(&p->position), st->damage_flags, st->damage, 0.0f, 0, 1, 0);
        moby_set_state(p, 1, -1);
    }
    switch (p->state) {
    case 0:
        st->unk_38 = st->unk_38 + st->phase_step;
        vec_add_ba(&np, &p->position, st);
        damage_info_fill(info, p, st->damage_flags, st->damage, st);
        ((struct FireballDamage *)info)->oclass = p->oclass;
        ((struct FireballDamage *)info)->unk_10 = st->source;
        ((struct FireballDamage *)info)->skip_source = st->skip_source;
        info[0x19] = 1;
        info[0x18] = 0;
        moby_list_coll_on();
        hit = coll_line_us(&p->position, &np, 0, t, info);
        if (hit != 0) {
            h = coll_hit_moby_marcadia_us[0];
            if (h != 0 && h->oclass == 0x186D && h->state != 2 && h->state != 5) {
                h->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            g = (u8 *)coll_hit_result_marcadia_us;
            if (((EnergyBoltUpdateCollResult *)g)->unk_18 != 0) {
                if (((EnergyBoltUpdateCollResult *)g)->unk_18 != st->source) {
                    dir = st->push;
                    vec_scale_us(&dir, &dir, 2.0f);
                    dir.w = 5627.925f;
                    damage_info_fill(info2, p, st->damage_flags, st->damage, &dir);
                    info2[0x19] = 1;
                    ((struct FireballDamage *)info2)->oclass = p->oclass;
                    ((struct FireballDamage *)info2)->unk_14 = 0x10000;
                    info2[0x18] = 0;
                    ((struct FireballDamage *)info2)->unk_10 = st->source;
                    ((struct FireballDamage *)info2)->skip_source = st->skip_source;
                    ball_damage_us((s32)(g + 0x20), 0, 0.3f, (s32)p, (s32)info2);
                    moby_set_state(p, 1, -1);
                    return;
                }
            } else {
                dir = st->push;
                vec_scale_us(&dir, &dir, 3.0f);
                dir.w = 5627.925f;
                damage_info_fill(info2, p, st->damage_flags, st->damage, &dir);
                info2[0x19] = 1;
                ((struct FireballDamage *)info2)->oclass = (u16)p->oclass;
                info2[0x18] = 0;
                ((struct FireballDamage *)info2)->unk_10 = st->source;
                ((struct FireballDamage *)info2)->skip_source = st->skip_source;
                ball_damage_us((s32)(g + 0x20), 0, 0.6f, (s32)t, (s32)info2);
                moby_set_state(p, 1, -1);
                return;
            }
        }
        p->position = np;
        vec_scale_us(&dir, st, -0.5f);
        qzero(info2);
        break;
    case 1:
        energy_bolt_burst_us(5.85f, &p->position, 0x803B0612, 0x80DA5615, 0x64FFFFFF, 0x507030FF, 0x320000FF);
        moby_remove_us(p);
        return;
    }
    vec_rotate_axis_us(&p->matrix[2], &p->matrix[2], &p->matrix[1], 0.0f);
    vec_rotate_axis_us(p->matrix, p->matrix, &p->matrix[1], 0.0f);
    draw_callback_add(energy_bolt_draw, p);
}
/* localdecomp:end func_L04_00354138 */
