#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"


/* declared by functions of L13_003ADA98.c, which this file was cut from */
extern void func_L13_004220E8(u8 *, s32, s32, s32);
extern void tyhrranoid_start_move_seq3_us(void *);

/* localdecomp:start func_L13_003ACDE0 */
extern f32 tyhrranoid_seq3_max_speed_us;
__asm__(".extern D_L13_001DE6B4, 4");
extern f32 tyhrranoid_seq3_acceleration_us;
__asm__(".extern D_L13_001DE6B8, 4");
extern f32 tyhrranoid_seq3_deceleration_us;
__asm__(".extern D_L13_001DE6BC, 4");
extern void walker_set_speed_params(u8 *, f32, f32, f32);

/* Applies the second set of movement speeds and accelerations to the walker and plays animation
   3. */
void tyhrranoid_start_move_seq3_us(void *arg) {
    struct Moby *obj = arg;
    walker_set_speed_params(((u8 *)obj->pvar) + 0x150, tyhrranoid_seq3_max_speed_us * 0.0166666675f, tyhrranoid_seq3_acceleration_us * 0.000277777785f, tyhrranoid_seq3_deceleration_us * 0.000277777785f);
    if (obj->cur_seq != 3) {
        func_L13_004220E8(obj, 3, 0, 10);
    }
}
/* localdecomp:end func_L13_003ACDE0 */
