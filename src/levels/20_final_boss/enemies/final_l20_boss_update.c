#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union Mo_ { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; union Mo_ *mp[0x40]; u128_t q[0x10]; } Mo;
typedef union Pv_ { u8 b[0x400]; s8 c[0x400]; s16 h[0x200]; u16 uh[0x200]; s32 i[0x100]; u32 u[0x100]; f32 f[0x100]; void *p[0x100]; Mo *mp[0x100]; u128_t q[0x40]; } Pv;
typedef union { f32 f[4]; s32 i[4]; u128_t q; } __attribute__((aligned(16))) V4;
typedef struct { V4 pos; V4 dir; f32 f20[16]; } Beam;
typedef union { u8 b[0x3000]; s16 h[0x1800]; s32 i[0xC00]; f32 f[0xC00]; } GBig;
typedef union { u8 *p[0x100]; } PtrTab;
typedef struct { u8 pad[0xD0]; u8 on; u8 pad1[0xB]; union Mo_ *owner; } Chan;

/* localdecomp:start func_L20_003AF880 */
/* `final_l20_boss_update`: the final boss's per-frame update (Nefarious's ship / its two arm mobys at pvar
   0x2E0/0x2E4): a switch on the boss mode (m+0x95, 0-5) and one on its state (m+0x20, 1-14) with
   particle bursts (`particle_spawn_ember` / `particle_spawn_sprite`), the 30-argument explosion call
   `explosion_spawn` and sound slots in `sound_slots_base` (0x80-byte records, owner at +0xDC, live flag at
   +0xD0). Written from retail by hand (Opus, 2026-11-14); m2c had failed on it.
   Near miss: 2421 of 2423 instructions; 2396 (98.9 percent) equal when aligned with registers
   ignored. Needs "-mvu0-use-vf0-vf2 ... @ps2as" on src/levels/20_final_boss/L20_003AF880.c and
   include/vu0.h; the later C functions of the file declare `timer_tick`/`timer_tick_short` as s32 too.
   What mattered:
   - all vectors are function-scope locals (gcc 2.95 never shares stack slots between blocks): 0x90,
     0xA0, a 0x60-byte union at 0xB0 (the beam record copied from `final_boss_death_blast_params` in mode 3, and the
     vectors 0xB0..0x100 of the other states), a 4-row matrix at 0x110 and 0x150; case 1's and
     case 14's vC0/vD0 read uninitialised slots, as retail does;
   - case order 1, 3, 6, 7, 8, 11, 10, 9, 12, 13, 14 (retail's layout; 8 and 11 cross-jump into
     9 and 10);
   - `hero`, `sound_stream_state`, `sound_slots_base`, `final_boss_game_camera` and `final_boss_particle_texture_lists` as aggregates with
     .extern size hints (lui/addiu base + offset loads);
   - the particle pointer is one u8 * variable: the vector address, then the call's result
     (retail's $s0); the random int argument in a variable before the call; `particle_spawn_ember` takes
     (void *, f32, f32, f32, void *, s32, s32, s32, s32, f32, f32);
   - constants retail builds at run time (1680000 * 2.4f is inexact, so not folded) and the
     one-ulp-off ones (0.0200000014f, 1.60000014f, 0.100000009f, 0.140000015f, 1.00000012f).
   Left (about 28 small hunks):
   - mode 3: retail reloads m+0x96 for every test (and again for the subtraction); this C keeps
     it in a register (one instruction short);
   - case 1's loop: retail's vadd has D0 in vf1 and the sum in vf2 (vf1/vf2 swapped here), and a
     nop before the loop head;
   - argument set-up order around `particle_spawn_ember` (the `final_boss_zero_vector` lui) and
     `particle_spawn_sprite` (a0 before t0) in cases 13/14. */
#include "vu0.h"
/* Stores a + b in dest for x, y and z (w comes from a), loading b before a. */
static __inline__ void vec_add_bt(void *dest, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dest) : "j"(qa));
}

extern GBig hero;
extern GBig sound_stream_state;
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_001CCFD0, 16");
extern Mo *moby_array;
extern f32 final_boss_death_seconds;
extern GBig final_boss_game_camera;
__asm__(".extern D_L20_001E2E80, 16");
extern char popup_queue[];
extern Beam final_boss_death_blast_params;
extern char final_boss_zero_vector[] __attribute__((section(".sdata")));
extern u8 *final_boss_spark_texture_list[];

