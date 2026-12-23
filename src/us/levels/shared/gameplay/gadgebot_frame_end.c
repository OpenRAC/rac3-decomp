#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_00333FC0 (src/levels/shared/L19_00331380.c): 0.0432 -> 0.03; 0.432 -> 0.3 */
extern s32 func_0038CAD0(void *);

/* localdecomp:start func_L19_003335E8 */
extern void moby_colour_pulse_update_us(void *a, void *b);
extern s32 func_0038CAD0(void *a);
extern void gadgebot_glow_update(void *a);
extern void joint_layer_drive(void *a, void *b, s32 c, f32 d, f32 e);
extern u8 cheat_big_clank_us;
__asm__(".extern D_001D5470, 16");

/* Per-frame update of a moby: runs the damage/hit step, ticks a saturating counter at +0x96,
 * updates a timer, calls `gadgebot_glow_update`, boosts a field to 1.75 when a global flag is set, and
 * runs two `joint_layer_drive` steps. */
void gadgebot_frame_end(u8 *obj) {
    u8 *st = *(u8 **)(obj + 0x68);
    moby_colour_pulse_update_us(obj, st + 0x70);
    if (*(u16 *)(obj + 0x96) < 0xFFFF) {
        *(u16 *)(obj + 0x96) = *(u16 *)(obj + 0x96) + 1;
    }
    func_0038CAD0(st + 0x360);
    gadgebot_glow_update(obj);
    if (cheat_big_clank_us != 0 && obj[0x20] != 1) {
        *(f32 *)(st + 0x2A0) = 1.75f;
    }
    joint_layer_drive(obj, st + 0x230, 1, 0.0299999993f, 0.300000012f);
    joint_layer_drive(obj, st + 0x2B0, 0, 0.0299999993f, 0.300000012f);
}
/* localdecomp:end func_L19_003335E8 */
