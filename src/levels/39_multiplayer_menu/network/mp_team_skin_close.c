#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006CBC28 */
extern s32 mp_team_skin_preview __attribute__((section(".data")));
extern s32 mp_menu_slot_pop(void *);
extern void mp_menu_close(void *);

/* mp_team_skin_close: (screen) Close the picker, clear its preview and detach the caller's
 * output pointers. */
void mp_team_skin_close(void *screen)
{
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
    mp_team_skin_preview = -1;
    *(s32 *)((u8 *)screen + 0x2B0) = 0;
    *(s32 *)((u8 *)screen + 0x2A8) = 0;
    *(s32 *)((u8 *)screen + 0x2AC) = 0;
}
/* localdecomp:end func_L39_006CBC28 */
