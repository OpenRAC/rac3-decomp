#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_004DF068 */
typedef struct {
    u8 reserved0[0x600];
    s32 unk_600;
    u8 reserved604[0x4C];
    f32 value650;
    u8 reserved654[8];
    s16 unk_65C;
    u8 reserved65E[0x25C0 - 0x65E];
    u8 *target25C0;
    s32 mode25C4;
} State;

extern struct Hero hero_us;
extern void moby_wobble(u8 *, f32 *, f32 *, f32, f32, f32);

/* When the hero global's mode is 0x81 or 0x50, turns the target moby toward its two stored angles
 * via `moby_wobble`; then, if field 0x65C is set and 0x600 is clear, copies a float (0x650)
 * into the target's +0xF4. */
void hero_surface_wobble_us(void) {
    if (hero_us.state == 0x81 ||
        hero_us.state == 0x50) {
        moby_wobble((u8 *)hero_us.body_moby,
                           (f32 *)&hero_us.unk_738[8],
                           (f32 *)&hero_us.unk_738[12], DEG_TO_RAD(10.0f),
                           DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
    }
    if ((*(State *)&(*(State *)&hero_us)).unk_65C == 0) {
        return;
    }
    if ((*(State *)&(*(State *)&hero_us)).unk_600 != 0) {
        return;
    }
    hero_us.body_moby->rotation.y =
        (*(State *)&(*(State *)&hero_us)).value650;
}
/* localdecomp:end func_L01_004DF068 */
