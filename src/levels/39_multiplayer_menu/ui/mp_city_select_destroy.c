#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C8250 */
extern u8 mp_city_select_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* Restore the City Select method table and call the base destructor with the supplied flags. */
void mp_city_select_destroy(struct MpErrorDialogScreen2 *screen, s32 flags)
{
    screen->unk_60 = mp_city_select_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006C8250 */
