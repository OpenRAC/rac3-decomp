#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L07_00334E18 */
typedef struct ArenaChallengeVars {
    u8 pad0[0x80];
    u8 unk_80[0x30];
    u8 unk_B0;
    u8 unk_B1;
    u8 padB2[2];
    s16 unk_B4;
} ArenaChallengeVars;

extern struct ArenaRouletteWeapons arena_roulette_weapons_us[];
extern struct AnnihilationItemTable annihilation_item_table_us[];
extern u8 item_weapon_rows_us[];
extern void func_L01_0047C800_00334E18(void);
extern void hud_weapon_icon_set(s32, s32);
extern void hud_weapon_ammo_text_us(s32, s32);
extern void hud_weapon_xp_update(s32);
extern void hud_weapon_show(s32);

/* Shows the weapon HUD for roulette: the current weapon's icon, shots left and XP, and the next
   weapon's icon. */
void arena_roulette_hud_update_us(struct Moby *moby) {
    ArenaChallengeVars *s = moby->pvar;
    struct ArenaRouletteWeapons *row;
    struct AnnihilationItemTable *gun;

    func_L01_0047C800_00334E18();
    row = &arena_roulette_weapons_us[s->unk_B0];
    gun = &annihilation_item_table_us[item_weapon_rows_us[row->idx]];
    hud_weapon_icon_set(gun->icon, 0);
    hud_weapon_ammo_text_us(s->unk_B4, 0);
    hud_weapon_xp_update(row->idx);
    hud_weapon_show(10);
    s = (ArenaChallengeVars *)((u8 *)s + s->unk_B1);
    row = &arena_roulette_weapons_us[s->unk_80[0]];
    gun = &annihilation_item_table_us[item_weapon_rows_us[row->idx]];
    hud_weapon_icon_set(gun->icon, 1);
}
/* localdecomp:end func_L07_00334E18 */
