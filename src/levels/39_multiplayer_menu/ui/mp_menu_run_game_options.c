#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L39_00687508 */
void mp_rules_load(void *, s32, s32, s32, u32, u8, u32, u32, u32, u32, u32, u32, u32, u32, u32);
void mp_rules_store(void *s, u32 *p1, u8 *p2, u32 *p3, u32 *p4, u32 *p5,
                       u32 *p6, u32 *p7, u32 *p8, u32 *p9, u32 *p10, u32 *p11);
extern void mp_menu_run_overlay(void *, s32);

/*
 * Opens the options of the game and writes the chosen ones back. Opens screen 13, the extra game
 * options page (object), with the values a2 to a4 and the twelve option values pointed to by p5 to
 * p15, runs it, and then writes the values it left back through the same pointers
 * (`mp_rules_store`). Returns 0.
 */
s32 mp_menu_run_game_options(struct MpMenuManager *manager, s32 a1, s32 rule_set, s32 map, s32 mode, u32 *no_vehicles, u8 *nodes, u32 *kill_limit,
                      u32 *teams, u32 *player_names, u32 *style, u32 *capture_limit, u32 *base_defenses, u32 *unlimited_ammo, u32 *spawn_with_weapons, u32 *charge_boots)
{
    void *screen = manager->screens[13];

    if (screen != 0) {
        mp_rules_load(screen, rule_set, map, mode, *no_vehicles, *nodes, *kill_limit, *teams, *player_names, *style, *capture_limit, *base_defenses, *unlimited_ammo, *spawn_with_weapons, *charge_boots);
        mp_menu_run_overlay(manager, 0xD);
        mp_rules_store(screen, no_vehicles, nodes, kill_limit, teams, player_names, style, capture_limit, base_defenses, unlimited_ammo, spawn_with_weapons, charge_boots);
    }
    return 0;
}
/* localdecomp:end func_L39_00687508 */

/* localdecomp:start func_L39_00687640 */
extern void mp_match_rules_load(void *, s32, s32, s32, s32, s32, s32, s32, u8, u8, u8, u8, u8);

/*
 * Opens the rules of the match with the given values. Opens screen 39, the Capture the Flag
 * options page (object), with the given settings (`mp_match_rules_load`) and runs it.
 */
void mp_menu_run_ctf_options(struct MpMenuManager *manager, s32 mode, s32 minutes, s32 kill_limit, s32 nodes, s32 captures, s32 style, s32 weapons, u8 charge_boots, u8 spawn_with_weapons, u8 base_defenses, u8 unlimited_ammo, u8 teams) {
    struct MpScreen *screen = manager->screens[39];
    if (screen != 0) {
        mp_match_rules_load(screen, mode, minutes, kill_limit, nodes, captures, style, weapons, charge_boots, spawn_with_weapons, base_defenses, unlimited_ammo, teams);
        mp_menu_run_overlay(manager, 0x27);
    }
}
/* localdecomp:end func_L39_00687640 */
