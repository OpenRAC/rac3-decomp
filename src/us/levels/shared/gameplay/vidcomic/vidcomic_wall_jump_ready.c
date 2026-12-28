#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

extern struct Hero hero_us;
#include "vu0.h"
extern f32 fast_atan2_us(f32, f32);
#include "vu0.h"

/* localdecomp:start func_L30_004E1ED8 */

typedef struct {
    u8 pad0[0x40];
    f32 unk_40;
    f32 unk_44;
} VidcomicCollNormalView;

extern VidcomicCollNormalView D_L30_001E9000_004E1ED8;
extern s32 hero_wall_probe(f32 *out, f32 scale, f32 amount);
extern s32 hero_was_in_state_within(s32, s32);
extern f32 angle_between_us(f32, f32);

/* Returns 1 when `hero_wall_probe` probes find a wall within range ahead of the hero and the hero
 * faces it within 90 degrees, else 0. */
s32 vidcomic_wall_jump_ready_us(void) {
    f32 buf[4];
    f32 s;

    if (hero_us.ground_clearance < 0.5f) {
        return 0;
    }
    if (!hero_wall_probe(buf, 0.3f, 2.0f)) {
        return 0;
    }
    s = 4.0f;
    if (hero_us.state == 0xA7 || hero_was_in_state_within(0xA7, 0x5A)) {
        s = 2.0f;
    }
    if (hero_was_in_state_within(0xA9, 10)) {
        s = 2.0f;
    }
    if (!hero_wall_probe(buf, s, 2.0f)) {
        return 0;
    }
    if (0.1f < buf[0]) {
        return 0;
    }
    if (angle_between_us(fast_atan2_us(D_L30_001E9000_004E1ED8.unk_40, D_L30_001E9000_004E1ED8.unk_44), hero_us.rot.z) < DEG_TO_RAD(90.0f)) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L30_004E1ED8 */
