#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0067C0E0 */
extern s32 func_00126150(void);
extern s32 libgcc_divdi3(s32, s32);
extern void func_001916E0(void);
extern s32 D_001E19E0_sda;

/* Stores in a global the 64-bit division (__divdi3) of func_00126150's result by 60, then calls
 * func_001916E0. */
void mp_keyboard_polling_start_us(void) {
    D_001E19E0_sda = libgcc_divdi3(func_00126150(), 0x3C);
    func_001916E0();
}
/* localdecomp:end func_L39_0067C0E0 */
