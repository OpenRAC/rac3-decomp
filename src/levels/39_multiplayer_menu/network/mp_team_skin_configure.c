#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006CC0E8 */
/* mp_team_skin_configure: (screen, teamOut, skinOut, pad, teamCount, allowTeam, unlockSkin21,
 * unlockSkin18) Bind the output pointers and controller and set the available teams and special
 * skins. */
void mp_team_skin_configure(u8 *screen, s32 teamOut, s32 skinOut, s32 pad, s32 teamCount, u8 allowTeam, u8 unlockSkin21, u8 unlockSkin18) {
    *(s32 *)(screen + 0x2A8) = teamOut;
    *(s32 *)(screen + 0x2AC) = skinOut;
    *(s32 *)(screen + 0x2B0) = pad;
    *(s32 *)(screen + 0x2B4) = teamCount;
    *(u8 *)(screen + 0x2B8) = allowTeam;
    *(u8 *)(screen + 0x2B9) = unlockSkin21;
    *(u8 *)(screen + 0x2BA) = unlockSkin18;
}
/* localdecomp:end func_L39_006CC0E8 */

/* localdecomp:start func_L39_006CC108 */
/* from rac2-decomp's func_00343028, renamed, constants adapted */
/* mp_team_skin_set_position: (screen, x, y) Store the two coordinates supplied when opening the
 * picker. */
void mp_team_skin_set_position(u8 *screen, f32 x, f32 y) { *(f32 *)(screen + 0x2bc) = x; *(f32 *)(screen + 0x2c0) = y; }
/* localdecomp:end func_L39_006CC108 */

LINKER_REMNANT("asm/levels", func_L39_006CC118);

/* localdecomp:start func_L39_006CC120 */
extern s32 mp_game_settings_methods[];
extern void mp_game_settings_reset(void *);

/* mp_game_settings_create: (settings) Install the method table, clear all options and filters
 * and return the initialized settings. */
void *mp_game_settings_create(void *settings) {
    *(s32 **)((u8 *)settings + 0x1D0) = mp_game_settings_methods;
    mp_game_settings_reset(settings);
    return settings;
}
/* localdecomp:end func_L39_006CC120 */

/* localdecomp:start func_L39_006CC158 */
extern s32 mp_game_settings_methods[];
extern void vendor_upgrade_step_empty(void *);

/* mp_game_settings_dispose: (settings, flags) Restore the method table and free the settings
 * object when bit zero of flags is set. */
void mp_game_settings_dispose(void *settings, s32 flags) {
    *(u8 **)((u8 *)settings + 0x1D0) = mp_game_settings_methods;
    if (flags & 1) {
        vendor_upgrade_step_empty(settings);
    }
}
/* localdecomp:end func_L39_006CC158 */

/* localdecomp:start func_L39_006CC188 */
/* mp_game_settings_reset: (settings) Clear all 29 option values and disable their search
 * conditions. */
void mp_game_settings_reset(void *settings) {
    s32 i;

    /* The filter records follow the 29 unpacked words at offset 0x74. */
    for (i = 0; i < 0x1D; i++) {
        *(s32 *)((u8 *)settings + i * 4) = 0;
        *((u8 *)settings + 0x74 + i * 12) = 0;
    }
}
/* localdecomp:end func_L39_006CC188 */
