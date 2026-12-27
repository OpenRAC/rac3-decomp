#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

extern struct Hero hero_us;
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_004E1698 */
#include "vu0.h"

extern void hero_local_tilt_angles(void *, void *);
extern void hero_velocity_along(f32);

/* Only in hero state 0x9D: sets the hero's speed (field 0x1B4) from a fixed value by direction (the
 * moby's flag 0x8000 flips it) and calls hero_velocity_along with 0 or pi, while below a frame
 * count. */
void vidcomic_melee_lunge_us(void) {
    f32 g;
    f32 dir;
    s32 n;
    f32 buf[4];

    if (hero_us.state != 0x9D) {
        return;
    }
    dir = 1.0f;
    if (hero_us.body_moby->mode_flags & 0x8000) {
        dir = -1.0f;
    }
    g = 0.0f;
    n = 0;
    switch (hero_us.attack_record) {
    case 0:
        g = 0.183333337f;
        n = 7;
        break;
    case 1:
        g = 0.183333337f;
        n = 7;
        break;
    case 2:
        g = 0.183333337f;
        n = 7;
        break;
    }
    dir *= 1.7f;
    hero_local_tilt_angles(&hero_us.ground_normal, buf);
    hero_us.ground_pitch = buf[1];
    if (hero_us.state_timer < n) {
        hero_us.speed = fabs_asm(g * dir);
        if (dir > 0.0f) {
            hero_velocity_along(0.0f);
        } else {
            hero_velocity_along(3.1415927f);
        }
    } else {
        hero_us.speed = 0.0f;
    }
}
/* localdecomp:end func_L30_004E1698 */
