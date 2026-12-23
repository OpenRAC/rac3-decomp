#include "common.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L33_003A4920 */
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update of a moby that waits to be triggered, then sets off an explosion where it is and hides
   itself for good. */
void vidcomic_triggered_explosion_update(u8 *moby) {
    switch (moby[0x20]) {
    case 0:
        if (moby_is_triggered(moby) != 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            explosion_spawn(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        break;
    }
}
/* localdecomp:end func_L33_003A4920 */
