#include "common.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L20_003D4708 */
typedef struct {
    u8 pad[0x2850];
    s32 w2850;
} Hero2850;

extern s32 final_boss_init_us(void *);
extern s32 item_machine_request_item(void *, s32);
extern void final_boss_place_arms(void *);
extern s32 func_L01_0044FCD0(void *, void *, s32, s32, s32);
extern void func_0039FE80(s32, s32, void *);
extern void enemy_group_alert_same_class(void *);
extern void func_003BF4F8(void *, void *);
extern s32 func_0037E1D8(s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern Hero2850 hero_us;
extern u8 *moby_list_head_final_boss_us;
__asm__(".extern D_L20_001E02A8, 16");
extern s32 final_boss_death_count_snapshot_us;
__asm__(".extern D_L20_001E2698, 16");
extern s32 final_boss_hero_death_count_us;
__asm__(".extern D_L20_001D67A8, 16");
extern s32 final_boss_phase_two_started_us;
extern u8 D_L20_001DEBF0_003D4708;
extern u8 D_L20_001DEBF4_003D4708;
extern u8 final_boss_trail_axis_length;

/* Per-frame update of an enemy with a health counter: advances its phase thresholds, handles hits
 * with func_L01_0044FCD0 (probably enemy_take_hit) and a sound, flips to an anim and state when the
 * hero is dead, and updates its enemy roster entry and a bar; returns 0. */
s32 final_l20_boss_upkeep(u8 *obj) {
    u8 *p = *(u8 **)(obj + 0x68);
    u8 *o;
    s32 saved;

    if (obj[0x20] == 0) {
        if (final_boss_init_us(obj) != 0) {
            return 1;
        }
    }
    if (700.0f <= fabs_asm(*(f32 *)(p + 0x30) - (f32)*(s32 *)(p + 0x650))) {
        for (o = moby_list_head_final_boss_us; o != 0; o = *(u8 **)(o + 0x28)) {
            if (*(s16 *)(o + 0xAA) == 0x1941) {
                item_machine_request_item(o, 0);
            }
        }
        *(s32 *)(p + 0x650) = (s32)*(f32 *)(p + 0x30);
    }
    if (*(f32 *)(p + 0x30) < (f32)*(s32 *)(p + 0x620)) {
        if (*(s32 *)(p + 0x5CC) < 2) {
            final_boss_phase_two_started_us = 1;
            *(s32 *)(p + 0x638) = 1;
            *(s32 *)(p + 0x5CC) = 2;
        }
    }
    if (*(f32 *)(p + 0x30) < (f32)*(s32 *)(p + 0x624)) {
        if (*(s32 *)(p + 0x5CC) != 3) {
            *(s32 *)(p + 0x5CC) = 3;
        }
    }
    if (*(f32 *)(p + 0x30) < (f32)*(s32 *)(p + 0x628)) {
        if (*(s32 *)(p + 0x5CC) != 4) {
            *(s32 *)(p + 0x5CC) = 4;
        }
    }
    final_boss_place_arms(obj);
    saved = (s32)*(f32 *)(p + 0x30);
    if (func_L01_0044FCD0(obj, p + 0x160, 0, 0, 0) != 0) {
        if (*(s32 *)(p + 0x664) == 0) {
            *(s32 *)(p + 0x664) = 0x78;
            func_0039FE80(7, 0, obj);
        }
        enemy_group_alert_same_class(obj);
    }
    if (*(f32 *)(p + 0x30) < (f32)saved) {
        p[0x167] = D_L20_001DEBF0_003D4708;
        p[0x168] = D_L20_001DEBF4_003D4708;
        p[0x169] = final_boss_trail_axis_length;
        func_003BF4F8(obj, p + 0x160);
    }
    if (final_boss_death_count_snapshot_us == final_boss_hero_death_count_us && hero_us.w2850 <= 0) {
        final_boss_hero_death_count_us = final_boss_death_count_snapshot_us + 1;
    }
    if (hero_us.w2850 <= 0) {
        if (obj[0x95] != 4 && obj[0x20] != 5 && obj[0x20] != 6) {
            if (func_0037E1D8(2) != 0) {
                if (obj[0x43] != 3) {
                    func_003BE4F0(obj, 3, 0, 7);
                }
            } else {
                if (obj[0x43] != 4) {
                    func_003BE4F0(obj, 4, 0, 7);
                }
            }
            moby_set_state(obj, 0x1F, 4);
        }
    }
    if (p[0x5F] != 0) {
        enemy_roster_add(obj, 5);
        if (obj[0x95] == 0) {
            enemy_find_target(obj, *(s32 *)(p + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(p + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(obj, *(s32 *)(p + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(p + 0x2CC), 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(obj, 3);
        if (obj[0x95] == 0) {
            enemy_find_target(obj, *(s32 *)(p + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(p + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(obj, *(s32 *)(p + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(p + 0x2CC), 10.0f, 1.0f);
        }
    }
    hud_l01_health_gauge_show(5, 0, *(f32 *)(p + 0x30) / (f32)*(s16 *)(p + 0x34));
    return 0;
}
/* localdecomp:end func_L20_003D4708 */
