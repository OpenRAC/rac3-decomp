#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"

extern struct Hero hero_us;
extern s32 level_current_us;
extern s32 play_time_ticks_us;
extern struct PlayerBolts player_bolts_us;

/* localdecomp:start func_L01_005037C0 */
extern s32 item_ammo_us[];
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern QuickSwitchRecord usage_records_us;
extern s32 equipped_gun_us;
extern s32 item_ammo_owner(s32 arg0);
extern void recent_guns_rotate(s32 n);

/*
 * From the wrench to the equipped gun; otherwise turns the recent guns round among the first three
 * until a gun with ammo leads, and asks to switch to it.
 */
void hero_quick_switch_us(void) {
    s32 gun;
    s32 first;
    u32 time;

    if (hero_us.quick_switch_pending == 0) {
        return;
    }
    hero_us.quick_switch_pending = 0;
    if (hero_us.item_slots[0].item != 9) {
        first = player_bolts_us.gun;
        do {
            recent_guns_rotate(3);
            gun = player_bolts_us.gun;
            /* rounds left, or a gun that uses none */
            if (item_ammo_us[gun] != 0) {
                break;
            }
            if ((weapon_table_l01_us + item_weapon_rows_us[gun])->max_ammo == 0) {
                break;
            }
        } while (gun != first);
    } else {
        gun = item_ammo_owner(equipped_gun_us);
    }
    if (hero_us.item_slots[0].item == gun) {
        return;
    }
    if (usage_records_us.quick_switches < 0xFFFF) {
        usage_records_us.quick_switches++;
    }
    time = play_time_ticks_us;
    if (usage_records_us.quick_switch_time < time) {
        usage_records_us.quick_switch_time = time;
    }
    usage_records_us.quick_switch_levels |= 1 << level_current_us;
    usage_records_us.quick_switch_levels |= 0x80000000;
    hero_us.pending_item_0 = gun;
    hero_us.quick_switch_tap = 0;
    hero_us.quick_switch_tapped = 0;
}
/* localdecomp:end func_L01_005037C0 */
