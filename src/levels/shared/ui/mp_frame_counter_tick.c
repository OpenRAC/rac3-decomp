#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_frame_counter_tick.h"

/* localdecomp:start func_L39_005D6408 */
extern u8 D_L39_002429AE;
extern s32 frame_counter_60hz;
extern s32 mp_player_settings[];

/* While D_L39_002429AE is 0, advances the frame counter `frame_counter_60hz`; when `mp_player_settings` is nonzero
   it adds 10 extra every 50 calls, probably so that 50 Hz video counts in 60ths. */
void mp_frame_counter_tick(void) {
    if (D_L39_002429AE == 0) {
        s32 ticks = frame_counter_60hz;
        frame_counter_60hz = ticks + 1;
        if ((ticks + 1) % 50 == 0 && mp_player_settings[0] != 0) {
            frame_counter_60hz = ticks + 11;
        }
    }
}
/* localdecomp:end func_L39_005D6408 */
