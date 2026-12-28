#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"



/* localdecomp:start func_L01_003A5340 */
extern f32 tyhrranoid_saucer_bob_height_us;
__asm__(".extern D_L01_001DE32C, 4");
extern f32 tyhrranoid_saucer_bob_rate_us;
__asm__(".extern D_L01_001DE330, 4");
extern f32 tyhrranoid_saucer_wobble_phase_rate_us;
__asm__(".extern D_L01_001DE334, 4");
extern f32 tyhrranoid_saucer_wobble_turn_rate_us;
__asm__(".extern D_L01_001DE338, 4");
extern f32 tyhrranoid_saucer_wobble_angle_us;
__asm__(".extern D_L01_001DE33C, 4");
/*
 * End-of-frame upkeep: counts down two timers, advances the frame counter, updates the joint scale
 * layer and applies the hover bob and wobble.
 */
void tyhrranoid_saucer_post_update_us(struct Moby *obj) {
    extern s32 func_L01_0040BA90(s32 *);
    extern void func_L01_0040BAC0(s32 *);
    extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
    extern void moby_bob(void *, void *, void *, f32, f32, f32);
    extern void moby_wobble(void *, void *, void *, f32, f32, f32);
    struct TyhrranoidSaucerVars *v = obj->pvar;
    func_L01_0040BA90(&v->timer_2E0);
    func_L01_0040BAC0((s32 *)&v->timer_2E4);
    if (obj->state_time < 0xFFFF) ++obj->state_time;
    joint_layer_target_scale_by_flag_us(obj, v->layer, 4, 1, 2.5f);
    moby_bob(obj, &v->phase, v->offset, tyhrranoid_saucer_bob_height_us, tyhrranoid_saucer_bob_rate_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, -1.0f);
    moby_wobble(obj, v->phase2, v->turn, tyhrranoid_saucer_wobble_angle_us * DEG_TO_RAD(1.0f), tyhrranoid_saucer_wobble_phase_rate_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, tyhrranoid_saucer_wobble_turn_rate_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
}
/* localdecomp:end func_L01_003A5340 */
