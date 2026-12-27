#include "common.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* The last four instruction and padding pairs extend through 0029AEA7. */
LINKER_REMNANT("asm/mp_core/remnants", func_0029ADF0);

/* localdecomp:start mp_moby_team */
typedef struct {
    u8 pad00[4];
    s16 classId;
    u8 pad06[0x80 - 6];
} TeamClass;
/* Small data: retail takes its address with one la (docs/build/globals.md). */
extern struct MpHero *mp_team_players[8] __attribute__((section(".sdata")));
extern TeamClass mp_team_classes[16];

/* The team of a moby: fixed for seven classes, else the player who owns it (or its parent), else
   the index of its class in the class table, else 0xFF. */
/*
 * Return the moby's fixed team or look up the moby and its parent among the players and team
 * classes. Return 0xFF if neither has a match.
 */
s32 mp_moby_team(struct Moby *moby) {
    s32 playerIndex;
    s32 teamIndex;
    struct MpHero *player;

    switch (moby->oclass) {
    case 0x1095:
        return 1;
    case 0x108E:
    case 0x108F:
    case 0x1090:
        return 5;
    case 0x1087:
        return 2;
    case 0x1097:
        return 3;
    case 0x108C:
        return 4;
    case 0x1099:
        return 6;
    case 0x10A4:
        return 7;
    }
    for (playerIndex = 0; playerIndex < 8; playerIndex++) {
        player = mp_team_players[playerIndex];
        if (player == 0) {
            continue;
        }
        if (moby == player->item_moby) {
            return player->item_in_hand;
        }
        if (moby->parent == 0) {
            continue;
        }
        if (moby->parent == player->item_moby) {
            return player->item_in_hand;
        }
    }
    for (teamIndex = 0; teamIndex < 16; teamIndex++) {
        if (moby->oclass == mp_team_classes[teamIndex].classId) {
            return teamIndex;
        }
        if (moby->parent != 0 && moby->parent->oclass == mp_team_classes[teamIndex].classId) {
            return teamIndex;
        }
    }
    return 0xFF;
}
/* localdecomp:end mp_moby_team */
