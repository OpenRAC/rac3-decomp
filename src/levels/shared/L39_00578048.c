#include "common.h"

/* localdecomp:start func_L39_00578048 */
typedef struct E_00578048 {
    u8 pad0[0x188];
    u8 small_motor;
    u8 large_motor;
    u8 pad1[0x558 - 0x18A];
    u8 connected;
    u8 pad2[0x5C0 - 0x559];
} E_00578048;
typedef struct R_00578048 {
    s32 small_level;
    u8 large_level;
} R_00578048;
__asm__(".extern D_L39_00225780, 16");
extern E_00578048 D_L39_00225780[8];
extern u8 D_001A58BE[];
__asm__(".extern D_001D6C58_sda, 4");
extern s32 D_001D6C58_sda;
extern s32 func_L01_003F22D8(R_00578048 *, E_00578048 *);

/* Updates controller vibration for all eight pads: advances each pad's rumble steps, turns the
   small motor's strength into an on/off pulse train by accumulating it, and copies the large
   motor's strength. Vibration is skipped for players who have it off. */
void func_L39_00578048(void)
{
    s32 i;
    s32 *pulse_accum = &D_001D6C58_sda;
    for (i = 0; i < 8; i++) {
        E_00578048 *pad = &D_L39_00225780[i];
        if (pad->connected != 0) {
            R_00578048 motors;
            func_L01_003F22D8(&motors, pad);
            if (D_001A58BE[i] != 0) {
                s32 total = pulse_accum[i] + motors.small_level;
                pulse_accum[i] = total;
                if (total >= 0x100) {
                    pad->small_motor = 1;
                    pulse_accum[i] = total - 0xFF;
                } else {
                    pad->small_motor = 0;
                }
                pad->large_motor = motors.large_level;
            }
        } else {
            pad->small_motor = 0;
            pad->large_motor = 0;
        }
    }
}
/* localdecomp:end func_L39_00578048 */
