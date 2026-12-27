#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

#include "vu0.h"

/* localdecomp:start func_L01_0033EC00 */
typedef struct {
    s32 unk_00;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
} ChargeOrbPulse;
extern ChargeOrbPulse D_L01_00278E20_0033EC00[];
extern s32 D_L01_001E1940_0033EC00[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1944[] __attribute__((section(".sdata")));
extern s32 charge_orb_pulse_frames_us[] __attribute__((section(".sdata")));
extern f32 charge_orb_pulse_frames_inverse_us[] __attribute__((section(".sdata")));
extern s32 D_L01_001DD090_0033EC00;
extern s32 D_L01_001DD094_0033EC00;
extern f32 D_L01_001DD098_0033EC00;
extern f32 D_L01_001DD0D4;
extern u16 D_L01_001DD0D8;
__asm__(".extern D_L01_001DD090_0033EC00, 4");
__asm__(".extern D_L01_001DD094_0033EC00, 4");
__asm__(".extern D_L01_001DD098_0033EC00, 4");
__asm__(".extern D_L01_001DD0D4, 4");
__asm__(".extern D_L01_001DD0D8, 2");
extern s32 timer_tick_us(s32 *);
extern s32 timer_tick_short_us(u8 *);

/* Updates the pool of ten pulse quads: clears it on the first call after a reset, starts a new
   pulse in a free slot each time the interval timer expires, and counts down the live ones until
   their slots are freed. */
void charge_orb_pulses_update_us(void) {
    s32 i;
    s32 n;

    if (D_L01_001DD090_0033EC00 != 0) {
        for (i = 9; i >= 0; i--) {
            D_L01_00278E20_0033EC00[i].unk_08 = 0;
        }
        D_L01_001DD090_0033EC00 = 0;
        D_L01_001E1940_0033EC00[0] = 0;
        n = (s32)(D_L01_001DD098_0033EC00 / (D_L01_001DD0D4 * 0.016666668f));
        charge_orb_pulse_frames_us[0] = n;
        charge_orb_pulse_frames_inverse_us[0] = 1.0f / (f32)n;
    }
    if (D_L01_001E1944[0] == 0) {
        if (timer_tick_us(D_L01_001E1940_0033EC00) != 0) {
            for (i = 0; i < 10; i++) {
                if (D_L01_00278E20_0033EC00[i].unk_08 == 0) {
                    D_L01_001E1940_0033EC00[0] = D_L01_001DD094_0033EC00;
                    D_L01_00278E20_0033EC00[i].unk_08 = 1;
                    D_L01_00278E20_0033EC00[i].unk_04 = charge_orb_pulse_frames_us[0];
                    D_L01_00278E20_0033EC00[i].unk_06 = D_L01_001DD0D8;
                    break;
                }
            }
        }
    }
    for (i = 0; i < 10; i++) {
        if (D_L01_00278E20_0033EC00[i].unk_08 != 0) {
            if (timer_tick_short_us((u8 *)&D_L01_00278E20_0033EC00[i].unk_04) != 0) {
                D_L01_00278E20_0033EC00[i].unk_08 = 0;
            }
        }
    }
}
/* localdecomp:end func_L01_0033EC00 */
