#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/hero.h"
#include "structs/moby.h"


/* localdecomp:start func_L21_003AEB70 */
#include "vu0.h"

extern s32 game_mode_current_splitters;
extern u8 *obani_teleporter_hit_mobys[];
extern struct Hero hero;
extern u8 zero_vector_phoenix_attack;
extern s32 obani_teleporter_init(struct Moby *);
extern void obani_teleporter_perceive(u8 *);
extern void obani_teleporter_reset(void *);
extern void obani_teleporter_square_draw(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 moby_state_entered(void *);
extern s32 rand_int(s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern void walker_step_weaving(void *, void *, f32);
extern s32 timer_tick_short(void *);
extern void draw_callback_add(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void vec_set_length(void *, void *, f32);
extern void walker_move_by(void *, void *);
extern s32 lerp_int(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_below(s32);
extern void particle_spawn_drift(void *, void *, s32, s32, f32, u8, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_debris_throw(void *, s32, void *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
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
void obani_teleporter_update(struct Moby *moby)
{
    struct ObaniTeleporterVars *pvars;
    vu0_v4 start_pos;
    vu0_v4 a;
    vu0_v4 v;
    s32 i;
    s32 count;
    s32 r;
    f32 f;

    if (obani_teleporter_init(moby) != 0) {
        return;
    }
    if (moby->behavior != 4) {
        if (game_mode_current_splitters == 2) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            return;
        }
        if (game_mode_in_cutscene() == 0) {
            syncvis_003AEB70(moby);
        }
    }
    /* Senses, damage and targeting. */
    obani_teleporter_perceive(moby);
    start_pos = moby->position;
    pvars = moby->pvar;
    switch (moby->state) {
    case 2:
    case 3:
        if (moby_state_entered(moby) != 0 || (moby->anim_flags & 2)) {
            moby_anim_blend(moby, rand_int(1, 2), 0, 8);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            pvars->walker.flags &= ~0x10;
            walker_set_params(moby, 0.0048f, 0.080000006f, 0.0050265486f, 0.50265485f);
            pvars->yaw = rand_range_signed(25.0f, 50.0f) * 0.017453292f;
            count = rand_int(2, 8);
            pvars->unk_304 = 0;
            pvars->timer = (f32)count * 50.0f;
            moby_anim_blend(moby, 4, 0, 4);
        }
        if (moby->cur_seq == 4 && (moby->anim_flags & 2)) {
            moby_anim_blend(moby, 5, 0, 0);
        } else if (moby->cur_seq == 5) {
            count = ball_damage_pushed_at_joint(moby, 0, 0.3f, pvars->damage.infected ? 0x10000 : 1, (f32)pvars->damage.damage, 1.0f, 0, 1, 0);
            if (pvars->damage.infected != 0) {
                s32 j;
                for (j = 0; j < count; j++) {
                    if (((struct Moby *)obani_teleporter_hit_mobys[j])->oclass == moby->oclass) {
                        pvars->unk_304 = 1;
                    }
                }
            } else {
                s32 j;
                for (j = 0; j < count; j++) {
                    u8 *e = obani_teleporter_hit_mobys[j];
                    struct Hero *g = &hero;
                    if (e == (u8 *)g->body_moby) {
                        pvars->unk_304 = 1;
                    }
                }
            }
            walker_step_weaving(moby, &pvars->target_info.position.x, pvars->yaw);
            if (timer_tick_short(&pvars->timer) != 0) {
                pvars->yaw = rand_range_signed(25.0f, 50.0f) * 0.017453292f;
                pvars->timer = (f32)rand_int(2, 8) * 50.0f;
            }
            draw_callback_add(obani_teleporter_square_draw, moby);
            if (pvars->unk_304 != 0 && (moby->anim_flags & 2)) {
                moby_anim_blend(moby, 6, 0, 0);
            }
        } else if (moby->cur_seq == 6) {
            if (moby->anim_flags & 2) {
                pvars->unk_304 = 0;
                moby_set_state((s32)moby, 5, -1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            pvars->walker.flags &= ~0x10;
            moby_anim_blend(moby, 8, 0, 0);
        }
        f = moby_anim_frame_number(moby);
        if (8.0f < f && f < 18.0f) {
            vu0_q q1, q2;
            vec_set_length(&a, &moby->matrix[0], 0.16f);
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(a));
            __asm__("vsub.xyz %0, $vf0, %1" : "=j"(q2) : "j"(q1));
            __asm__("sqc2 %1, %0" : "=m"(a) : "j"(q2));
            walker_move_by(moby, &a);
            break;
        }
        if (moby->anim_flags & 2) {
            moby_set_state((s32)moby, 4, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            pvars->timer = 100;
            pvars->walker.flags &= ~0x10;
            moby_anim_blend(moby, 0, 0, 0);
        }
        if (timer_tick_short(&pvars->timer) != 0) {
            if (moby->behavior == 0) {
                moby_set_state((s32)moby, 2, -1);
            } else if (moby->behavior == 1) {
                moby_set_state((s32)moby, 3, -1);
            } else if (moby->behavior == 2) {
                moby_set_state((s32)moby, 4, -1);
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            pvars->timer = 25;
            pvars->unk_308 = 0.04f;
            moby->mode_flags |= 0x808;
            pvars->reaction.heavy_hit_sequence = pvars->reaction.light_hit_sequence = 0xFF;
            moby_anim_blend(moby, 3, 0, 0);
        }
        syncvis_003AEB70(moby);
        if (timer_tick_short(&pvars->timer) != 0) {
            moby->opacity = 0x80;
            pvars->reaction.light_hit_sequence = 7;
            pvars->reaction.heavy_hit_sequence = 9;
            {
                s8 t = pvars->order;
                if (t == 2) {
                    pvars->unk_300 = t;
                } else if (t == 3) {
                    pvars->unk_300 = t;
                }
            }
            moby_set_state((s32)moby, 2, 0);
            break;
        }
        moby->opacity = lerp_int(0x80, 0, (f32)pvars->timer * pvars->unk_308);
        for (i = 0; i < 5; i++) {
            f32 ang, r, sc;
            s32 col, k;
            vu0_q qa, qb, qr;
            qzero(&v);
            col = 0xFFE01FC8;
            v.z = rand_range(3.0f, 4.0f) * 0.020000001f;
            ang = rand_angle();
            r = rand_range(0.25f, 0.5f);
            a.x = fast_cos(ang) * r;
            a.y = fast_sin(ang) * r;
            a.z = 0.0f;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(moby->position));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(a));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(a) : "j"(qr));
            k = (rand_int(0x1E, 0x3C) * 5 + 2) / 6;
            sc = rand_range(0.1f, 0.3f);
            if (rand_below(2) != 0) {
                col = 0xFFDE5CED;
            }
            particle_spawn_drift(&a, &v, col, k, sc, rand_below(0xFF), 0, 0x40, 0);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            pvars->timer = 25;
            pvars->unk_308 = 0.04f;
            moby->mode_flags |= 0x808;
            pvars->reaction.heavy_hit_sequence = pvars->reaction.light_hit_sequence = 0xFF;
            moby_anim_blend(moby, 3, 0, 8);
        }
        if (timer_tick_short(&pvars->timer) != 0) {
            moby->opacity = 0;
            pvars->reaction.light_hit_sequence = 7;
            pvars->reaction.heavy_hit_sequence = 9;
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            {
                s8 t = pvars->order;
                if (t == 0) {
                    pvars->unk_300 = t;
                } else if (t == 1) {
                    pvars->unk_300 = t;
                }
            }
            moby_set_state((s32)moby, 1, 4);
            break;
        }
        moby->opacity = lerp_int(0, 0x80, (f32)pvars->timer * pvars->unk_308);
        for (i = 0; i < 5; i++) {
            f32 ang, r, sc;
            s32 col, k;
            vu0_q qa, qb, qr;
            qzero(&v);
            col = 0xFFE01FC8;
            v.z = rand_range(3.0f, 4.0f) * 0.020000001f;
            ang = rand_angle();
            r = rand_range(0.25f, 0.5f);
            a.x = fast_cos(ang) * r;
            a.y = fast_sin(ang) * r;
            a.z = 0.0f;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(moby->position));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(a));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(a) : "j"(qr));
            k = (rand_int(0x1E, 0x3C) * 5 + 2) / 6;
            sc = rand_range(0.1f, 0.3f);
            if (rand_below(2) != 0) {
                col = 0xFFDE5CED;
            }
            particle_spawn_drift(&a, &v, col, k, sc, rand_below(0xFF), 0, 0x40, 0);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            moby_play_sound(1, 0, moby);
        }
        r = enemy_knockback_update(moby, &pvars->reaction.pulse.timer);
        if ((r & 1) || pvars->damage.health <= 0.0f) {
            moby_debris_throw(moby, 0x7F, &zero_vector_phoenix_attack, 4, 2, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0.5f);
            explosion_spawn(&moby->position, 0, 0xA, 0, 0, 0, 0xF, 2, 1.0f, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 1, 0, 0, 0, 0xF7388E, 0xF70063, 0xFF407F, 0xFF0020, 0xFF008F, 0xFF3064,
                0x7FFF60A0, 0x28FF0000, 0xFF3064, 0);
            if (rand_below(5) == 0) {
                boss_fight_line_start(moby->parent, 3, 0);
            }
            moby->mode_flags &= ~0x808;
            death_list_add(moby, 6, obani_teleporter_reset);
            break;
        }
        if (r & 2) {
            moby_anim_blend(moby, 0, 0, 0);
            if (moby->behavior == 0) {
                moby_set_state((s32)moby, 2, -1);
            } else if (moby->behavior == 1) {
                moby_set_state((s32)moby, 3, -1);
            } else if (moby->behavior == 2) {
                moby_set_state((s32)moby, 4, -1);
            }
        }
        break;
    }
    if (moby->behavior == 2) {
        obani_boss_keep_in_arena(moby, &start_pos, moby->state == 9);
    }
}
/* localdecomp:end func_L21_003AEB70 */

/* localdecomp:start func_L21_003AF758 */

/* On the first frame (state 0), sets up the enemy's pvars (health 25 if none is set, movement
   and effect settings), resets it and returns 1. Returns 0 on later frames. */
s32 obani_teleporter_init(struct Moby *moby) {
    struct ObaniTeleporterVars *pvars;
    if (moby->state != 0) {
        return 0;
    }
    pvars = moby->pvar;
    pvars->reaction.flags = 0;
    moby->collision = moby->pclass->collision;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.state = 9;
    pvars->reaction.light_hit_sequence = 7;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.behavior = 0xFF;
    pvars->reaction.heavy_hit_sequence = 9;
    pvars->reaction.death_sequence = 10;
    pvars->reaction.hit_speed = 0.3f;
    pvars->reaction.hit_up_speed = 1.2f / 60.0f;
    pvars->reaction.hit_acceleration = 0.6f / 60.0f;
    pvars->reaction.hit_fall_acceleration = 0.014f;
    pvars->reaction.damping = 0.8f / 1000.0f;
    pvars->reaction.finish_frame = 0xFF;
    pvars->reaction.no_flinch = 0;
    pvars->reaction.light_hit_key = 0;
    pvars->reaction.heavy_hit_key = 0;
    pvars->reaction.death_key = 0;
    pvars->reaction.death_stop_frame = 0;
    pvars->reaction.death_end_frame = 0;
    pvars->reaction.minimum_height = moby->position.z - 10.0f;
    pvars->reaction.heavy_hit_share = 0.8f;
    pvars->reaction.light_hit_share = 0.4f;
    pvars->walker.radius = 0.1f;
    pvars->walker.clearance = 0.2f;
    pvars->reaction.ground_snap = 1.0f;
    pvars->walker.step_up = 2.0f;
    pvars->walker.step_down = 2.0f;
    pvars->walker.max_slope = 1.3089969f;
    pvars->walker.turn_limit = 3.1415927f;
    pvars->walker.gravity = 0.00392f;
    pvars->walker.stop_distance = 1.0f;
    pvars->damage.aim_height = 1.0f;
    pvars->damage.life_state = 1;
    pvars->damage.hit_sound = 0;
    pvars->damage.suckable = 0;
    pvars->damage.riftable = 0;
    pvars->damage.infected = 0;
    if (pvars->damage.max_health == 0 || pvars->damage.health <= 0.0f) {
        pvars->damage.max_health = 25;
        pvars->damage.health = 25.0f;
    }
    if (pvars->damage.damage == 0) {
        pvars->damage.damage = 2;
    }
    pvars->damage.look_distance = 0x28;
    pvars->damage.look_height = 0x60;
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    obani_teleporter_reset(moby);
    return 1;
}
/* localdecomp:end func_L21_003AF758 */
