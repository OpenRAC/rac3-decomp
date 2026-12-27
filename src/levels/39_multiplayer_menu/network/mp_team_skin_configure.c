#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006CC0E8 */
/* Bind the output pointers and controller and set the available teams and special skins. */
void mp_team_skin_configure(struct MpTeamSkinScreen *screen, s32 teamOut, s32 skinOut, s32 pad, s32 teamCount, u8 allowTeam, u8 unlockSkin21, u8 unlockSkin18) {
    screen->team_out = teamOut;
    screen->skin_out = skinOut;
    screen->unk_2B0 = pad;
    screen->team_count = teamCount;
    screen->allow_team = allowTeam;
    screen->unlock_skin21 = unlockSkin21;
    screen->unlock_skin18 = unlockSkin18;
}
/* localdecomp:end func_L39_006CC0E8 */

/* localdecomp:start func_L39_006CC108 */
/* from rac2-decomp's func_00343028, renamed, constants adapted */
/* Store the two coordinates supplied when opening the picker. */
void mp_team_skin_set_position(struct MpTeamSkinScreen *screen, f32 x, f32 y) { screen->unk_2BC = x; screen->unk_2C0 = y; }
/* localdecomp:end func_L39_006CC108 */

LINKER_REMNANT("asm/levels", func_L39_006CC118);

/* localdecomp:start func_L39_006CC120 */
extern s32 mp_game_settings_methods[];
extern void mp_game_settings_reset(void *);

/* Install the method table, clear all options and filters and return the initialized settings. */
void *mp_game_settings_create(struct MpImageWidgetDestroyWidget *settings) {
    settings->unk_1D0 = mp_game_settings_methods;
    mp_game_settings_reset(settings);
    return settings;
}
/* localdecomp:end func_L39_006CC120 */

/* localdecomp:start func_L39_006CC158 */
extern void vendor_upgrade_step_empty(void *);

/* Restore the method table and free the settings object when bit zero of flags is set. */
void mp_game_settings_dispose(struct MpImageWidgetDestroyWidget *settings, s32 flags) {
    settings->unk_1D0 = mp_game_settings_methods;
    if (flags & 1) {
        vendor_upgrade_step_empty(settings);
    }
}
/* localdecomp:end func_L39_006CC158 */

/* localdecomp:start func_L39_006CC188 */
/* Clear all 29 option values and disable their search conditions. */
void mp_game_settings_reset(void *settings) {
    s32 i;

    /* The filter records follow the 29 unpacked words at offset 0x74. */
    for (i = 0; i < 0x1D; i++) {
        ((s32 *)settings)[i] = 0;
        *((u8 *)settings + 0x74 + i * 12) = 0;
    }
}
/* localdecomp:end func_L39_006CC188 */
