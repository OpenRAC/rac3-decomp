#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"

/* localdecomp:start func_L21_003AD028 */
#include "vu0.h"

extern s32 D_L21_001D6694_003AD028;
extern u8 *D_L21_001EC540[];
extern struct Hero hero_us;
extern u8 D_L21_001D66B0_003AD028;
extern s32 obani_teleporter_init_us(struct Moby *);
extern void obani_teleporter_perceive(struct Moby *);
extern void obani_teleporter_reset(void *);
extern void obani_teleporter_square_draw(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 moby_state_entered(void *);
extern s32 rand_int_us(s32, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern s32 ball_damage_pushed_at_joint(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void walker_step_weaving(void *, void *, f32);
extern s32 timer_tick_short_us(void *);
extern void draw_callback_add(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void walker_move_by(void *, void *);
extern s32 func_L01_00444F38_003AD028(s32, s32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_below_us(s32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, u8, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_debris_throw(void *, s32, void *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern s32 func_L01_0032FE90_003AD028(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void boss_fight_line_start(s32, s32, s32);
extern void death_list_add(void *, s32, void *);
extern void obani_boss_keep_in_arena(void *, void *, s32);
void moby_set_state(s32, s32, s32);

static __inline__ void syncvis_003AEB70(struct Moby *m)
{
    struct MobyClass *c = m->pclass;
    m->mode_flags &= ~0x41;
    m->mode_flags |= c->mode_flags & 0x1000;
    m->collision = c->collision;
}

/* Update of an enemy that teleports, fading out (state 7) and back in (state 8) in a burst of
   pink and purple particles. Its other states idle, attack, jump back, wait before picking a
   state by substate, and take knockback or die in an explosion. */
void obani_teleporter_update_us(struct Moby *m)
{
    struct ObaniTeleporterVars *p;
    vu0_v4 pos;
    vu0_v4 a;
    vu0_v4 v;
    s32 n;
    s32 r;
    f32 f;

    if (obani_teleporter_init_us(m) != 0) {
        return;
    }
    if (m->behavior != 4) {
        if (D_L21_001D6694_003AD028 == 2) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(m, 1);
            return;
        }
        if (game_mode_in_cutscene() == 0) {
            syncvis_003AEB70(m);
        }
    }
    obani_teleporter_perceive(m);
    pos = m->position;
    p = m->pvar;
    switch (m->state) {
    case 2:
    case 3:
        if (moby_state_entered(m) != 0 || (m->anim_flags & 2)) {
            moby_anim_blend_us(m, rand_int_us(1, 2), 0, 10);
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            p->walker.flags &= ~0x10;
            walker_set_params(m, 0.0033333334f, 0.06666667f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
            p->yaw = rand_range_signed_us(25.0f, 50.0f) * DEG_TO_RAD(1.0f);
            n = rand_int_us(2, 8);
            p->unk_304 = 0;
            p->timer = (f32)n * 60.0f;
            moby_anim_blend_us(m, 4, 0, 5);
        }
        if (m->cur_seq == 4 && (m->anim_flags & 2)) {
            moby_anim_blend_us(m, 5, 0, 0);
        } else if (m->cur_seq == 5) {
            n = ball_damage_pushed_at_joint(m, 0, p->damage.infected ? 0x10000 : 1, 0, 1, 0, 0.3f, (f32)p->damage.damage, 1.0f);
            if (p->damage.infected != 0) {
                s32 j;
                for (j = 0; j < n; j++) {
                    if (((struct ObaniShockwaveDamageDL21 *)D_L21_001EC540[j])->oclass == m->oclass) {
                        p->unk_304 = 1;
                    }
                }
            } else {
                s32 j;
                for (j = 0; j < n; j++) {
                    u8 *e = D_L21_001EC540[j];
                    struct Hero *g = &hero_us;
                    if (e == (u8 *)g->body_moby) {
                        p->unk_304 = 1;
                    }
                }
            }
            walker_step_weaving(m, &p->target_info.position.x, p->yaw);
            if (timer_tick_short_us(&p->timer) != 0) {
                p->yaw = rand_range_signed_us(25.0f, 50.0f) * DEG_TO_RAD(1.0f);
                p->timer = (f32)rand_int_us(2, 8) * 60.0f;
            }
            draw_callback_add(obani_teleporter_square_draw, m);
            if (p->unk_304 != 0 && (m->anim_flags & 2)) {
                moby_anim_blend_us(m, 6, 0, 0);
            }
        } else if (m->cur_seq == 6) {
            if (m->anim_flags & 2) {
                p->unk_304 = 0;
                moby_set_state((s32)m, 5, -1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            p->walker.flags &= ~0x10;
            moby_anim_blend_us(m, 8, 0, 0);
        }
        f = moby_anim_frame_number(m);
        if (8.0f < f && f < 18.0f) {

            vec_set_length_us(&a, m->matrix, 0.16f);
            vec_neg(&a, &a);
            walker_move_by(m, &a);
            break;
        }
        if (m->anim_flags & 2) {
            moby_set_state((s32)m, 4, -1);
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0) {
            p->timer = 120;
            p->walker.flags &= ~0x10;
            moby_anim_blend_us(m, 0, 0, 0);
        }
        if (timer_tick_short_us(&p->timer) != 0) {
            if (m->behavior == 0) {
                moby_set_state((s32)m, 2, -1);
            } else if (m->behavior == 1) {
                moby_set_state((s32)m, 3, -1);
            } else if (m->behavior == 2) {
                moby_set_state((s32)m, 4, -1);
            }
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            p->timer = 30;
            p->unk_308 = 0.033333335f;
            m->mode_flags |= 0x808;
            p->reaction.heavy_hit_sequence = p->reaction.light_hit_sequence = 0xFF;
            moby_anim_blend_us(m, 3, 0, 0);
        }
        syncvis_003AEB70(m);
        if (timer_tick_short_us(&p->timer) != 0) {
            m->opacity = 0x80;
            p->reaction.light_hit_sequence = 7;
            p->reaction.heavy_hit_sequence = 9;
            {
                s8 t = p->order;
                if (t == 2) {
                    p->unk_300 = t;
                } else if (t == 3) {
                    p->unk_300 = t;
                }
            }
            moby_set_state((s32)m, 2, 0);
            break;
        }
        m->opacity = func_L01_00444F38_003AD028(0x80, 0, (f32)p->timer * p->unk_308);
        {
        s32 i;
        for (i = 0; i < 5; i++) {
            f32 ang, r, sc;
            s32 col, k;

            qzero(&v);
            col = 0xFFE01FC8;
            v.z = rand_range_us(3.0f, 4.0f) * NTSC_FRAME_TIME;
            ang = rand_angle_us();
            r = rand_range_us(0.25f, 0.5f);
            a.x = fast_cos_us(ang) * r;
            a.y = fast_sin_us(ang) * r;
            a.z = 0.0f;
            vec_add_ba(&a, &a, &m->position);
            k = rand_int_us(0x1E, 0x3C);
            sc = rand_range_us(0.1f, 0.3f);
            if (rand_below_us(2) != 0) {
                col = 0xFFDE5CED;
            }
            particle_spawn_drift(&a, &v, col, sc, k, rand_below_us(0xFF), 0, 0x40, 0);
        }
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            p->timer = 30;
            p->unk_308 = 0.033333335f;
            m->mode_flags |= 0x808;
            p->reaction.heavy_hit_sequence = p->reaction.light_hit_sequence = 0xFF;
            moby_anim_blend_us(m, 3, 0, 10);
        }
        if (timer_tick_short_us(&p->timer) != 0) {
            m->opacity = 0;
            p->reaction.light_hit_sequence = 7;
            p->reaction.heavy_hit_sequence = 9;
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(m, 1);
            {
                s8 t = p->order;
                if (t == 0) {
                    p->unk_300 = t;
                } else if (t == 1) {
                    p->unk_300 = t;
                }
            }
            moby_set_state((s32)m, 1, 4);
            break;
        }
        m->opacity = func_L01_00444F38_003AD028(0, 0x80, (f32)p->timer * p->unk_308);
        {
        s32 i;
        for (i = 0; i < 5; i++) {
            f32 ang, r, sc;
            s32 col, k;

            qzero(&v);
            col = 0xFFE01FC8;
            v.z = rand_range_us(3.0f, 4.0f) * NTSC_FRAME_TIME;
            ang = rand_angle_us();
            r = rand_range_us(0.25f, 0.5f);
            a.x = fast_cos_us(ang) * r;
            a.y = fast_sin_us(ang) * r;
            a.z = 0.0f;
            vec_add_ba(&a, &a, &m->position);
            k = rand_int_us(0x1E, 0x3C);
            sc = rand_range_us(0.1f, 0.3f);
            if (rand_below_us(2) != 0) {
                col = 0xFFDE5CED;
            }
            particle_spawn_drift(&a, &v, col, sc, k, rand_below_us(0xFF), 0, 0x40, 0);
        }
        }
        break;
    case 9:
        if (moby_state_entered(m) != 0) {
            moby_play_sound_us(1, 0, m);
        }
        r = enemy_knockback_update(m, &p->reaction.pulse.timer);
        if ((r & 1) || p->damage.health <= 0.0f) {
            moby_debris_throw(m, 0x7F, &D_L21_001D66B0_003AD028, 4, 2, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0.5f);
            func_L01_0032FE90_003AD028(&m->position, 0, 0xA, 0, 0, 0, 0xF, 2, 1.0f, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 1, 0, 0, 0, 0xF7388E, 0xF70063, 0xFF407F, 0xFF0020, 0xFF008F, 0xFF3064,
                0x7FFF60A0, 0x28FF0000, 0xFF3064, 0);
            if (rand_below_us(5) == 0) {
                boss_fight_line_start((s32)m->parent, 3, 0);
            }
            m->mode_flags &= ~0x808;
            death_list_add(m, 6, obani_teleporter_reset);
            break;
        }
        if (r & 2) {
            moby_anim_blend_us(m, 0, 0, 0);
            if (m->behavior == 0) {
                moby_set_state((s32)m, 2, -1);
            } else if (m->behavior == 1) {
                moby_set_state((s32)m, 3, -1);
            } else if (m->behavior == 2) {
                moby_set_state((s32)m, 4, -1);
            }
        }
        break;
    }
    if (m->behavior == 2) {
        obani_boss_keep_in_arena(m, &pos, m->state == 9);
    }
}
/* localdecomp:end func_L21_003AD028 */
