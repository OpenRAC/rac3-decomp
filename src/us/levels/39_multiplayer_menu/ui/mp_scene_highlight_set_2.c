#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0x10];
    s32 handle;
} MpKeyboardView;

/* localdecomp:start func_L39_0067C220 */
extern MpKeyboardView mp_network_state_us;
extern s32 func_001918A8(s32);
extern void func_00191730(void);
extern s32 func_00126150(void);
extern void libgcc_divdi3(s32, s32);

/* Closes the global network handle (func_001918A8), sets it to -1, calls func_00191730, then passes
 * func_00126150's value and a word at 0x0024D270 to __divdi3. */
void mp_keyboard_polling_stop_us(void) {
    s32 value;
    func_001918A8(mp_network_state_us.handle);
    mp_network_state_us.handle = -1;
    func_00191730();
    value = func_00126150();
    libgcc_divdi3(value, *(s32 *)0x0024D270);
}
/* localdecomp:end func_L39_0067C220 */
