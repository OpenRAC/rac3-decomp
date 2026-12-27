#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006CBC28 */
extern s32 mp_team_skin_preview __attribute__((section(".data")));
extern s32 mp_menu_slot_pop(void *);
extern void mp_menu_close(void *);

/* Close the picker, clear its preview and detach the caller's output pointers. */
void mp_team_skin_close(struct MpTeamSkinScreen *screen)
{
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
    mp_team_skin_preview = -1;
    screen->unk_2B0 = 0;
    screen->team_out = 0;
    screen->skin_out = 0;
}
/* localdecomp:end func_L39_006CBC28 */
