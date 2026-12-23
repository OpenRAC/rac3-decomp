#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0069A120 */
void mp_menu_destroy(void *, s32);
void mp_game_settings_dispose(void *, s32);
extern u8 mp_create_methods[];

/* mp_create_destroy: (screen, flags) Restore the Create Game method table and release the
 * settings buffer before calling the base destructor with the supplied flags. */
void mp_create_destroy(void *screen, s32 flags) {
    *(void **)((u8 *)screen + 0x60) = mp_create_methods;
    mp_game_settings_dispose(screen + 0x384, 2);
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_0069A120 */
