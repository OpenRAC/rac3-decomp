#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_006B0720.c, which this file was cut from */
void mp_menu_destroy(void *, s32);

/* localdecomp:start func_L39_006B15A8 */
void mp_menu_destroy(void *, s32);
void mp_game_settings_dispose(void *, s32);
extern u8 mp_online_methods[];

/* mp_online_destroy: (screen, flags) Restore the Online Play method table and release the
 * settings buffer before calling the base destructor with the supplied flags. */
void mp_online_destroy(void *screen, s32 flags) {
    *(void **)((u8 *)screen + 0x60) = mp_online_methods;
    mp_game_settings_dispose(screen + 0x2B8, 2);
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006B15A8 */
