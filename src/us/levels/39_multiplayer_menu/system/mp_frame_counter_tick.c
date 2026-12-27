#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005D3E98 */
extern u8 D_L39_00242B2E;
__asm__(".extern D_L39_00242B2E, 16");
extern s32 D_001D5C98_sda_005D3E98;
__asm__(".extern D_001D5C98_sda_005D3E98, 4");
extern s32 D_L39_00241528;
__asm__(".extern D_L39_00241528, 16");
extern s32 mp_player_settings_us[];

/*
 * While the flag is 0, advances the frame counter `frame_counter_60hz`; when `mp_player_settings`
 * is nonzero it adds 10 extra every 50 calls, probably so that 50 Hz video counts in 60ths.
 */
void mp_frame_counter_tick_us(void) {
    s32 n;
    if (D_L39_00242B2E == 0) {
        n = D_001D5C98_sda_005D3E98;
        D_001D5C98_sda_005D3E98 = n + 1;
        if ((n + 1) % 50 == 0) {
            if (mp_player_settings_us[0] != 0) {
                D_L39_00241528 = n + 11;
            }
        }
    }
}
/* localdecomp:end func_L39_005D3E98 */
