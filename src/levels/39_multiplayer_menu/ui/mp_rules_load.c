#include "common.h"
#include "names/levels/level_39.h"


/* localdecomp:start func_L39_0069D1F8 */
typedef struct {
    u8 pad[0x2A8];
    s32 ruleSet, gameMode, noVehicles, teams, playerNames, style, baseDefenses, unlimitedAmmo, spawnWithWeapons, chargeBoots, mapIndex, captureLimit, killLimit;
    u8 nodes;
} RulesScreen;

/* Cache the caller's map and match rules for the options overlay. */
void mp_rules_load(RulesScreen *screen, s32 ruleSet, s32 map, s32 mode, s32 noVehicles, u8 nodes, s32 killLimit, s32 teams,
                       s32 playerNames, s32 style, s32 captureLimit, s32 baseDefenses, s32 unlimitedAmmo, s32 spawnWithWeapons, s32 chargeBoots)
{
    screen->ruleSet = ruleSet;
    screen->mapIndex = map;
    screen->gameMode = mode;
    screen->noVehicles = noVehicles;
    screen->nodes = nodes;
    screen->killLimit = killLimit;
    screen->style = style;
    screen->captureLimit = captureLimit;
    screen->teams = teams;
    screen->playerNames = playerNames;
    screen->baseDefenses = baseDefenses;
    screen->unlimitedAmmo = unlimitedAmmo;
    screen->spawnWithWeapons = spawnWithWeapons;
    screen->chargeBoots = chargeBoots;
}
/* localdecomp:end func_L39_0069D1F8 */
