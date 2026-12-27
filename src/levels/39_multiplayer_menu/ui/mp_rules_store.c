#include "common.h"
#include "names/levels/level_39.h"

typedef struct MpExtraOptionsScreen {
    u8 pad0[0x2B0];
    u32 unk_2B0;
    u32 unk_2B4;
    u32 unk_2B8;
    u32 unk_2BC;
    u32 unk_2C0;
    u32 unk_2C4;
    u32 unk_2C8;
    u32 unk_2CC;
    u8 pad1[0x4];
    u32 unk_2D4;
    u32 unk_2D8;
    u8 unk_2DC;
} MpExtraOptionsScreen;

/* localdecomp:start func_L39_0069D260 */
/* Write the edited rules through the output pointers in the order used by Create Game. */
void mp_rules_store(MpExtraOptionsScreen *screen, u32 *noVehicles, u8 *nodes, u32 *killLimit, u32 *teams, u32 *playerNames,
                       u32 *style, u32 *captureLimit, u32 *baseDefenses, u32 *unlimitedAmmo, u32 *spawnWithWeapons, u32 *chargeBoots) {
    *noVehicles = screen->unk_2B0;
    *nodes = screen->unk_2DC;
    *killLimit = screen->unk_2D8;
    *style = screen->unk_2BC;
    *captureLimit = screen->unk_2D4;
    *teams = screen->unk_2B4;
    *playerNames = screen->unk_2B8;
    *baseDefenses = screen->unk_2C0;
    *unlimitedAmmo = screen->unk_2C4;
    *spawnWithWeapons = screen->unk_2C8;
    *chargeBoots = screen->unk_2CC;
}
/* localdecomp:end func_L39_0069D260 */
