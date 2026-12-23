#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006CB8B0 */
extern u8 mp_team_skin_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_team_skin_destroy: (screen, flags) Restore the team and skin picker method table and call
 * the base destructor with the supplied flags. */
void mp_team_skin_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_team_skin_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006CB8B0 */
