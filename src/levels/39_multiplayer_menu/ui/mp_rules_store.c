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

/* localdecomp:start func_L39_0069D260 */
/* mp_rules_store: (screen, noVehicles, nodes, killLimit, teams, toggle, style, captureLimit,
 * nodeRule, option27, option28, names) Write the edited rules through the output pointers in
 * the order used by Create Game. */
void mp_rules_store(MpExtraOptionsScreen *screen, u32 *noVehicles, u8 *nodes, u32 *killLimit, u32 *teams, u32 *toggle,
                       u32 *style, u32 *captureLimit, u32 *nodeRule, u32 *option27, u32 *option28, u32 *names) {
    *noVehicles = screen->f2B0;
    *nodes = screen->f2DC;
    *killLimit = screen->f2D8;
    *style = screen->f2BC;
    *captureLimit = screen->f2D4;
    *teams = screen->f2B4;
    *toggle = screen->f2B8;
    *nodeRule = screen->f2C0;
    *option27 = screen->f2C4;
    *option28 = screen->f2C8;
    *names = screen->f2CC;
}
/* localdecomp:end func_L39_0069D260 */
