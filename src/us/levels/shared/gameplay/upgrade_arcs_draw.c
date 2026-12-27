#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"


#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void fe_func_0038CE20(vu0_v4 *, vu0_v4 *, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern struct WeaponUpgradeState weapon_upgrade_state_us __attribute__((section(".sdata")));
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_004C6AD8[];
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_004C6AD8 */
#include "vu0.h"

extern f32 D_L01_001DB06C, D_L01_001DB070, D_L01_001DB074, D_L01_001DB078;
__asm__(".extern D_L01_001DB06C, 4");
__asm__(".extern D_L01_001DB070, 4");
__asm__(".extern D_L01_001DB074, 4");
__asm__(".extern D_L01_001DB078, 4");
/* Draws six random lightning arcs between points in front of the camera; the colors swap from the
   sequence's state 3 on. */
void upgrade_arcs_draw_us(void) {
    extern void fe_func_0038CE20(vu0_v4 *, vu0_v4 *, f32);
    extern void vec_random_direction_length(void *, f32, f32);
    extern s32 fe_func_00382498(s32, s32);
    extern void beam_effect_spawn(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
    vu0_v4 temp, start, end, offset;
    s32 i;
    i=5; do {
        fe_func_0038CE20(&temp, &D_L01_001E2A40_004C6AD8[2], 9.0f);
        vec_add_ba(&start, &D_L01_001E2A40_004C6AD8[0], &temp);
        vec_random_direction_length(&end, 0.1f, 3.0f);
        fe_func_0038CE20(&temp, &D_L01_001E2A40_004C6AD8[2], 3.0f);
        vec_add_ba(&offset, &D_L01_001E2A40_004C6AD8[0], &temp);
        vec_add_ab(&end, &offset, &end);
        if (weapon_upgrade_state_us.state>=3) {
            beam_effect_spawn(&start,&end,fe_func_00382498(8,12),D_L01_001DB06C,D_L01_001DB070,D_L01_001DB074,D_L01_001DB078,0x808080,0x808080,0xFF105F,0x1010FF,0x1010FF);
        } else {
            beam_effect_spawn(&start,&end,fe_func_00382498(8,12),D_L01_001DB06C,D_L01_001DB070,D_L01_001DB074,D_L01_001DB078,0x808080,0x808080,0x5F10FF,0xFF1010,0xFF1010);
        }
    } while (--i >= 0);
}
/* localdecomp:end func_L01_004C6AD8 */
