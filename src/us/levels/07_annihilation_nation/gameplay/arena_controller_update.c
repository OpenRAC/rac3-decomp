#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_0032EE68 */
typedef struct {
    s32 w[0x1F];
    u16 unk_7C;
    u8 pad7E[0x20];
    u8 unk_9E;
    u8 index;
    u8 padA0[8];
    u8 result;
    u8 padA9;
    u8 unk_AA;
} St_0032EE68;
typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 pad2[14];
} Row;

extern f32 annihilation_screen_fade_us;
extern f32 D_001DED50_sda;
__asm__(".extern D_001DED50_sda, 4");
extern struct Hero hero_us;
extern u8 *D_L07_001DF41C_0032EE68;
extern u16 D_001A7466[];
extern f32 pickup_radius_us[];
extern u8 D_L07_002B0D40_0032EE68[];
extern void arena_controller_init(void *);
extern void arena_challenge_rules_update_us(void *);
extern void level_chunk_load(s32, s32);
extern void arena_challenge_intro(void *);
extern void hud_bolts_resume(void);
extern void hud_health_resume(void);
extern void hud_weapon_resume(void);
extern void hero_change_state_us(s32, s32);
extern void arena_challenge_begin(void *);
extern void arena_obstacles_set_for_round_us(void *);
extern void arena_items_dispense_us(void *);
extern void arena_wave_spawn(void *);
extern void arena_boss_spawn(void *);
extern void moby_set_state(void *, s32, s32);
extern void arena_share_all_group_tokens(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_to_positive(f32);
extern s32 enemy_spawner_is_open(void *);
extern f32 angle_between_us(f32, f32);
extern s32 arena_obstacles_unsettled(void *);
extern s32 arena_spawners_busy(void *);
extern s32 arena_enemies_alive(void *);
extern void arena_round_setup_us(void *);
extern void arena_announce_win_us(void *);
extern void arena_challenge_end(void *);
extern s32 moby_is_triggered(void *);
extern void arena_challenge_cleanup(void *);

/* Steps a controller moby's state machine: state 2 fades a global value up by 0.08 and state 3
 * fades it down, then calls the setup functions and hero_change_state(0, 1). States 4 and 5 set up
 * and run the level scene, including hero distance checks. */
void arena_controller_update_us(struct Moby *a) {
    St_0032EE68 *s;
    f32 ang;
    f32 d;
    s32 k;
    s32 idx;

    if (a->state == 0) {
        arena_controller_init(a);
    }
    arena_challenge_rules_update_us(a);
    s = a->pvar;
    switch (a->state) {
    case 1:
        break;
    case 2:
        if (annihilation_screen_fade_us < 1.0f) {
            D_001DED50_sda = annihilation_screen_fade_us + 0.08f;
        } else {
            annihilation_screen_fade_us = 1.0f;
            level_chunk_load(1, 0);
            arena_challenge_intro(a);
        }
        break;
    case 3:
        D_001DED50_sda = annihilation_screen_fade_us - 0.08f;
        if (D_001DED50_sda <= 0.0f) {
            D_001DED50_sda = 0.0f;
            hud_bolts_resume();
            hud_health_resume();
            hud_weapon_resume();
            hero_change_state_us(0, 1);
            arena_challenge_begin(a);
        }
        break;
    case 4:
        arena_obstacles_set_for_round_us(a);
        arena_items_dispense_us(a);
        arena_wave_spawn(a);
        arena_boss_spawn(a);
        moby_set_state(a, 5, -1);
        break;
    case 5:
        a->state_time = a->state_time + 1;
        if (a->state_time >= 0x1F) {
            arena_share_all_group_tokens(a);
            a->state_time = 0;
        }
        d = vec_distance_squared(&hero_us.pos, &a->position);
        if (d > 576.0f && d < 615.04f) {
            struct Hero *hero = &hero_us;
            ang = fast_atan2_us(hero->pos.x - a->position.x, hero->pos.y - a->position.y);
            k = (s32)(angle_to_positive(angle_add_us(ang, 0.3926991f)) / 0.3926991f) >> 1;
            if ((k & 3) != 2) {
                if (k < 7) {
                    idx = k - (k >= 3);
                } else {
                    idx = k - 2;
                }
                if (enemy_spawner_is_open(D_L07_001DF41C_0032EE68 + (s->w[idx] << 8)) != 0) {
                    if (angle_between_us(ang, (f32)k * 0.785398f) < DEG_TO_RAD(7.0f)) {
                        D_001A7466[0] = s->unk_7C;
                    }
                }
            }
        }
        if (arena_obstacles_unsettled(a) != 0) {
            break;
        }
        if (arena_spawners_busy(a) != 0) {
            break;
        }
        moby_set_state(a, 6, -1);
        break;
    case 6:
        a->state_time = a->state_time + 1;
        if (a->state_time >= 0x1F) {
            arena_share_all_group_tokens(a);
            a->state_time = 0;
        }
        if (arena_enemies_alive(a) != 0) {
            break;
        }
        moby_set_state(a, 7, -1);
        break;
    case 7:
        if (s->index < ((Row *)((s->unk_9E << 4) + D_L07_002B0D40_0032EE68))->unk_00 - 1) {
            arena_round_setup_us(a);
            moby_set_state(a, 4, -1);
            break;
        }
        if (s->unk_AA == 0) {
            arena_announce_win_us(a);
        }
        s->result = 0;
        arena_challenge_end(a);
        break;
    case 8:
        pickup_radius_us[0] = 200.0f;
        if (moby_is_triggered(a) != 0) {
            arena_challenge_cleanup(a);
            moby_set_state(a, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L07_0032EE68 */
