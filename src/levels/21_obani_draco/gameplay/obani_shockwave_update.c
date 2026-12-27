#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L21_003B1960 */
s32 timer_tick_short(void *);
void moby_remove(void *);
void draw_callback2_add(void *, void *);
void obani_shockwave_damage(void *, void *);
extern u8 D_L21_003B1F10[];

/* Update of the arc shock wave: counts its age, starts a 12 frame fade after 120 frames and
   removes it when the fade ends. On other frames it applies the wave's damage, and it queues the
   draw. */
void obani_shockwave_update(struct Moby *moby) {
    struct ObaniShockwaveVars *pvars;

    pvars = moby->pvar;
    pvars->age = (u16) ((pvars->age) + 1);
    if (((pvars->fade_timer) != 0) && (timer_tick_short(&pvars->fade_timer) != 0)) {
        moby_remove(moby);
        return;
    }
    if (((s16) (pvars->age) >= 0x79) && ((pvars->fade_timer) == 0)) {
        pvars->fade_timer = 0xC;
    } else {
        obani_shockwave_damage(moby, pvars);
    }
    draw_callback2_add(D_L21_003B1F10, moby);
}
/* localdecomp:end func_L21_003B1960 */
