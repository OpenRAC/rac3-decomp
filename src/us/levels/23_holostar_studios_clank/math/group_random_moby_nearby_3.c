#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
#include "vu0.h"
typedef struct { V4 pos[2]; s32 color0; s32 x24; s32 color1; s32 x2C; } Sparks;

/* NTSC-U counterpart of func_L23_003B5318. */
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
extern Sparks arc_prop_arc_curve_us;
extern s32 func_00388398(void *);
extern s32 func_0037E1D8(s32);
extern void fx_curve_wobble_init_us(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void draw_callback2_add(void *, void *);
void arc_prop_arc_draw(void);

void arc_prop_arc_update_us(void)
{
    func_00388398(&arc_prop_arc_timer_us);
    if (arc_prop_arc_timer_us <= 0) {
        arc_prop_arc_targets_us[0] = arc_prop_arc_targets_us[1];
        if (arc_prop_arc_targets_us[1] == 0 || func_0037E1D8(10) == 0)
            arc_prop_arc_targets_us[0] = group_random_moby_nearby((u8 *)arc_prop_arc_controller_us, 0, 1000000.0f);
        arc_prop_arc_targets_us[1] = group_random_moby_nearby(arc_prop_arc_targets_us[0], arc_prop_arc_targets_us[0], 16.0f);
        if (arc_prop_arc_targets_us[0] != 0 && arc_prop_arc_targets_us[1] != 0) {
            fx_curve_wobble_init_us(&arc_prop_arc_curve_us, &arc_prop_arc_settings_us);
            arc_prop_arc_curve_us.color0 = 0x606060;
            arc_prop_arc_curve_us.x24 = 0x7070;
            arc_prop_arc_curve_us.color1 = 0x6060;
            arc_prop_arc_curve_us.x2C = 0x204040;
            func_003886E8(&arc_prop_arc_curve_us.pos[0], &enemy_1be3_slow_motion,
                          *(f32 *)(arc_prop_arc_targets_us[0] + 0x2C) / *(f32 *)(*(u8 **)(arc_prop_arc_targets_us[0] + 0x24) + 0x24));
            vec_add_ab(&arc_prop_arc_curve_us.pos[0], &arc_prop_arc_curve_us.pos[0], arc_prop_arc_targets_us[0] + 0x10);
            func_003886E8(&arc_prop_arc_curve_us.pos[1], &enemy_1be3_slow_motion,
                          *(f32 *)(arc_prop_arc_targets_us[1] + 0x2C) / *(f32 *)(*(u8 **)(arc_prop_arc_targets_us[1] + 0x24) + 0x24));
            vec_add_ab(&arc_prop_arc_curve_us.pos[1], &arc_prop_arc_curve_us.pos[1], arc_prop_arc_targets_us[1] + 0x10);
        }
        arc_prop_arc_timer_us = 10;
    }
    if (arc_prop_arc_targets_us[0] != 0 && arc_prop_arc_targets_us[1] != 0)
        draw_callback2_add(arc_prop_arc_draw, arc_prop_arc_controller_us);
}
/* localdecomp:end func_L23_003B3A10 */
