#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

typedef struct {
    u8 pad0[0x740];
    f32 first;
    f32 second;
    u8 pad748[0x25C0 - 0x748];
    u8 *object;
    s32 mode;
} Global;

/* localdecomp:start func_L02_004B4968 */
extern struct Hero hero_us;
extern void func_L02_00422FA0(u8 *, f32 *, f32 *, f32, f32, f32);

/* When the hero global's mode is 0x81 or 0x50, turns the target object toward its two stored angles
 * via func_L02_00422FA0 with fixed rate limits. */
void hero_body_wobble_update_us(void) {
    Global *global = &hero_us;
    if (global->mode != 0x81 && global->mode != 0x50) {
        return;
    }
    func_L02_00422FA0(global->object, &global->first, &global->second,
                       DEG_TO_RAD(10.0f), DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
}
/* localdecomp:end func_L02_004B4968 */
