#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006A5A78 */
extern u8 mp_invite_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_invite_destroy: (screen, flags) Restore the Game invitation method table and call the base
 * destructor with the supplied flags. */
void mp_invite_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_invite_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006A5A78 */
