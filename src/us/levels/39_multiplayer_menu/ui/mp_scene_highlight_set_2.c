#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"


/* localdecomp:start func_L39_0067C220 */
extern struct MpNetworkState mp_network_state_us;
extern s32 keyboard_close_us(s32);
extern void input_suspend_polling_us(void);
extern s32 mp_get_thread_id_us(void);
extern void libgcc_divdi3(s32, s32);

/* Closes the global network handle (`keyboard_close_us`), sets it to -1, calls `input_suspend_polling_us`, then passes
 * `mp_get_thread_id_us`'s value and a word at 0x0024D270 to __divdi3. */
void mp_keyboard_polling_stop_us(void) {
    s32 value;
    keyboard_close_us(mp_network_state_us.handle);
    mp_network_state_us.handle = -1;
    input_suspend_polling_us();
    value = mp_get_thread_id_us();
    libgcc_divdi3(value, *(s32 *)BY_VERSION(0x0024D270, 0x2536F0, 0x293A80));
}
/* localdecomp:end func_L39_0067C220 */
