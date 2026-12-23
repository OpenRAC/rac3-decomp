#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/system/pad_rumble_update_mp.h"

/* localdecomp:start func_L39_00578048 */
typedef struct MpController {
    u8 pad0[0x188];
    u8 small_motor;
    u8 large_motor;
    u8 pad1[0x558 - 0x18A];
    u8 connected;
    u8 pad2[0x5C0 - 0x559];
} MpController;
typedef struct PadMotorLevels {
    s32 small_level;
    u8 large_level;
} PadMotorLevels;
__asm__(".extern D_L39_00225780, 16");
extern MpController mp_controllers_l39[8];
extern u8 mp_pad_rumble_enabled[];
__asm__(".extern D_001D6C58_sda, 4");
extern s32 mp_card_save_completion_callback;
extern s32 rumble_mix_motors(PadMotorLevels *, MpController *);

/* Updates controller vibration for all eight pads: advances each pad's rumble steps, turns the
   small motor's strength into an on/off pulse train by accumulating it, and copies the large
   motor's strength. Vibration is skipped for players who have it off. */
void pad_rumble_update_mp(void)
{
    s32 i;
    s32 *pulse_accum = &mp_card_save_completion_callback;
    for (i = 0; i < 8; i++) {
        MpController *pad = &mp_controllers_l39[i];
        if (pad->connected != 0) {
            PadMotorLevels motors;
            rumble_mix_motors(&motors, pad);
            if (mp_pad_rumble_enabled[i] != 0) {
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
