#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L04_004F9C78 */
extern void hero_stick_move(s32, f32);
extern struct Hero hero_us;
extern s32 level_current_us;
extern HeroStickMoveTiltScaledView D_L04_001DBCD4_004F9C78;
__asm__(".extern D_L04_001DBCD4_004F9C78, 16");

/* Applies stick movement and, when the resulting speed is positive, replaces it with a tuned
   speed scaled by the value at hero +0x2838 (probably stick tilt). Slower by 15% on level 21 in
   one condition. */
void hero_stick_move_tilt_scaled_us(void) {
    struct Hero *h;
    hero_stick_move(0, 1.0f);
    h = &hero_us;
    if (h->speed_target > 0.0f) {
        h->speed_target = D_L04_001DBCD4_004F9C78.b * NTSC_FRAME_TIME * h->stick_mag;
    }
    if (level_current_us == 0x15 && h->walk_slow_flag != 0) {
        h->speed_target *= 0.85f;
    }
}
/* localdecomp:end func_L04_004F9C78 */
