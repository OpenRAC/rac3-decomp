#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/sound.h"
#include "structs/enemies_types.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
#include "structs/stream.h"
#include "structs/globals_camera.h"
#include "pvars/final_boss.h"
#include "structs/particle.h"
#include "structs/enemy.h"

typedef union Pv_ {
    u8 b[0x400];
    s8 c[0x400];
    s16 h[0x200];
    u16 uh[0x200];
    s32 i[0x100];
    u32 u[0x100];
    f32 f[0x100];
    void *p[0x100];
    struct Moby *mp[0x100];
    vu0_q q[0x40];
} Pv;
typedef union {
    u8 *p[0x100];
} PtrTab;

/* localdecomp:start func_L20_003AE0E8 */
#include "vu0.h"
/*
 * Stores a + b in dest for x, y and z (w comes from a), loading b before a. Per-frame update for
 * the final boss and its two arm mobys.
 */
static __inline__ void vec_add_bt(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qa));
}

extern struct Hero hero_us;
/* KEPT: reads StreamState by index; the named fields change how its address is loaded.
   0x24 is voice_request, 0x6C channels[1], 0x94 channels[2]. */
extern GBig sound_stream_state_us;
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_001CCFD0, 16");
extern struct Moby *D_L20_001E029C_003AE0E8;
extern f32 D_L20_001DFB50_003AE0E8;
extern struct CameraTransform D_L20_001E2E80_003AE0E8;
__asm__(".extern D_L20_001E2E80_003AE0E8, 16");
extern char D_L20_001E9980_003AE0E8[];
extern Beam D_L20_002C5280_003AE0E8;
extern char D_L20_001D66B0_003AE0E8[] __attribute__((section(".sdata")));
extern u8 *D_L20_002203C8_003AE0E8[];

