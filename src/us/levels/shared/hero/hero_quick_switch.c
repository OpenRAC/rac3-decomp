#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00507738 (src/levels/shared/L01_005063E8.c) */
typedef struct {
    u8 x0;
    u8 p1[0x89];
    u16 x8A;
    u8 p8C[0x64];
} WeaponDef;
extern u8 hero_us[];
extern u8 hero_us[];
extern s32 level_current_us;
extern u8 hero_us[];
extern u8 hero_us[];
extern s32 play_time_ticks_us;
extern s32 level_current_us;
extern u8 hero_us[];
typedef struct {
    u8 pad0[0x10];
    s32 arr[1];
} S_503760;
extern S_503760 player_bolts_us;

/* localdecomp:start func_L01_005037C0 */
typedef struct {
    u8 pad0[0x1228];
    s32 held_item; /* 9 the wrench */
    u8 pad122C[0x25F8 - 0x122C];
    s32 hand_item_request;
    u8 pad25FC[0x2880 - 0x25FC];
    s16 quick_switch_tap[2];
    u8 pad2884[0x28C0 - 0x2884];
    u8 quick_switch_request;
} HeroQuickSwitch;
typedef struct {
    u8 pad0[0x174];
    u16 quick_switches;
    u8 pad176[2];
    u32 quick_switch_time;
    u32 quick_switch_levels; /* a bit per level, and bit 31 */
} QuickSwitchRecord;
extern u8 hero_us[];
extern S_503760 player_bolts_us;
extern s32 item_ammo_us[];
extern u8 item_weapon_rows_us[];
extern WeaponDef weapon_table_l01_us[];
extern QuickSwitchRecord usage_records_us;
extern s32 play_time_ticks_us;
extern s32 equipped_gun_us;
extern s32 level_current_us;
extern s32 item_ammo_owner(s32 arg0);
extern void recent_guns_rotate(s32 n);

/* hero_quick_switch: from the wrench to the equipped gun; otherwise turns the recent guns round
   among the first three until a gun with ammo leads, and asks to switch to it */
void hero_quick_switch_us(void) {
    s32 gun;
    s32 first;
    u32 time;

    if (((HeroQuickSwitch *)hero_us)->quick_switch_request == 0) {
        return;
    }
    ((HeroQuickSwitch *)hero_us)->quick_switch_request = 0;
    if (((HeroQuickSwitch *)hero_us)->held_item != 9) {
        first = player_bolts_us.arr[0];
        do {
            recent_guns_rotate(3);
            gun = player_bolts_us.arr[0];
            /* rounds left, or a gun that uses none */
            if (item_ammo_us[gun] != 0) {
                break;
            }
            if ((weapon_table_l01_us + item_weapon_rows_us[gun])->x8A == 0) {
                break;
            }
        } while (gun != first);
    } else {
        gun = item_ammo_owner(equipped_gun_us);
    }
    if (((HeroQuickSwitch *)hero_us)->held_item == gun) {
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
    ((HeroQuickSwitch *)hero_us)->hand_item_request = gun;
    ((HeroQuickSwitch *)hero_us)->quick_switch_tap[0] = 0;
    ((HeroQuickSwitch *)hero_us)->quick_switch_tap[1] = 0;
}
/* localdecomp:end func_L01_005037C0 */
