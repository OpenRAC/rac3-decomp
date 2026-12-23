#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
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
void obani_shockwave_update(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    *(u16 *)((u8 *)pvars + 0x7A) = (u16) ((*(u16 *)((u8 *)pvars + 0x7A)) + 1);
    if (((*(s16 *)((u8 *)pvars + 0x78)) != 0) && (timer_tick_short(pvars + 0x78) != 0)) {
        moby_remove(moby);
        return;
    }
    if (((s16) (*(u16 *)((u8 *)pvars + 0x7A)) >= 0x79) && ((*(s16 *)((u8 *)pvars + 0x78)) == 0)) {
        *(s16 *)((u8 *)pvars + 0x78) = 0xC;
    } else {
        obani_shockwave_damage(moby, pvars);
    }
    draw_callback2_add(D_L21_003B1F10, moby);
}
/* localdecomp:end func_L21_003B1960 */
