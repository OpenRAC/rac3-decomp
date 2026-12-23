#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_00359FE0 (src/levels/24_insomniac_museum/L24_00359248.c): 12 -> 15 */
extern void moby_set_state(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* localdecomp:start func_L24_00358F08 */
extern u8 D_L24_001E2200_00358F08[];
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void hover_enemy_init(void *);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern void hover_enemy_end_charge(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void moby_killed_us(void *, s32, s32);
extern void func_003C2880(void *);
extern s32 func_L01_0044FCD0(void *, void *, s32, s32, s32);
extern void hover_enemy_alert_group(u8 *);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern f32 hover_enemy_search_radius(void *);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Updates an enemy moby: wakes when the hero is near, handles falling damage, hit reaction (state
 * 0xC, anim 4) and death via moby_killed, takes hits with func_L01_0044FCD0 (probably
 * enemy_take_hit), and registers itself with the enemy roster and target finder. */
void hover_enemy_common_update(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 0x68);
    if (a0[0x31] != 0) {
        if (vec_distance_squared(D_L24_001E2200_00358F08, a0 + 0x10) < 576.0f) {
            moby_ground_probe(a0);
            a0[0x6F] = 0x16;
        }
    }
    if (a0[0x95] == 0 && a0[0x20] == 0) {
        hover_enemy_init(a0);
    }
    if (*(f32 *)(a0 + 0x18) <= *(f32 *)(p + 0xB0)) {
        damage_queue_add_unpushed(a0, a0, 0x10000, a0 + 0x10, (f32)*(s16 *)(p + 0x34));
    }
    if (a0[0xBC] != 0 && a0[0x95] != 5 && 0.0f < *(f32 *)(p + 0x30)) {
        hover_enemy_end_charge(a0, 0);
        moby_set_state(a0, 0xC, 5);
        if (a0[0x43] != 4) {
            func_003C3A10(a0, 4, 0, 0xF);
        }
        *(f32 *)(a0 + 0x48) = 0.75f;
    }
    if (p[0x5E] != 0) {
        moby_killed_us(a0, 0, 3);
        func_003C2880(a0);
        return;
    }
    if (func_L01_0044FCD0(a0, p + 0x70, 0, 0, 0) != 0) {
        hover_enemy_alert_group(a0);
        hover_enemy_end_charge(a0, 1);
    }
    enemy_infection_update_us(a0, p + 0x30, 0);
    if (p[0x5F] != 0) {
        enemy_roster_add(a0, 5);
        enemy_find_target(a0, *(s32 *)(p + 0x180), 0, 0, 0, 0, 3, 0, 0, 0, hover_enemy_search_radius(a0), 10.0f, 1.0f);
    } else {
        enemy_roster_add(a0, 3);
        enemy_find_target(a0, *(s32 *)(p + 0x180), 0, 0, 0, 0, 1, 0, 0, 0, hover_enemy_search_radius(a0), 10.0f, 1.0f);
    }
}
/* localdecomp:end func_L24_00358F08 */