extern PtrTab D_L20_00220258_003AE0E8;
__asm__(".extern D_L20_00220258_003AE0E8, 16");
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void rand_direction_us(void *, f32, f32);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 popup_queue_push_us();
extern s32 popup_queue_show_next_us(void *);
extern s32 game_mode_push_us(s32, s32, s32, s32, u8 *);
extern void stream_voice_play_preloaded_us(void);
extern void stream_voice_request_us(s32, s32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_remove_us(void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void moby_point_position_us(void *, s32, void *);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern void func_003C23E8(void *, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 func_L01_0032FE90_003AE0E8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_empty_update_10(void *);
extern void moby_empty_update_11(void *);
extern void moby_empty_update_12(void *);
extern void draw_callback2_add(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range_signed_us(f32, f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern f32 ballistic_launch_vz(f32 *, f32 *, f32 *, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_is_triggered(void *);
extern s32 walker_turn_towards(void *, f32);
extern struct Particle *particle_spawn_ember_us(void *, f32, void *, s32, s32, s32, s32, f32, f32, f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern s32 final_boss_upkeep();
extern void final_boss_killed(s32);
extern void final_boss_tick(u8 *);
extern void final_boss_anim_blend(void *, s32, s32, s32);
extern void final_boss_explosion_spawn_us(void *);

extern struct SoundSlot sound_slots_base_us;
__asm__(".extern D_001A30B0, 16");
extern s32 D_L20_001DFD40_003AE0E8;
extern s32 D_L20_001E9BD8_003AE0E8[];
extern f32 D_L20_001DE338;
extern f32 D_L20_001DE33C;
extern f32 D_L20_001DE340;
__asm__(".extern D_L20_001DE338, 4");
__asm__(".extern D_L20_001DE33C, 4");
__asm__(".extern D_L20_001DE340, 4");
extern void final_boss_beam_draw(void);
extern void final_boss_glow_draw(void);
extern void homing_missile_spawn(void *, void *, void *, void *);
extern void energy_orb_spawn(void *, void *, void *, s32, f32, f32);
extern void moby_1d91_spawn(void *, f32, f32);


#define SND(h) ((struct SoundSlot *)((u8 *)&sound_slots_base_us + (h) * 0x80))


/* Per-frame update of the final boss and its two part mobys (pvars +0x2E0 and +0x2E4): runs the
   phase logic by sub-state, including the defeat sequence, then the current attack by state, and
   queues its glow drawing. */
void final_l20_boss_update_us(struct Moby *m) {
    struct FinalL20BossVars *pv = m->pvar;
    s32 flag;
    AmoeboidUpdateView v90, vA0;
    union {
        Beam b;
        struct { AmoeboidUpdateView b0, c0, d0, e0, f0, x100; } s;
    } u;
    AmoeboidUpdateView v110[4];
    AmoeboidUpdateView v150;
    s32 n;
    struct Particle *pp;

    if (final_boss_upkeep() != 0) {
        moby_remove_us(m);
        return;
    }
    flag = 0;
    if (hero_us.vehicle_moby != 0) {
        struct DamageRecord *p = moby_damage_record_us((void *)hero_us.vehicle_moby);
        if (p != 0) {
            f32 f = p->health;
            if (pv->unk_394 != f) {
                if (f < pv->unk_394) {
                    flag = 1;
                }
                pv->unk_394 = f;
            }
        }
    } else {
        pv->unk_394 = 0.0f;
    }
    if ((flag != 0) || ((hero_us.attacker != 0) && (hero_us.vehicle_moby == 0))) {
        if ((rand_below_us(10) == 0) && (m->behavior == 2)) {
            moby_empty_update_12(m);
        }
    }
    switch (m->behavior) {
    case 5:
        if (game_mode_in_cutscene() == 0) {
            game_mode_push_us(9, 1, 0, 0, 0);
        }
        break;
    case 4:
        if (moby_is_triggered(m) != 0) {
            struct MobyClass *c;
            final_boss_anim_blend(m, 2, 0, 0);
            c = *(struct Moby * *)&m->pclass;
            m->mode_flags &= 0xFFBE;
            m->mode_flags |= c->mode_flags & 0x1000;
            m->collision = c->collision;
            ((struct Moby *)pv->turret)->mode_flags &= 0xFFBE;
            ((struct Moby *)pv->turret)->mode_flags |= pv->turret->pclass->mode_flags & 0x1000;
            ((struct Moby *)pv->turret)->collision = pv->turret->pclass->collision;
            ((struct Moby *)pv->cannon)->mode_flags &= 0xFFBE;
            ((struct Moby *)pv->cannon)->mode_flags |= pv->cannon->pclass->mode_flags & 0x1000;
            ((struct Moby *)pv->cannon)->collision = pv->cannon->pclass->collision;
            moby_set_state(m, 3, 2);
        }
        break;
    case 0:
        walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        if (moby_substate_entered(m) != 0) {
            pv->react_delay = rand_int_us(0, 30);
        }
        if ((pv->target_info.valid == 1) && (timer_tick_short_us((u8 *)&pv->react_delay) != 0)) {
            moby_set_state(m, 4, 2);
        } else if ((pv->alerted != 0) && (timer_tick_short_us((u8 *)&pv->react_delay) != 0)) {
            moby_set_state(m, 2, 1);
            pv->alerted = 0;
            if (pv->give_up_timer < 0x12C) {
                pv->give_up_timer = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (pv->target_info.valid == 1) {
            moby_set_state(m, 4, 2);
        } else if (pv->give_up_timer == 0) {
            moby_set_state(m, 1, 0);
        }
        break;
    case 2:
        if (moby_substate_entered(m) != 0) {
            stream_voice_request_us((pv->unk_364 & 0x3FFF) + 0x7D0, 0);
            pv->unk_398 = rand_int_us(0xB4, 0x168);
        }
        if (sound_stream_state_us.i[0x6C / 4] == 0) {
            if ((sound_stream_state_us.i[0x24 / 4] == -1) && (sound_stream_state_us.i[0x94 / 4] == 0) && (pv->unk_390 == 0) &&
                (hero_us.health > 0) && (timer_tick_us((u8 *)&pv->unk_398) != 0)) {
                moby_empty_update_10(m);
            }
            if ((sound_stream_state_us.i[0x6C / 4] == 0) && (sound_stream_state_us.i[0x24 / 4] == -1) && (sound_stream_state_us.i[0x94 / 4] == 0) &&
                (pv->unk_390 == 0) && (hero_us.health < 0)) {
                moby_empty_update_11(m);
            }
        }
        if ((sound_stream_state_us.h[0x76 / 2] == 0) && (sound_stream_state_us.h[0x9E / 2] == 3) && (sound_stream_state_us.h[0x98 / 2] < 7000)) {
            stream_voice_play_preloaded_us();
            pv->unk_390 = 0;
        }
        if (hero_us.vehicle_moby != 0) {
            walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
        } else {
            struct Moby *t = &D_L20_001E029C_003AE0E8[pv->moby_index];
            walker_turn_towards(m, fast_atan2_us(t->position.x - m->position.x, t->position.y - m->position.y));
        }
        if (pv->target_info.valid != 1) {
            moby_substate_entered(m);
        }
        break;
    case 3: {
        s32 r = enemy_knockback_update(m, (u8 *)&pv->reaction);
        if ((moby_substate_entered(m) != 0) && (pv->damage.health <= 0.0f)) {
            final_boss_anim_blend(m, 0x11, 0, 0x14);
            m->anim_speed = 0.65f;
            moby_point_position_us(m, 0, &v90);
            moby_point_position_us(pv->cannon, 1, &vA0);
            func_L01_0032FE90_003AE0E8(&vA0, 1, 10, 10, 10, 10, 0x14, 0, 9.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 1, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_play_sound_us(rand_int_us(5, 9), 0, m);
            D_L20_001E2E80_003AE0E8.unk_40 = 0.1f;
            D_L20_001E2E80_003AE0E8.unk_48 = 0x5A;
            D_L20_001E2E80_003AE0E8.shake = 0.2f;
            D_L20_001E2E80_003AE0E8.timer = 0xBE;
            D_L20_001E2E80_003AE0E8.timer_2C = 0;
        }
        if (pv->damage.health <= 0.0f) {
            if (m->state_time == 0x96) {
                m->anim_speed = 0.65f;
            }
            if (*(u16 *)&*(s16 *)&m->state_time >= 0x96) {
                D_L20_001DFB50_003AE0E8 = (f32)(m->state_time - 0x96) / 60.0f;
            }
            if (m->state_time == 0x96) {
                moby_point_position_us(m, 0, &v90);
                moby_point_position_us(pv->cannon, 1, &vA0);
                moby_play_sound_us(10, 0, m);
                func_L01_0032FE90_003AE0E8(&vA0, 1, 0, 0, 0, 0, 0, 0, 9.0f, 0.0f, 0.0f, 2.0f,
                                  1, 1, 1, 1, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            if (m->state_time >= 0xDD) {
                final_boss_killed((s32)m);
                m->collision = 0;
                m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(m, 1);
                ((struct Moby *)pv->turret)->mode_flags |= 0x41;
                ((struct Moby *)pv->turret)->mode_flags &= 0xEFFF;
                ((struct Moby *)pv->turret)->collision = 0;
                moby_sounds_stop(pv->turret, 1);
                ((struct Moby *)pv->cannon)->mode_flags |= 0x41;
                ((struct Moby *)pv->cannon)->mode_flags &= 0xEFFF;
                ((struct Moby *)pv->cannon)->collision = 0;
                moby_sounds_stop(pv->cannon, 1);
                moby_set_state(m, 0x12, 5);
                popup_queue_push_us(D_L20_001E9980_003AE0E8, 0x16);
                popup_queue_show_next_us(D_L20_001E9980_003AE0E8);
            } else {
                s32 hit;
                f32 s;
                hero_us.invulnerable_frames = 4;
                u.b = D_L20_002C5280_003AE0E8;
                hit = 0;
                u.b.unk_20[1] = rand_range_us(2.0f, 5.0f);
                u.b.unk_20[13] = 1.4f;
                u.b.unk_20[0] = 1.0f;
                if (rand_below_us(25) == 0) {
                    moby_joint_matrix_us(pv->cannon, 1, v110);
                    hit = 1;
                }
                if (rand_below_us(25) == 0) {
                    moby_joint_matrix_us(pv->cannon, 2, v110);
                    hit = 1;
                }
                if (rand_below_us(25) == 0) {
                    moby_joint_matrix_us(pv->turret, 2, v110);
                    hit = 1;
                }
                if (rand_below_us(25) == 0) {
                    moby_joint_matrix_us(pv->turret, 3, v110);
                    hit = 1;
                }
                if (rand_below_us(25) == 0) {
                    moby_joint_matrix_us(m, 1, v110);
                    hit = 1;
                }
                if (rand_below_us(25) == 0) {
                    moby_joint_matrix_us(m, 2, v110);
                    hit = 1;
                }
                if (hit != 0) {
                    u.b.pos = v110[3];
                    moby_point_position_us(m, 0, &v90);
                    s = -1.0f;
                    if (rand_below_us(2) == 0) {
                        s = 1.0f;
                    }
                    vec_set_length_us(&u.b.dir, &v110[rand_below_us(3)], s);
                    vec_sub_ab(&vA0, &u.b.pos, &v90);
                    vec_set_length_us(&vA0, &vA0, 1.0f);
                    v150 = u.b.dir;
                    math_lerp_vec4_us(&u.b.dir, &vA0, &v150, rand_range_us(0.1f, 0.5f));
                    final_boss_explosion_spawn_us(&u.b);
                    if (rand_below_us(3) == 0) {
                        moby_play_sound_us(rand_int_us(5, 9), 0, m);
                    }
                }
            }
        } else if ((r & 2) && (pv->damage.health > 0.0f)) {
            if (pv->target_info.valid == 1) {
                moby_set_state(m, 4, 2);
            } else {
                moby_set_state(m, 2, 1);
                pv->give_up_timer = rand_int_us(0x244, 0x258);
            }
        }
        break;
    }
    }
    switch (m->state) {
    case 1: {
        struct Particle *e;
        s32 i;
        f32 k = 1680000.0f;
        moby_joint_matrix_us(pv->cannon, 1, &v90);
        vec_set_length_us(&u.s.e0, &v90, 3.0f);
        vec_add_ab(&u.s.d0, &u.s.e0, &u.s.c0);
        if (rand_below_us(2) != 0) {
            e = (u8 *)&u.s.d0;
            n = (s32)rand_range_signed_us(1.0f, -1.0f);
            e = particle_spawn_ember_us(e, k * 6.0f, D_L20_001D66B0_003AE0E8, 0xF, 6, 0x7C0030, n, 500.0f, 1.0f, 0.0f, 0.0f);
            if (e != 0) {
                e->texture = D_L20_002203C8_003AE0E8[0][1];
            }
        }
        u.s.f0.f[0] = u.s.d0.f[0] + rand_range_signed_us(0.0f, 0.04f);
        u.s.f0.f[1] = u.s.d0.f[1] + rand_range_signed_us(0.0f, 0.04f);
        u.s.f0.f[2] = u.s.d0.f[2] + rand_range_signed_us(0.0f, 0.04f);
        if (rand_below_us(2) != 0) {
            e = (u8 *)&u.s.f0;
            n = (s32)rand_range_signed_us(1.0f, -1.0f);
            e = particle_spawn_ember_us(e, k * 2.4f, D_L20_001D66B0_003AE0E8, 0xF, 0x7F, 0x7C0030, n, 500.0f, 1.0f, 0.0f, 0.0f);
            if (e != 0) {
                e->blend = rand_below_us(2) ? 0x48 : 0x44;
                e->texture = D_L20_002203C8_003AE0E8[0][0];
            }
        }
        for (i = 0; i < 20; i++) {
            rand_direction_us(&u.s.x100, 5.0f, 8.0f);
            vec_add_ab(&v110[0], &u.s.x100, &u.s.d0);
            vec_sub_ab(&u.s.x100, &u.s.d0, &v110[0]);
            vec_set_length_us(&u.s.x100, &u.s.x100, 0.20000001788139343f);
            pp = particle_spawn_sprite_us(&v110[0], &u.s.x100, 0x1E, 0, (s32)rand_range_signed_us(2.0f, 5.0f), 0x7F, 0x7F,
                                  rand_range_us(0.8f, 1.25f) * 210000.0f, 2100.0f, 0.004055555909872055f, 6);
            if (pp != 0) {
                pp->blend = 0x44;
                pp->texture = D_L20_00220258_003AE0E8.p[0xD4 / 4][0];
            }
            pp = particle_spawn_sprite_us(&v110[0], &u.s.x100, 0x1E, 0, (s32)rand_range_signed_us(2.0f, 5.0f), 0x30, 0x30,
                                  rand_range_us(0.8f, 1.25f) * 210000.0f * 3.0f, 4200.0f, 0.004055555909872055f, 0);
            if (pp != 0) {
                pp->blend = 0x44;
                pp->texture = D_L20_00220258_003AE0E8.p[0xD4 / 4][0];
            }
        }
        break;
    }
    case 3:
        if (m->anim_flags & 2) {
            moby_set_state(m, 6, -1);
            final_boss_anim_blend(m, 0xC, 0, 0x8);
        }
        break;
    case 6: {
        f32 d = moby_anim_frame_number(m);
        if ((13.0f < d) && (d < 28.0f)) {
            f32 a;
            struct Moby *t;
            moby_play_sound_us(2, 0, m);
            moby_point_position_us(pv->cannon, 1, &v90);
            a = m->rotation.z;
            a = angle_add_us(a, rand_range_signed_us(15.0f, 65.0f) * 0.0174532924f);
            vA0.f[0] = fast_cos_us(a);
            vA0.f[1] = fast_sin_us(a);
            vA0.i[2] = 0;
            vA0.f[2] = rand_range_signed_us(vA0.f[2], 45.0f) * 0.0174532924f;
            vec_set_length_us(&vA0, &vA0, 0.8333333730697632f);
            if (hero_us.vehicle_moby != 0) {
                t = *(struct Moby **)&hero_us.body_moby;
            } else if (rand_below_us(2) != 0) {
                t = *(struct Moby **)&hero_us.body_moby;
            } else {
                t = &D_L20_001E029C_003AE0E8[pv->moby_index];
            }
            homing_missile_spawn(pv->cannon, &v90, &vA0, t);
        }
        if (m->anim_flags & 2) {
            final_boss_anim_blend(m, 7, 0, 0x12);
            moby_set_state(m, 7, -1);
        }
        break;
    }
    case 7:
        if (m->anim_flags & 2) {
            final_boss_anim_blend(m, 8, 0, 2);
            moby_set_state(m, 8, -1);
        }
        break;
    case 8:
        if (m->anim_flags & 2) {
            final_boss_anim_blend(m, 9, 0, 0x5);
            moby_set_state(m, 9, -1);
        }
        if ((anim_frame_reached_us(m, 0.5f) != 0) || (anim_frame_reached_us(m, 15.0f) != 0)) {
            f32 sp, r;
            moby_play_sound_us(0, 0, m);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position_us(pv->turret, 0, &vA0);
            vec_scale_us(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.c0.q = *(vu0_q *)&hero_us.body_center;
            if (hero_us.vehicle_moby == 0) {
                u.s.c0.q = *(vu0_q *)&((struct Moby *)((u8 *)D_L20_001E029C_003AE0E8 + (pv->moby_index << 8)))->position;
            }
            vec_add_ba(&u.s.b0, &u.s.b0, &u.s.c0);
            sp = D_L20_001DE338 * 0.01666666753590107f;
            r = rand_range_us(D_L20_001DE33C, D_L20_001DE340) * 0.00027777778450399637f;
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            u.s.d0.f[2] = 0.0f;
            vec_set_length_us(&u.s.d0, &u.s.d0, sp);
            u.s.d0.f[2] = ballistic_launch_vz(vA0.f, u.s.b0.f, 0, D_L20_001DE338 * 0.01666666753590107f, -r);
            func_L01_0032FE90_003AE0E8(&vA0, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            energy_orb_spawn(pv->turret, &vA0, &u.s.d0, 0, r, 150.0f);
        }
        break;
    case 11:
        if (m->anim_flags & 2) {
            final_boss_anim_blend(m, 0xC, 0, 0xa);
            moby_set_state(m, 6, -1);
        }
        if ((D_L20_001DFD40_003AE0E8 & 5) == (((s32)m >> 8) & 5)) {
            struct Moby *h;
            moby_play_sound_us(0, 0, m);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position_us(pv->turret, 1, &vA0);
            u.s.c0.q = *(vu0_q *)&hero_us.body_center;
            if (hero_us.vehicle_moby == 0) {
                u.s.c0.q = *(vu0_q *)&((struct Moby *)((u8 *)D_L20_001E029C_003AE0E8 + (pv->moby_index << 8)))->position;
            }
            vec_scale_us(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.b0 = u.s.c0;
            h = *(struct Moby **)&hero_us.vehicle_moby;
            if ((h != 0) && (h->oclass == 0x107E)) {
                vec_set_length_us(&u.s.d0, (u8 *)h->pvar + 0x290, rand_range_us(4.0f, 10.0f));
                vec_add_ab(&u.s.b0, &u.s.d0, &u.s.b0);
            }
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            vec_set_length_us(&u.s.d0, &u.s.d0, 1.3333333730697632f);
            func_L01_0032FE90_003AE0E8(&vA0, 0, 0, 0, 0, 5, 0, 0, 2.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            glow_shot_spawn(m, &vA0, &u.s.d0, 1, 0xF0, 0, 45.0f, 3.0f, 0.0f);
        }
        break;
    case 10:
        if (m->anim_flags & 2) {
            final_boss_anim_blend(m, 9, 0, 0x5);
            moby_set_state(m, 0xB, -1);
        }
        if ((D_L20_001DFD40_003AE0E8 & 5) == (((s32)m >> 8) & 5)) {
            struct Moby *h;
            moby_play_sound_us(0, 0, m);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position_us(pv->turret, 0, &vA0);
            vec_scale_us(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.c0.q = *(vu0_q *)&hero_us.body_center;
            h = *(struct Moby **)&hero_us.vehicle_moby;
            if (h == 0) {
                u.s.c0.q = *(vu0_q *)&((struct Moby *)((u8 *)D_L20_001E029C_003AE0E8 + (pv->moby_index << 8)))->position;
            }
            u.s.b0 = u.s.c0;
            if ((h != 0) && (h->oclass == 0x107E)) {
                vec_set_length_us(&u.s.d0, (u8 *)h->pvar + 0x290, rand_range_us(14.0f, 24.0f));
                vec_add_ab(&u.s.b0, &u.s.d0, &u.s.b0);
            }
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            vec_set_length_us(&u.s.d0, &u.s.d0, 1.3333333730697632f);
            func_L01_0032FE90_003AE0E8(&vA0, 0, 0, 0, 0, 5, 0, 0, 2.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            glow_shot_spawn(pv->turret, &vA0, &u.s.d0, 1, 0xB4, 0, 45.0f, 3.0f, 0.0f);
        }
        break;
    case 9:
        if (m->anim_flags & 2) {
            final_boss_anim_blend(m, 0xA, 0, 0x8);
            moby_set_state(m, 0xC, -1);
        }
        if ((anim_frame_reached_us(m, 4.0f) != 0) || (anim_frame_reached_us(m, 18.0f) != 0)) {
            f32 sp, r;
            moby_play_sound_us(0, 0, m);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position_us(pv->turret, 1, &vA0);
            u.s.c0.q = *(vu0_q *)&hero_us.body_center;
            if (hero_us.vehicle_moby == 0) {
                u.s.c0.q = *(vu0_q *)&((struct Moby *)((u8 *)D_L20_001E029C_003AE0E8 + (pv->moby_index << 8)))->position;
            }
            vec_scale_us(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            vec_add_ba(&u.s.b0, &u.s.b0, &u.s.c0);
            sp = D_L20_001DE338 * 0.01666666753590107f;
            r = rand_range_us(D_L20_001DE33C, D_L20_001DE340) * 0.00027777778450399637f;
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            u.s.d0.f[2] = 0.0f;
            vec_set_length_us(&u.s.d0, &u.s.d0, sp);
            u.s.d0.f[2] = ballistic_launch_vz(vA0.f, u.s.b0.f, 0, D_L20_001DE338 * 0.01666666753590107f, -r);
            func_L01_0032FE90_003AE0E8(&vA0, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            energy_orb_spawn(pv->turret, &vA0, &u.s.d0, 0, r, 150.0f);
        }
        break;
    case 12:
        if (m->anim_flags & 2) {
            if (m->prev_seq == 10) {
                final_boss_anim_blend(m, 0xB, 0, 0x8);
            }
            if ((m->anim_flags & 2) && (m->prev_seq == 11)) {
                final_boss_anim_blend(m, 8, 0, 0xf);
                moby_set_state(m, 0xA, -1);
            }
        }
        break;
    case 13:
        if (moby_state_entered(m) != 0) {
            *(s32 *)&pv->unk_2F4 = 0;
            *(s32 *)&pv->unk_2FC = 0;
            *(s32 *)&pv->unk_2F8 = 0;
        }
        pv->unk_2F4 += 0.0299999993f;
        if (m->anim_flags & 2) {
            final_boss_anim_blend(m, 0xD, 0, 0x14);
            moby_set_state(m, 0xE, -1);
            moby_point_position_us(pv->cannon, 2, &v90);
            *(vu0_q *)&pv->unk_310 = v90.q;
            vA0.q = *(vu0_q *)&hero_us.body_center;
            if (hero_us.vehicle_moby == 0) {
                vA0.q = *(vu0_q *)&((struct Moby *)((u8 *)D_L20_001E029C_003AE0E8 + (pv->moby_index << 8)))->position;
            }
            *(vu0_q *)&pv->unk_300 = vA0.q;
        } else {
            f32 k = pv->unk_2F4 * 262500.0f;
            struct Particle *e;
            s32 i;
            moby_joint_matrix_us(pv->cannon, 1, &u.s.b0);
            vec_set_length_us(&u.s.f0, &u.s.b0, 3.0f);
            vec_add_ab(&v90, &u.s.e0, &u.s.f0);
            if (rand_below_us(2) != 0) {
            e = (u8 *)&v90;
                n = (s32)rand_range_signed_us(1.0f, -1.0f);
                e = particle_spawn_ember_us(e, k * 6.0f, D_L20_001D66B0_003AE0E8, 0xF, 6, 0x7C0030, n, 500.0f, 1.0f, 0.0f, 0.0f);
                if (e != 0) {
                    e->texture = D_L20_002203C8_003AE0E8[0][1];
                }
            }
            vA0.f[0] = v90.f[0] + rand_range_signed_us(0.0f, 0.04f);
            vA0.f[1] = v90.f[1] + rand_range_signed_us(0.0f, 0.04f);
            vA0.f[2] = v90.f[2] + rand_range_signed_us(0.0f, 0.04f);
            if (rand_below_us(2) != 0) {
            e = (u8 *)&vA0;
                n = (s32)rand_range_signed_us(1.0f, -1.0f);
                e = particle_spawn_ember_us(e, k * 2.4f, D_L20_001D66B0_003AE0E8, 0xF, 0x7F, 0x7C0030, n, 500.0f, 1.0f, 0.0f, 0.0f);
                if (e != 0) {
                    e->blend = rand_below_us(2) ? 0x48 : 0x44;
                    e->texture = D_L20_002203C8_003AE0E8[0][0];
                }
            }
            for (i = 0; i < 6; i++) {
                rand_direction_us(&u.s.x100, pv->unk_2F4 * 0.0833333358168602f, pv->unk_2F4 * 0.11666667461395264f);
                pp = particle_spawn_sprite_us(&v90, &u.s.x100, 0xF, 0, (s32)rand_range_signed_us(2.0f, 5.0f), 0x7F, 0x7F,
                                      rand_range_us(0.8f, 1.25f) * 210000.0f * pv->unk_2F4,
                                      pv->unk_2F4 * 2100.0f, 0.004055555909872055f, 6);
                if (pp != 0) {
                    pp->blend = 0x44;
                    pp->texture = D_L20_00220258_003AE0E8.p[0xD4 / 4][0];
                }
                pp = particle_spawn_sprite_us(&v90, &u.s.x100, 0xF, 0, (s32)rand_range_signed_us(2.0f, 5.0f), 0x30, 0x30,
                                      rand_range_us(0.8f, 1.25f) * 210000.0f * 3.0f * pv->unk_2F4,
                                      pv->unk_2F4 * 4200.0f, 0.004055555909872055f, 0);
                if (pp != 0) {
                    pp->blend = 0x44;
                    pp->texture = D_L20_00220258_003AE0E8.p[0xD4 / 4][0];
                }
            }
        }
        break;
    case 14: {
        struct Particle *e;
        s32 i, h, h2, h3;
        f32 k;
        draw_callback2_add(final_boss_beam_draw, m);
        pv->unk_2FC += 0.05000000447034836f;
        if (2.5f < pv->unk_2FC) {
            pv->unk_2FC = 2.5f;
        }
        pv->unk_2F8 += 0.01666666753590107f;
        if (2.5f < pv->unk_2F8) {
            pv->unk_2F8 = 2.5f;
        }
        moby_joint_matrix_us(pv->cannon, 1, &vA0);
        vec_set_length_us(&u.s.e0, &vA0, 3.0f);
        vec_add_ba(&v90, &u.s.d0, &u.s.e0);
        ((struct Moby *)pv->turret)->collision = 0;
        ((struct Moby *)pv->cannon)->collision = 0;
        func_003C23E8(pv->turret, 0x80807F7F);
        func_003C23E8(pv->cannon, 0x80807F7F);
        coll_line_damage(m, &v90, (u8 *)&pv->unk_310, 1, 0, 1, 0, 45.0f, 1.0f);
        ((struct Moby *)pv->turret)->collision = pv->turret->pclass->collision;
        ((struct Moby *)pv->cannon)->collision = pv->cannon->pclass->collision;
        func_003C23E8(pv->turret, 0x80807F7F);
        func_003C23E8(pv->cannon, 0x80807F7F);
        vec_sub_ba(&u.s.f0, (u8 *)&pv->unk_300, &v90);
        vec_set_length_us(&u.s.f0, &u.s.f0, pv->unk_2F8 * 120.0f);
        vec_add_ab(&u.s.f0, &u.s.f0, &v90);
        if (coll_line_us(&v90, &u.s.f0, 2, m, 0) != 0) {
            if (D_L20_001E9BD8_003AE0E8[0] == 0) {
                h2 = pv->unk_2EC;
                if ((h2 == -1) || ((struct Moby *)SND(h2)->owner != m) || (SND(h2)->state == 0)) {
                    pv->unk_2EC = moby_play_sound_us(4, 4, m);
                }
                moby_1d91_spawn((u8 *)&pv->unk_310, 2.0f, 3.0f);
            }
        } else {
            h = pv->unk_2EC;
            if ((h != -1) && ((struct Moby *)SND(h)->owner == m) && (SND(h)->state != 0)) {
                sound_stop_us(h);
            }
            pv->unk_2EC = -1;
        }
        k = pv->unk_2F4 * 262500.0f;
        if (rand_below_us(2) != 0) {
            n = (s32)rand_range_signed_us(1.0f, -1.0f);
            e = particle_spawn_ember_us(&v90, k * 6.0f, D_L20_001D66B0_003AE0E8, 0xF, 6, 0x7C0030, n, 500.0f, 1.0f, 0.0f, 0.0f);
            if (e != 0) {
                e->texture = D_L20_002203C8_003AE0E8[0][1];
            }
        }
        u.s.x100.f[0] = v90.f[0] + rand_range_signed_us(0.0f, 0.04f);
        u.s.x100.f[1] = v90.f[1] + rand_range_signed_us(0.0f, 0.04f);
        u.s.x100.f[2] = v90.f[2] + rand_range_signed_us(0.0f, 0.04f);
        if (rand_below_us(2) != 0) {
            e = (u8 *)&u.s.x100;
            n = (s32)rand_range_signed_us(1.0f, -1.0f);
            e = particle_spawn_ember_us(e, k * 2.4f, D_L20_001D66B0_003AE0E8, 0xF, 0x7F, 0x7C0030, n, 500.0f, 1.0f, 0.0f, 0.0f);
            if (e != 0) {
                e->blend = rand_below_us(2) ? 0x48 : 0x44;
                e->texture = D_L20_002203C8_003AE0E8[0][0];
            }
        }
        for (i = 0; i < 6; i++) {
            rand_direction_us(&v110[0], pv->unk_2F4 * 0.0833333358168602f, pv->unk_2F4 * 0.11666667461395264f);
            pp = particle_spawn_sprite_us(&v90, &v110[0], 0xF, 0, (s32)rand_range_signed_us(2.0f, 5.0f), 0x7F, 0x7F,
                                  rand_range_us(0.8f, 1.25f) * 210000.0f * pv->unk_2F4,
                                  pv->unk_2F4 * 2100.0f, 0.004055555909872055f, 6);
            if (pp != 0) {
                pp->blend = 0x44;
                pp->texture = D_L20_00220258_003AE0E8.p[0xD4 / 4][0];
            }
            pp = particle_spawn_sprite_us(&v90, &v110[0], 0xF, 0, (s32)rand_range_signed_us(2.0f, 5.0f), 0x30, 0x30,
                                  rand_range_us(0.8f, 1.25f) * 210000.0f * 3.0f * pv->unk_2F4,
                                  pv->unk_2F4 * 4200.0f, 0.004055555909872055f, 0);
            if (pp != 0) {
                pp->blend = 0x44;
                pp->texture = D_L20_00220258_003AE0E8.p[0xD4 / 4][0];
            }
        }
        h3 = pv->unk_2E8;
        if ((h3 == -1) || ((struct Moby *)SND(h3)->owner != m) || (SND(h3)->state == 0)) {
            pv->unk_2E8 = moby_play_sound_us(1, 4, m);
        }
        if (m->state_time > 0xB4) {
            h = pv->unk_2EC;
            if ((h != -1) && ((struct Moby *)SND(h)->owner == m) && (SND(h)->state != 0)) {
                sound_stop_us(h);
            }
            pv->unk_2EC = -1;
            h = pv->unk_2E8;
            if ((h != -1) && ((struct Moby *)SND(h)->owner == m) && (SND(h)->state != 0)) {
                sound_stop_us(h);
            }
            *(s32 *)&pv->unk_2F8 = 0;
            *(s32 *)&pv->unk_2F4 = 0;
            *(s32 *)&pv->unk_2FC = 0;
            pv->unk_2E8 = -1;
            final_boss_anim_blend(m, 0xC, 0, 0xa);
            moby_set_state(m, 6, -1);
        }
        break;
    }
    }
    final_boss_tick((u8 *)m);
    if ((u8)(m->behavior - 4) >= 2) {
        draw_callback2_add(final_boss_glow_draw, m);
    }
}
/* localdecomp:end func_L20_003AE0E8 */
