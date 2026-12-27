#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "common.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L05_003BB4D8 */

extern ZapStrandTimers zap_path_rebuild_timers_us[];
extern ZapStrandTimers zap_path_rebuild_periods_daxx_us[];
extern s32 zap_lifetime_frames_daxx_us;
__asm__(".extern D_L05_001DEB20, 4");
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 rand_angle_us(void);

/* Spawns a zap (class 0x1B6F) at *a0 aimed at *a3 for the owner a1, following the owner's joint
   t0 and using path slot t1. Owners of class 0x1BF6 get a ten times longer lifetime. */
struct Moby *scoutbot_zap_us(Vec4f *position, struct Moby *owner, void *unused, Vec4f *direction,
                              s32 pattern, s32 slot) {
    struct Moby *moby;
    struct ScoutbotZapVars *pvars;
    s32 i;
    s32 lifetime;

    moby = moby_spawn_us(0x1B6F, 0x80);
    if (moby != 0) {
        pvars = moby->pvar;
        pvars->slot = slot;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 0;
        moby->parent = owner;
        *(vu0_q *)&pvars->unk_30 = *(vu0_q *)direction;
        *(vu0_q *)&moby->position = *(vu0_q *)position;
        lifetime = zap_lifetime_frames_daxx_us;
        pvars->frames = lifetime;
        if (owner->oclass == 0x1BF6) {
            pvars->frames = lifetime * 10;
        }
        pvars->joint = pattern;
        pvars->unk_14 = 1.0f / (f32)pvars->frames;
        moby->rotation.x = rand_angle_us();
        moby->rotation.y = rand_angle_us();
        moby->rotation.z = rand_angle_us();
        pvars->angle = rand_angle_us();
        pvars->angle2 = rand_angle_us();
        pvars->angle3 = rand_angle_us();
        for (i = 0; i < 3; i++) {
            zap_path_rebuild_timers_us[pvars->slot].h[i] = -1;
            zap_path_rebuild_periods_daxx_us[pvars->slot].h[i] = 5;
        }
        moby->state = 0;
    }
    return moby;
}
/* localdecomp:end func_L05_003BB4D8 */
