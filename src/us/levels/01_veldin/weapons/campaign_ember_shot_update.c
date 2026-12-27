#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `campaign_ember_shot_update`. Constants changed from PAL to NTSC-U: 151 ->
 * 181; 9 -> 11.
 */
/* localdecomp:start func_L01_0035AA10 */
#include "vu0.h"
extern struct CollResult coll_result_us;
extern void explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage_us(void *, s32, void *, void *, f32);
extern s32 moby_state_entered(void *);
extern void moby_remove_us(void *);
extern s32 sphere_in_view(void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern void campaign_ember_shot_draw();
extern void campaign_ember_shot_trail_emit_us();

/* Steps a projectile moby: in state 1 it flies along its velocity, tests the path with coll_line
 * and on a hit enters state 2 and deals ball_damage, then explodes via a particle spawn and removes
 * itself after a timer or when out of bounds. */
void campaign_ember_shot_update_us(struct Moby *m) {
    s32 st = m->state;
    CampaignEmberShotVars *p = (CampaignEmberShotVars *)m->pvar;
    vu0_v4 v90;
    vu0_v4 vA0;
    CampaignEmberDamage sB0;
    switch (st) {
    case 1: {
        s32 save;
        vu0_v4 *pv = &v90;
        *pv = m->position;
        vec_add_ba(&m->position, &p->vel, &m->position);
        if (m->position.x < 2.0f || 1021.0f < m->position.x || m->position.y < 2.0f || 1021.0f < m->position.y ||
            m->position.z < 2.0f || 1021.0f < m->position.z) goto kill;
        p->counter++;
        save = p->unk_1C->unk_98;
        p->unk_1C->unk_98 = 0;
        moby_list_coll_on();
        if (coll_line_us(pv, &m->position, 0, m, 0)) {
            struct CollResult *t = &coll_result_us;
            if (t->moby == 0 || (CampaignEmberShooter *)t->moby != p->unk_1C) {
                vu0_v4 *tv;
                tv = &t->pos;
                m->position = *tv;
                m->state = 2;
                vA0 = p->vel;
                vec_scale_us(&vA0, &vA0, 3.0f);
                vA0.w = 5627.925f;
                damage_info_fill(&sB0, m, p->flags, p->damage, &vA0);
                sB0.state = st;
                sB0.unk_1A = m->oclass;
                sB0.unk_18 = 0;
                if (t->moby != 0) {
                    if ((CampaignEmberShooter *)t->moby != p->unk_1C) ball_damage_us(tv, 0, m, &sB0, 1.0f);
                } else {
                    ball_damage_us(tv, 0, m, &sB0, 0.6f);
                }
            }
        }
        moby_list_coll_off();
        p->unk_1C->unk_98 = save;
        if (p->counter < 0xB5) break;
        goto kill;
    }
    case 2:
        explosion_spawn_us((u8 *)&m->position, 0, 5, 2, 2, 2, 0, 0, 0.25f, 1.0f, 0.0f, 2.0f, 0, 1, 0, 0, 1, 0,
                          0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                          0x280000FF, 0x3064FF, 0);
        moby_set_state(m, 4, -1);
        break;
    case 4:
        if (moby_state_entered(m)) {
            m->collision = 0;
            m->mode_flags |= 1;
            m->in_view = 0;
        }
        if (m->state_time >= 11) {
        kill:
            moby_remove_us(m);
            return;
        }
        m->state_time++;
        break;
    }
    vA0 = m->position;
    vA0.w = 0.5f;
    if (sphere_in_view(&vA0, 0, 96.0f) > 0) {
        draw_callback_add(campaign_ember_shot_draw, m);
        sB0.pos = m->position;
        campaign_ember_shot_trail_emit_us(m, &sB0.pos, &v90);
    }
}
/* localdecomp:end func_L01_0035AA10 */
