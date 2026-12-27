#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C8490 */
extern void mp_menu_close(void *);
extern s32 mp_menu_slot_pop();

/* Close the widgets and invalidate all frame handles for the next visit. */
void mp_city_select_close(struct MpCitySelectScreen *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
    screen->unk_380 = -1;
    screen->unk_384 = -1;
    screen->unk_388 = -1;
    screen->unk_38C = -1;
    screen->unk_398 = -1;
    screen->unk_390 = -1;
    screen->unk_39C = -1;
    screen->unk_3A0 = -1;
    screen->unk_3A4 = -1;
}
/* localdecomp:end func_L39_006C8490 */
