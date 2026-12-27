#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_0069A120 */
void mp_menu_destroy(void *, s32);
void mp_game_settings_dispose(void *, s32);
extern u8 mp_create_methods[];

/*
 * Restore the Create Game method table and release the settings buffer before calling the base
 * destructor with the supplied flags.
 */
void mp_create_destroy(struct MpErrorDialogScreen2 *screen, s32 flags) {
    screen->unk_60 = mp_create_methods;
    mp_game_settings_dispose((u8 *)screen + 0x384, 2);
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_0069A120 */
