#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00367430 (src/levels/shared/L01_00363E68.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 D_L01_001E1CC0, D_L01_001E1CC8, D_L01_001E1CCC, refractor_power_timer_us, refractor_power_frame_us, D_L01_001E1D00;
extern f32 refractor_beam_power_us, D_L01_001E1C28, D_L01_001E1C68;
extern s32 D_L01_001E1CA4, D_L01_001E1C60, D_L01_001E1C6C;
extern void func_003A4F28(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && *(u8 **)(slot_00366400(h) + 0xDC) == (self) && slot_00366400(h)[0xD0] != 0) { \
        func_003A4F28(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || *(u8 **)(slot_00366400(h) + 0xDC) != (self) || slot_00366400(h)[0xD0] == 0)
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_003666A8 */
extern s32 D_L01_001E1CA4;
extern s32 refractor_power_frame_us;
extern s32 D_L01_001DFBC0_003666A8;
extern f32 refractor_beam_power_us;
extern s32 refractor_power_timer_us;
extern s32 level_current_us;
extern f32 refractor_beam_params_us[];
void refractor_power_beam(s32 a, f32 amount) {
    if (amount <= 0.0f && a != D_L01_001E1CA4) return;
    if (amount < refractor_beam_power_us && refractor_power_frame_us == D_L01_001DFBC0_003666A8) return;
    D_L01_001E1CA4 = a;
    refractor_power_timer_us = 10;
    refractor_power_frame_us = D_L01_001DFBC0_003666A8;
    refractor_beam_power_us = amount;
    if (amount > 2.0f) {
        if (level_current_us == 16) refractor_beam_params_us[5] = 0.08f;
        else refractor_beam_params_us[5] = (amount - 2.0f) * 0.05f + 0.08f;
        if (refractor_beam_params_us[5] > 1.0f) refractor_beam_params_us[5] = 1.0f;
        refractor_beam_params_us[6] = 0.08f / refractor_beam_params_us[5];
        refractor_beam_params_us[7] = 0.55f;
    } else {
        refractor_beam_params_us[5] = 0.08f;
        refractor_beam_params_us[7] = 0.0f;
    }
}
/* localdecomp:end func_L01_003666A8 */
