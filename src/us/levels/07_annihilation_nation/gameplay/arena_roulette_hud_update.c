#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_00335558 (src/levels/07_annihilation_nation/L07_00334B68.c) */
/* localdecomp:start func_L07_00334E18 */
typedef struct ArenaChallengeVars {
    u8 pad0[0x80];
    u8 f80[0x30];
    u8 bB0;
    u8 bB1;
    u8 padB2[2];
    s16 hB4;
} ArenaChallengeVars;
typedef struct ArenaChallengeMoby {
    u8 pad0[0x68];
    ArenaChallengeVars *f68;
} ArenaChallengeMoby;
typedef struct ArenaRouletteWeapon {
    s32 w0;
    s32 w4;
} ArenaRouletteWeapon;
typedef struct ArenaItemIconRow {
    u8 pad0[0x38];
    u16 icon;
    u8 pad1[0xF0 - 0x3A];
} ArenaItemIconRow;

extern ArenaRouletteWeapon arena_roulette_weapons_us[];
extern ArenaItemIconRow annihilation_item_table_us[];
extern u8 item_weapon_rows_us[];
extern void func_L01_0047C800_00334E18(void);
extern void hud_weapon_icon_set(s32, s32);
extern void hud_weapon_ammo_text_us(s32, s32);
extern void hud_weapon_xp_update(s32);
extern void hud_weapon_show(s32);

void arena_roulette_hud_update_us(ArenaChallengeMoby *arg0) {
    ArenaChallengeVars *s = arg0->f68;
    ArenaRouletteWeapon *row;
    ArenaItemIconRow *gun;

    func_L01_0047C800_00334E18();
    row = &arena_roulette_weapons_us[s->bB0];
    gun = &annihilation_item_table_us[item_weapon_rows_us[row->w0]];
    hud_weapon_icon_set(gun->icon, 0);
    hud_weapon_ammo_text_us(s->hB4, 0);
    hud_weapon_xp_update(row->w0);
    hud_weapon_show(10);
    s = (ArenaChallengeVars *)((u8 *)s + s->bB1);
    row = &arena_roulette_weapons_us[s->f80[0]];
    gun = &annihilation_item_table_us[item_weapon_rows_us[row->w0]];
    hud_weapon_icon_set(gun->icon, 1);
}
/* localdecomp:end func_L07_00334E18 */