extern PtrTab final_boss_particle_texture_lists;
__asm__(".extern D_L20_00220258, 16");
extern u8 *moby_damage_record(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void rand_direction(void *, f32, f32);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 popup_queue_push();
extern s32 popup_queue_show_next(void *);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void stream_voice_play_preloaded(void);
extern void stream_voice_request(s32, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void update_moby_grids(void *, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00356C90(void *);
extern void func_L01_003B1350(void *);
extern void func_L01_003B84E8(void *);
extern void draw_callback2_add(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range_signed(f32, f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern f32 ballistic_launch_vz(f32 *, f32 *, f32 *, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_is_triggered(void *);
extern s32 walker_turn_towards(void *, f32);
extern u8 *particle_spawn_ember(void *, f32, void *, s32, s32, s32, s32, f32, f32, f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern s32 final_boss_upkeep();
extern void final_boss_killed(s32);
extern void final_boss_tick(u8 *);
extern void final_boss_anim_blend(void *, s32, s32, s32);
extern void final_boss_explosion_spawn(void *);

extern Chan sound_slots_base;
__asm__(".extern D_001A30B0, 16");
extern s32 frame_counter;
extern s32 final_boss_coll_hit_moby[];
extern f32 final_boss_orb_speed;
extern f32 final_boss_orb_gravity_min;
extern f32 final_boss_orb_gravity_max;
__asm__(".extern D_L20_001DE2F8, 4");
__asm__(".extern D_L20_001DE2FC, 4");
__asm__(".extern D_L20_001DE300, 4");
extern void final_boss_beam_draw(void);
extern void final_boss_glow_draw(void);
extern void homing_missile_spawn(void *, void *, void *, void *);
extern void energy_orb_spawn(void *, void *, void *, s32, f32, f32);
extern void moby_1d91_spawn(void *, f32, f32);



#define SND(h) ((Chan *)((u8 *)&D_001A30B0 + (h) * 0x80))


/* Per-frame update of the final boss and its two part mobys (pvars +0x2E0 and +0x2E4): runs the
   phase logic by sub-state, including the defeat sequence, then the current attack by state, and
   queues its glow drawing. */
void final_l20_boss_update(Mo *moby) {
    Pv *pvars = moby->p[0x68 / 4];
    s32 vehicle_hurt;
    V4 v90, vA0;
    union {
        Beam b;
        struct { V4 b0, c0, d0, e0, f0, x100; } s;
    } u;
    V4 v110[4];
    V4 v150;
    s32 spin;
    u8 *particle;

    if (final_boss_upkeep() != 0) {
        moby_remove(moby);
        return;
    }
    vehicle_hurt = 0;
    if (hero.i[0x19E0 / 4] != 0) {
        f32 *p = (f32 *)moby_damage_record((void *)hero.i[0x19E0 / 4]);
        if (p != 0) {
            f32 f = *p;
            if (pvars->f[0x394 / 4] != f) {
                if (f < pvars->f[0x394 / 4]) {
                    vehicle_hurt = 1;
                }
                pvars->f[0x394 / 4] = f;
            }
        }
    } else {
        pvars->f[0x394 / 4] = 0.0f;
    }
    if ((vehicle_hurt != 0) || ((hero.i[0x2808 / 4] != 0) && (hero.i[0x19E0 / 4] == 0))) {
        if ((rand_below(10) == 0) && (moby->b[0x95] == 2)) {
            func_L01_003B84E8(moby);
        }
    }
    /* Sub-state is the phase: 4 waits to be triggered, 0 to 2 are the fight, 3 is the defeat and
       5 is what follows it. */
    switch (moby->b[0x95]) {
    case 5:
        if (game_mode_in_cutscene() == 0) {
            game_mode_push(9, 1, 0, 0, 0);
        }
        break;
    case 4:
        if (moby_is_triggered(moby) != 0) {
            Mo *c;
            final_boss_anim_blend(moby, 2, 0, 0);
            c = moby->mp[0x24 / 4];
            moby->uh[0x34 / 2] &= 0xFFBE;
            moby->uh[0x34 / 2] |= c->uh[0x44 / 2] & 0x1000;
            moby->i[0x98 / 4] = c->i[0x10 / 4];
            pvars->mp[0x2E4 / 4]->uh[0x34 / 2] &= 0xFFBE;
            pvars->mp[0x2E4 / 4]->uh[0x34 / 2] |= pvars->mp[0x2E4 / 4]->mp[0x24 / 4]->uh[0x44 / 2] & 0x1000;
            pvars->mp[0x2E4 / 4]->i[0x98 / 4] = pvars->mp[0x2E4 / 4]->mp[0x24 / 4]->i[0x10 / 4];
            pvars->mp[0x2E0 / 4]->uh[0x34 / 2] &= 0xFFBE;
            pvars->mp[0x2E0 / 4]->uh[0x34 / 2] |= pvars->mp[0x2E0 / 4]->mp[0x24 / 4]->uh[0x44 / 2] & 0x1000;
            pvars->mp[0x2E0 / 4]->i[0x98 / 4] = pvars->mp[0x2E0 / 4]->mp[0x24 / 4]->i[0x10 / 4];
            moby_set_state(moby, 3, 2);
        }
        break;
    case 0:
        walker_turn_towards(moby, fast_atan2(hero.f[0x80 / 4] - moby->f[0x10 / 4], hero.f[0x84 / 4] - moby->f[0x14 / 4]));
        if (moby_substate_entered(moby) != 0) {
            pvars->h[0x2D6 / 2] = (rand_int(0, 30) * 5 + 2) / 6;
        }
        if ((pvars->h[0x234 / 2] == 1) && (timer_tick_short(pvars->b + 0x2D6) != 0)) {
            moby_set_state(moby, 4, 2);
        } else if ((pvars->i[0x2D8 / 4] != 0) && (timer_tick_short(pvars->b + 0x2D6) != 0)) {
            moby_set_state(moby, 2, 1);
            pvars->i[0x2D8 / 4] = 0;
            if (pvars->i[0x2D0 / 4] < 0xFA) {
                pvars->i[0x2D0 / 4] = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->h[0x234 / 2] == 1) {
            moby_set_state(moby, 4, 2);
        } else if (pvars->i[0x2D0 / 4] == 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if (moby_substate_entered(moby) != 0) {
            stream_voice_request((pvars->i[0x364 / 4] & 0x3FFF) + 0x7D0, 0);
            pvars->i[0x398 / 4] = rand_int(0xB4, 0x168);
        }
        if (sound_stream_state.i[0x6C / 4] == 0) {
            if ((sound_stream_state.i[0x24 / 4] == -1) && (sound_stream_state.i[0x94 / 4] == 0) && (pvars->i[0x390 / 4] == 0) &&
                (hero.i[0x2850 / 4] > 0) && (timer_tick(pvars->b + 0x398) != 0)) {
                func_L01_00356C90(moby);
            }
            if ((sound_stream_state.i[0x6C / 4] == 0) && (sound_stream_state.i[0x24 / 4] == -1) && (sound_stream_state.i[0x94 / 4] == 0) &&
                (pvars->i[0x390 / 4] == 0) && (hero.i[0x2850 / 4] < 0)) {
                func_L01_003B1350(moby);
            }
        }
        if ((sound_stream_state.h[0x76 / 2] == 0) && (sound_stream_state.h[0x9E / 2] == 3) && (sound_stream_state.h[0x98 / 2] < 7000)) {
            stream_voice_play_preloaded();
            pvars->i[0x390 / 4] = 0;
        }
        if (hero.i[0x19E0 / 4] != 0) {
            walker_turn_towards(moby, fast_atan2(hero.f[0x80 / 4] - moby->f[0x10 / 4], hero.f[0x84 / 4] - moby->f[0x14 / 4]));
        } else {
            Mo *aim_target = &moby_array[pvars->i[0x2DC / 4]];
            walker_turn_towards(moby, fast_atan2(aim_target->f[0x10 / 4] - moby->f[0x10 / 4], aim_target->f[0x14 / 4] - moby->f[0x14 / 4]));
        }
        if (pvars->h[0x234 / 2] != 1) {
            moby_substate_entered(moby);
        }
        break;
    case 3: {
        s32 r = enemy_knockback_update(moby, pvars->b + 0x160);
        if ((moby_substate_entered(moby) != 0) && (pvars->f[0x30 / 4] <= 0.0f)) {
            final_boss_anim_blend(moby, 0x11, 0, 0x11);
            moby->f[0x48 / 4] = 0.65f;
            moby_point_position(moby, 0, &v90);
            moby_point_position(pvars->mp[0x2E0 / 4], 1, &vA0);
            explosion_spawn(&vA0, 1, 10, 10, 10, 10, 0x14, 0, 9.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 1, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_play_sound(rand_int(5, 9), 0, moby);
            final_boss_game_camera.f[0x40 / 4] = 0.1f;
            final_boss_game_camera.i[0x48 / 4] = 0x4B;
            final_boss_game_camera.f[0x20 / 4] = 0.2f;
            final_boss_game_camera.i[0x28 / 4] = 0x9E;
            final_boss_game_camera.i[0x2C / 4] = 0;
        }
        /* Health is gone: the frame counter at +0x96 drives the explosions, a fade and, at 184
           frames, the hiding of the boss and its parts. */
        if (pvars->f[0x30 / 4] <= 0.0f) {
            if (*(u16 *)((u8 *)moby + 0x96) == 0x96) {
                moby->f[0x48 / 4] = 0.65f;
            }
            if (*(u16 *)((u8 *)moby + 0x96) >= 0x96) {
                final_boss_death_seconds = (f32)(*(u16 *)((u8 *)moby + 0x96) - 0x96) / 60.0f;
            }
            if (*(u16 *)((u8 *)moby + 0x96) == 0x7D) {
                moby_point_position(moby, 0, &v90);
                moby_point_position(pvars->mp[0x2E0 / 4], 1, &vA0);
                moby_play_sound(10, 0, moby);
                explosion_spawn(&vA0, 1, 0, 0, 0, 0, 0, 0, 9.0f, 0.0f, 0.0f, 2.0f,
                                  1, 1, 1, 1, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            if (*(u16 *)((u8 *)moby + 0x96) >= 0xB8) {
                final_boss_killed((s32)moby);
                moby->i[0x98 / 4] = 0;
                moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
                pvars->mp[0x2E4 / 4]->uh[0x34 / 2] |= 0x41;
                pvars->mp[0x2E4 / 4]->uh[0x34 / 2] &= 0xEFFF;
                pvars->mp[0x2E4 / 4]->i[0x98 / 4] = 0;
                moby_sounds_stop(pvars->mp[0x2E4 / 4], 1);
                pvars->mp[0x2E0 / 4]->uh[0x34 / 2] |= 0x41;
                pvars->mp[0x2E0 / 4]->uh[0x34 / 2] &= 0xEFFF;
                pvars->mp[0x2E0 / 4]->i[0x98 / 4] = 0;
                moby_sounds_stop(pvars->mp[0x2E0 / 4], 1);
                moby_set_state(moby, 0x12, 5);
                popup_queue_push(popup_queue, 0x16);
                popup_queue_show_next(popup_queue);
            } else {
                s32 joint_picked;
                f32 sign;
                hero.h[0x1DC / 2] = 3;
                u.b = final_boss_death_blast_params;
                joint_picked = 0;
                u.b.f20[1] = rand_range(2.0f, 5.0f);
                u.b.f20[13] = 1.4f;
                u.b.f20[0] = 1.0f;
                if (rand_below(25) == 0) {
                    moby_joint_matrix(pvars->mp[0x2E0 / 4], 1, v110);
                    joint_picked = 1;
                }
                if (rand_below(25) == 0) {
                    moby_joint_matrix(pvars->mp[0x2E0 / 4], 2, v110);
                    joint_picked = 1;
                }
                if (rand_below(25) == 0) {
                    moby_joint_matrix(pvars->mp[0x2E4 / 4], 2, v110);
                    joint_picked = 1;
                }
                if (rand_below(25) == 0) {
                    moby_joint_matrix(pvars->mp[0x2E4 / 4], 3, v110);
                    joint_picked = 1;
                }
                if (rand_below(25) == 0) {
                    moby_joint_matrix(moby, 1, v110);
                    joint_picked = 1;
                }
                if (rand_below(25) == 0) {
                    moby_joint_matrix(moby, 2, v110);
                    joint_picked = 1;
                }
                if (joint_picked != 0) {
                    u.b.pos = v110[3];
                    moby_point_position(moby, 0, &v90);
                    sign = -1.0f;
                    if (rand_below(2) == 0) {
                        sign = 1.0f;
                    }
                    vec_set_length(&u.b.dir, &v110[rand_below(3)], sign);
                    vec_sub_ab(&vA0, &u.b.pos, &v90);
                    vec_set_length(&vA0, &vA0, 1.0f);
                    v150 = u.b.dir;
                    math_lerp_vec4(&u.b.dir, &vA0, &v150, rand_range(0.1f, 0.5f));
                    final_boss_explosion_spawn(&u.b);
                    if (rand_below(3) == 0) {
                        moby_play_sound(rand_int(5, 9), 0, moby);
                    }
                }
            }
        } else if ((r & 2) && (pvars->f[0x30 / 4] > 0.0f)) {
            if (pvars->h[0x234 / 2] == 1) {
                moby_set_state(moby, 4, 2);
            } else {
                moby_set_state(moby, 2, 1);
                pvars->i[0x2D0 / 4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    }
    /* State is the attack: 6 throws shots during its animation, 8 and 9 lob shells, 10 and 11
       fire streams of shots, 13 charges the beam and 14 fires it. */
    switch (moby->b[0x20]) {
    case 1: {
        u8 *particle_ptr;
        s32 i;
        f32 particle_scale = 1680000.0f;
        moby_joint_matrix(pvars->mp[0x2E0 / 4], 1, &v90);
        vec_set_length(&u.s.e0, &v90, 3.0f);
        vec_add_ab(&u.s.d0, &u.s.e0, &u.s.c0);
        if (rand_below(2) != 0) {
            particle_ptr = (u8 *)&u.s.d0;
            spin = (s32)rand_range_signed(1.0f, -1.0f);
            particle_ptr = particle_spawn_ember(particle_ptr, particle_scale * 6.0f, final_boss_zero_vector, 0xC, 6, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr[2] = final_boss_spark_texture_list[0][1];
            }
        }
        u.s.f0.f[0] = u.s.d0.f[0] + rand_range_signed(0.0f, 0.04f);
        u.s.f0.f[1] = u.s.d0.f[1] + rand_range_signed(0.0f, 0.04f);
        u.s.f0.f[2] = u.s.d0.f[2] + rand_range_signed(0.0f, 0.04f);
        if (rand_below(2) != 0) {
            particle_ptr = (u8 *)&u.s.f0;
            spin = (s32)rand_range_signed(1.0f, -1.0f);
            particle_ptr = particle_spawn_ember(particle_ptr, particle_scale * 2.4f, final_boss_zero_vector, 0xC, 0x7F, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr[3] = rand_below(2) ? 0x48 : 0x44;
                particle_ptr[2] = final_boss_spark_texture_list[0][0];
            }
        }
        for (i = 0; i < 20; i++) {
            rand_direction(&u.s.x100, 5.0f, 8.0f);
            vec_add_ab(&v110[0], &u.s.x100, &u.s.d0);
            vec_sub_ab(&u.s.x100, &u.s.d0, &v110[0]);
            vec_set_length(&u.s.x100, &u.s.x100, 0.240000010f);
            particle = particle_spawn_sprite(&v110[0], &u.s.x100, 0x19, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F,
                                  rand_range(0.8f, 1.25f) * 210000.0f, 2100.0f, 0.00584f, 6);
            if (particle != 0) {
                particle[3] = 0x44;
                particle[2] = final_boss_particle_texture_lists.p[0xD4 / 4][0];
            }
            particle = particle_spawn_sprite(&v110[0], &u.s.x100, 0x19, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30,
                                  rand_range(0.8f, 1.25f) * 210000.0f * 3.0f, 4200.0f, 0.00584f, 0);
            if (particle != 0) {
                particle[3] = 0x44;
                particle[2] = final_boss_particle_texture_lists.p[0xD4 / 4][0];
            }
        }
        break;
    }
    case 3:
        if (moby->b[0x60] & 2) {
            moby_set_state(moby, 6, -1);
            final_boss_anim_blend(moby, 0xC, 0, 7);
        }
        break;
    case 6: {
        f32 anim_frame = moby_anim_frame_number(moby);
        if ((13.0f < anim_frame) && (anim_frame < 28.0f)) {
            f32 a;
            Mo *aim_target;
            moby_play_sound(2, 0, moby);
            moby_point_position(pvars->mp[0x2E0 / 4], 1, &v90);
            a = moby->f[0xF8 / 4];
            a = angle_add(a, rand_range_signed(15.0f, 65.0f) * 0.0174532924f);
            vA0.f[0] = fast_cos(a);
            vA0.f[1] = fast_sin(a);
            vA0.i[2] = 0;
            vA0.f[2] = rand_range_signed(vA0.f[2], 45.0f) * 0.0174532924f;
            vec_set_length(&vA0, &vA0, 1.00000012f);
            if (hero.i[0x19E0 / 4] != 0) {
                aim_target = *(Mo **)&hero.i[0x25C0 / 4];
            } else if (rand_below(2) != 0) {
                aim_target = *(Mo **)&hero.i[0x25C0 / 4];
            } else {
                aim_target = &moby_array[pvars->i[0x2DC / 4]];
            }
            homing_missile_spawn(pvars->mp[0x2E0 / 4], &v90, &vA0, aim_target);
        }
        if (moby->b[0x60] & 2) {
            final_boss_anim_blend(moby, 7, 0, 0xF);
            moby_set_state(moby, 7, -1);
        }
        break;
    }
    case 7:
        if (moby->b[0x60] & 2) {
            final_boss_anim_blend(moby, 8, 0, 2);
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        if (moby->b[0x60] & 2) {
            final_boss_anim_blend(moby, 9, 0, 4);
            moby_set_state(moby, 9, -1);
        }
        if ((anim_frame_reached(moby, 0.5f) != 0) || (anim_frame_reached(moby, 15.0f) != 0)) {
            f32 speed, r;
            moby_play_sound(0, 0, moby);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position(pvars->mp[0x2E4 / 4], 0, &vA0);
            vec_scale(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.c0.q = *(u128_t *)&hero.f[0xD0 / 4];
            if (hero.i[0x19E0 / 4] == 0) {
                u.s.c0.q = *(u128_t *)((u8 *)moby_array + (pvars->i[0x2DC / 4] << 8) + 0x10);
            }
            vec_add_ba(&u.s.b0, &u.s.b0, &u.s.c0);
            speed = final_boss_orb_speed * 0.0200000014f;
            r = rand_range(final_boss_orb_gravity_min, final_boss_orb_gravity_max) * 0.000400000019f;
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            u.s.d0.f[2] = 0.0f;
            vec_set_length(&u.s.d0, &u.s.d0, speed);
            u.s.d0.f[2] = ballistic_launch_vz(vA0.f, u.s.b0.f, 0, final_boss_orb_speed * 0.0200000014f, -r);
            explosion_spawn(&vA0, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            energy_orb_spawn(pvars->mp[0x2E4 / 4], &vA0, &u.s.d0, 0, r, 150.0f);
        }
        break;
    case 11:
        if (moby->b[0x60] & 2) {
            final_boss_anim_blend(moby, 0xC, 0, 8);
            moby_set_state(moby, 6, -1);
        }
        if ((frame_counter & 5) == (((s32)moby >> 8) & 5)) {
            Mo *h;
            moby_play_sound(0, 0, moby);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position(pvars->mp[0x2E4 / 4], 1, &vA0);
            u.s.c0.q = *(u128_t *)&hero.f[0xD0 / 4];
            if (hero.i[0x19E0 / 4] == 0) {
                u.s.c0.q = *(u128_t *)((u8 *)moby_array + (pvars->i[0x2DC / 4] << 8) + 0x10);
            }
            vec_scale(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.b0 = u.s.c0;
            h = *(Mo **)&hero.i[0x19E0 / 4];
            if ((h != 0) && (h->h[0xAA / 2] == 0x107E)) {
                vec_set_length(&u.s.d0, (u8 *)h->p[0x68 / 4] + 0x290, rand_range(4.0f, 10.0f));
                vec_add_ab(&u.s.b0, &u.s.d0, &u.s.b0);
            }
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            vec_set_length(&u.s.d0, &u.s.d0, 1.60000014f);
            explosion_spawn(&vA0, 0, 0, 0, 0, 5, 0, 0, 2.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            glow_shot_spawn(moby, &vA0, &u.s.d0, 1, 0xC8, 0, 45.0f, 3.0f, 0.0f);
        }
        break;
    case 10:
        if (moby->b[0x60] & 2) {
            final_boss_anim_blend(moby, 9, 0, 4);
            moby_set_state(moby, 0xB, -1);
        }
        if ((frame_counter & 5) == (((s32)moby >> 8) & 5)) {
            Mo *h;
            moby_play_sound(0, 0, moby);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position(pvars->mp[0x2E4 / 4], 0, &vA0);
            vec_scale(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            u.s.c0.q = *(u128_t *)&hero.f[0xD0 / 4];
            h = *(Mo **)&hero.i[0x19E0 / 4];
            if (h == 0) {
                u.s.c0.q = *(u128_t *)((u8 *)moby_array + (pvars->i[0x2DC / 4] << 8) + 0x10);
            }
            u.s.b0 = u.s.c0;
            if ((h != 0) && (h->h[0xAA / 2] == 0x107E)) {
                vec_set_length(&u.s.d0, (u8 *)h->p[0x68 / 4] + 0x290, rand_range(14.0f, 24.0f));
                vec_add_ab(&u.s.b0, &u.s.d0, &u.s.b0);
            }
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            vec_set_length(&u.s.d0, &u.s.d0, 1.60000014f);
            explosion_spawn(&vA0, 0, 0, 0, 0, 5, 0, 0, 2.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            glow_shot_spawn(pvars->mp[0x2E4 / 4], &vA0, &u.s.d0, 1, 0x96, 0, 45.0f, 3.0f, 0.0f);
        }
        break;
    case 9:
        if (moby->b[0x60] & 2) {
            final_boss_anim_blend(moby, 0xA, 0, 7);
            moby_set_state(moby, 0xC, -1);
        }
        if ((anim_frame_reached(moby, 4.0f) != 0) || (anim_frame_reached(moby, 18.0f) != 0)) {
            f32 speed, r;
            moby_play_sound(0, 0, moby);
            vec_random_direction_length(v90.f, 0.0f, 1.0f);
            moby_point_position(pvars->mp[0x2E4 / 4], 1, &vA0);
            u.s.c0.q = *(u128_t *)&hero.f[0xD0 / 4];
            if (hero.i[0x19E0 / 4] == 0) {
                u.s.c0.q = *(u128_t *)((u8 *)moby_array + (pvars->i[0x2DC / 4] << 8) + 0x10);
            }
            vec_scale(&u.s.b0, &v90, 3.0f);
            u.s.b0.f[2] = 0.0f;
            vec_add_ba(&u.s.b0, &u.s.b0, &u.s.c0);
            speed = final_boss_orb_speed * 0.0200000014f;
            r = rand_range(final_boss_orb_gravity_min, final_boss_orb_gravity_max) * 0.000400000019f;
            vec_sub_ab(&u.s.d0, &u.s.b0, &vA0);
            u.s.d0.f[2] = 0.0f;
            vec_set_length(&u.s.d0, &u.s.d0, speed);
            u.s.d0.f[2] = ballistic_launch_vz(vA0.f, u.s.b0.f, 0, final_boss_orb_speed * 0.0200000014f, -r);
            explosion_spawn(&vA0, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            energy_orb_spawn(pvars->mp[0x2E4 / 4], &vA0, &u.s.d0, 0, r, 150.0f);
        }
        break;
    case 12:
        if (moby->b[0x60] & 2) {
            if (moby->b[0x42] == 10) {
                final_boss_anim_blend(moby, 0xB, 0, 7);
            }
            if ((moby->b[0x60] & 2) && (moby->b[0x42] == 11)) {
                final_boss_anim_blend(moby, 8, 0, 0xC);
                moby_set_state(moby, 0xA, -1);
            }
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            pvars->i[0x2F4 / 4] = 0;
            pvars->i[0x2FC / 4] = 0;
            pvars->i[0x2F8 / 4] = 0;
        }
        pvars->f[0x2F4 / 4] += 0.0299999993f;
        if (moby->b[0x60] & 2) {
            final_boss_anim_blend(moby, 0xD, 0, 0x11);
            moby_set_state(moby, 0xE, -1);
            moby_point_position(pvars->mp[0x2E0 / 4], 2, &v90);
            pvars->q[0x310 / 16] = v90.q;
            vA0.q = *(u128_t *)&hero.f[0xD0 / 4];
            if (hero.i[0x19E0 / 4] == 0) {
                vA0.q = *(u128_t *)((u8 *)moby_array + (pvars->i[0x2DC / 4] << 8) + 0x10);
            }
            pvars->q[0x300 / 16] = vA0.q;
        } else {
            f32 particle_scale = pvars->f[0x2F4 / 4] * 262500.0f;
            u8 *particle_ptr;
            s32 i;
            moby_joint_matrix(pvars->mp[0x2E0 / 4], 1, &u.s.b0);
            vec_set_length(&u.s.f0, &u.s.b0, 3.0f);
            vec_add_ab(&v90, &u.s.e0, &u.s.f0);
            if (rand_below(2) != 0) {
            particle_ptr = (u8 *)&v90;
                spin = (s32)rand_range_signed(1.0f, -1.0f);
                particle_ptr = particle_spawn_ember(particle_ptr, particle_scale * 6.0f, final_boss_zero_vector, 0xC, 6, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
                if (particle_ptr != 0) {
                    particle_ptr[2] = final_boss_spark_texture_list[0][1];
                }
            }
            vA0.f[0] = v90.f[0] + rand_range_signed(0.0f, 0.04f);
            vA0.f[1] = v90.f[1] + rand_range_signed(0.0f, 0.04f);
            vA0.f[2] = v90.f[2] + rand_range_signed(0.0f, 0.04f);
            if (rand_below(2) != 0) {
            particle_ptr = (u8 *)&vA0;
                spin = (s32)rand_range_signed(1.0f, -1.0f);
                particle_ptr = particle_spawn_ember(particle_ptr, particle_scale * 2.4f, final_boss_zero_vector, 0xC, 0x7F, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
                if (particle_ptr != 0) {
                    particle_ptr[3] = rand_below(2) ? 0x48 : 0x44;
                    particle_ptr[2] = final_boss_spark_texture_list[0][0];
                }
            }
            for (i = 0; i < 6; i++) {
                rand_direction(&u.s.x100, pvars->f[0x2F4 / 4] * 0.100000009f, pvars->f[0x2F4 / 4] * 0.140000015f);
                particle = particle_spawn_sprite(&v90, &u.s.x100, 0xC, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F,
                                      rand_range(0.8f, 1.25f) * 210000.0f * pvars->f[0x2F4 / 4],
                                      pvars->f[0x2F4 / 4] * 2100.0f, 0.00584f, 6);
                if (particle != 0) {
                    particle[3] = 0x44;
                    particle[2] = final_boss_particle_texture_lists.p[0xD4 / 4][0];
                }
                particle = particle_spawn_sprite(&v90, &u.s.x100, 0xC, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30,
                                      rand_range(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->f[0x2F4 / 4],
                                      pvars->f[0x2F4 / 4] * 4200.0f, 0.00584f, 0);
                if (particle != 0) {
                    particle[3] = 0x44;
                    particle[2] = final_boss_particle_texture_lists.p[0xD4 / 4][0];
                }
            }
        }
        break;
    case 14: {
        u8 *particle_ptr;
        s32 i, h, h2, h3;
        f32 particle_scale;
        draw_callback2_add(final_boss_beam_draw, moby);
        pvars->f[0x2FC / 4] += 0.0600000024f;
        if (2.5f < pvars->f[0x2FC / 4]) {
            pvars->f[0x2FC / 4] = 2.5f;
        }
        pvars->f[0x2F8 / 4] += 0.0200000014f;
        if (2.5f < pvars->f[0x2F8 / 4]) {
            pvars->f[0x2F8 / 4] = 2.5f;
        }
        moby_joint_matrix(pvars->mp[0x2E0 / 4], 1, &vA0);
        vec_set_length(&u.s.e0, &vA0, 3.0f);
        vec_add_ba(&v90, &u.s.d0, &u.s.e0);
        pvars->mp[0x2E4 / 4]->i[0x98 / 4] = 0;
        pvars->mp[0x2E0 / 4]->i[0x98 / 4] = 0;
        update_moby_grids(pvars->mp[0x2E4 / 4], 0x80807F7F);
        update_moby_grids(pvars->mp[0x2E0 / 4], 0x80807F7F);
        coll_line_damage(moby, &v90, pvars->b + 0x310, 1, 0, 1, 0, 45.0f, 1.0f);
        pvars->mp[0x2E4 / 4]->i[0x98 / 4] = pvars->mp[0x2E4 / 4]->mp[0x24 / 4]->i[0x10 / 4];
        pvars->mp[0x2E0 / 4]->i[0x98 / 4] = pvars->mp[0x2E0 / 4]->mp[0x24 / 4]->i[0x10 / 4];
        update_moby_grids(pvars->mp[0x2E4 / 4], 0x80807F7F);
        update_moby_grids(pvars->mp[0x2E0 / 4], 0x80807F7F);
        vec_sub_ba(&u.s.f0, pvars->b + 0x300, &v90);
        vec_set_length(&u.s.f0, &u.s.f0, pvars->f[0x2F8 / 4] * 120.0f);
        vec_add_ab(&u.s.f0, &u.s.f0, &v90);
        if (coll_line(&v90, &u.s.f0, 2, moby, 0) != 0) {
            if (final_boss_coll_hit_moby[0] == 0) {
                h2 = pvars->i[0x2EC / 4];
                if ((h2 == -1) || ((Mo *)SND(h2)->owner != moby) || (SND(h2)->on == 0)) {
                    pvars->i[0x2EC / 4] = moby_play_sound(4, 4, moby);
                }
                moby_1d91_spawn(pvars->b + 0x310, 2.0f, 3.0f);
            }
        } else {
            h = pvars->i[0x2EC / 4];
            if ((h != -1) && ((Mo *)SND(h)->owner == moby) && (SND(h)->on != 0)) {
                sound_stop(h);
            }
            pvars->i[0x2EC / 4] = -1;
        }
        particle_scale = pvars->f[0x2F4 / 4] * 262500.0f;
        if (rand_below(2) != 0) {
            spin = (s32)rand_range_signed(1.0f, -1.0f);
            particle_ptr = particle_spawn_ember(&v90, particle_scale * 6.0f, final_boss_zero_vector, 0xC, 6, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr[2] = final_boss_spark_texture_list[0][1];
            }
        }
        u.s.x100.f[0] = v90.f[0] + rand_range_signed(0.0f, 0.04f);
        u.s.x100.f[1] = v90.f[1] + rand_range_signed(0.0f, 0.04f);
        u.s.x100.f[2] = v90.f[2] + rand_range_signed(0.0f, 0.04f);
        if (rand_below(2) != 0) {
            particle_ptr = (u8 *)&u.s.x100;
            spin = (s32)rand_range_signed(1.0f, -1.0f);
            particle_ptr = particle_spawn_ember(particle_ptr, particle_scale * 2.4f, final_boss_zero_vector, 0xC, 0x7F, 0x7C0030, spin, 500.0f, 1.0f, 0.0f, 0.0f);
            if (particle_ptr != 0) {
                particle_ptr[3] = rand_below(2) ? 0x48 : 0x44;
                particle_ptr[2] = final_boss_spark_texture_list[0][0];
            }
        }
        for (i = 0; i < 6; i++) {
            rand_direction(&v110[0], pvars->f[0x2F4 / 4] * 0.100000009f, pvars->f[0x2F4 / 4] * 0.140000015f);
            particle = particle_spawn_sprite(&v90, &v110[0], 0xC, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F,
                                  rand_range(0.8f, 1.25f) * 210000.0f * pvars->f[0x2F4 / 4],
                                  pvars->f[0x2F4 / 4] * 2100.0f, 0.00584f, 6);
            if (particle != 0) {
                particle[3] = 0x44;
                particle[2] = final_boss_particle_texture_lists.p[0xD4 / 4][0];
            }
            particle = particle_spawn_sprite(&v90, &v110[0], 0xC, 0, (s32)rand_range_signed(2.0f, 5.0f), 0x30, 0x30,
                                  rand_range(0.8f, 1.25f) * 210000.0f * 3.0f * pvars->f[0x2F4 / 4],
                                  pvars->f[0x2F4 / 4] * 4200.0f, 0.00584f, 0);
            if (particle != 0) {
                particle[3] = 0x44;
                particle[2] = final_boss_particle_texture_lists.p[0xD4 / 4][0];
            }
        }
        h3 = pvars->i[0x2E8 / 4];
        if ((h3 == -1) || ((Mo *)SND(h3)->owner != moby) || (SND(h3)->on == 0)) {
            pvars->i[0x2E8 / 4] = moby_play_sound(1, 4, moby);
        }
        if (moby->uh[0x96 / 2] > 0x96) {
            h = pvars->i[0x2EC / 4];
            if ((h != -1) && ((Mo *)SND(h)->owner == moby) && (SND(h)->on != 0)) {
                sound_stop(h);
            }
            pvars->i[0x2EC / 4] = -1;
            h = pvars->i[0x2E8 / 4];
            if ((h != -1) && ((Mo *)SND(h)->owner == moby) && (SND(h)->on != 0)) {
                sound_stop(h);
            }
            pvars->i[0x2F8 / 4] = 0;
            pvars->i[0x2F4 / 4] = 0;
            pvars->i[0x2FC / 4] = 0;
            pvars->i[0x2E8 / 4] = -1;
            final_boss_anim_blend(moby, 0xC, 0, 8);
            moby_set_state(moby, 6, -1);
        }
        break;
    }
    }
    final_boss_tick((u8 *)moby);
    if ((u8)(moby->b[0x95] - 4) >= 2) {
        draw_callback2_add(final_boss_glow_draw, moby);
    }
}
/* localdecomp:end func_L20_003AF880 */

/* localdecomp:start func_L20_003B1E58 */
#include "vu0.h"

extern s32 final_l20_boss_init(u8 *);
extern void final_boss_killed(s32);
extern s32 damage_queue_get(void *, s32, s32);
extern void damage_queue_add(void *, s32, s32, f32, void *, void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 rand_below(s32);
extern void func_L01_003500C0(void *);
extern void moby_group_flag_pvar_2d8(void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_update_bounds(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);

/* The boss's shared upkeep each frame: initializes it, passes hits on its part mobys on to the
   body, handles damage, keeps the parts attached and reports targeting and the health gauge.
   Returns 1 when the rest of the update must be skipped. */
s32 final_boss_upkeep(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 body_hit;
    u8 *part2_hit;
    u8 *part1_hit;
    u8 *part;

    if (moby[0x20] == 0 && final_l20_boss_init(moby) != 0) return 1;
    if (pvars[0x3E] == 2) {
        final_boss_killed((s32)moby);
        return 1;
    }
    body_hit = damage_queue_get(moby, 0x10000, 1);
    part2_hit = (u8 *)damage_queue_get(*(u8 **)(pvars + 0x2E4), 0x10000, 0);
    part1_hit = (u8 *)damage_queue_get(*(u8 **)(pvars + 0x2E0), 0x10000, 0);
    if (body_hit == 0) {
        if (part2_hit != 0) {
            damage_queue_add(moby, *(s32 *)(part2_hit + 0x20), 0x10000, *(f32 *)(part2_hit + 0x2C), part2_hit, part2_hit + 0x10);
        } else if (part1_hit != 0) {
            damage_queue_add(moby, *(s32 *)(part1_hit + 0x20), 0x10000, *(f32 *)(part1_hit + 0x2C), part1_hit, part1_hit + 0x10);
        }
        (*(u8 **)(pvars + 0x2E4))[0xA8] = 0xFF;
        (*(u8 **)(pvars + 0x2E0))[0xA8] = 0xFF;
    }
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
        if (sound_stream_state.i[0x6C / 4] == 0 && sound_stream_state.i[0x24 / 4] == -1
            && sound_stream_state.i[0x94 / 4] == 0 && *(s32 *)(pvars + 0x390) == 0
            && rand_below(10) == 0) {
            func_L01_003500C0(moby);
        }
        moby_group_flag_pvar_2d8(moby);
    }
    if (*(u8 **)(pvars + 0x2E0) != 0) moby_attach_to_joint(moby, *(u8 **)(pvars + 0x2E0), 0, 0);
    if (*(u8 **)(pvars + 0x2E4) != 0 && *(u8 **)(pvars + 0x2E0) != 0) {
        if (moby[0x42] != 1 && moby[0x43] != 1) {
            moby_attach_to_joint(*(u8 **)(pvars + 0x2E0), *(u8 **)(pvars + 0x2E4), 0, 0);
            *(unsigned long *)(*(u8 **)(pvars + 0x2E4) + 0x38) = *(unsigned long *)(moby + 0x38);
            *(unsigned long *)(*(u8 **)(pvars + 0x2E0) + 0x38) = *(unsigned long *)(moby + 0x38);
        } else {
            *(vu0_q *)(*(u8 **)(pvars + 0x2E4) + 0x10) = *(vu0_q *)(moby + 0x10);
            *(f32 *)(*(u8 **)(pvars + 0x2E4) + 0x18) += 40.0f;
            *(vu0_q *)(*(u8 **)(pvars + 0x2E4) + 0xF0) = *(vu0_q *)(moby + 0xF0);
            part = *(u8 **)(pvars + 0x2E4);
            mat3_from_euler_vu0(part + 0xC0, part + 0xF0);
            moby_update_bounds(*(u8 **)(pvars + 0x2E4));
        }
    }
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        final_boss_killed((s32)moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        if (moby[0x95] == 0) enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        else enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
    } else {
        enemy_roster_add(moby, 3);
        if (moby[0x95] == 0) enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        else enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
    }
    if ((u8)(moby[0x95] - 2) < 2) {
        hud_l01_health_gauge_show(0, 0, *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34));
    }
    return 0;
}
/* localdecomp:end func_L20_003B1E58 */

/* localdecomp:start func_L20_003B2200 */
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void walker_set_params(u8 *, f32, f32, f32, f32);
extern s32 challenge_mode_active(void);
extern void moby_set_state(void *, s32, s32);

/* Sets up the boss: spawns its two part mobys (classes 0x199B and 0x199C), fills in health
   (32000), movement and reaction settings, hides all three and puts the boss in its waiting
   state. Returns 0. */
s32 final_l20_boss_init(u8 *moby) {
    u8 *pvars;
    u8 *part;

    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0xFF;
    pvars = *(u8 **)(moby + 0x68);
    part = moby_spawn(0x199B, 0x80);
    *(u8 **)(pvars + 0x2E0) = part;
    if (part != 0) moby_follow_parent(part, moby);
    part = moby_spawn(0x199C, 0x80);
    *(u8 **)(pvars + 0x2E4) = part;
    if (part != 0) moby_follow_parent(part, moby);
    *(s16 *)(moby + 0x32) = 500;
    *(s16 *)(*(u8 **)(pvars + 0x2E4) + 0x32) = 500;
    *(s16 *)(*(u8 **)(pvars + 0x2E0) + 0x32) = 500;
    pvars[0x1DB] = 0xFF;
    pvars[0x1D7] = 1;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    pvars[0x170] = 0x10;
    pvars[0x1A8] = 3;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    *(f32 *)(pvars + 0x70) = 0.7f;
    *(f32 *)(pvars + 0x78) = *(f32 *)(pvars + 0x74) = *(f32 *)(pvars + 0x194) = *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 0.7853982f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 32000;
        *(f32 *)(pvars + 0x30) = 32000.0f;
    }
    if (challenge_mode_active() != 0) {
        *(s16 *)(pvars + 0x34) = 32000;
        *(f32 *)(pvars + 0x30) = 32000.0f;
    }
    if (pvars[0x44] == 0) {
        pvars[0x44] = 0x2D;
        pvars[0x45] = 0x2D;
        pvars[0x46] = 0x2D;
    }
    pvars[0x39] = 1;
    *(f32 *)(pvars + 0x40) = 2.0f;
    pvars[0x3E] = 1;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
    moby_sounds_stop(moby, 1);
    *(u16 *)(*(u8 **)(pvars + 0x2E4) + 0x34) |= 0x41;
    *(u16 *)(*(u8 **)(pvars + 0x2E4) + 0x34) &= ~0x1000;
    *(s32 *)(*(u8 **)(pvars + 0x2E4) + 0x98) = 0;
    moby_sounds_stop(*(u8 **)(pvars + 0x2E4), 1);
    *(u16 *)(*(u8 **)(pvars + 0x2E0) + 0x34) |= 0x41;
    *(u16 *)(*(u8 **)(pvars + 0x2E0) + 0x34) &= ~0x1000;
    *(s32 *)(*(u8 **)(pvars + 0x2E0) + 0x98) = 0;
    moby_sounds_stop(*(u8 **)(pvars + 0x2E0), 1);
    moby_set_state(moby, 1, 0);
    final_boss_anim_blend(moby, 1, 0, 0);
    moby_set_state(moby, 0x11, 4);
    return 0;
}
/* localdecomp:end func_L20_003B2200 */
