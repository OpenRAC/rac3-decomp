#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/enemies/final_l20_boss_upkeep.h"

typedef struct {
    u8 pad[0x2850];
    s32 w2850;
} Hero2850;

/* localdecomp:start func_L20_003D61B8 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_003D4708.c */
#include "vu0.h"


extern s32 final_boss_init(void *);
extern s32 item_machine_request_item(void *, s32);
extern void final_boss_place_arms(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void enemy_group_alert_same_class(void *);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 rand_below(s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern Hero2850 hero;
extern u8 *moby_list_head;
__asm__(".extern D_L20_001E02A8, 16");
extern s32 final_boss_death_count_snapshot;
__asm__(".extern D_L20_001E2698, 16");
extern s32 final_boss_hero_death_count;
__asm__(".extern D_L20_001D67A8, 16");
extern s32 final_boss_phase_two_started;
extern u8 D_L20_001DEBB0;
extern u8 D_L20_001DEBB4;
extern u8 D_L20_001DEBB8;

/* Per-frame upkeep for the final boss; returns 1 if setup asked for it to be removed. Advances
   the fight phase as health drops, handles damage and its reaction, counts a hero death, picks a
   flinch or idle animation, seeks a target and updates the health bar. */
s32 final_l20_boss_upkeep(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *other;
    s32 health_before_hit;

    if (moby[0x20] == 0) {
        if (final_boss_init(moby) != 0) {
            return 1;
        }
    }
    if (700.0f <= fabs_asm(*(f32 *)(pvars + 0x30) - (f32)*(s32 *)(pvars + 0x650))) {
        for (other = moby_list_head; other != 0; other = *(u8 **)(other + 0x28)) {
            if (*(s16 *)(other + 0xAA) == 0x1941) {
                item_machine_request_item(other, 0);
            }
        }
        *(s32 *)(pvars + 0x650) = (s32)*(f32 *)(pvars + 0x30);
    }
    if (*(f32 *)(pvars + 0x30) < (f32)*(s32 *)(pvars + 0x620)) {
        if (*(s32 *)(pvars + 0x5CC) < 2) {
            final_boss_phase_two_started = 1;
            *(s32 *)(pvars + 0x638) = 1;
            *(s32 *)(pvars + 0x5CC) = 2;
        }
    }
    if (*(f32 *)(pvars + 0x30) < (f32)*(s32 *)(pvars + 0x624)) {
        if (*(s32 *)(pvars + 0x5CC) != 3) {
            *(s32 *)(pvars + 0x5CC) = 3;
        }
    }
    if (*(f32 *)(pvars + 0x30) < (f32)*(s32 *)(pvars + 0x628)) {
        if (*(s32 *)(pvars + 0x5CC) != 4) {
            *(s32 *)(pvars + 0x5CC) = 4;
        }
    }
    final_boss_place_arms(moby);
    health_before_hit = (s32)*(f32 *)(pvars + 0x30);
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
        if (*(s32 *)(pvars + 0x664) == 0) {
            *(s32 *)(pvars + 0x664) = 100;
            moby_play_sound(7, 0, moby);
        }
        enemy_group_alert_same_class(moby);
    }
    if (*(f32 *)(pvars + 0x30) < (f32)health_before_hit) {
        pvars[0x167] = D_L20_001DEBB0;
        pvars[0x168] = D_L20_001DEBB4;
        pvars[0x169] = D_L20_001DEBB8;
        moby_hit_flash_start_front(moby, pvars + 0x160);
    }
    if (final_boss_death_count_snapshot == final_boss_hero_death_count && hero.w2850 <= 0) {
        final_boss_hero_death_count = final_boss_death_count_snapshot + 1;
    }
    if (hero.w2850 <= 0) {
        if (moby[0x95] != 4 && moby[0x20] != 5 && moby[0x20] != 6) {
            if (rand_below(2) != 0) {
                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, 6);
                }
            } else {
                if (moby[0x43] != 4) {
                    moby_anim_blend(moby, 4, 0, 6);
                }
            }
            moby_set_state(moby, 0x1F, 4);
        }
    }
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    }
    hud_l01_health_gauge_show(5, 0, *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34));
    return 0;
}
/* localdecomp:end func_L20_003D61B8 */
