#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0069F5E8 */
typedef struct WeaponsScreen {
    char _p0[0x2a8];
    u8 enabled[20];
} WeaponsScreen;

/* from rac4-decomp's func_L00_00763480 */
/* mp_weapons_load: (screen, enabled) Copy eight availability bytes into the picker before the
 * overlay runs. */
void mp_weapons_load(WeaponsScreen *screen, u8 *enabled) {
    s32 i;
    for (i = 0; i < 8; i++) {
        screen->enabled[i] = enabled[i];
    }
}
/* localdecomp:end func_L39_0069F5E8 */

/* localdecomp:start func_L39_0069F618 */
typedef struct {
    char _p0[0x2A8];
    u8 enabled[8];
} WeaponsScreen2;

/* from rac4-decomp's func_L00_007634B0 */
/* mp_weapons_store: (screen, enabled) Copy the eight edited flags back to the caller. */
void mp_weapons_store(WeaponsScreen2 *screen, u8 *enabled) {
    s32 i;
    for (i = 0; i < 8; i++) {
        enabled[i] = screen->enabled[i];
    }
}
/* localdecomp:end func_L39_0069F618 */

LINKER_REMNANT("asm/levels", func_L39_0069F648);
