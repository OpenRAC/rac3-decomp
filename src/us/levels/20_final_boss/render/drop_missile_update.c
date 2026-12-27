#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/final_boss_records.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
extern f32 angle_add_us(f32, f32);
extern void moby_remove_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void draw_callback2_add(void (*)(void *), void *);
#include "vu0.h"
#include "vu0.h"
#include "structs/render_types.h"
extern void moby_sounds_stop(void *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line_us(void *, void *, s32, void *, void *);

/* localdecomp:start func_L20_003E8C98 */

extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern s32 timer_tick_us(void *);
extern s32 drop_missile_pick_target(void *pv, void *qv);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void drop_target_marker_draw(void);
extern s32 moby_state_entered(void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern void moby_set_triggered(void *, s32);
extern void *boss_explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 vec_length_us(void *);
extern f32 vec_length_xy_us(void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void drop_missile_trail(u8 *arg0, struct DropMissileVars2 *arg1);
extern s32 D_L20_001DF2C0_003E8C98;
__asm__(".extern D_L20_001DF2C0_003E8C98, 4");
extern f32 D_L20_001DF2D4_003E8C98;
__asm__(".extern D_L20_001DF2D4_003E8C98, 4");
extern s32 drop_missile_pick_delay_frames_us;
__asm__(".extern D_L20_001DF2C4, 4");
extern s32 D_L20_001DF2C8_003E8C98;
__asm__(".extern D_L20_001DF2C8_003E8C98, 4");
extern s32 D_L20_001DF2CC_003E8C98;
__asm__(".extern D_L20_001DF2CC_003E8C98, 4");
extern s32 D_L20_001DF2D0_003E8C98;
__asm__(".extern D_L20_001DF2D0_003E8C98, 4");
extern f32 D_L20_001DF2D8_003E8C98;
__asm__(".extern D_L20_001DF2D8_003E8C98, 4");
extern f32 D_L20_001DF2DC_003E8C98;
__asm__(".extern D_L20_001DF2DC_003E8C98, 4");
extern f32 D_L20_001DF2E0_003E8C98;
__asm__(".extern D_L20_001DF2E0_003E8C98, 4");
extern f32 D_L20_001DF2E4_003E8C98;
__asm__(".extern D_L20_001DF2E4_003E8C98, 4");
extern f32 D_L20_001DF2E8_003E8C98;
__asm__(".extern D_L20_001DF2E8_003E8C98, 4");
extern f32 D_L20_001DF2EC_003E8C98;
__asm__(".extern D_L20_001DF2EC_003E8C98, 4");
extern f32 drop_missile_fall_gravity_us;
__asm__(".extern D_L20_001DF2F0, 4");
extern s32 drop_missile_remove_delay_frames_us;
__asm__(".extern D_L20_001DF2F4, 4");
extern s16 D_L20_001DF300;
__asm__(".extern D_L20_001DF300, 16");
extern s16 D_L20_001DF302;
__asm__(".extern D_L20_001DF302, 16");
extern u8 D_L20_001D9BE0[];
extern u8 *D_L20_001E9BD8_003E8C98[];
extern s32 D_L20_001EDC40_003E8C98[];
extern struct Hero hero_us;

/* Update of the drop missile. It climbs, picks a spot near the hero, marks it, then falls onto it
   from above and explodes on hitting anything or when its time runs out; after that it is
   removed. Flags the owner if the blast reached the hero. */
void drop_missile_update_us(DropMissileMobyUs *m) {
    struct DropMissileVars2 *pv = m->vars;
    vu0_v4 tmp;
    DropMissileDamageInfoUs s;
    vu0_v4 dir;
    f32 t;
    f32 k;
    f32 drop;
    s32 hit;
    s32 n;
    s32 i;
    void *o;
    struct Moby *e;

    switch (m->state) {
    case 1:
        k = (f32)pv->unk_00 / (f32)D_L20_001DF2C0_003E8C98;
        *(f32 *)&m->scale = ((struct MobyClass *)m->cls)->scale * D_L20_001DF2D4_003E8C98 * k;
        *(s16 *)&pv->unk_38 = (f32)D_L20_001DF300 * k;
        pv->unk_3A = (f32)D_L20_001DF302 * k;
        vec_set_length_us(&dir, &pv->push, 1.0f);
        dir_turn_towards(&dir, &dir, D_L20_001D9BE0, 1, D_L20_001DF2E0_003E8C98);
        vec_set_length_us(&pv->push, &dir, vec_length_us(&pv->push));
        m->rot[2] = fast_atan2_us(pv->push.x, pv->push.y);
        m->rot[1] = -fast_atan2_us(vec_length_xy_us(&pv->push), pv->push.z);
        vec_add_ba(&tmp, &m->pos, &pv->push);
        m->rot[0] = angle_add_us(m->rot[0], D_L20_001DF2E4_003E8C98);
        mat3_from_euler_vu0_us(m->mtx, m->rot);
        m->pos = tmp;
        drop_missile_trail((u8 *)m, pv);
        if (timer_tick_us(pv)) {
            moby_set_state(m, 2, -1);
            m->flags = (m->flags | 0x41) & ~0x1000;
            m->collision = 0;
            moby_sounds_stop(m, 1);
            pv->unk_00 = drop_missile_pick_delay_frames_us;
        }
        break;
    case 2:
        if (timer_tick_us(pv)) {
            moby_set_state(m, 3, -1);
            if (drop_missile_pick_target(m, pv) == 0) {
                moby_remove_us(m);
                return;
            }
            pv->unk_00 = D_L20_001DF2C8_003E8C98;
            moby_play_sound_us(1, 0, m);
        }
        break;
    case 3:
        draw_callback2_add(drop_target_marker_draw, m);
        if (timer_tick_us(pv)) {
            moby_set_state(m, 4, -1);
            pv->unk_00 = D_L20_001DF2CC_003E8C98;
        }
        break;
    case 4:
        draw_callback2_add(drop_target_marker_draw, m);
        if (timer_tick_us(pv)) {
            struct DropMissileRecord *c;
            u8 *vel = &pv->push;
            moby_set_state(m, 5, -1);
            m->flags &= ~0x41;
            c = (struct DropMissileRecord *)m->cls;
            m->flags |= c->unk_44 & 0x1000;
            m->collision = c->unk_10;
            qzero(vel);
            pv->push.z = -pv->unk_08;
            m->rot[2] = fast_atan2_us(pv->push.x, pv->push.y);
            m->rot[1] = -fast_atan2_us(vec_length_xy_us(vel), pv->push.z);
            mat3_from_euler_vu0_us(m->mtx, m->rot);
            *(vu0_q *)&m->pos = *(vu0_q *)&pv->unk_20;
            m->pos.z += D_L20_001DF2E8_003E8C98;
            pv->unk_00 = D_L20_001DF2D0_003E8C98;
        }
        break;
    case 5:
        if (moby_state_entered(m)) {
            pv->unk_40 = 0.0f;
            pv->unk_44 = 0.0f;
        }
        if (pv->unk_00 < 0x14) {
            pv->unk_40 -= 0.05f;
            if (pv->unk_40 < 0.0f) {
                pv->unk_40 = 0.0f;
            }
        } else {
            pv->unk_40 += 0.05f;
            pv->unk_44 += 0.15f;
            if (1.0f < pv->unk_40) {
                pv->unk_40 = 1.0f;
            }
        }
        if (2.5f < pv->unk_44) {
            pv->unk_44 = 2.5f;
        }
        draw_callback2_add(drop_target_marker_draw, m);
        k = m->scale / ((struct MobyClass *)m->cls)->scale + D_L20_001DF2EC_003E8C98 * D_L20_001DF2D4_003E8C98;
        if (D_L20_001DF2D4_003E8C98 < k) {
            k = D_L20_001DF2D4_003E8C98;
        }
        t = 1.0f / D_L20_001DF2D4_003E8C98;
        drop = drop_missile_fall_gravity_us * 0.00027777778450399637f;
        *(f32 *)&m->scale = ((struct MobyClass *)m->cls)->scale * k;
        k = k * t;
        *(s16 *)&pv->unk_38 = (f32)D_L20_001DF300 * k;
        pv->unk_3A = (f32)D_L20_001DF302 * k;
        vec_add_ba(&tmp, &m->pos, &pv->push);
        pv->push.z -= drop;
        damage_info_fill(&s, m->owner, 0x8000001, pv->damage, &pv->push);
        s.oclass = m->oclass;
        vec_sub_ab(&s.v, &m->pos, m->owner + 0x10);
        s.v.z = 0.0f;
        vec_set_length_us(&s.v, &s.v, 1.6666667461395264f);
        s.unk_18 = 3;
        s.v.w = 5627.925f;
        s.unk_20 |= 1;
        o = m->owner;
        moby_list_coll_on();
        hit = coll_line_us(&m->pos, &tmp, 0, o, &s);
        if (hit) {
            e = D_L20_001E9BD8_003E8C98[0];
            if (e != 0 && e->oclass == 0x186D && e->state != 2 && e->state != 5) {
                e->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit || coll_sphere_push(&m->pos, 1, D_L20_001DF2D8_003E8C98, m->owner) ||
            timer_tick_us(pv)) {
            n = ball_damage_us(&m->pos, 0, D_L20_001DF2DC_003E8C98, m->owner, &s);
            for (i = 0; i < n; i++) {
                s32 *l = D_L20_001EDC40_003E8C98;
                struct Hero *h = &hero_us;
                if (l[i] == (s32)h->body_moby) {
                    moby_set_triggered(m->owner, 1);
                }
            }
            moby_play_sound_us(0, 0, m);
            boss_explosion_spawn_us(&m->pos, 1, 0xF, 10, 10, 10, 0x19, 0, 0.75f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            m->flags = (m->flags | 0x41) & ~0x1000;
            m->collision = 0;
            moby_sounds_stop(m, 1);
            moby_set_state(m, 6, -1);
            return;
        }
        m->pos = tmp;
        drop_missile_trail((u8 *)m, pv);
        break;
    case 6:
        if (moby_state_entered(m)) {
            pv->unk_00 = drop_missile_remove_delay_frames_us;
        }
        if (timer_tick_us(pv)) {
            moby_remove_us(m);
        }
        break;
    }
}
/* localdecomp:end func_L20_003E8C98 */
