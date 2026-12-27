#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L04_003616E8 */
extern void text_fit_scale_forward_us(void *p);
extern void timer_tick_short_us(void *p);
extern void func_003C7C38(void *p);
extern void joint_layer_target_scale_by_flag_us(void *a, void *b, s32 c, s32 d, f32 e);
extern void joint_layer_drive(void *a, void *b, s32 c, f32 d, f32 e);

/* Updates a moby's per-frame state: ticks two sub-effects, clears the 8 slot objects it holds and
 * updates them, increments a u16 counter up to 0xFFFF, then drives two joint layers. */
void tyhrranoid_three_eyed_end_frame_us(struct Moby *a0) {
    u8 *s = a0->pvar;
    TyhrranoidAttachedPart **p = (TyhrranoidAttachedPart **)(s + 0x4B0);
    s32 i;
    text_fit_scale_forward_us(s + 0x2F0);
    timer_tick_short_us(s + 0x2F4);
    for (i = 7; i >= 0; i--) {
        if (*p != 0) {
            (*p)->unk_98 = 0;
            func_003C7C38(*p);
        }
        p++;
    }
    if (a0->state_time < 0xFFFF) {
        a0->state_time += 1;
    }
    joint_layer_target_scale_by_flag_us(a0, s + 0x260, 2, 1, 2.5f);
    joint_layer_drive(a0, s + 0x390, 1, 0.0299999993f, 0.300000012f);
}
/* localdecomp:end func_L04_003616E8 */
