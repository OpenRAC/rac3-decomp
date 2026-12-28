#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A34B0 */
extern s32 mp_first_card_result_us[];
extern s32 D_L39_00240578;
extern s32 save_screen_restore_state;
__asm__(".extern save_screen_restore_state, 4");
__asm__(".extern save_message_state, 16");
extern s32 save_message_state;

/* Clears `mp_first_card_result_us`[0] and sets D_L39_00240578 to 4. */
void save_card_state_reset_us(void) {
    mp_first_card_result_us[0] = 0;
#ifdef VERSION_ASIA
    save_message_state = 4;
    save_screen_restore_state = 5;
#else
    D_L39_00240578 = 4;
#endif
}
/* localdecomp:end func_L39_005A34B0 */
