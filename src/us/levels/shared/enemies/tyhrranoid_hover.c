#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"


/* declared by functions of L13_003ADA98.c, which this file was cut from */
extern void func_L13_004220E8(u8 *, s32, s32, s32);
extern void tyhrranoid_start_move_seq2_us(void *);

/* localdecomp:start func_L13_003ACD60 */
extern f32 D_L13_001DE6A8;
__asm__(".extern D_L13_001DE6A8, 4");
extern f32 D_L13_001DE6AC;
__asm__(".extern D_L13_001DE6AC, 4");
extern f32 tyhrranoid_seq2_deceleration_us;
__asm__(".extern D_L13_001DE6B0, 4");
extern void walker_set_speed_params(u8 *, f32, f32, f32);

/* Applies the first set of movement speeds and accelerations to the walker and plays animation 2.
   */
void tyhrranoid_start_move_seq2_us(void *arg) {
    struct Moby *obj = arg;
    walker_set_speed_params(((u8 *)obj->pvar) + 0x150, D_L13_001DE6A8 * 0.0166666675f, D_L13_001DE6AC * 0.000277777785f, tyhrranoid_seq2_deceleration_us * 0.000277777785f);
    if (obj->cur_seq != 2) {
        func_L13_004220E8(obj, 2, 0, 12);
    }
}
/* localdecomp:end func_L13_003ACD60 */
