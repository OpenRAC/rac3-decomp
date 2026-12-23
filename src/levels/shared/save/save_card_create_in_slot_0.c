#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00480EB8 */
extern s32 D_L01_001D8390;

extern s32 save_card_request_create(s32, void *);
extern void save_screen_restart();
/* Asks the save system to create the save data in slot 0, restarting the save screen afterwards,
   and sets D_L01_001D8390. Returns 0 for a bad slot. */
s32 save_card_create_in_slot_0(void) {
    s32 result = save_card_request_create(0, save_screen_restart);
    D_L01_001D8390 = 1;
    return result;
}
/* localdecomp:end func_L01_00480EB8 */

/* localdecomp:start func_L01_00480EE8 */
extern s32 D_L01_001D8390;

extern s32 save_card_request_create(s32, void *);
extern void save_screen_restart();
/* Same as `save_card_create_in_slot_0`. */
s32 save_card_create_in_slot_0_copy(void) {
    s32 result = save_card_request_create(0, save_screen_restart);
    D_L01_001D8390 = 1;
    return result;
}
/* localdecomp:end func_L01_00480EE8 */
