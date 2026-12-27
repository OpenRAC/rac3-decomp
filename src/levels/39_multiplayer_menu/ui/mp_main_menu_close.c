#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_006B0C50 */
extern void *mp_menu_manager_l39[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x2A8];
    /* 0x2A8 */ u8 unk_2A8;
} MpMainMenuCloseScreen;


s32 mp_menu_slot_pop(void);
void mp_menu_close(void *);

/* Copy the saved display flag back to the manager before closing the widgets. */
void mp_main_menu_close(MpMainMenuCloseScreen *screen)
{
    mp_menu_slot_pop();
    ((MpMenuManagerL39Data *)mp_menu_manager_l39[0])->unk_280 = screen->unk_2A8;
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006B0C50 */
