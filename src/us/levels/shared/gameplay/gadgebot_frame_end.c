#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `gadgebot_frame_end` in src/levels/shared/gameplay/gadgebot_update.c.
 * Constants changed from PAL to NTSC-U: 0.0432 -> 0.03; 0.432 -> 0.3.
 */
extern s32 text_fit_scale_forward_us(void *);

/* localdecomp:start func_L19_003335E8 */
extern void moby_colour_pulse_update_us(void *a, void *b);
extern s32 text_fit_scale_forward_us(void *a);
extern void gadgebot_glow_update_us(void *a);
extern void joint_layer_drive(void *a, void *b, s32 c, f32 d, f32 e);
extern u8 cheat_big_clank_us;
__asm__(".extern D_001D5470, 16");

/*
 * Per-frame update of a moby: runs the damage/hit step, ticks a saturating counter, updates a
 * timer, calls `gadgebot_glow_update_us`, boosts a field to 1.75 when a global flag is set, and
 * runs two `joint_layer_drive` steps.
 */
void gadgebot_frame_end_us(struct Moby *obj) {
    struct GadgebotFrameEndVars *st = obj->pvar;
    moby_colour_pulse_update_us(obj, &st->reaction);
    if (obj->state_time < 0xFFFF) {
        obj->state_time = obj->state_time + 1;
    }
    text_fit_scale_forward_us(st->unk_360);
    gadgebot_glow_update_us(obj);
    if (cheat_big_clank_us != 0 && obj->state != 1) {
        st->layer_230.factor = 1.75f;
    }
    joint_layer_drive(obj, &st->layer_230, 1, 0.0299999993f, 0.300000012f);
    joint_layer_drive(obj, &st->layer_2B0, 0, 0.0299999993f, 0.300000012f);
}
/* localdecomp:end func_L19_003335E8 */
