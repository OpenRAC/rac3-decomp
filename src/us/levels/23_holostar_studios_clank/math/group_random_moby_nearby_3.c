#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/globals_system.h"
#include "structs/math_types.h"

/* localdecomp:start func_L23_003B3A10 */
extern struct Moby *arc_prop_arc_controller_us;
__asm__(".extern D_L23_001DE450, 4");
extern u8 *group_random_moby_nearby(u8 *, u8 *, f32);
__asm__(".extern D_L23_001DE3F0, 4");
__asm__(".extern D_L23_001DE440, 4");
__asm__(".extern D_L23_001DE454, 4");
__asm__(".extern D_L23_001DE458, 8");
extern s32 arc_prop_arc_settings_us;
extern s32 enemy_1be3_slow_motion;
extern s32 arc_prop_arc_timer_us;
extern u8 *arc_prop_arc_targets_us[2];
extern struct ArcPropArcCurve arc_prop_arc_curve_us;
extern s32 timer_tick_us(void *);
extern s32 rand_below_us(s32);
extern void fx_curve_wobble_init_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void draw_callback2_add(void *, void *);


void arc_prop_arc_draw(void);

/*
 * Every few frames picks a new pair of nearby objects for the electric arc (usually continuing
 * from the last end point) and sets up its curve and colors. While there is a pair, queues the
 * arc's draw callback.
 */
void arc_prop_arc_update_us(void)
{
    timer_tick_us(&arc_prop_arc_timer_us);
    if (arc_prop_arc_timer_us <= 0) {
        arc_prop_arc_targets_us[0] = arc_prop_arc_targets_us[1];
        if (arc_prop_arc_targets_us[1] == 0 || rand_below_us(10) == 0)
            arc_prop_arc_targets_us[0] = group_random_moby_nearby((u8 *)arc_prop_arc_controller_us, 0, 1000000.0f);
        arc_prop_arc_targets_us[1] = group_random_moby_nearby(arc_prop_arc_targets_us[0], arc_prop_arc_targets_us[0], 16.0f);
        if (arc_prop_arc_targets_us[0] != 0 && arc_prop_arc_targets_us[1] != 0) {
            fx_curve_wobble_init_us(&arc_prop_arc_curve_us, &arc_prop_arc_settings_us);
            arc_prop_arc_curve_us.color0 = 0x606060;
            arc_prop_arc_curve_us.unk_24 = 0x7070;
            arc_prop_arc_curve_us.color1 = 0x6060;
            arc_prop_arc_curve_us.unk_2C = 0x204040;
            vec_scale_us(&arc_prop_arc_curve_us.pos, &enemy_1be3_slow_motion,
                          ((struct ArcPropArcArcPropArcTargets *)arc_prop_arc_targets_us[0])->unk_2C / ((ArcPropArcArcPropArcTargetsUnk24 *)((struct ArcPropArcArcPropArcTargets *)arc_prop_arc_targets_us[0])->unk_24)->unk_24);
            vec_add_ab(&arc_prop_arc_curve_us.pos, &arc_prop_arc_curve_us.pos, arc_prop_arc_targets_us[0] + 0x10);
            vec_scale_us(&arc_prop_arc_curve_us.unk_10, &enemy_1be3_slow_motion,
                          ((struct ArcPropArcArcPropArcTargets *)arc_prop_arc_targets_us[1])->unk_2C / ((ArcPropArcArcPropArcTargetsUnk24 *)((struct ArcPropArcArcPropArcTargets *)arc_prop_arc_targets_us[1])->unk_24)->unk_24);
            vec_add_ab(&arc_prop_arc_curve_us.unk_10, &arc_prop_arc_curve_us.unk_10, arc_prop_arc_targets_us[1] + 0x10);
        }
        arc_prop_arc_timer_us = 10;
    }
    if (arc_prop_arc_targets_us[0] != 0 && arc_prop_arc_targets_us[1] != 0)
        draw_callback2_add(arc_prop_arc_draw, arc_prop_arc_controller_us);
}
/* localdecomp:end func_L23_003B3A10 */
