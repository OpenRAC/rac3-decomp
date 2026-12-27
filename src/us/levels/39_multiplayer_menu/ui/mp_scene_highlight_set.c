#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0067C0E0 */
extern s32 mp_get_thread_id_us(void);
extern s32 libgcc_divdi3(s32, s32);
extern void input_resume_polling_us(void);
extern s32 D_001E19E0_sda;

/* Stores in a global the 64-bit division (__divdi3) of `mp_get_thread_id_us`'s result by 60, then calls
 * `input_resume_polling_us`. */
void mp_keyboard_polling_start_us(void) {
    D_001E19E0_sda = libgcc_divdi3(mp_get_thread_id_us(), 0x3C);
    input_resume_polling_us();
}
/* localdecomp:end func_L39_0067C0E0 */
