#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_0067C110 */

extern int mp_network_state_us[];
__asm__(".extern D_L39_0024D258_0067C110, 16");
extern int D_L39_0024D258_0067C110;
extern int D_001E19C8_sda;
extern void *mp_memset_us(void *, s32, s32);
extern int keyboard_assign_us(int, void *);
extern void keyboard_open_us(int, int *);
extern int keyboard_read_events_us(int, MpKeyboardEventBuffer *);
extern void keyboard_translate_events_us(int, MpKeyboardEventBuffer *, int *);
extern void keyboard_get_held_us(int, void *);
extern int keyboard_close_us(int);

/* Polls a memory-card style device through `mp_network_state_us`[4]: opens or queries it with the
 * func_0019xxxx calls and returns the result global D_001E19C8 (or the value in D_L39_0024D258
 * after closing it on error). */
int mp_card_poll_us(void) {
    u8 buf[0x20];
    u8 info[0x10];
    MpKeyboardEventBuffer st;
    int n;

    mp_memset_us(&D_L39_0024D258_0067C110, 0, 0x18);
    if (mp_network_state_us[4] == -1) {
        if (keyboard_assign_us(0, info) == 0) {
            keyboard_open_us(0, &mp_network_state_us[4]);
        }
    } else if (keyboard_read_events_us(mp_network_state_us[4], &st) == 0) {
        if (st.count != 0) {
            keyboard_translate_events_us(mp_network_state_us[4], &st, &D_L39_0024D258_0067C110);
            for (n = 0; n < st.count; n++) {
            }
            keyboard_get_held_us(mp_network_state_us[4], buf);
        }
    } else {
        keyboard_close_us(mp_network_state_us[4]);
        mp_network_state_us[4] = -1;
        return D_L39_0024D258_0067C110;
    }
    return D_001E19C8_sda;
}
/* localdecomp:end func_L39_0067C110 */
