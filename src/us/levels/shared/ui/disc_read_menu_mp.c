#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005C2A40 (src/levels/shared/L39_005C2A40.c) */
/* localdecomp:start func_L39_005C09F8 */
/* from rac2-decomp's func_002B7C10 */
__asm__(".extern D_L39_00241264, 16");
__asm__(".extern D_L39_002405A8, 16");
typedef struct __attribute__((packed)) { u8 mode[4]; } DiscReadMode;
extern DiscReadMode mp_menu_disc_mode_template_us __attribute__((section(".data")));
extern u8 disc_read_mode_mp_us;
extern s32 level_read_polls_mp_us;
extern s32 D_001D4D1C_sda_005C09F8 __attribute__((section(".sdata")));
extern s32 func_00194760(void);
extern s32 func_00193680(void);
extern s32 func_00194A60(s32, s32, s32, u8 *);

/* Sets up a CD read: builds a 4-byte mode from two globals, clears two globals, calls func_00194A60
 * with the arguments, then func_00194760 and func_00193680, and returns 1. */
s32 disc_read_menu_mp(s32 a0, s32 a1, s32 a2) {
    DiscReadMode mode;
    mode = mp_menu_disc_mode_template_us;
    mode.mode[1] = disc_read_mode_mp_us;
    level_read_polls_mp_us = 0;
    D_001D4D1C_sda_005C09F8 = 0;
    func_00194A60(a1, a2, a0, mode.mode);
    func_00194760();
    func_00193680();
    return 1;
}
/* localdecomp:end func_L39_005C09F8 */
