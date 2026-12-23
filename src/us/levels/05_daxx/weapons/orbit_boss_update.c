#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_003B00A8 (src/levels/05_daxx/L05_003AFF38.c) */
#include "vu0.h"
typedef struct { u8 pad[0x2A0]; s32 ids[3]; } OrbitBossLinkedMobys;

/* localdecomp:start func_L05_003AE190 */
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern s32 level_current_us;
extern u8 progress_flags_us[];
extern s16 music_primary_track[];
extern u8 *moby_array_base_daxx_us;
extern u8 *cuboids_us;
extern u8 hero_us[];
extern u8 player_bolts_us[];
extern s32 hero_health_us[];
extern s32 hero_max_health_us[];
extern u8 D_L05_001D9B20[8];
extern u8 orbit_boss_fight_active_us;
extern u8 D_L05_001D66B0_003AE190;
extern u8 camera_position_l05_us[];
extern u8 *teleporting_shooter_glow_texture_us[];
extern vu0_v4 orbit_boss_arena_center_us __attribute__((section(".sdata")));
__asm__(".extern D_L05_001DE7F0, 4");

extern void orbit_boss_init(u8 *);
extern void orbit_boss_frame_update_us(u8 *);
extern void orbit_boss_move_us(u8 *);
extern void orbit_boss_snap_to_goal(u8 *);
extern void orbit_boss_pick_goal(u8 *);
extern u8 *moby_group_find_near_point(u8 *, void *);
extern void orbit_boss_beams_trace(u8 *);
extern s32 orbit_boss_joint_index(s32, s32);
extern void orbit_boss_pick_attack(u8 *);
extern u8 *lobbed_shot_spawn(u8 *, vu0_v4 *, vu0_v4 *, s32, s32, u8, f32);
extern void fire_bursts_near_moby(u8 *, f32, f32, f32, f32, s32, s32, s32);
extern void orbit_boss_warp_draw_us(u8 *);
extern void orbit_boss_beams_draw(u8 *);
extern void orbit_boss_death_glow_draw(u8 *);
extern void orbit_boss_death_flash_draw(u8 *);
extern s32 func_L01_0032FE90_003AE190(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void draw_callback_add(void *, void *);
extern s32 func_003883C8(void *);
extern void func_003886E8(void *, void *, f32);
extern f32 dist2_xy(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern void func_003BD360(void *);
extern void progress_flag_set(s32);
extern void func_003C4F30();
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern void moby_killed_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003BF6A8(void *, f32);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 moby_state_entered(void *);
extern void func_0039C8A8(s32, s32, s32);
extern void music_request_track(s32, s32);
extern void func_0039CBA0(void);
extern u8 *particle_spawn_on_moby(void *, void *, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern void checkpoint_save(u8 *, u8 *);
extern void class_sounds_stop(s32, void *);
extern void moby_sounds_stop(void *, s32);
extern s32 class_sound_play(s32, s32, void *, s32);


void orbit_boss_update_us(u8 *m)
{
    vu0_v4 v90;
    vu0_v4 mtx[4];
    vu0_v4 vE0;
    vu0_v4 vF0;
    s32 t;
    u8 *v;
    u8 *o;
    s32 *p;
    s32 *q0;
    s32 *ids;
    s32 i;
    s32 j;
    f32 f;

    v = PTR(m, 0x68);
    orbit_boss_init(m);
    orbit_boss_frame_update_us(m);
    if (progress_flags_us[U8(m, 0xB0) + (level_current_us << 4)] & 0x80) {
        s32 *pp = (s32 *)(v + 0x2A0);
        u8 *o2;
        if (music_primary_track[0] == S32(v, 0x2C8)) {
            func_0039CBA0();
            func_0039C8A8(0, 1, 0x400);
        }
        for (i = 0; i < 2; i++) {
            u8 *q = moby_array_base_daxx_us + (*pp++ << 8);
            S32(q, 0x98) = 0;
            U16(q, 0x34) = (U16(q, 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(q, 1);
        }
        o2 = moby_array_base_daxx_us + (S32(v, 0x2A8) << 8);
        U16(o2, 0x34) &= ~0x41;
        U16(o2, 0x34) |= U16(PTR(o2, 0x24), 0x44) & 0x1000;
        S32(o2, 0x98) = S32(PTR(o2, 0x24), 0x10);
        func_003BD360(m);
        return;
    }
    switch (U8(m, 0x20)) {
    case 1:
        moby_set_state(m, 2, -1);
        break;
    case 2:
        ids = ((OrbitBossLinkedMobys *)v)->ids;
        p = ids;
        ids += U8(v, 0x2C0);
        o = moby_array_base_daxx_us + (*ids << 8);
        if (func_0037E0F0(hero_us + 0x80, S32(v, 0x2C4), 0) == 0) {
            break;
        }
        {
            u8 *g1 = hero_us;
            if (S32(g1, 0x25CC) == 0xE && o == PTR(g1, 0xA54)) {
                return;
            }
        }
        F32(m, 0xF8) = func_00388A28(F32(v, 0x260) - F32(m, 0x10), F32(v, 0x264) - F32(m, 0x14));
        orbit_boss_fight_active_us = 1;
        orbit_boss_pick_goal(m);
        orbit_boss_snap_to_goal(m);
        orbit_boss_move_us(m);
        U8(v, 0x2B9) = 2;
        q0 = p;
        for (j = 0; j < 2; j++) {
            o = moby_array_base_daxx_us;
            o += *q0++ << 8;
            blast_pieces_spawn_us(o, D_L05_001D9B20, 0, 0.5f, 1.0f, 5.0f, 2.5f, 9.0f, 1.5f, 15.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x1010001);
            S32(o, 0x98) = 0;
            U16(o, 0x34) = (U16(o, 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(o, 1);
        }
        func_0039CBA0();
        func_0039C8A8(S32(v, 0x2C8), 1, 0x400);
        {
            u8 *h = player_bolts_us;
            u8 *g2 = hero_us;
            S32(g2, 0x2850) = S32(h, 8);
        }
        moby_set_state(m, 3, -1);
        break;
    case 3:
        if (moby_state_entered(m)) {
            class_sound_play(3, 4, m, 0x1A13);
            S16(v, 0x2B4) = 120;
        }
        if (func_003883C8(v + 0x2B4)) {
            hero_health_us[0] = hero_max_health_us[0];
            moby_set_state(m, 6, -1);
            U16(m, 0x34) |= 0x4000;
            break;
        }
        draw_callback_add(orbit_boss_warp_draw_us, m);
        break;
    case 6:
        if (moby_state_entered(m)) {
            if (U8(v, 0x2B8) >= 2) {
                class_sound_play(3, 0, m, 0x1A13);
            }
            U8(v, 0x2B9) = 1;
            S16(v, 0x2B4) = 120;
        }
        orbit_boss_move_us(m);
        if (U8(v, 0x2B8) < 2) {
            orbit_boss_pick_attack(m);
            break;
        }
        if (func_003883C8(v + 0x2B4)) {
            moby_set_state(m, 7, -1);
            break;
        }
        draw_callback_add(orbit_boss_warp_draw_us, m);
        break;
    case 7:
        if (moby_state_entered(m)) {
            S16(v, 0x2B4) = 0x14;
        }
        if (func_003883C8(v + 0x2B4)) {
            orbit_boss_pick_goal(m);
            orbit_boss_snap_to_goal(m);
            orbit_boss_move_us(m);
            U8(v, 0x2B9) = 2;
            moby_set_state(m, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(m)) {
            class_sound_play(3, 0, m, 0x1A13);
            S16(v, 0x2B4) = 120;
        }
        orbit_boss_move_us(m);
        if (func_003883C8(v + 0x2B4)) {
            orbit_boss_pick_attack(m);
            break;
        }
        draw_callback_add(orbit_boss_warp_draw_us, m);
        break;
    case 9:
        if (moby_state_entered(m)) {
            F32(v, 0x284) = 4.6f;
            F32(v, 0x290) = 22.0f;
            U8(v, 0x2BB) = 3;
            U8(v, 0x2BE) = 1;
            S16(v, 0x2B4) = 0x96;
            S32(v, 0x270) = 0;
        }
        orbit_boss_move_us(m);
        F32(v, 0x248) = -0.17453292f;
        F32(v, 0x1C8) = 0.17453292f;
        if (func_003883C8(v + 0x2B4)) {
            moby_set_state(m, 10, -1);
        }
        break;
    case 10:
        if (moby_state_entered(m)) {
            S16(v, 0x2B4) = 0x8C;
            class_sound_play(2, 4, m, 0x1A13);
        }
        orbit_boss_move_us(m);
        F32(v, 0x248) = 0.69813168f;
        F32(v, 0x1C8) = -0.69813168f;
        orbit_boss_beams_trace(m);
        draw_callback2_add(orbit_boss_beams_draw, m);
        if (func_003883C8(v + 0x2B4)) {
            if (U8(v, 0x2B8) >= 4) {
                moby_set_state(m, 11, -1);
            } else {
                U8(v, 0x2BE) = 0;
                orbit_boss_pick_goal(m);
                class_sounds_stop(2, m);
                moby_set_state(m, 6, -1);
            }
        }
        break;
    case 11:
        if (moby_state_entered(m)) {
            S16(v, 0x2B4) = 0x8C;
        }
        orbit_boss_move_us(m);
        F32(v, 0x248) = -0.17453292f;
        F32(v, 0x1C8) = 0.17453292f;
        orbit_boss_beams_trace(m);
        draw_callback2_add(orbit_boss_beams_draw, m);
        if (func_003883C8(v + 0x2B4)) {
            U8(v, 0x2BE) = 0;
            orbit_boss_pick_goal(m);
            class_sounds_stop(2, m);
            moby_set_state(m, 6, -1);
        }
        break;
    case 12:
        if (moby_state_entered(m)) {
            U8(v, 0x2BA) = func_0037E208(0, 1);
            switch (U8(v, 0x2BA)) {
            case 0:
                F32(v, 0x27C) = func_003893C8(F32(v, 0x278), 0.87266463f);
                U8(v, 0x2BB) = 2;
                break;
            case 1:
                F32(v, 0x27C) = func_00389380(F32(v, 0x278), 0.87266463f);
                U8(v, 0x2BB) = 1;
                break;
            }
            F32(v, 0x284) = 4.6f;
            F32(v, 0x290) = 22.0f;
            U8(v, 0x2BE) = 1;
            U8(v, 0x2BF) = 1;
            S16(v, 0x2B4) = 0xB4;
        }
        orbit_boss_move_us(m);
        if (func_003883C8(v + 0x2B4)) {
            switch (U8(v, 0x2BA)) {
            case 0:
                F32(v, 0x27C) = func_00389380(F32(v, 0x278), 1.0821041f);
                break;
            case 1:
                F32(v, 0x27C) = func_003893C8(F32(v, 0x278), 1.0821041f);
                break;
            }
            moby_set_state(m, 0xD, -1);
        }
        break;
    case 13:
        if (moby_state_entered(m)) {
            S16(v, 0x2B4) = 0xF0;
            class_sound_play(2, 4, m, 0x1A13);
        }
        orbit_boss_move_us(m);
        orbit_boss_beams_trace(m);
        draw_callback2_add(orbit_boss_beams_draw, m);
        if (func_003883C8(v + 0x2B4)) {
            U8(v, 0x2BE) = 0;
            U8(v, 0x2BF) = 0;
            orbit_boss_pick_goal(m);
            class_sounds_stop(2, m);
            moby_set_state(m, 0xE, -1);
        }
        break;
    case 14:
        if (moby_state_entered(m)) {
            S16(v, 0x2B4) = 0x4B;
        }
        orbit_boss_move_us(m);
        if (func_003883C8(v + 0x2B4)) {
            moby_set_state(m, 6, -1);
        }
        break;
    case 15:
        if (moby_state_entered(m)) {
            U8(v, 0x2BD) = func_0037E208(4, 6);
            S16(v, 0x2B4) = 120;
            U8(v, 0x2BC) = 0;
        }
        t = orbit_boss_joint_index(U8(v, 0x2BA), 0);
        f = F32(m, 0x2C);
        f = f * 0.0009765625f;
        func_003C4F30(m, 1, &t, mtx);
        func_003886E8(&v90, &mtx[3], f);
        if (S16(v, 0x2B4) < 6) {
            u8 *r;
            *(vu0_q *)&vE0 = *(vu0_q *)&v90;
            f = 3 - S16(v, 0x2B4) / 2;
            f = f * 0.8f;
            f = f + 1.5f;
            f *= func_0037E250(0.9f, 1.1f);
            func_003BF6A8(&vE0, 0.3f);
            r = particle_spawn_on_moby(&vE0, m, 0x30204080, -1, 0, 10, f * 210000.0f, 0.0f, 0, -1, 0.92f, func_0037E1D8(2) ? 0xD0 : 0x30, 0);
            if (r != 0) {
                r[2] = *teleporting_shooter_glow_texture_us[0];
            }
        }
        orbit_boss_move_us(m);
        if (func_003883C8(v + 0x2B4)) {
            u8 *r;
            func_003888C8(&v90, &v90, m + 0xC0);
            vec_add_ab(&v90, &v90, m + 0x10);
            *(vu0_q *)&vE0 = *(vu0_q *)(v + 0x140);
            if (dist2_xy(&vE0, &orbit_boss_arena_center_us) > 118.80999f) {
                vec_sub_ab(&vF0, &vE0, &orbit_boss_arena_center_us);
                vF0.z = 0.0f;
                func_00388830(&vF0, &vF0, 10.9f);
                vec_add_ab(&vE0, &orbit_boss_arena_center_us, &vF0);
            }
            r = moby_group_find_near_point(m, &vE0);
            if (r != 0) {
                vE0.z = F32(r, 0x18) + 0.2f;
            } else {
                vE0.z = 32.35f;
            }
            lobbed_shot_spawn(m, &v90, &vE0, (s32)r, 0x3C, 1, U8(v, 0x44));
            class_sound_play(1, 0, m, 0x1A13);
            if (U8(v, 0x2BC) >= U8(v, 0x2BD)) {
                moby_set_state(m, 0x10, -1);
            } else {
                U8(v, 0x2BC)++;
                S16(v, 0x2B4) = 0x1E;
                U8(v, 0x2BA) ^= 1;
            }
        }
        break;
    case 16:
        if (moby_state_entered(m)) {
            S16(v, 0x2B4) = 0x3C;
        }
        orbit_boss_move_us(m);
        if (func_003883C8(v + 0x2B4)) {
            moby_set_state(m, 6, -1);
        }
        break;
    case 17:
        if (moby_state_entered(m)) {
            F32(v, 0x27C) = 0.0f;
            S16(v, 0x2B4) = 0x87;
            class_sound_play(5, 0, m, 0x1A13);
        }
        if (S16(v, 0x2B4) % 6 == 0) {
            fire_bursts_near_moby(m, 2.0f, 3.0f, 1.5f, F32(m, 0x2C) / F32(PTR(m, 0x24), 0x24), 5, 0xFF, 2);
            if (S16(v, 0x2B4) % 42 == 0) {
                u8 *e = camera_position_l05_us;
                F32(e, 0x11A0) = 1.0f;
                S32(e, 0x11A8) = 0x1E;
                S32(e, 0x11AC) = 0;
                class_sound_play(5, 0, m, 0x1A13);
            }
        }
        orbit_boss_move_us(m);
        F32(m, 0x18) -= 0.5f;
        if (func_003883C8(v + 0x2B4)) {
            moby_set_state(m, 0x12, -1);
        }
        break;
    case 18:
        if (moby_state_entered(m)) {
            S32(v, 0x29C) = 0;
            S16(v, 0x2B4) = 0x1E;
            class_sound_play(5, 0, m, 0x1A13);
        }
        if (S16(v, 0x2B4) % 6 == 0) {
            fire_bursts_near_moby(m, 0.0f, 3.0f, 1.7f, F32(m, 0x2C) / F32(PTR(m, 0x24), 0x24), 5, 0xFF, 2);
        }
        orbit_boss_move_us(m);
        F32(m, 0x18) -= 0.25f;
        if (func_003883C8(v + 0x2B4)) {
            moby_set_state(m, 0x13, -1);
            break;
        }
        draw_callback2_add(orbit_boss_death_glow_draw, m);
        break;
    case 19:
        if (moby_state_entered(m)) {
            S32(v, 0x29C) = 0;
            S16(v, 0x2B4) = 0x50;
            F32(v, 0x298) = func_0037E2A8();
            U8(v, 0x2C1) = 1;
            class_sound_play(5, 0, m, 0x1A13);
        }
        if (S16(v, 0x2B4) % 6 == 0) {
            fire_bursts_near_moby(m, 0.0f, 5.0f, 2.0f, F32(m, 0x2C) / F32(PTR(m, 0x24), 0x24), 5, 0xFF, 2);
        }
        if (func_003883C8(v + 0x2B4)) {
            moby_set_state(m, 0x15, -1);
            break;
        }
        S32(m, 0x98) = 0;
        U16(m, 0x34) = (U16(m, 0x34) | 0x41) & ~0x1000;
        moby_sounds_stop(m, 1);
        draw_callback2_add(orbit_boss_death_flash_draw, m);
        if (U8(v, 0x2C1) != 0) {
            func_L01_0044ED60(m, 0x3FFF, &D_L05_001D66B0_003AE190, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            {
                u8 *e = camera_position_l05_us;
                F32(e, 0x40) = 0.15f;
                S32(e, 0x48) = 0x1E;
                S32(e, 0x2C) = 0;
            }
            func_00388830(&mtx[0], m + 0xE0, 1.0f);
            vec_add_ab(&v90, m + 0x10, &mtx[0]);
            func_L01_0032FE90_003AE190(&v90, 0, 0x19, 0, 0x28, 0x19, 0x23, 1, 1.5f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            U8(v, 0x2C1) = 0;
        }
        break;
    case 21:
        music_request_track(0, S32(v, 0x2CC));
        moby_killed_us(m, 0, 3);
        progress_flag_set(U8(m, 0xB0));
        {
            u8 *a = cuboids_us + (S32(v, 0x2C4) << 7);
            checkpoint_save(a + 0x30, a + 0x70);
        }
        orbit_boss_fight_active_us = 0;
        {
            u8 *b;
            ids = ((OrbitBossLinkedMobys *)v)->ids;
            b = moby_array_base_daxx_us + (ids[2] << 8);
            U16(b, 0x34) &= ~0x41;
            U16(b, 0x34) |= U16(PTR(b, 0x24), 0x44) & 0x1000;
            S32(b, 0x98) = S32(PTR(b, 0x24), 0x10);
        }
        class_sound_play(5, 0, m, 0x1A13);
        func_003BD360(m);
        break;
    }
}
/* localdecomp:end func_L05_003AE190 */
