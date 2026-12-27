#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D72E8 */
typedef struct {
    /* 0x0000 */ u8 unk_00[17664];
} MpHeroStride;

extern MpHeroStride mp_local_heroes[];
extern u8 mp_health_readout_enabled[2];
extern s32 mp_health_readout_timers[2];
extern MpHeroStride *mp_health_readout_heroes[2];
extern s32 gui_element_set_flags(s32, s32, s32);

/* If the health panel of `ratchet` is enabled, shows it for `frames` frames for that hero. */
void mp_health_readout_show(s32 frames, MpHeroStride *ratchet) {
    s32 index = ratchet - mp_local_heroes;
    if (mp_health_readout_enabled[index] != 0) {
        mp_health_readout_timers[index] = frames;
        mp_health_readout_heroes[index] = ratchet;
        gui_element_set_flags(0x90000, 1, 1);
    }
}
/* localdecomp:end func_L39_005D72E8 */
