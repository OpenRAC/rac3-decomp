#include "common.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `megabot_death_update` in src/levels/shared/gameplay/megabot_walk_update.c:
 * w28 = 30 against PAL's 25 (60 Hz).
 */
/* localdecomp:start func_L06_003572B8 */
#include "vu0.h"

extern int moby_state_entered(u8 *);
extern void moby_anim_blend_with_part(u8 *, struct MegabotRecord *, int, int, int);
extern s32 megabot_turret_center_us(u8 *, struct MegabotRecord *);
extern void megabot_reset_volley(s32, struct MegabotRecord *);
extern s32 anim_frame_reached_us(void *, f32);
extern void megabot_destroy_us(u8 *, struct MegabotRecord *);
extern struct CameraTransformMegabot camera_transform_megabot_us;
/* Death animation: plays sequence 0x13 with what is probably a screen shake at frames 21 and 53,
   then destroys the robot and returns 5. */
s32 megabot_death_update_us(struct Moby *a0) {
    struct MegabotRecord *v = a0->pvar;
    if (moby_state_entered(a0)) {
        moby_anim_blend_with_part(a0, v, 0x13, 0, 10);
        megabot_reset_volley((s32)a0, v);
        v->unk_384 = 0;
        qzero(&v->unk_110);
    }
    megabot_turret_center_us(a0, v);
    if (anim_frame_reached_us(a0, 21.0f) || anim_frame_reached_us(a0, 53.0f)) {
        camera_transform_megabot_us.unk_20 = 0.1f;
        camera_transform_megabot_us.unk_28 = 30;
        camera_transform_megabot_us.unk_2C = 0;
    }
    if (a0->anim_flags & 2) {
        megabot_destroy_us(a0, v);
        return 5;
    }
    return 0;
}
/* localdecomp:end func_L06_003572B8 */
