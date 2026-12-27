#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void mp_menu_destroy(void *, s32);
s32 mp_menu_slot_pop(void);
void mp_menu_close(void *);

/* localdecomp:start func_L39_006C16F0 */
s32 mp_menu_slot_pop(void);
void mp_menu_close(void *);

/* Clear rematch and challenge state before popping the staging page. */
void mp_staging_close(struct MpStagingCloseScreen *screen)
{
    screen->unk_2B4 = 0;
    screen->unk_2AC = -1;
    screen->unk_2B0 = -1;
    mp_menu_slot_pop();
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006C16F0 */
