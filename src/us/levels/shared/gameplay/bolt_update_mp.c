#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00564678 */
#include "vu0.h"


extern f32 bolt_fx_far_distance_mp_us;
__asm__(".extern D_L39_0024B664, 4");
extern u8 zero_vector_mp_us;
extern struct MpHero *mp_local_player_us;
extern struct CollResult coll_result_mp_us;

extern s32 sphere_in_view_mp(void *, s32, f32);
extern f32 func_L39_005B25C8_00564678(void);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void player_moby_lists_coll_off(void);
extern s32 moby_is_triggered(void *);
extern void bolt_impact_effect_mp(void *, s32, s32, f32);
extern void moby_set_triggered(void *, s32);
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void straight_shot_trail_callback(u8 *);
extern void draw_callback_add(void *, void *);
/* level 39 calls `moby_empty_update_8`'s place, level 45 another empty function */
extern void func_L01_0034F5E8_00564678(void *);
extern void moby_remove_us(void *);

/* Update function of a bolt projectile. Its head advances along its direction and is
   collision-tested; after 15 frames it stops growing and the tail catches up. A hit spawns an
   impact effect and damage and removes it. */
void bolt_update_mp_us(struct Moby *obj) {
    struct BoltVars *p = obj->pvar;
    vu0_q seg[2];
    vu0_v4 dir;
    BoltDamageRecord hit;
    vu0_v4 back;
    f32 t;
    f32 s;
    f32 scale;
    s32 r;
    s32 last;
    f32 step;
    s32 team;
    struct CollResult *g;
    vu0_v4 *pos;

    t = p->age + 1.0f;
    scale = p->unk_3C;
    p->age = t;
    if (t > 32.0f) {
        scale *= 1.0f - (t - 32.0f) / 6.0f;
    }
    scale = (scale > 1.0f) ? scale : 1.0f;
    if (t > 2.0f) {
        seg[0] = *(vu0_q *)&p->position;
    } else {
        seg[0] = *(vu0_q *)&p->position2;
    }
    seg[1] = *(vu0_q *)&p->position;
    ((f32 *)&seg[1])[3] = 0.5f;
    if (sphere_in_view_mp(&seg[1], 0, bolt_fx_far_distance_mp_us) != -1) {
        particle_spawn_ember_us(&p->position, &zero_vector_mp_us, 4, 0x60, p->color, (s32)func_L39_005B25C8_00564678(),
                          obj->scale * 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    }
    if (p->age < 15.0f) {
        p->unk_34 += p->unk_4C * NTSC_FRAME_TIME;
        vec_set_length_us(&p->position, &p->unk_20, p->unk_34);
        vec_set_length_us(&dir, &p->unk_20, 0.0666666701f);
        damage_info_fill(&hit, obj, 0x10001, scale, &dir);
        hit.oclass = obj->oclass;
        vec_add_ba(&p->position, &((ShieldStillActiveBoltVars *)p)->unk_00, &p->position);
        vec_set_length_us(&hit.unk_30, &p->unk_20, -(p->unk_4C * NTSC_FRAME_TIME));
        vec_add_ab(&hit.unk_30, &hit.unk_30, &p->position);
        team = -1;
        if (mp_local_player_us != 0) {
            team = mp_local_player_us->team;
        }
        player_moby_lists_coll_on(team);
        r = coll_line_us(&p->position, seg, 0x10, obj, &hit);
        player_moby_lists_coll_off();
        if (r != 0 && (g = &coll_result_mp_us)->moby != obj->parent) {
            last = g->moby == 0;
            pos = &g->pos;
            p->position = *pos;
            if (moby_is_triggered(obj) == 0) {
                bolt_impact_effect_mp(pos, 0x14, p->unk_48, obj->scale);
                moby_set_triggered(obj, 1);
                if (last) {
                    ball_damage_pushed((s32)obj, 0.75f, (s32)pos, 0x10001, scale, 1.0f, 0, 1, 0);
                }
            }
            moby_remove_us(obj);
            return;
        }
        draw_callback_add(straight_shot_trail_callback, obj);
    } else if (p->age < 38.0f) {
        f32 d = vec_distance_xy_us(p, &p->position);
        step = p->unk_4C * NTSC_FRAME_TIME;
        if (step < d) {
            p->unk_34 += step;
            vec_set_length_us(&p->position, &p->unk_20, p->unk_34);
            vec_set_length_us(&dir, &p->unk_20, 0.0666666701f);
            damage_info_fill(&hit, obj, 0x10001, scale, &dir);
            hit.oclass = obj->oclass;
            vec_add_ba(&p->position, &((ShieldStillActiveBoltVars *)p)->unk_00, &p->position);
            vec_set_length_us(&hit.unk_30, &p->unk_20, -(p->unk_4C * NTSC_FRAME_TIME));
            vec_add_ab(&hit.unk_30, &hit.unk_30, &p->position);
            team = -1;
            if (mp_local_player_us != 0) {
                team = mp_local_player_us->team;
            }
            player_moby_lists_coll_on(team);
            r = coll_line_us(&p->position, seg, 0x10, obj, &hit);
            player_moby_lists_coll_off();
            if (r != 0 && (g = &coll_result_mp_us)->moby != obj->parent) {
                last = g->moby == 0;
                if (g->moby == 0 || ((struct Moby *)g->moby)->oclass != 0x1625) {
                    pos = &g->pos;
                    p->position = *pos;
                    if (moby_is_triggered(obj) == 0) {
                        bolt_impact_effect_mp(pos, 0x14, p->unk_48, obj->scale);
                        moby_set_triggered(obj, 1);
                        if (last) {
                            ball_damage_pushed((s32)obj, 0.75f, (s32)pos, 0x10001, scale, 1.0f, 0, 1, 0);
                        }
                    }
                    moby_remove_us(obj);
                    return;
                }
            }
            vec_set_length_us(&back, &p->unk_20, p->unk_4C * 2.0f * NTSC_FRAME_TIME);
            vec_add_ab(&((ShieldStillActiveBoltVars *)p)->unk_00, &((ShieldStillActiveBoltVars *)p)->unk_00, &back);
            draw_callback_add(straight_shot_trail_callback, obj);
        }
    } else {
        func_L01_0034F5E8_00564678(&p->position);
        moby_remove_us(obj);
        return;
    }
    obj->position = p->position2;
}
/* localdecomp:end func_L39_00564678 */
