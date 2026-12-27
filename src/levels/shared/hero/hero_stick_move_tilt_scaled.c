#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L04_004FDD98 */
extern void hero_stick_move(s32, f32);
extern struct Hero hero;
extern s32 level_current;
extern HeroStickMoveTiltScaledView D_L04_001DBC94_004FDD98;
__asm__(".extern D_L04_001DBC94_004FDD98, 16");

/* Applies stick movement and, when the resulting speed is positive, replaces it with a tuned
   speed scaled by the value at hero +0x2838 (probably stick tilt). Slower by 15% on level 21 in
   one condition. */
void hero_stick_move_tilt_scaled(void) {
    struct Hero *hero_data;
    hero_stick_move(0, 1.0f);
    hero_data = &hero;
    if (hero_data->speed_target > 0.0f) {
        hero_data->speed_target = D_L04_001DBC94_004FDD98.b * 0.020000001f * hero_data->stick_mag;
    }
    if (level_current == 0x15 && hero_data->walk_slow_flag != 0) {
        hero_data->speed_target *= 0.85f;
    }
}
/* localdecomp:end func_L04_004FDD98 */
