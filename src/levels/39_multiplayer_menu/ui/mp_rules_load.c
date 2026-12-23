#include "common.h"
#include "names/levels/level_39.h"

typedef struct MpExtraOptionsScreen {
    u8 pad0[0x2B0];
    u32 f2B0;
    u32 f2B4;
    u32 f2B8;
    u32 f2BC;
    u32 f2C0;
    u32 f2C4;
    u32 f2C8;
    u32 f2CC;
    u8 pad1[0x4];
    u32 f2D4;
    u32 f2D8;
    u8 f2DC;
} MpExtraOptionsScreen;

/* localdecomp:start func_L39_0069D1F8 */
typedef struct {
    u8 pad[0x2A8];
    s32 ruleSet, gameMode, noVehicles, teams, toggle, style, nodeRule, option27, option28, names, mapIndex, captureLimit, killLimit;
    u8 nodes;
} RulesScreen;

/* mp_rules_load: (screen, ruleSet, map, mode, noVehicles, nodes, killLimit, teams, toggle,
 * style, captureLimit, nodeRule, option27, option28, names) Cache the caller's map and match
 * rules for the options overlay. */
void mp_rules_load(RulesScreen *screen, s32 ruleSet, s32 map, s32 mode, s32 noVehicles, u8 nodes, s32 killLimit, s32 teams,
                       s32 toggle, s32 style, s32 captureLimit, s32 nodeRule, s32 option27, s32 option28, s32 names)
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
    screen->toggle = toggle;
    screen->nodeRule = nodeRule;
    screen->option27 = option27;
    screen->option28 = option28;
    screen->names = names;
}
/* localdecomp:end func_L39_0069D1F8 */
