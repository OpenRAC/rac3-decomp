#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L39_005416E8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ s32 tgt;
    /* 0x14 */ f32 damage;
    /* 0x18 */ u8 unk_18[0xC];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 flags;
    /* 0x30 */ s32 shooter_id;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} EnergyBoltVars;
extern struct MpHero *mp_local_player_us;
extern struct CollResult coll_result_mp_us;
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void player_moby_lists_coll_off(void);
extern void vec_scale_us(void *, void *, f32);
extern void ball_damage_us(void *, s32, void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove_us(void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern void energy_bolt_burst_us(f32, void *, u32, u32, u32, u32, u32);
extern void energy_bolt_draw(void);

/* Update of an energy bolt: moves it, damages what it hits (skipping its owner when a shooter id
   is set), bursts in state 1, and removes it after 57 frames. */
void energy_l39_bolt_update_us(EnergyBoltMoby *o) {
    EnergyBoltVars *m = o->pvars;
    u8 *tgt = (u8 *)o;
    vu0_v4 v0; EnergyBoltDamageRecord s; vu0_v4 v40; EnergyBoltDamageRecord s2;
    s32 hit, a;
    void *p;

    if (m->shooter_id != 0xFFFFFFFF) {
        tgt = (u8 *)m->tgt;
    }
    m->unk_24 = m->unk_24 + 1;
    if (m->unk_24 >= 0x45) {
        moby_remove_us(o);
        return;
    }
    switch (o->state) {
    case 0:
        m->unk_38 = m->unk_38 + m->unk_3C;
        vec_add_ba(&v0, &o->pos, m);
        damage_info_fill(&s, o, m->flags, m->damage, m);
        s.unk_1A = o->unk_AA;
        s.shooter_id = m->shooter_id;
        s.unk_18 = 0;
        s.unk_19 = 1;
        a = -1; if (mp_local_player_us != 0) { a = mp_local_player_us->team; }
        player_moby_lists_coll_on(a);
        hit = coll_line_us(&o->pos, &v0, 0, tgt, &s);
        player_moby_lists_coll_off();
        if (hit != 0) {
            if (coll_result_mp_us.moby != 0) {
                if ((s32)coll_result_mp_us.moby != m->tgt) {
                    v40 = m->v;
                    vec_scale_us(&v40, &v40, 2.0f);
                    tgt = ((u8 *)&coll_result_mp_us.pos);
                    v40.w = 5627.9248f;
                    damage_info_fill(&s2, o, m->flags, m->damage, &v40);
                    s2.unk_19 = 1;
                    s2.unk_1A = o->unk_AA;
                    s2.unk_14 = 0x10001;
                    s2.unk_18 = 0;
                    s2.shooter_id = m->shooter_id;
                    a = -1; if (mp_local_player_us != 0) { a = mp_local_player_us->team; }
                    player_moby_lists_coll_on(a);
                    ball_damage_us(tgt, 0, o, &s2, 1.0f);
                    player_moby_lists_coll_off();
                    moby_set_state(o, 1, -1);
                    return;
                }
            } else {
                v40 = m->v;
                vec_scale_us(&v40, &v40, 3.0f);
                p = ((u8 *)&coll_result_mp_us.pos);
                v40.w = 5627.9248f;
                damage_info_fill(&s2, o, m->flags, m->damage, &v40);
                s2.unk_19 = 1;
                s2.unk_1A = o->unk_AA;
                s2.unk_18 = 0;
                s2.shooter_id = m->shooter_id;
                a = -1; if (mp_local_player_us != 0) { a = mp_local_player_us->team; }
                player_moby_lists_coll_on(a);
                ball_damage_us(p, 0, tgt, &s2, 2.0f);
                player_moby_lists_coll_off();
                moby_set_state(o, 1, -1);
                return;
            }
        }
        o->pos = v0;
        vec_scale_us(&v40, m, -0.5f);
        qzero(&s2);
        break;
    case 1:
        energy_bolt_burst_us(5.85f, &o->pos, 0x803B0612, 0x80DA5615, 0x64FFFFFF, 0x507030FF, 0x320000FF);
        moby_remove_us(o);
        return;
    default:
        break;
    }
    vec_rotate_axis_us(o->unk_E0, o->unk_E0, o->unk_D0, 0.0f);
    vec_rotate_axis_us(o->unk_C0, o->unk_C0, o->unk_D0, 0.0f);
    draw_callback_add(energy_bolt_draw, o);
}
/* localdecomp:end func_L39_005416E8 */
