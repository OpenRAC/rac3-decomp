#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00300678 (src/levels/shared/L01_00300678.c): 8 -> 10 */
#include "vu0.h"

/* localdecomp:start func_L01_00300608 */
extern s32 hero_state_us[];
extern void func_003BE4F0(void *, s32, s32, s32);

void heli_pack_update_us(u8 *a0) {
    if (hero_state_us[0] == 8) {
        if (a0[0x43] != 6) {
            func_003BE4F0(a0, 6, 0, 10);
        }
    }
}
/* localdecomp:end func_L01_00300608 */
