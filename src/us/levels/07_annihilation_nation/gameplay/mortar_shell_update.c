#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/annihilation_nation_records.h"
#include "structs/gameplay_types.h"
#include "structs/render_types.h"

/* localdecomp:start func_L07_003D1DE0 */
#include "vu0.h"

extern void vec_set_length_us(void *, void *, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 timer_tick_us(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 mortar_shell_pick_landing(void *, void *);
extern void moby_remove_us(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 sound_start_us(u8 *, s32, s32, s32, s32);
extern void draw_callback2_add(void (*)(void *), void *);
extern void mortar_shell_draw_marker(void *);
extern s32 moby_state_entered(void *);
extern void moby_list_coll_on(void);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern void moby_list_coll_off(void);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern void moby_set_triggered(void *, s32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 vec_length_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void megabot_mortar_exhaust(void *, void *);
extern s32 rand_below_us(s32);
extern s16 D_L07_001DE800;
extern s16 D_L07_001DE802;
extern u8 world_up_vector_l07_us[];
extern u8 *annihilation_line_hit_moby_us[];
extern s32 sphere_hit_mobys_l07_us[];
extern struct Hero hero_us;


/* Update for a lobbed mortar shell. It flies up (state 1), hides (2), marks a landing spot on the
   ground (3, 4), falls back onto it and explodes (5 to 7); shells with kind bit 2 (value 4)
   explode at the end of the first flight instead. */
void mortar_shell_update_us(DropMissileMobyUs *m) {
    struct MortarShellVars *pv = m->vars;
    vu0_v4 tmp;
    MortarShellDamage s;
    vu0_v4 dir;
    f32 k;
    f32 drop;
    s32 hit;
    s32 n;
    s32 i;
    void *o;
    struct Moby *e;

    switch (m->state) {
    case 1:
        if (moby_state_entered(m) && (pv->kind & 4)) {
            pv->unk_00 = (pv->unk_00 >> 2) + rand_below_us(pv->unk_00 - (pv->unk_00 >> 2));
        }
        k = (f32)pv->unk_00 / 100.0f;
        *(f32 *)&m->scale = ((struct MobyClass *)m->cls)->scale * 1.25f * k;
        *(s16 *)&((MortarShellUpdatePvars *)pv)->unk_38 = (f32)D_L07_001DE800 * k;
        ((MortarShellUpdatePvars *)pv)->unk_3A = (f32)D_L07_001DE802 * k;
        vec_set_length_us(&dir, &pv->unk_10, 1.0f);
        dir_turn_towards(&dir, &dir, world_up_vector_l07_us, 1, 0.00800000038f);
        vec_set_length_us(&pv->unk_10, &dir, vec_length_us(&pv->unk_10));
        m->rot[2] = fast_atan2_us(pv->unk_10.x, pv->unk_10.y);
        m->rot[1] = -fast_atan2_us(vec_length_xy_us(&pv->unk_10), pv->unk_10.z);
        vec_add_ba(&tmp, &m->pos, &pv->unk_10);
        m->rot[0] = angle_add_us(m->rot[0], DEG_TO_RAD(320.0f) * NTSC_FRAME_TIME);
        mat3_from_euler_vu0_us(m->mtx, m->rot);
        m->pos = tmp;
        megabot_mortar_exhaust(m, pv);
        if (timer_tick_us(pv)) {
            if (pv->kind & 4) {
                moby_set_state(m, 6, -1);
                return;
            }
            moby_set_state(m, 2, -1);
            m->flags = (m->flags | 0x41) & ~0x1000;
            m->collision = 0;
            moby_sounds_stop(m, 1);
            if (pv->kind & 2) {
                pv->unk_00 = 240;
            } else {
                pv->unk_00 = 10;
            }
        }
        break;
    case 2:
        if (timer_tick_us(pv)) {
            moby_set_state(m, 3, -1);
            if (mortar_shell_pick_landing(m, pv) == 0) {
                moby_remove_us(m);
                return;
            }
            pv->unk_00 = 60;
            sound_start_us(*(u8 **)&((struct MobyClass *)m->cls)->sounds + 0x20, 0, 0, (s32)(pv->unk_20), 0x400);
        }
        break;
    case 3:
        draw_callback2_add(mortar_shell_draw_marker, m);
        if (timer_tick_us(pv)) {
            moby_set_state(m, 4, -1);
            pv->unk_00 = 5;
        }
        break;
    case 4:
        draw_callback2_add(mortar_shell_draw_marker, m);
        if (timer_tick_us(pv)) {
            struct MortarShellRecord *c;
            u8 *vel = &pv->unk_10;
            moby_set_state(m, 5, -1);
            m->flags &= ~0x41;
            c = m->cls;
            m->flags |= c->mode_flags & 0x1000;
            m->collision = c->collision;
            qzero(vel);
            pv->unk_10.z = -pv->length;
            m->rot[2] = fast_atan2_us(pv->unk_10.x, pv->unk_10.y);
            m->rot[1] = -fast_atan2_us(vec_length_xy_us(vel), pv->unk_10.z);
            mat3_from_euler_vu0_us(m->mtx, m->rot);
            *(vu0_q *)&m->pos = *(vu0_q *)pv->unk_20;
            m->pos.z += 20.0f;
            pv->unk_00 = 240;
        }
        break;
    case 5:
        draw_callback2_add(mortar_shell_draw_marker, m);
        k = m->scale / ((struct MobyClass *)m->cls)->scale + 0.037499998f;
        if (1.25f < k) {
            k = 1.25f;
        }
        *(f32 *)&m->scale = ((struct MobyClass *)m->cls)->scale * k;
        k = k * 0.8f;
        drop = 0.00277777785f;
        *(s16 *)&((MortarShellUpdatePvars *)pv)->unk_38 = (f32)D_L07_001DE800 * k;
        ((MortarShellUpdatePvars *)pv)->unk_3A = (f32)D_L07_001DE802 * k;
        vec_add_ba(&tmp, &m->pos, &pv->unk_10);
        pv->unk_10.z -= drop;
        s.unk_14 = 0x10001;
        qzero(&s.v);
        s.unk_20 = 0;
        s.owner = m->owner;
        s.speed = pv->speed;
        s.speed2 = pv->speed;
        s.oclass = m->oclass;
        vec_sub_ab(&s.v, &m->pos, m->owner + 0x10);
        s.v.z = 0.0f;
        vec_set_length_us(&s.v, &s.v, 1.66666675f);
        s.unk_18 = 3;
        s.v.w = 5627.925f;
        s.unk_20 |= 1;
        o = m->owner;
        moby_list_coll_on();
        hit = coll_line_us(&m->pos, &tmp, 0, (s32)o, (s32)&s);
        if (hit) {
            e = annihilation_line_hit_moby_us[0];
            if (e != 0 && e->oclass == 0x186D && e->state != 2 && e->state != 5) {
                e->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit || coll_sphere_push(&m->pos, 1, 0.2f, m->owner) ||
            timer_tick_us(pv)) {
            n = ball_damage_us(&m->pos, 0, 1.5f, m->owner, &s);
            for (i = 0; i < n; i++) {
                s32 *l = sphere_hit_mobys_l07_us;
                struct Hero *h = &hero_us;
                if (l[i] == (s32)h->body_moby) {
                    moby_set_triggered(m->owner, 1);
                }
            }
            moby_play_sound_us(0, 0, m);
            explosion_spawn_us(&m->pos, 0, 0, 6, 6, 3, 0, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            m->flags = (m->flags | 0x41) & ~0x1000;
            m->collision = 0;
            moby_sounds_stop(m, 1);
            moby_set_state(m, 7, -1);
            return;
        }
        m->pos = tmp;
        megabot_mortar_exhaust(m, pv);
        break;
    case 6:
        moby_play_sound_us(0, 0, m);
        m->flags = (m->flags | 0x41) & ~0x1000;
        m->collision = 0;
        moby_sounds_stop(m, 1);
        explosion_spawn_us(&m->pos, 0, 0, 6, 6, 3, 0, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_set_state(m, 7, -1);
        return;
    case 7:
        if (moby_state_entered(m)) {
            pv->unk_00 = 60;
        }
        if (timer_tick_us(pv)) {
            moby_remove_us(m);
        }
        break;
    }
}
/* localdecomp:end func_L07_003D1DE0 */
