#include "common.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L20_003CEE88 */
/* `final_boss_update_us`: the final boss's per-frame update on level 20 (Dr. Nefarious' arena; the moby
   with pvars at m+0x68): a switch on its mode (m+0x95) then one on its state (m+0x20: 2-34), then
   the 0x618/0x67C child updates. States 16, 23 and 29 are three copies of one charge/burst routine
   (light, 20-particle ring, sparks, 300-particle blast) with their own bones and constants. */
typedef union Mo_ { long d[0x20]; u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; union Pv_ *pv[0x40]; union Mo_ *mp[0x40]; u128_t q[0x10]; } Mo;
typedef struct { f32 bounds[6]; } CameraVolume;
typedef union Pv_ { u8 b[0x800]; s8 c[0x800]; s16 h[0x400]; u16 uh[0x400]; s32 i[0x200]; u32 u[0x200]; f32 f[0x200]; void *p[0x200]; Mo *mp[0x200]; f32 *fp[0x200]; u128_t q[0x80]; } Pv;
typedef union { u8 b[0x2900]; s32 i[0xA40]; f32 f[0xA40]; u128_t q[0x290]; } Hero;
typedef struct { u8 x0[0x30]; u128_t pos; u8 x40[0x30]; u128_t x70; } Spot;

typedef struct { f32 r, g, b; s32 on; union { u128_t pos; struct { f32 x, y, z, w; } v; } u; } Light;
typedef struct { u8 x0[0x20]; f32 x20; u8 x24[4]; s32 x28; s32 x2C; u8 x30[0x10]; f32 x40; u8 x44[4]; s32 x48; u8 x4C[0xF8]; Mo *x144; s32 x148; } Boss;

