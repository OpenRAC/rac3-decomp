#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} TakeoverClassVtable;

/* declared by functions of L13_003ADA98.c, which this file was cut from */
extern void func_L13_004220E8(u8 *, s32, s32, s32);
extern void tyhrranoid_start_move_seq2_us(void *);
extern void tyhrranoid_start_move_seq3_us(void *);

/* localdecomp:start func_L13_003ACDE0 */
extern f32 tyhrranoid_seq3_max_speed_us;
__asm__(".extern D_L13_001DE6B4, 4");
extern f32 tyhrranoid_seq3_acceleration_us;
__asm__(".extern D_L13_001DE6B8, 4");
extern f32 tyhrranoid_seq3_deceleration_us;
__asm__(".extern D_L13_001DE6BC, 4");
extern void walker_set_speed_params(u8 *, f32, f32, f32);
extern void func_L13_004220E8(u8 *, s32, s32, s32);

void tyhrranoid_start_move_seq3_us(void *arg) {
    u8 *obj = arg;
    walker_set_speed_params(*(u8 **)(obj + 0x68) + 0x150, tyhrranoid_seq3_max_speed_us * 0.0166666675f, tyhrranoid_seq3_acceleration_us * 0.000277777785f, tyhrranoid_seq3_deceleration_us * 0.000277777785f);
    if (obj[0x43] != 3) {
        func_L13_004220E8(obj, 3, 0, 10);
    }
}
/* localdecomp:end func_L13_003ACDE0 */
