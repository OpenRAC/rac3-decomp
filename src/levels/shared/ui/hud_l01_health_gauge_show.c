#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_003FB148 */
extern void hud_l01_gauge_show(s32, s32, s32);
/* Shows the first on-screen gauge (`hud_l01_gauge_show`, gauge 0) with the given icon. Level code
   passes a fill fraction in f12, which goes straight through. */
void hud_l01_health_gauge_show(s32 icon) {
    hud_l01_gauge_show(icon, 0, 0);
}
/* localdecomp:end func_L02_003FB148 */