extern s32 final_l20_boss_upkeep(Mo *);
extern s32 final_boss_first_arm_shot_frame(Mo *);
extern s32 final_boss_second_arm_shot_frame(Mo *);
extern void final_boss_finish(Mo *);
extern void final_boss_tick_common_us(Mo *);
extern u8 *boss_beam_spawn(Mo *, f32 *, f32 *, u8, s32);
extern Mo *shockwave_ring_spawn_us(Mo *, f32 *, void *);
extern u8 *energy_ball_spawn(Mo *, u128_t *, u128_t *, f32);
extern void final_boss_draw_charge_flare(Mo *);
extern void final_boss_draw_shield(Mo *);
extern void final_boss_draw_orbit_trails(Mo *);
extern void final_boss_draw_rings(Mo *);
extern CameraVolume *camera_volume_add_us(s32, s32);
extern void draw_callback2_add(void (*)(Mo *), Mo *);
extern void draw_callback_add(void (*)(Mo *), Mo *);
extern s32 func_00388398(s32 *);
extern s32 func_003883C8(s16 *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_003887A0(u128_t *);
extern f32 func_00388800(void *, void *);
extern void func_00388830(u128_t *, void *, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern void func_00389118(void *, void *, void *);
extern void func_00389158(void *, void *, void *, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00389468(f32, f32);
extern s32 func_0038E2E8(u8 *, s32);
extern s32 func_0038E440(u8 *);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void light_remove(u32);
extern Mo *func_003BCFB0(s32, s32);
extern void func_003BD360(Mo *);
extern f32 moby_anim_frame_number(Mo *);
extern void func_003BD9A0(Mo *, s32, void *);
extern void func_003BDA38(Mo *, s32, u128_t *);
extern void func_003C26C8(Mo *);
extern s32 func_0037E0F0(void *, s32, void *);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E2A8(void);
extern void func_0037E2F0(void *, f32, f32);
extern void func_003BE418(Mo *, s32, s32);
extern void func_003BE4F0(Mo *, s32, s32, s32);
extern void moby_set_state(Mo *, s32, s32);
extern f32 func_003BE7F0(u8 *, s32, s32, f32);
extern s32 ball_damage_pushed_at_joint(Mo *, s32, f32, s32, f32, f32, s32, s32, s32);
extern f32 ballistic_launch_vz(void *, void *, void *, f32, f32);
extern f32 func_003BEC60(f32 *, void *, f32, f32, f32, f32);
extern void func_003BF2F8(void *, void *, f32);
extern s32 anim_frame_reached_us(Mo *, f32);
extern s32 enemy_knockback_update(Mo *, u8 *);
extern void moby_follow_parent(Mo *, Mo *);
extern s32 moby_state_entered(Mo *);
extern s32 moby_substate_entered(Mo *);
extern void moby_set_triggered(Mo *, s32);
extern s32 walker_step_facing_point(Mo *, void *);
extern s32 walker_step_with_params(Mo *, void *, s32, f32, f32, f32, f32);
extern s32 walker_move_by(Mo *, u128_t *);
extern s32 walker_turn_towards(Mo *, f32);
extern void walker_set_params(Mo *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(Mo *, s32);
/* PAL caller order, with the same inputs in each argument register bank. */
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void moby_sounds_stop(Mo *, s32);
extern void func_0039FB08(u32);
extern s32 func_0039FE80(s32, s32, Mo *);
extern s32 class_sound_play(s32, s32, Mo *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);

extern f32 final_boss_zero_vector[4] __attribute__((section(".sdata")));
__asm__(".extern D_L20_001D66B0, 16");
extern s32 game_mode_current_final_boss;
extern s32 final_boss_hero_death_count_us;
extern s32 D_L20_001D67A8_003CEE88;
extern s32 final_boss_phase_two_started_us;
extern s32 final_boss_defeated_us;
extern s32 final_boss_emitters_stopped_us;
extern f32 D_L20_001DEBFC_003CEE88;
extern f32 D_L20_001DEC00_003CEE88;
extern f32 D_L20_001DEC04_003CEE88;
extern f32 D_L20_001DEC08_003CEE88;
extern f32 D_L20_001DEC0C_003CEE88;
extern f32 D_L20_001DEC10_003CEE88;
extern f32 D_L20_001DEC14_003CEE88;
extern f32 D_L20_001DEC18_003CEE88;
extern f32 D_L20_001DEC1C_003CEE88;
extern f32 D_L20_001DEC20_003CEE88;
extern f32 D_L20_001DEC24_003CEE88;
extern f32 D_L20_001DEC28_003CEE88;
extern s32 frame_counter_final_boss_us;
extern s32 D_L20_001DFD40_003CEE88;
extern Mo *D_L20_001E029C_003CEE88;
extern Spot *cuboid_table_final_boss;
extern Spot *D_L20_001E0380_003CEE88;
extern s32 final_boss_death_count_snapshot_us;
extern s32 D_L20_001E2698_003CEE88;
extern Boss D_L20_001E2E80;
extern u8 D_L20_001E9980[];
extern Light final_boss_point_lights_us[];
extern void *map_path_table_final_boss[];
extern u8 *final_boss_particle_texture_lists_us[];
extern u8 sound_slots_base_us[];
extern char hero_us[];
extern s32 D_00142C58[];


__asm__(".extern D_L20_001D6694, 4");
__asm__(".extern D_L20_001D67A8, 4");
__asm__(".extern D_L20_001DEC2C, 4");
__asm__(".extern D_L20_001DEC30, 4");
__asm__(".extern D_L20_001DEC34, 4");
__asm__(".extern D_L20_001DEBFC_003CEE88, 4");
__asm__(".extern D_L20_001DEC00_003CEE88, 4");
__asm__(".extern D_L20_001DEC04_003CEE88, 4");
__asm__(".extern D_L20_001DEC08_003CEE88, 4");
__asm__(".extern D_L20_001DEC0C_003CEE88, 4");
__asm__(".extern D_L20_001DEC10_003CEE88, 4");
__asm__(".extern D_L20_001DEC14_003CEE88, 4");
__asm__(".extern D_L20_001DEC18_003CEE88, 4");
__asm__(".extern D_L20_001DEC1C_003CEE88, 4");
__asm__(".extern D_L20_001DEC20_003CEE88, 4");
__asm__(".extern D_L20_001DEC24_003CEE88, 4");
__asm__(".extern D_L20_001DEC28_003CEE88, 4");
__asm__(".extern D_L20_001E2698, 4");
__asm__(".extern D_L20_001DFD40, 4");
__asm__(".extern D_L20_001E0380, 4");

void final_boss_update_us(Mo *m) {
    Pv *pv;
    f32 joint[4][4] __attribute__((aligned(16)));
    f32 sp40[4] __attribute__((aligned(16)));
    f32 sp50[4] __attribute__((aligned(16)));
    f32 sp60[4] __attribute__((aligned(16)));
    f32 sp70[4] __attribute__((aligned(16)));
    f32 sp80[4] __attribute__((aligned(16)));
    f32 sp90[4] __attribute__((aligned(16)));
    f32 spA0[4] __attribute__((aligned(16)));

    pv = m->pv[0x68/4];
    if ((pv->mp[0x618/4] != 0) && (m->b[0x20] != 0x1B)) {
        pv->mp[0x618/4]->i[0x98/4] = pv->mp[0x618/4]->mp[0x24/4]->i[0x10/4];
        func_003C26C8(pv->mp[0x618/4]);
    }
    if ((pv->mp[0x67C/4] != 0) && (m->b[0x20] != 0x1B)) {
        pv->mp[0x67C/4]->i[0x98/4] = pv->mp[0x67C/4]->mp[0x24/4]->i[0x10/4];
        func_003C26C8(pv->mp[0x67C/4]);
    }
    if (final_l20_boss_upkeep(m) != 0) {
        func_003BD360(m);
        return;
    }
    if (game_mode_current_final_boss == 2) {
        m->i[0x98/4] = 0;
        m->uh[0x34/2] = (m->uh[0x34/2] | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        if (pv->mp[0x2F8/4] != 0) {
            pv->mp[0x2F8/4]->uh[0x34/2] |= 0x41;
            pv->mp[0x2F8/4]->uh[0x34/2] &= 0xEFFF;
            pv->mp[0x2F8/4]->i[0x98/4] = 0;
            moby_sounds_stop(pv->mp[0x2F8/4], 1);
        }
        if (pv->mp[0x2FC/4] != 0) {
            pv->mp[0x2FC/4]->uh[0x34/2] |= 0x41;
            pv->mp[0x2FC/4]->uh[0x34/2] &= 0xEFFF;
            pv->mp[0x2FC/4]->i[0x98/4] = 0;
            moby_sounds_stop(pv->mp[0x2FC/4], 1);
        }
    } else {
        Mo *c = m->mp[0x24/4];
        m->uh[0x34/2] &= 0xFFBE;
        m->uh[0x34/2] |= c->uh[0x44/2] & 0x1000;
        m->i[0x98/4] = c->i[0x10/4];
    }
    switch (m->b[0x95]) {
    case 5:
        if (game_mode_in_cutscene() == 0) {
            f32 *v = (f32 *)&joint[0];
            v[2] = 203.97f;
            v[1] = 152.22f;
            v[0] = 267.92f;
            hero_teleport(&joint[0], hero_us + 0x90, 0, 1);
            {
            Mo *c = m->mp[0x24/4];
            m->uh[0x34/2] &= 0xFFBE;
            m->uh[0x34/2] |= c->uh[0x44/2] & 0x1000;
            m->i[0x98/4] = c->i[0x10/4];
            }
            if (m->b[0x43] != 9) {
                func_003BE4F0(m, 9, 0, 10);
            }
            moby_set_state(m, 7, 2);
        }
        break;
    case 7:
        if ((pv->i[0x638/4] != 0) && (game_mode_in_cutscene() == 0)) {
            Spot *s;
            void **t;
            {
            Mo *c = m->mp[0x24/4];
            m->uh[0x34/2] &= 0xFFBE;
            m->uh[0x34/2] |= c->uh[0x44/2] & 0x1000;
            m->i[0x98/4] = c->i[0x10/4];
            }
            s = &D_L20_001E0380_003CEE88[pv->i[0x65C/4]];
            hero_teleport(&s->pos, &s->x70, 0, 1);
            final_boss_emitters_stopped_us = 1;
            moby_set_state(m, 0x1B, 2);
            if (m->b[0x43] != 0xB) {
                func_003BE4F0(m, 0xB, 0, 2);
            }
            t = &map_path_table_final_boss[pv->i[0x63C/4]];
            m->q[0x10/16] = ((Mo *)*t)->q[0x10/16];
            func_003BE418(m, 0xB, 0);
        }
        break;
    case 6:
        if (game_mode_in_cutscene() == 0) {
            final_boss_finish(m);
            func_003BD360(m);
            return;
        }
        break;
    case 0:
        if (moby_substate_entered(m) != 0) {
            pv->h[0x2D6/2] = 0;
        }
        if ((pv->h[0x234/2] == 1) && (func_003883C8(&pv->h[0x2D6/2]) != 0)) {
            if (D_L20_001E2E80.x144 == 0) {
                D_L20_001E2E80.x144 = m;
                D_L20_001E2E80.x148 = 0;
            }
            moby_set_state(m, 7, 2);
            if (m->b[0x43] != 9) {
                func_003BE4F0(m, 9, 0, 10);
            }
            if (!(D_00142C58[0] & 0x2000000)) {
                moby_set_state(m, 4, 2);
                if (m->b[0x43] != 8) {
                    func_003BE4F0(m, 8, 0, 10);
                }
            }
        }
        if (func_0037E0F0(hero_us + 0x80, pv->i[0x654/4], 0) != 0) {
            final_boss_phase_two_started_us = 1;
            final_boss_defeated_us = 1;
            final_boss_emitters_stopped_us = 1;
            final_boss_finish(m);
            func_003BD360(m);
            return;
        }
        break;
    case 1:
        if (pv->h[0x234/2] == 1) {
            moby_set_state(m, 7, 2);
        } else if (pv->i[0x2D0/4] == 0) {
            moby_set_state(m, 2, 0);
        }
        break;
    case 2:
        {
        s32 n;
        if (moby_substate_entered(m) != 0) {
            D_L20_001E2698_003CEE88 = final_boss_hero_death_count_us;
        }
        n = final_boss_death_count_snapshot_us;
        if (pv->i[0x648/4] == 0) {
            f32 *p = camera_volume_add_us(0, 5)->bounds;
            pv->fp[0x644/4] = p;
            pv->i[0x648/4] = 1;
            p[0] = 7.0f;
            pv->fp[0x644/4][1] = 3.0f;
            n = D_L20_001E2698_003CEE88;
        }
        if ((n == D_L20_001D67A8_003CEE88) && (((Hero *)hero_us)->i[0x2850/4] <= 0)) {
            D_L20_001D67A8_003CEE88 = n + 1;
        }
        if ((pv->h[0x234/2] != 1) && (moby_substate_entered(m) == 0)) {
            pv->i[0x2D0/4] = func_0037E208(0x244, 0x258);
        }
        }
        break;
    case 3:
        {
        s32 r = enemy_knockback_update(m, pv->b + 0x160);
        if (r & 1) {
            if (D_L20_001E2E80.x144 == m) {
                D_L20_001E2E80.x144 = 0;
            }
            m->i[0x98/4] = 0;
            m->uh[0x34/2] = (m->uh[0x34/2] | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            moby_set_state(m, 2, 6);
            if (func_0038E2E8(D_L20_001E9980, 0xBB) != 0) {
                m->i[0x98/4] = 0;
                m->uh[0x34/2] = (m->uh[0x34/2] | 0x41) & 0xEFFF;
                moby_sounds_stop(m, 1);
                moby_set_state(m, 2, 6);
                func_0038E440(D_L20_001E9980);
            }
            return;
        }
        if (r & 2) {
            if (pv->h[0x234/2] == 1) {
                if (m->b[0x43] != 9) {
                    func_003BE4F0(m, 9, 0, 10);
                }
                moby_set_state(m, 7, 2);
                if (func_00388800(m->b + 0x10, hero_us + 0x80) <= 18.0f) {
                    if (m->b[0x43] != 0xE) {
                        func_003BE4F0(m, 0xE, 0, 6);
                    }
                    moby_set_state(m, 8, -1);
                }
            } else {
                moby_set_state(m, 3, 1);
                pv->i[0x2D0/4] = func_0037E208(0x244, 0x258);
            }
        }
        }
        break;
    case 4:
        break;
    }
    switch (m->b[0x20]) {
    case 2:
    case 3:
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, D_L20_001DEC08_003CEE88 * 0.0002777777845f, D_L20_001DEC04_003CEE88 * 0.01666666754f, 0.00698131742f, 0.209439531f);
        }
        walker_step_facing_point(m, hero_us + 0x80);
        if ((m->uh[0x96/2] >= 31) && (func_0038E2E8(D_L20_001E9980, 0xB9) != 0)) {
            moby_set_state(m, 2, 5);
            func_0038E440(D_L20_001E9980);
        }
        break;
    case 5:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
        if (moby_state_entered(m) != 0) {
            pv->q[0x5D0/16] = m->q[0x10/16];
        }
        if (m->b[0x42] != 5) {
            break;
        }
        if (pv->i[0x5C8/4] != 0) {
            if (final_boss_first_arm_shot_frame(m) != 0) {
                func_003BDA38(pv->mp[0x2F8/4], 0, joint[0]);
                vec_sub_ba(joint[1], hero_us + 0xD0, joint[0]);
                boss_beam_spawn(m, joint[0], joint[1], pv->b[0x45], 1);
            }
            if (final_boss_second_arm_shot_frame(m) != 0) {
                func_003BDA38(pv->mp[0x2FC/4], 0, joint[0]);
                vec_sub_ab(joint[1], hero_us + 0xD0, joint[0]);
                boss_beam_spawn(m, joint[0], joint[1], pv->b[0x45], 1);
            }
        }
        f = moby_anim_frame_number(m);
        *(u128_t *)joint[0] = m->q[0x10/16];
        if ((f > 115.0f) && (f < 124.0f)) {
            func_003BEC60(joint[0] + 2, pv->b + 0x5C0, pv->f[0x5D8/4] + 10.0f, 0.02222222276f, 0.02500000037f, 0.1666666716f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = func_003BE7F0(m->b + 0x10, 0, 0, 0.5f);
            func_003BEC60(joint[0] + 2, pv->b + 0x5C0, t5, 0.04166666791f, 0.04166666791f, 0.3333333433f);
        } else {
            pv->i[0x5C0/4] = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            func_00388830(joint[1], m->b + 0xD0, -(3.5f / den));
            vec_add_ba(joint[0], joint[0], joint[1]);
            vec_sub_ba(joint[1], joint[0], m->b + 0x10);
            walker_move_by(m, joint[1]);
        } else {
            f32 g = func_003BE7F0(m->b + 0x10, 0, 0, 0.5f);
            if (g < m->f[0x18/4]) {
                m->f[0x18/4] = m->f[0x18/4] - 0.06666667014f;
                if (m->f[0x18/4] < g) {
                    m->f[0x18/4] = g;
                }
            }
        }
        if (m->b[0x60] & 2) {
            moby_set_state(m, 0x15, -1);
            if (m->b[0x43] != 0x23) {
                func_003BE4F0(m, 0x23, 0, 15);
            }
        }
        }
        break;
    case 32:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
        if (moby_state_entered(m) != 0) {
            pv->q[0x5D0/16] = m->q[0x10/16];
        }
        if (m->b[0x42] != 5) {
            break;
        }
        if (pv->i[0x5C8/4] != 0) {
            if (final_boss_first_arm_shot_frame(m) != 0) {
                func_003BDA38(pv->mp[0x2F8/4], 0, joint[0]);
                vec_sub_ba(joint[1], hero_us + 0xD0, joint[0]);
                boss_beam_spawn(m, joint[0], joint[1], pv->b[0x45], 1);
            }
            if (final_boss_second_arm_shot_frame(m) != 0) {
                func_003BDA38(pv->mp[0x2FC/4], 0, joint[0]);
                vec_sub_ab(joint[1], hero_us + 0xD0, joint[0]);
                boss_beam_spawn(m, joint[0], joint[1], pv->b[0x45], 1);
            }
        }
        f = moby_anim_frame_number(m);
        *(u128_t *)joint[0] = m->q[0x10/16];
        if ((f > 115.0f) && (f < 124.0f)) {
            func_003BEC60(joint[0] + 2, pv->b + 0x5C0, pv->f[0x5D8/4] + 10.0f, 0.02222222276f, 0.02500000037f, 0.1666666716f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = func_003BE7F0(m->b + 0x10, 0, 0, 0.5f);
            func_003BEC60(joint[0] + 2, pv->b + 0x5C0, t5, 0.02777777798f, 0.04166666791f, 0.25f);
        } else {
            pv->i[0x5C0/4] = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            func_00388830(joint[1], m->b + 0xD0, -(7.0f / den));
            vec_add_ba(joint[0], joint[0], joint[1]);
            vec_sub_ba(joint[1], joint[0], m->b + 0x10);
            walker_move_by(m, joint[1]);
        } else {
            f32 g = func_003BE7F0(m->b + 0x10, 0, 0, 0.5f);
            if (g < m->f[0x18/4]) {
                m->f[0x18/4] = m->f[0x18/4] - 0.06666667014f;
                if (m->f[0x18/4] < g) {
                    m->f[0x18/4] = g;
                }
            }
        }
        if (m->b[0x60] & 2) {
            if (pv->i[0x670/4] == 0xA) {
                if (m->b[0x43] != 0xE) {
                    func_003BE4F0(m, 0xE, 0, 8);
                }
                moby_set_state(m, 8, -1);
            } else {
                moby_set_state(m, 0x15, -1);
                if (m->b[0x43] != 0x23) {
                    func_003BE4F0(m, 0x23, 0, 18);
                }
            }
        }
        }
        break;
    case 6:
        {
        f32 f;
        f32 t5; f32 den = 20.0f;
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
        if (moby_state_entered(m) != 0) {
            pv->q[0x5D0/16] = m->q[0x10/16];
        }
        if (m->b[0x42] != 7) {
            break;
        }
        if (pv->i[0x5C8/4] != 0) {
            if (final_boss_first_arm_shot_frame(m) != 0) {
                func_003BDA38(pv->mp[0x2F8/4], 0, joint[0]);
                vec_sub_ba(joint[1], hero_us + 0xD0, joint[0]);
                boss_beam_spawn(m, joint[0], joint[1], pv->b[0x45], 1);
            }
            if (final_boss_second_arm_shot_frame(m) != 0) {
                func_003BDA38(pv->mp[0x2FC/4], 0, joint[0]);
                vec_sub_ab(joint[1], hero_us + 0xD0, joint[0]);
                boss_beam_spawn(m, joint[0], joint[1], pv->b[0x45], 1);
            }
        }
        f = moby_anim_frame_number(m);
        *(u128_t *)joint[0] = m->q[0x10/16];
        if ((f > 115.0f) && (f < 124.0f)) {
            func_003BEC60(joint[0] + 2, pv->b + 0x5C0, pv->f[0x5D8/4] + 10.0f, 0.02222222276f, 0.02500000037f, 0.1666666716f);
        } else if ((f > 124.0f) && (f < 135.0f)) {
            t5 = func_003BE7F0(m->b + 0x10, 0, 0, 0.5f);
            func_003BEC60(joint[0] + 2, pv->b + 0x5C0, t5, 0.02777777798f, 0.04166666791f, 0.25f);
        } else {
            pv->i[0x5C0/4] = 0;
        }
        if ((f > 115.0f) && (f < 135.0f)) {
            func_00388830(joint[1], m->b + 0xD0, 3.5f / den);
            vec_add_ba(joint[0], joint[0], joint[1]);
            vec_sub_ba(joint[1], joint[0], m->b + 0x10);
            walker_move_by(m, joint[1]);
        } else {
            f32 g = func_003BE7F0(m->b + 0x10, 0, 0, 0.5f);
            if (g < m->f[0x18/4]) {
                m->f[0x18/4] = m->f[0x18/4] - 0.06666667014f;
                if (m->f[0x18/4] < g) {
                    m->f[0x18/4] = g;
                }
            }
        }
        if (m->b[0x60] & 2) {
            moby_set_state(m, 0x15, -1);
            if (m->b[0x43] != 0x23) {
                func_003BE4F0(m, 0x23, 0, 15);
            }
        }
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, D_L20_001DEC00_003CEE88 * 0.0002777777845f, D_L20_001DEBFC_003CEE88 * 0.01666666754f, 0.00698131742f, 0.209439531f);
        }
        walker_step_facing_point(m, hero_us + 0x80);
        if (func_00388800(m->b + 0x10, hero_us + 0x80) <= 16.0f) {
            if (func_00389468(m->f[0xF8/4], func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4])) < 0.2617994f) {
                if (m->b[0x43] != 0xE) {
                    func_003BE4F0(m, 0xE, 0, 10);
                }
                moby_set_state(m, 8, -1);
            }
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            pv->p[0x300/4] = 0;
            pv->p[0x304/4] = 0;
            pv->p[0x308/4] = 0;
        }
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 0xF) {
                func_003BE4F0(m, 0xF, 0, 1);
            }
            moby_set_state(m, 9, -1);
        }
        if ((anim_frame_reached_us(m, 120.0f) != 0) && (m->b[0x42] == 0xE) && (pv->i[0x5CC/4] >= 2)) {
            func_0039FE80(0xE, 0, m);
            func_00388830(joint[0], m->b + 0xD0, 2.0f);
            vec_add_ab(joint[0], joint[0], m->b + 0x10);
            pv->mp[0x300/4] = func_003BCFB0(0x1CAF, 0x130);
            moby_follow_parent(pv->mp[0x300/4], m);
            pv->mp[0x300/4]->q[0x10/16] = *(u128_t *)joint[0];
            func_003BE418(pv->mp[0x300/4], 0, m->b[0x40]);
        }
        if ((anim_frame_reached_us(m, 125.0f) != 0) && (m->b[0x42] == 0xE) && (pv->i[0x5CC/4] >= 2)) {
            func_0039FE80(0xE, 0, m);
            func_00388830(joint[0], m->b + 0xD0, -2.0f);
            vec_add_ab(joint[0], joint[0], m->b + 0x10);
            pv->mp[0x304/4] = func_003BCFB0(0x1CAF, 0x130);
            moby_follow_parent(pv->mp[0x304/4], m);
            pv->mp[0x304/4]->q[0x10/16] = *(u128_t *)joint[0];
            func_003BE418(pv->mp[0x304/4], 0, m->b[0x40]);
        }
        if ((anim_frame_reached_us(m, 115.0f) != 0) && (m->b[0x42] == 0xE) && (pv->i[0x5CC/4] != 2)) {
            func_0039FE80(0xE, 0, m);
            func_00388830(joint[0], m->b + 0xC0, 2.0f);
            vec_add_ab(joint[0], joint[0], m->b + 0x10);
            pv->mp[0x308/4] = func_003BCFB0(0x1CAF, 0x130);
            moby_follow_parent(pv->mp[0x308/4], m);
            pv->mp[0x308/4]->q[0x10/16] = *(u128_t *)joint[0];
            func_003BE418(pv->mp[0x308/4], 0, m->b[0x40]);
        }
        break;
    case 9:
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
        if (m->uh[0x96/2] >= 6) {
            if (pv->mp[0x300/4] != 0) {
                pv->mp[0x300/4]->b[0xBC] = 1;
            }
            if (pv->mp[0x304/4] != 0) {
                pv->mp[0x304/4]->b[0xBC] = 1;
            }
            if (pv->mp[0x308/4] != 0) {
                pv->mp[0x308/4]->b[0xBC] = 1;
            }
            if ((pv->i[0x61C/4] == 1) || (pv->i[0x61C/4] == 3)) {
                if (m->b[0x43] != 0x11) {
                    func_003BE4F0(m, 0x11, 1, 5);
                }
            } else {
                if (m->b[0x43] != 0x10) {
                    func_003BE4F0(m, 0x10, 1, 5);
                }
            }
            moby_set_state(m, 0xA, -1);
        }
        break;
    case 10:
        {
        f32 f;
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.25f, 1.666666746f, 0.00698131742f, 0.209439531f);
        }
        if ((anim_frame_reached_us(m, 127.0f) != 0) && ((u32)(m->b[0x42] - 0x10) < 2)) {
            if (pv->i[0x5CC/4] == 1) {
                pv->i[0x61C/4]++;
                if (pv->i[0x61C/4] >= 4) {
                    pv->i[0x61C/4] = 0;
                    if (m->b[0x43] != 0x1C) {
                        func_003BE4F0(m, 0x1C, 2, 15);
                    }
                    moby_set_state(m, 0xB, -1);
                } else {
                    if (m->b[0x43] != 0xE) {
                        func_003BE4F0(m, 0xE, 0, 8);
                    }
                    moby_set_state(m, 8, -1);
                }
            } else if (pv->i[0x5CC/4] == 2) {
                pv->i[0x61C/4]++;
                if (pv->i[0x61C/4] >= 2) {
                    pv->i[0x61C/4] = 0;
                    if (m->b[0x43] != 0x1C) {
                        func_003BE4F0(m, 0x1C, 2, 15);
                    }
                    moby_set_state(m, 0xB, -1);
                } else {
                    if (m->b[0x43] != 0xE) {
                        func_003BE4F0(m, 0xE, 0, 8);
                    }
                    moby_set_state(m, 8, -1);
                }
            } else {
                pv->i[0x61C/4] = 0;
                if (m->b[0x43] != 0x1C) {
                    func_003BE4F0(m, 0x1C, 2, 15);
                }
                moby_set_state(m, 0xB, -1);
            }
            if (func_00388800(m->b + 0x10, hero_us + 0x80) < 5.0f) {
                pv->i[0x670/4] = 0xA;
                if (m->b[0x43] != 5) {
                    func_003BE4F0(m, 5, 0, 10);
                }
                moby_set_state(m, 0x20, -1);
            }
            if ((pv->i[0x638/4] != 0) && (func_0038E2E8(D_L20_001E9980, 0xBA) != 0)) {
                moby_set_state(m, 2, 7);
                func_0038E440(D_L20_001E9980);
            }
        }
        f = moby_anim_frame_number(m);
        if ((f > 112.0f) && (f < 118.0f) && ((u32)(m->b[0x42] - 0x10) < 2)) {
            if (m->b[0x42] == 0x10) {
                ball_damage_pushed_at_joint(m, 0, 0.5f, 1, pv->b[0x44], 3.0f, 0, 1, 0);
            } else {
                ball_damage_pushed_at_joint(m, 1, 0.5f, 1, pv->b[0x44], 3.0f, 0, 1, 0);
            }
        }
        }
        break;
    case 11:
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 0x12) {
                func_003BE4F0(m, 0x12, 0, 8);
            }
            moby_set_state(m, 0x13, -1);
        }
        break;
    case 13:
        {
        f32 f;
        if (m->b[0x60] & 2) {
            m->f[0x48/4] = 1.0f;
            if (m->b[0x43] != 0xC) {
                func_003BE4F0(m, 0xC, 0, 3);
            }
            moby_set_state(m, 0x10, -1);
            if (pv->i[0x638/4] != 0) {
                final_boss_emitters_stopped_us = 1;
                moby_set_state(m, 0x1B, -1);
                if (m->b[0x43] != 0xB) {
                    func_003BE4F0(m, 0xB, 0, 2);
                }
            }
        }
        f = moby_anim_frame_number(m);
        if ((f > 112.0f) && (f < 117.0f) && (m->b[0x42] == 0xA)) {
            m->f[0x48/4] = 0.77f;
            walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
            m->f[0x18/4] = m->f[0x18/4] + 0.4166666865f;
        } else {
            m->f[0x48/4] = 1.0f;
        }
        }
        break;
    case 14:
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
        if (m->uh[0x96/2] >= 61) {
            if (m->b[0x43] != 0xC) {
                func_003BE4F0(m, 0xC, 0, 6);
            }
            moby_set_state(m, 0x10, -1);
        }
        break;
    case 18:
        {
        f32 f;
        if (m->b[0x60] & 2) {
            pv->i[0x5EC/4] = 0;
            m->f[0x18/4] = func_003BE7F0(m->b + 0x10, 0, 0, 0.5f);
            if ((u32)(m->b[0x94] - 0x10) < 2) {
                moby_set_state(m, 0x22, -1);
                if (m->b[0x43] != 0x1C) {
                    func_003BE4F0(m, 0x1C, 0, 15);
                }
            } else {
                if (m->b[0x43] != 0x11) {
                    func_003BE4F0(m, 0x11, 0, 10);
                }
                moby_set_state(m, 0x17, -1);
            }
            if ((pv->f[0x30/4] < 400.0f) && (pv->i[0x610/4] == 0)) {
                if (m->b[0x43] != 9) {
                    func_003BE4F0(m, 9, 0, 8);
                }
                moby_set_state(m, 0x19, -1);
            }
        }
        f = moby_anim_frame_number(m);
        if ((f > 119.0f) && (f < 123.0f) && (m->b[0x42] == 0xD)) {
            f32 g;
            f32 t;
            walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
            g = func_003BE7F0(m->b + 0x10, 0, 0, 0.5f);
            t = m->f[0x18/4] - 0.5333333611f;
            m->f[0x18/4] = t;
            if (t < g) {
                m->f[0x18/4] = g;
            }
        }
        }
        break;
    case 34:
        if (moby_state_entered(m) != 0) {
            m->f[0x48/4] = 0.8f;
        }
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 0x11) {
                func_003BE4F0(m, 0x11, 0, 10);
            }
            moby_set_state(m, 0x17, -1);
        }
        break;
    case 16:
        {
        f32 f;
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
        if (moby_state_entered(m) != 0) {
            pv->f[0x2E8/4] = 0.0f;
            pv->i[0x2EC/4] = 0;
            pv->i[0x5E0/4] = func_0037E1D8(2);
            if (pv->i[0x5CC/4] == 2) {
                pv->i[0x5E0/4] = 1;
            }
            pv->i[0x62C/4] = -1;
        }
        if (pv->i[0x62C/4] == -1) {
            if (moby_anim_frame_number(m) < 163.0f) {
                pv->i[0x62C/4] = light_add_floats(m->b + 0x10, pv->f[0x2E8/4] * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
            }
        } else {
            Light *l;
            func_003BDA38(m, 3, joint[0]);
            l = &final_boss_point_lights_us[pv->i[0x62C/4]];
            l->u.pos = *(u128_t *)joint[0];
            l->u.v.w = pv->f[0x2E8/4] * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
            if (pv->i[0x5E0/4] == 1) {
                l->r = 0.8f;
                l->g = 0.0f;
                l->b = 0.0f;
                l->on = 0;
            }
        }
        if ((pv->f[0x30/4] < 400.0f) && (pv->i[0x610/4] == 0)) {
            if (m->b[0x43] != 0xD) {
                func_003BE4F0(m, 0xD, 0, 10);
            }
            moby_set_state(m, 0x12, -1);
        }
        if (func_00388398(&pv->i[0x2EC/4]) == 0) {
            f32 ang;
            s32 k;
            func_00388398(&pv->i[0x2F0/4]);
            draw_callback_add(final_boss_draw_charge_flare, m);
            func_003BDA38(m, 3, joint[0]);
            *(u128_t *)joint[3] = 0;
            *(u128_t *)sp40 = *(u128_t *)joint[0];
            joint[3][0] = 0.3f;
            joint[3][1] = -1.0f;
            joint[3][3] = 1.0f;
            *(u128_t *)sp70 = m->q[0xC0/16];
            *(u128_t *)sp80 = m->q[0xD0/16];
            func_00389158(joint[3], sp70, sp80, 0.34906584f);
            qzero(sp90);
            *(u128_t *)joint[2] = *(u128_t *)joint[3];
            func_003886E8(spA0, sp70, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = func_00389380(ang, func_0037E250(0.0f, 0.62831855f));
                func_003886E8(sp50, joint[2], func_0037E250(0.2000000179f, 0.2666666806f));
                vec_add_ab(sp50, sp50, sp90);
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.3f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.3f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.3f);
                n = rand_range_signed(1.0f, 2.0f);
                p = particle_spawn_smoke_us(sp60, 0.0f, 1.0f, 1.01f, func_0037E250(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector, 0x7F000000, 0);
                if (p != 0) {
                    u8 *q;
                    p[3] = 0x44;
                    *(s16 *)(p + 0xA) = 60;
                    p[9] = 0x44;
                    q = p + 0x20;
                    *(f32 *)(q + 0x1C) = 5.0f;
                    *(s32 *)(q + 4) = 3;
                    q[0xA] = 0x30;
                    q[0xB] = p[0xA];
                }
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.6f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.6f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pv->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pv->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pv->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                r = func_0037E250(0.2f, 1.75f);
                vec_sub_ab(sp60, sp60, sp50);
                p = particle_spawn_ember_us(sp60, sp50, 6, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    func_003BF2F8(joint[1], sp70, ang);
                    func_00389118(joint[2], joint[3], joint[1]);
                }
            }
        }
        if (m->b[0x60] & 2) {
            if (pv->i[0x5EC/4] < 3) {
                if (m->b[0x43] != 0xB) {
                    func_003BE4F0(m, 0xB, 0, 3);
                }
                moby_set_state(m, 0x11, -1);
                pv->i[0x5EC/4]++;
            } else {
                if (m->b[0x43] != 0xD) {
                    func_003BE4F0(m, 0xD, 0, 9);
                }
                moby_set_state(m, 0x12, -1);
            }
            if ((pv->i[0x5CC/4] == 2) && (pv->i[0x5EC/4] >= 2)) {
                if (m->b[0x43] != 0xD) {
                    func_003BE4F0(m, 0xD, 0, 9);
                }
                moby_set_state(m, 0x12, -1);
            }
        }
        f = moby_anim_frame_number(m);
        if ((m->b[0x42] != 0xC) || (f < 156.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            t = pv->f[0x2E8/4] + 0.01333333459f;
            e = t * 262500.0f;
            pv->f[0x2E8/4] = t;
            func_003BDA38(m, 3, joint[0]);
            if (func_0037E1D8(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pv->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pv->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pv->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember_us(joint[0], final_boss_zero_vector, 15, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][1];
                }
            }
            joint[1][0] = joint[0][0] + rand_range_signed(0.0f, 0.04f);
            joint[1][1] = joint[0][1] + rand_range_signed(0.0f, 0.04f);
            joint[1][2] = joint[0][2] + rand_range_signed(0.0f, 0.04f);
            if (func_0037E1D8(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pv->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pv->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pv->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                q = joint[1];
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember_us(q, final_boss_zero_vector, 15, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (func_0037E1D8(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                func_0037E2F0(joint[2], pv->f[0x2E8/4] * 0.08333333582f, pv->f[0x2E8/4] * 0.1166666746f);
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite(joint[0], joint[2], 15, 0, n, 0x7F, 0x7F, func_0037E250(0.8f, 1.25f) * 210000.0f * pv->f[0x2E8/4], pv->f[0x2E8/4] * 2100.0f, 0.00405555591f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite(joint[0], joint[2], 15, 0, n, 0x30, 0x30, func_0037E250(0.8f, 1.25f) * 210000.0f * 3.0f * pv->f[0x2E8/4], pv->f[0x2E8/4] * 4200.0f, 0.00405555591f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 153.0f) || (m->b[0x42] != 0xC)) {
            m->f[0x48/4] = 0.2f;
        }
        if ((f > 153.0f) && (f < 156.0f) && (m->b[0x42] == 0xC)) {
            m->f[0x48/4] = 0.06f;
        }
        if ((f > 156.0f) && (f < 165.0f) && (m->b[0x42] == 0xC)) {
            m->f[0x48/4] = 3.0f;
        }
        if ((f > 165.0f) && (m->b[0x42] == 0xC)) {
            m->f[0x48/4] = 0.8f;
        }
        if (anim_frame_reached_us(m, 165.0f) != 0) {
            Mo *o;
            s32 i;
            if (pv->i[0x62C/4] != -1) {
                light_remove(pv->i[0x62C/4]);
            }
            pv->i[0x62C/4] = -1;
            if (pv->i[0x5E0/4] == 0) {
                o = func_003BCFB0(0x1AF1, 0xD90);
            } else if (pv->i[0x5E0/4] == 1) {
                o = func_003BCFB0(0x1CDA, 0xD50);
            } else if (pv->i[0x5E0/4] == 2) {
                o = func_003BCFB0(0x1CDB, 0xD50);
            } else {
                o = func_003BCFB0(0x1AF1, 0xD90);
            }
            *(u128_t *)joint[0] = m->q[0x10/16];
            joint[0][2] += 1.0f;
            shockwave_ring_spawn_us(m, final_boss_zero_vector, joint[0]);
            o->b[0x30] = 0xFF;
            o->uh[0x32/2] = 0xFF;
            o->b[0x31] = 1;
            o->mp[0xB8/4] = m;
            o->q[0x10/16] = m->q[0x10/16];
            o->q[0xF0/16] = m->q[0xF0/16];
            o->d[0x38/8] = m->d[0x38/8];
            o->f[0x18/4] += 1.5f;
            func_00388830(joint[1], m->b + 0xC0, 2.0f);
            vec_add_ba(o->b + 0x10, joint[1], o->b + 0x10);
            pv->i[0x2EC/4] = 25;
            pv->i[0x2F0/4] = 6;
            D_L20_001E2E80.x40 = 0.1f;
            D_L20_001E2E80.x48 = 90;
            D_L20_001E2E80.x20 = 0.2f;
            D_L20_001E2E80.x28 = 60;
            D_L20_001E2E80.x2C = 0;
            for (i = 0; i < 300; i++) {
                s32 n;
                s32 n2;
                s32 c;
                u8 *p;
                func_003BDA38(m, 3, joint[2]);
                func_0037E2F0(joint[3], 0.5f, 0.5833333731f);
                n = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite(joint[2], joint[3], 60, 0, n, 0x7F, 0x7F, func_0037E250(0.8f, 1.25f) * 210000.0f * pv->f[0x2E8/4], pv->f[0x2E8/4] * 2100.0f, 0.0f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            c = 0xFFFFFF;
                if (pv->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pv->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pv->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                n2 = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite(joint[2], joint[3], 60, c, n2, 0x30, 0x30, func_0037E250(0.8f, 1.25f) * 210000.0f * 1.25f * pv->f[0x2E8/4], pv->f[0x2E8/4] * 4200.0f, 0.0f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            }
        }
        }
        break;
    case 19:
        if (anim_frame_reached_us(m, 125.0f) != 0) {
            pv->i[0x5E4/4] = 0;
            moby_set_state(m, 0x15, -1);
            if (m->b[0x43] != 0x23) {
                func_003BE4F0(m, 0x23, 0, 18);
            }
            if (func_00389468(m->f[0xF8/4], func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4])) > 0.7853982f) {
                moby_set_state(m, 5, -1);
                if (m->b[0x43] != 5) {
                    func_003BE4F0(m, 5, 0, 8);
                }
            }
            if (func_00388800(m->b + 0x10, hero_us + 0x80) < 5.0f) {
                pv->i[0x670/4] = 0x13;
                if (m->b[0x43] != 5) {
                    func_003BE4F0(m, 5, 0, 10);
                }
                moby_set_state(m, 0x20, -1);
            }
        }
        if ((anim_frame_reached_us(m, 120.0f) != 0) && (m->b[0x42] == 0x12)) {
            pv->mp[0x2F8/4]->uh[0x34/2] &= 0xFFBE;
            pv->mp[0x2F8/4]->uh[0x34/2] |= pv->mp[0x2F8/4]->mp[0x24/4]->uh[0x44/2] & 0x1000;
            pv->mp[0x2F8/4]->i[0x98/4] = pv->mp[0x2F8/4]->mp[0x24/4]->i[0x10/4];
            pv->mp[0x2FC/4]->uh[0x34/2] &= 0xFFBE;
            pv->mp[0x2FC/4]->uh[0x34/2] |= pv->mp[0x2FC/4]->mp[0x24/4]->uh[0x44/2] & 0x1000;
            pv->mp[0x2FC/4]->i[0x98/4] = pv->mp[0x2FC/4]->mp[0x24/4]->i[0x10/4];
        }
        break;
    case 20:
        if (m->uh[0x96/2] >= 2) {
            moby_set_state(m, 0x15, -1);
            if (m->b[0x43] != 0x23) {
                func_003BE4F0(m, 0x23, 0, 15);
            }
        }
        pv->f[0x418/4] = D_L20_001DEC14_003CEE88 * 0.017453292f;
        pv->f[0x498/4] = D_L20_001DEC18_003CEE88 * 0.017453292f;
        pv->f[0x514/4] = D_L20_001DEC1C_003CEE88 * 0.017453292f;
        pv->f[0x510/4] = D_L20_001DEC20_003CEE88 * 0.017453292f;
        pv->f[0x518/4] = D_L20_001DEC28_003CEE88 * 0.017453292f;
        pv->f[0x590/4] = D_L20_001DEC24_003CEE88 * 0.017453292f;
        break;
    case 21:
        {
        f32 g;
        if (moby_state_entered(m) != 0) {
            m->f[0x48/4] = 1.5f;
            pv->f[0x630/4] = 0.0f;
        }
        g = func_003BE7F0(m->b + 0x10, 0, 0, 0.5f);
        if (g < m->f[0x18/4]) {
            m->f[0x18/4] = m->f[0x18/4] - 0.06666667014f;
            if (m->f[0x18/4] < g) {
                m->f[0x18/4] = g;
            }
        }
        if (m->b[0x42] == 0x23) {
            s32 h;
            u8 *s;
            s32 fr;
            s32 bit;
            func_003893C8(func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]), m->f[0xF8/4]);
            func_00389468(m->f[0xF8/4], func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
            h = pv->i[0x658/4];
            if ((h == -1) || (s = sound_slots_base_us + (h << 7), *(Mo **)(s + 0xDC) != m) || (s[0xD0] == 0)) {
                pv->i[0x658/4] = class_sound_play(0, 4, m, 0x1CB4);
            }
            if (m->uh[0x96/2] >= 181) {
                s32 h = pv->i[0x658/4];
                if (h != -1) {
                    s = sound_slots_base_us + (h << 7);
                    if ((*(Mo **)(s + 0xDC) == m) && (s[0xD0] != 0)) {
                        func_0039FB08(h);
                    }
                }
                pv->i[0x658/4] = -1;
                pv->i[0x5C8/4] = 0;
                if (pv->i[0x5C4/4] == 0) {
                    moby_set_state(m, 5, -1);
                    if (m->b[0x43] != 5) {
                        func_003BE4F0(m, 5, 0, 8);
                    }
                    if (func_00388800(m->b + 0x10, hero_us + 0x80) < 5.0f) {
                        pv->i[0x670/4] = 0x15;
                        if (m->b[0x43] != 5) {
                            func_003BE4F0(m, 5, 0, 10);
                        }
                        moby_set_state(m, 0x20, -1);
                    }
                    pv->i[0x5C4/4]++;
                } else if (pv->i[0x5C4/4] == 1) {
                    if (m->b[0x43] != 7) {
                        func_003BE4F0(m, 7, 0, 8);
                    }
                    moby_set_state(m, 6, -1);
                    if (func_00388800(m->b + 0x10, hero_us + 0x80) < 5.0f) {
                        pv->i[0x670/4] = 0x13;
                        if (m->b[0x43] != 5) {
                            func_003BE4F0(m, 5, 0, 10);
                        }
                        moby_set_state(m, 0x20, -1);
                    }
                    pv->i[0x5C4/4]++;
                } else {
                    moby_set_state(m, 0x16, -1);
                    if (m->b[0x43] != 0x16) {
                        func_003BE4F0(m, 0x16, 0, 6);
                    }
                }
                if ((pv->i[0x638/4] != 0) && (func_0038E2E8(D_L20_001E9980, 0xBA) != 0)) {
                    m->i[0x98/4] = 0;
                    m->uh[0x34/2] = (m->uh[0x34/2] | 0x41) & 0xEFFF;
                    moby_sounds_stop(m, 1);
                    moby_set_state(m, 2, 7);
                    func_0038E440(D_L20_001E9980);
                }
            }
            if ((pv->f[0x30/4] < 400.0f) && (pv->i[0x610/4] == 0)) {
                moby_set_state(m, 0x16, -1);
                if (m->b[0x43] != 0x16) {
                    func_003BE4F0(m, 0x16, 0, 6);
                }
            }
            bit = D_L20_001DFD40_003CEE88 & 1;
            if (bit == (((s32)m >> 8) & 1)) {
                f32 d;
                f32 z;
                f32 f;
                f32 a;
                func_003BD9A0(pv->mp[0x2F8/4], 0, joint);
                *(u128_t *)sp40 = *(u128_t *)joint[3];
                vec_sub_ab(sp60, hero_us + 0xD0, sp40);
                z = sp60[2];
                d = func_003887A0(sp60);
                a = m->f[0xF8/4];
                a = func_00389380(a, func_00388960(pv->f[0x630/4]));
                sp60[0] = func_00388960(a) * d;
                sp60[1] = func_00388978(a) * d;
                sp60[2] = z;
                *(u128_t *)sp50 = *(u128_t *)sp60;
                boss_beam_spawn(m, sp40, sp50, pv->b[0x45], 1);
                if ((D_L20_001DFD40_003CEE88 & 1) == bit) {
                    f32 d;
                    f32 z;
                    f32 a;
                    func_003BD9A0(pv->mp[0x2FC/4], 0, joint);
                    *(u128_t *)sp40 = *(u128_t *)joint[3];
                    vec_sub_ab(sp60, hero_us + 0xD0, sp40);
                    z = sp60[2];
                    d = func_003887A0(sp60);
                    a = m->f[0xF8/4];
                    a = func_003893C8(a, func_00388960(pv->f[0x630/4]));
                    sp60[0] = func_00388960(a) * d;
                    sp60[1] = func_00388978(a) * d;
                    sp60[2] = z;
                    *(u128_t *)sp50 = *(u128_t *)sp60;
                    boss_beam_spawn(m, sp40, sp50, pv->b[0x45], 1);
                }
            }
            pv->f[0x630/4] = pv->f[0x630/4] + 0.035f;
            if (pv->f[0x630/4] >= 6.0f) {
                pv->f[0x630/4] = 0.0f;
            }
        }
        }
        break;
    case 22:
        if (moby_state_entered(m) != 0) {
            pv->i[0x5C4/4] = 0;
        }
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 0x11) {
                func_003BE4F0(m, 0x11, 0, 10);
            }
            moby_set_state(m, 0x17, -1);
            if (pv->i[0x5CC/4] != 1) {
                if (m->b[0x43] != 0xA) {
                    func_003BE4F0(m, 0xA, 0, 7);
                }
                moby_set_state(m, 0xD, -1);
            }
            if ((pv->f[0x30/4] < 400.0f) && (pv->i[0x610/4] == 0)) {
                if (m->b[0x43] != 9) {
                    func_003BE4F0(m, 9, 0, 8);
                }
                moby_set_state(m, 0x19, -1);
            }
        }
        if ((anim_frame_reached_us(m, 125.0f) != 0) && (m->b[0x42] == 0x16)) {
            pv->mp[0x2F8/4]->uh[0x34/2] |= 0x41;
            pv->mp[0x2F8/4]->uh[0x34/2] &= 0xEFFF;
            pv->mp[0x2F8/4]->i[0x98/4] = 0;
            moby_sounds_stop(pv->mp[0x2F8/4], 1);
            pv->mp[0x2FC/4]->uh[0x34/2] |= 0x41;
            pv->mp[0x2FC/4]->uh[0x34/2] &= 0xEFFF;
            pv->mp[0x2FC/4]->i[0x98/4] = 0;
            moby_sounds_stop(pv->mp[0x2FC/4], 1);
        }
        break;
    case 23:
        {
        f32 f;
        if (moby_state_entered(m) != 0) {
            pv->f[0x2E8/4] = 0.0f;
            pv->i[0x62C/4] = -1;
            pv->i[0x2EC/4] = 0;
            pv->i[0x5E0/4] = 0;
        }
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
        if (pv->i[0x62C/4] == -1) {
            pv->i[0x62C/4] = light_add_floats(m->b + 0x10, pv->f[0x2E8/4] * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            Light *l;
            func_003BDA38(m, 9, joint[0]);
            l = &final_boss_point_lights_us[pv->i[0x62C/4]];
            l->u.pos = *(u128_t *)joint[0];
            l->u.v.w = pv->f[0x2E8/4] * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
        }
        if (func_00388398(&pv->i[0x2EC/4]) == 0) {
            f32 ang;
            s32 k;
            func_00388398(&pv->i[0x2F0/4]);
            draw_callback_add(final_boss_draw_charge_flare, m);
            func_003BDA38(m, 9, joint[0]);
            *(u128_t *)joint[3] = 0;
            *(u128_t *)sp40 = *(u128_t *)joint[0];
            joint[3][0] = 0.3f;
            joint[3][1] = -1.0f;
            joint[3][3] = 1.0f;
            *(u128_t *)sp70 = m->q[0xC0/16];
            *(u128_t *)sp80 = m->q[0xD0/16];
            func_00389158(joint[3], sp70, sp80, 0.34906584f);
            qzero(sp90);
            *(u128_t *)joint[2] = *(u128_t *)joint[3];
            func_003886E8(spA0, sp70, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = func_00389380(ang, func_0037E250(0.0f, 0.62831855f));
                func_003886E8(sp50, joint[2], func_0037E250(0.2000000179f, 0.2666666806f));
                vec_add_ab(sp50, sp50, sp90);
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.3f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.3f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.3f);
                n = rand_range_signed(1.0f, 2.0f);
                p = particle_spawn_smoke_us(sp60, 0.0f, 1.0f, 1.01f, func_0037E250(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector, 0x7F000000, 0);
                if (p != 0) {
                    u8 *q;
                    p[3] = 0x44;
                    *(s16 *)(p + 0xA) = 60;
                    p[9] = 0x44;
                    q = p + 0x20;
                    *(f32 *)(q + 0x1C) = 5.0f;
                    *(s32 *)(q + 4) = 3;
                    q[0xA] = 0x30;
                    q[0xB] = p[0xA];
                }
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.6f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.6f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pv->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pv->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pv->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                r = func_0037E250(0.2f, 1.75f);
                vec_sub_ab(sp60, sp60, sp50);
                p = particle_spawn_ember_us(sp60, sp50, 6, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    func_003BF2F8(joint[1], sp70, ang);
                    func_00389118(joint[2], joint[3], joint[1]);
                }
            }
        }
        if (anim_frame_reached_us(m, 127.0f) != 0) {
            if (pv->i[0x62C/4] != -1) {
                light_remove(pv->i[0x62C/4]);
            }
            pv->i[0x62C/4] = -1;
            if (m->b[0x43] != 2) {
                func_003BE4F0(m, 2, 0, 25);
            }
            moby_set_state(m, 0x18, -1);
        }
        f = moby_anim_frame_number(m);
        if ((m->b[0x42] != 0x11) || (f < 114.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            t = pv->f[0x2E8/4] + 0.02500000224f;
            e = t * 262500.0f;
            pv->f[0x2E8/4] = t;
            func_003BDA38(m, 1, joint[0]);
            if (func_0037E1D8(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pv->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                }
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember_us(joint[0], final_boss_zero_vector, 15, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][1];
                }
            }
            joint[1][0] = joint[0][0] + rand_range_signed(0.0f, 0.04f);
            joint[1][1] = joint[0][1] + rand_range_signed(0.0f, 0.04f);
            joint[1][2] = joint[0][2] + rand_range_signed(0.0f, 0.04f);
            if (func_0037E1D8(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pv->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                }
                q = joint[1];
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember_us(q, final_boss_zero_vector, 15, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (func_0037E1D8(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                func_0037E2F0(joint[2], pv->f[0x2E8/4] * 0.08333333582f, pv->f[0x2E8/4] * 0.1166666746f);
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite(joint[0], joint[2], 15, 0, n, 0x7F, 0x7F, func_0037E250(0.8f, 1.25f) * 210000.0f * pv->f[0x2E8/4], pv->f[0x2E8/4] * 2100.0f, 0.00405555591f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite(joint[0], joint[2], 15, 0, n, 0x30, 0x30, func_0037E250(0.8f, 1.25f) * 210000.0f * 3.0f * pv->f[0x2E8/4], pv->f[0x2E8/4] * 4200.0f, 0.00405555591f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 112.0f) || (m->b[0x42] != 0x11)) {
            m->f[0x48/4] = 0.5f;
        } else {
            m->f[0x48/4] = 1.0f;
        }
        if (anim_frame_reached_us(m, 114.0f) != 0) {
            s32 i; f32 rate = 0.1666666716f;
            func_003BDA38(m, 1, joint[0]);
            for (i = 0; i < 1; i++) {
                f32 w;
                *(u128_t *)joint[1] = *(u128_t *)(hero_us + 0xD0);
                if (func_00388800(m->b + 0x10, hero_us + 0x80) > 6.0f) {
                    vec_sub_ab(joint[2], m->b + 0x10, hero_us + 0x80);
                    func_00388830(joint[2], joint[2], 5.0f);
                    vec_add_ab(joint[1], joint[2], joint[1]);
                }
                w = func_00388800(m->b + 0x10, hero_us + 0x80) * 3.0f * 0.0002777777845f;
                if (w < 0.009722222574f) {
                    w = 0.009722222574f;
                }
                vec_sub_ab(joint[2], joint[1], joint[0]);
                joint[2][2] = 0.0f;
                func_00388830(joint[2], joint[2], rate);
                joint[2][2] = ballistic_launch_vz(joint[0], joint[1], 0, rate, -w);
                func_0039FE80(0x13, 0, m);
                energy_ball_spawn(m, joint[2], joint[0], w);
            }
        }
        }
        break;
    case 24:
        if (m->uh[0x96/2] >= 11) {
            if (pv->i[0x634/4] < 5) {
                pv->i[0x634/4] = pv->i[0x634/4] + 1;
                moby_set_state(m, 0x17, -1);
                if (m->b[0x43] != 0x11) {
                    func_003BE4F0(m, 0x11, 0, 10);
                }
            } else {
                moby_set_state(m, 0x21, -1);
                if (m->b[0x43] != 3) {
                    func_003BE4F0(m, 3, 0, 10);
                }
            }
        }
        break;
    case 33:
        if (m->b[0x60] & 2) {
            pv->i[0x634/4] = 0;
            if (m->b[0x43] != 9) {
                func_003BE4F0(m, 9, 0, 10);
            }
            moby_set_state(m, 0x19, -1);
            if (pv->i[0x5CC/4] != 4) {
                moby_set_state(m, 7, -1);
            }
            if ((pv->i[0x638/4] != 0) && (func_0038E2E8(D_L20_001E9980, 0xBA) != 0)) {
                m->i[0x98/4] = 0;
                m->uh[0x34/2] = (m->uh[0x34/2] | 0x41) & 0xEFFF;
                moby_sounds_stop(m, 1);
                moby_set_state(m, 2, 7);
                func_0038E440(D_L20_001E9980);
            }
        }
        break;
    case 17:
        {
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, D_L20_001DEC10_003CEE88 * 0.0002777777845f, D_L20_001DEC0C_003CEE88 * 0.01666666754f, 0.00698131742f, 0.209439531f);
            do {
                f32 a = func_0037E2A8();
                f32 r = func_0037E250(13.0f, 15.0f);
                qzero(joint[0]);
                joint[0][0] = func_00388960(a) * r;
                joint[0][1] = func_00388978(a) * r;
                vec_add_ab(pv->b + 0x5F0, m->b + 0x10, joint[0]);
                if (pv->i[0x5E8/4] != -1) {
                    vec_add_ba(pv->b + 0x5F0, &((Spot *)((u8 *)cuboid_table_final_boss + (pv->i[0x5E8/4] << 7)))->pos, joint[0]);
                }
            } while (!(func_00388800(m->b + 0x10, pv->b + 0x5F0) > 8.0f));
        }
        walker_step_with_params(m, pv->b + 0x5F0, 0x14, func_00388A28(pv->f[0x5F0/4] - m->f[0x10/4], pv->f[0x5F4/4] - m->f[0x14/4]), -1.0f, -1.0f, -1.0f);
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
        if (func_00388800(m->b + 0x10, pv->b + 0x5F0) < 0.75f) {
            if (m->b[0x43] != 0xC) {
                func_003BE4F0(m, 0xC, 0, 6);
            }
            moby_set_state(m, 0x10, -1);
        }
        if ((pv->f[0x30/4] < 400.0f) && (pv->i[0x610/4] == 0)) {
            if (m->b[0x43] != 0xD) {
                func_003BE4F0(m, 0xD, 0, 10);
            }
            moby_set_state(m, 0x12, -1);
        }
        }
        break;
    case 27:
        if (moby_state_entered(m) != 0) {
            if (D_L20_001E2E80.x144 == m) {
                D_L20_001E2E80.x144 = 0;
            }
            pv->i[0x638/4] = 0;
            pv->i[0xA8/4] |= 5;
            walker_set_params(m, D_L20_001DEC10_003CEE88 * 0.0002777777845f, D_L20_001DEC0C_003CEE88 * 0.01666666754f, 0.00698131742f, 0.209439531f);
        }
        pv->h[0x36/2] = 10;
        draw_callback2_add(final_boss_draw_shield, m);
        draw_callback2_add(final_boss_draw_orbit_trails, m);
        draw_callback2_add(final_boss_draw_rings, m);
        if (walker_follow_path_by_index(m, pv->i[0x63C/4]) != 0) {
            pv->q[0x5B0/16] = m->q[0x10/16];
            moby_set_state(m, 0x1C, -1);
        }
        break;
    case 28:
        {
        pv->h[0x36/2] = 10;
        draw_callback2_add(final_boss_draw_shield, m);
        draw_callback2_add(final_boss_draw_orbit_trails, m);
        draw_callback2_add(final_boss_draw_rings, m);
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0xD0/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0xD4/4] - m->f[0x14/4]));
        if ((func_00388800(m->b + 0x10, hero_us + 0x80) < 20.0f) || ((pv->i[0x640/4] != -1) && (func_0037E0F0(hero_us + 0x80, pv->i[0x674/4], 0) != 0))) {
            if (pv->i[0x640/4] != -1) {
                pv->i[0x63C/4] = pv->i[0x640/4];
                pv->i[0x640/4] = -1;
                moby_set_state(m, 0x1B, -1);
            } else {
                moby_set_triggered(&D_L20_001E029C_003CEE88[pv->i[0x660/4]], 1);
                if (D_L20_001E2E80.x144 == 0) {
                    D_L20_001E2E80.x144 = m;
                    D_L20_001E2E80.x148 = 0;
                }
                if (m->b[0x43] != 0xD) {
                    func_003BE4F0(m, 0xD, 0, 6);
                }
                moby_set_state(m, 0x12, -1);
            }
        } else if ((m->uh[0x96/2] >= 271) && (func_00388800(m->b + 0x10, hero_us + 0x80) < 60.0f)) {
            moby_set_state(m, 0x1D, -1);
            if (m->b[0x43] != 0xC) {
                func_003BE4F0(m, 0xC, 0, 6);
            }
        }
        }
        break;
    case 29:
        {
        f32 f;
        pv->h[0x36/2] = 10;
        draw_callback2_add(final_boss_draw_shield, m);
        draw_callback2_add(final_boss_draw_orbit_trails, m);
        draw_callback2_add(final_boss_draw_rings, m);
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
        if (moby_state_entered(m) != 0) {
            pv->f[0x2E8/4] = 0.0f;
            pv->i[0x2EC/4] = 0;
            func_0037E1D8(2);
            pv->i[0x5E0/4] = 0;
            if (pv->i[0x640/4] == -1) {
                pv->i[0x5E0/4] = 1;
            }
            pv->i[0x62C/4] = -1;
        }
        if (pv->i[0x62C/4] == -1) {
            if (moby_anim_frame_number(m) < 163.0f) {
                pv->i[0x62C/4] = light_add_floats(m->b + 0x10, pv->f[0x2E8/4] * 15.0f, 0.0f, 0.45f, 0.2f, 1.0f);
            }
        } else {
            Light *l;
            func_003BDA38(m, 3, joint[0]);
            l = &final_boss_point_lights_us[pv->i[0x62C/4]];
            l->u.pos = *(u128_t *)joint[0];
            l->u.v.w = pv->f[0x2E8/4] * 15.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->on = 0;
            if (pv->i[0x5E0/4] == 1) {
                l->r = 0.8f;
                l->g = 0.0f;
                l->b = 0.0f;
                l->on = 0;
            }
        }
        if ((pv->f[0x30/4] < 400.0f) && (pv->i[0x610/4] == 0)) {
            if (m->b[0x43] != 0xD) {
                func_003BE4F0(m, 0xD, 0, 10);
            }
            moby_set_state(m, 0x12, -1);
        }
        if (func_00388398(&pv->i[0x2EC/4]) == 0) {
            f32 ang;
            s32 k;
            func_00388398(&pv->i[0x2F0/4]);
            draw_callback_add(final_boss_draw_charge_flare, m);
            func_003BDA38(m, 3, joint[0]);
            *(u128_t *)joint[3] = 0;
            *(u128_t *)sp40 = *(u128_t *)joint[0];
            joint[3][0] = 0.3f;
            joint[3][1] = -1.0f;
            joint[3][3] = 1.0f;
            *(u128_t *)sp70 = m->q[0xC0/16];
            *(u128_t *)sp80 = m->q[0xD0/16];
            func_00389158(joint[3], sp70, sp80, 0.34906584f);
            qzero(sp90);
            *(u128_t *)joint[2] = *(u128_t *)joint[3];
            func_003886E8(spA0, sp70, 0.4f);
            vec_add_ab(sp40, sp40, spA0);
            ang = 0.0f;
            for (k = 0; k < 20; k++) {
                s32 n;
                s32 c;
                u8 *p;
                f32 r;
                ang = func_00389380(ang, func_0037E250(0.0f, 0.62831855f));
                func_003886E8(sp50, joint[2], func_0037E250(0.2000000179f, 0.2666666806f));
                vec_add_ab(sp50, sp50, sp90);
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.3f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.3f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.3f);
                n = rand_range_signed(1.0f, 2.0f);
                p = particle_spawn_smoke_us(sp60, 0.0f, 1.0f, 1.01f, func_0037E250(0.2f, 0.75f) * 210000.0f, n, final_boss_zero_vector, 0x7F000000, 0);
                if (p != 0) {
                    u8 *q;
                    p[3] = 0x44;
                    *(s16 *)(p + 0xA) = 60;
                    p[9] = 0x44;
                    q = p + 0x20;
                    *(f32 *)(q + 0x1C) = 5.0f;
                    *(s32 *)(q + 4) = 3;
                    q[0xA] = 0x30;
                    q[0xB] = p[0xA];
                }
                sp60[0] = sp40[0] + rand_range_signed(0.0f, 0.6f);
                sp60[1] = sp40[1] + rand_range_signed(0.0f, 0.6f);
                sp60[2] = sp40[2] + rand_range_signed(0.0f, 0.6f);
            c = 0xFFFFFF;
                if (pv->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pv->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pv->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                r = func_0037E250(0.2f, 1.75f);
                vec_sub_ab(sp60, sp60, sp50);
                p = particle_spawn_ember_us(sp60, sp50, 6, 0x7F, c, n, r * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x16C/4][1];
                }
                if (fabs_asm(ang) > 1e-05f) {
                    func_003BF2F8(joint[1], sp70, ang);
                    func_00389118(joint[2], joint[3], joint[1]);
                }
            }
        }
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 0xB) {
                func_003BE4F0(m, 0xB, 0, 3);
            }
            moby_set_state(m, 0x1C, -1);
        }
        f = moby_anim_frame_number(m);
        if ((m->b[0x42] != 0xC) || (f < 156.0f)) {
            {
            f32 e;
            f32 t;
            s32 i;
            u8 *p;
            t = pv->f[0x2E8/4] + 0.02500000224f;
            e = t * 262500.0f;
            pv->f[0x2E8/4] = t;
            func_003BDA38(m, 3, joint[0]);
            if (func_0037E1D8(2) != 0) {
                s32 n;
                s32 c;
                c = 0xFFFFFF;
                if (pv->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pv->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pv->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember_us(joint[0], final_boss_zero_vector, 15, 6, c, n, e * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][1];
                }
            }
            joint[1][0] = joint[0][0] + rand_range_signed(0.0f, 0.04f);
            joint[1][1] = joint[0][1] + rand_range_signed(0.0f, 0.04f);
            joint[1][2] = joint[0][2] + rand_range_signed(0.0f, 0.04f);
            if (func_0037E1D8(2) != 0) {
                s32 n;
                s32 c;
                f32 *q;
                c = 0xFFFFFF;
                if (pv->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pv->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pv->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                q = joint[1];
                n = rand_range_signed(1.0f, -1.0f);
                p = particle_spawn_ember_us(q, final_boss_zero_vector, 15, 0x7F, c, n, e * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
                if (p != 0) {
                    p[3] = (func_0037E1D8(2) != 0) ? 0x48 : 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0x170/4][0];
                }
            }
            for (i = 0; i < 6; i++) {
                s32 n;
                u8 *p;
                func_0037E2F0(joint[2], pv->f[0x2E8/4] * 0.08333333582f, pv->f[0x2E8/4] * 0.1166666746f);
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite(joint[0], joint[2], 15, 0, n, 0x7F, 0x7F, func_0037E250(0.8f, 1.25f) * 210000.0f * pv->f[0x2E8/4], pv->f[0x2E8/4] * 2100.0f, 0.00405555591f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
                n = rand_range_signed(2.0f, 5.0f);
                p = particle_spawn_sprite(joint[0], joint[2], 15, 0, n, 0x30, 0x30, func_0037E250(0.8f, 1.25f) * 210000.0f * 3.0f * pv->f[0x2E8/4], pv->f[0x2E8/4] * 4200.0f, 0.00405555591f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            }
            }
        }
        if ((f < 153.0f) || (m->b[0x42] != 0xC)) {
            m->f[0x48/4] = 0.5f;
        }
        if ((f > 153.0f) && (f < 156.0f) && (m->b[0x42] == 0xC)) {
            m->f[0x48/4] = 0.15f;
        }
        if ((f > 156.0f) && (f < 165.0f) && (m->b[0x42] == 0xC)) {
            m->f[0x48/4] = 3.0f;
        }
        if ((f > 165.0f) && (m->b[0x42] == 0xC)) {
            m->f[0x48/4] = 1.0f;
        }
        if (anim_frame_reached_us(m, 165.0f) != 0) {
            Mo *o;
            s32 i;
            if (pv->i[0x62C/4] != -1) {
                light_remove(pv->i[0x62C/4]);
            }
            pv->i[0x62C/4] = -1;
            if (pv->i[0x5E0/4] == 0) {
                o = func_003BCFB0(0x1AF1, 0xD90);
            } else if (pv->i[0x5E0/4] == 1) {
                o = func_003BCFB0(0x1CDA, 0xD50);
            } else if (pv->i[0x5E0/4] == 2) {
                o = func_003BCFB0(0x1CDB, 0xD50);
            } else {
                o = func_003BCFB0(0x1AF1, 0xD90);
            }
            *(u128_t *)joint[0] = m->q[0x10/16];
            joint[0][2] += 1.0f;
            shockwave_ring_spawn_us(m, final_boss_zero_vector, joint[0]);
            o->b[0x30] = 0xFF;
            o->uh[0x32/2] = 0xFF;
            o->b[0x31] = 1;
            o->mp[0xB8/4] = m;
            o->q[0x10/16] = m->q[0x10/16];
            o->q[0xF0/16] = m->q[0xF0/16];
            o->d[0x38/8] = m->d[0x38/8];
            o->f[0x18/4] += 1.5f;
            func_00388830(joint[1], m->b + 0xC0, 2.0f);
            vec_add_ba(o->b + 0x10, joint[1], o->b + 0x10);
            pv->i[0x2EC/4] = 25;
            pv->i[0x2F0/4] = 6;
            D_L20_001E2E80.x40 = 0.1f;
            D_L20_001E2E80.x48 = 90;
            D_L20_001E2E80.x20 = 0.2f;
            D_L20_001E2E80.x28 = 60;
            D_L20_001E2E80.x2C = 0;
            for (i = 0; i < 300; i++) {
                s32 n;
                s32 n2;
                s32 c;
                u8 *p;
                func_003BDA38(m, 3, joint[2]);
                func_0037E2F0(joint[3], 0.5f, 0.5833333731f);
                n = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite(joint[2], joint[3], 60, 0, n, 0x7F, 0x7F, func_0037E250(0.8f, 1.25f) * 210000.0f * pv->f[0x2E8/4], pv->f[0x2E8/4] * 2100.0f, 0.0f, 6);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            c = 0xFFFFFF;
                if (pv->i[0x5E0/4] == 0) {
                    c = 0x7C0030;
                } else if (pv->i[0x5E0/4] == 1) {
                    c = 0x6065C;
                } else if (pv->i[0x5E0/4] == 2) {
                    c = 0x7C30;
                }
                n2 = rand_range_signed(2.0f, 3.0f);
                p = particle_spawn_sprite(joint[2], joint[3], 60, c, n2, 0x30, 0x30, func_0037E250(0.8f, 1.25f) * 210000.0f * 1.25f * pv->f[0x2E8/4], pv->f[0x2E8/4] * 4200.0f, 0.0f, 0);
                if (p != 0) {
                    p[3] = 0x44;
                    p[2] = final_boss_particle_texture_lists_us[0xD4/4][0];
                }
            }
        }
        }
        break;
    case 30:
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 9) {
                func_003BE4F0(m, 9, 0, 8);
            }
            moby_set_state(m, 7, -1);
        }
        break;
    case 31:
        if (m->b[0x60] & 2) {
            if (m->b[0x42] == 3) {
                if (m->b[0x43] != 4) {
                    func_003BE4F0(m, 4, 0, 8);
                }
            } else if (m->b[0x42] == 4) {
                if (m->b[0x43] != 3) {
                    func_003BE4F0(m, 3, 0, 8);
                }
            }
        }
        break;
    case 25:
        {
        u8 *dst;
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, D_L20_001DEC00_003CEE88 * 0.0002777777845f, D_L20_001DEBFC_003CEE88 * 0.01666666754f, 0.00698131742f, 0.209439531f);
        }
        dst = pv->b + 0x5B0;
        walker_step_facing_point(m, dst);
        if (func_00388800(m->b + 0x10, dst) <= 0.75f) {
            if (m->b[0x43] != 0xE) {
                func_003BE4F0(m, 0xE, 0, 10);
            }
            moby_set_state(m, 0x1A, -1);
        }
        }
        break;
    case 26:
        if (moby_state_entered(m) != 0) {
            pv->i[0x610/4] = 1;
        }
        walker_turn_towards(m, func_00388A28(((Hero *)hero_us)->f[0x80/4] - m->f[0x10/4], ((Hero *)hero_us)->f[0x84/4] - m->f[0x14/4]));
        if ((m->b[0x60] & 2) && (m->b[0x43] != 0xF)) {
            func_003BE4F0(m, 0xF, 0, 1);
        }
        if ((anim_frame_reached_us(m, 125.0f) != 0) && (m->b[0x42] == 0xE)) {
            Spot *s;
            func_0039FE80(0xE, 0, m);
            s = &D_L20_001E0380_003CEE88[pv->i[0x71C/4]];
            pv->mp[0x304/4] = func_003BCFB0(0x1CAF, 0x130);
            moby_follow_parent(pv->mp[0x304/4], m);
            pv->mp[0x304/4]->q[0x10/16] = s->pos;
            func_003BE418(pv->mp[0x304/4], 0, m->b[0x40]);
        }
        if ((anim_frame_reached_us(m, 115.0f) != 0) && (m->b[0x42] == 0xE)) {
            Spot *s;
            func_0039FE80(0xE, 0, m);
            s = &D_L20_001E0380_003CEE88[pv->i[0x720/4]];
            pv->mp[0x308/4] = func_003BCFB0(0x1CAF, 0x130);
            moby_follow_parent(pv->mp[0x308/4], m);
            pv->mp[0x308/4]->q[0x10/16] = s->pos;
            func_003BE418(pv->mp[0x308/4], 0, m->b[0x40]);
        }
        if ((m->b[0x42] == 0xF) && ((D_L20_001DFD40_003CEE88 & 0xF) == (((s32)m >> 8) & 0xF))) {
            Spot *s; s32 r;
            func_0039FE80(0xE, 0, m);
            r = func_0037E1D8(0x10);
            s = &D_L20_001E0380_003CEE88[*(s32 *)((u8 *)pv + (r << 2) + 0x710)];
            pv->mp[0x308/4] = func_003BCFB0(0x1CAF, 0x130);
            moby_follow_parent(pv->mp[0x308/4], m);
            pv->mp[0x308/4]->q[0x10/16] = s->pos;
            func_003BE418(pv->mp[0x308/4], 0, m->b[0x40]);
        }
        if (m->uh[0x96/2] >= 601) {
            if (func_0037E1D8(2) != 0) {
                if (m->b[0x43] != 3) {
                    func_003BE4F0(m, 3, 0, 7);
                }
            } else {
                if (m->b[0x43] != 4) {
                    func_003BE4F0(m, 4, 0, 7);
                }
            }
            moby_set_state(m, 0x1E, -1);
        }
        break;
    }
    final_boss_tick_common_us(m);
    if (pv->mp[0x618/4] != 0) {
        pv->mp[0x618/4]->i[0x98/4] = 0;
        func_003C26C8(pv->mp[0x618/4]);
    }
    if (pv->mp[0x67C/4] != 0) {
        pv->mp[0x67C/4]->i[0x98/4] = 0;
        func_003C26C8(pv->mp[0x67C/4]);
    }
}
/* localdecomp:end func_L20_003CEE88 */
