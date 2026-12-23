#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"

/* localdecomp:start func_L03_0039B418 */
s32 moby_is_triggered(void *);
extern s32 moby_array;

/* Once the moby is triggered, sets the word at pvars+0xC of the moby it names (index in its own
   pvars) to 1. */
void phoenix_trigger_relay_update(void *moby) {
    void *linked_pvars;

    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    if (moby_is_triggered(moby) != 0) {
        linked_pvars = *(void **)((u8 *)((moby_array + (*(*(s32 **)((u8 *)moby + 0x68)) << 8))) + 0x68);
        if ((*(s32 *)((u8 *)linked_pvars + 0xC)) != 1) {
            *(s32 *)((u8 *)linked_pvars + 0xC) = 1;
        }
    }
}
/* localdecomp:end func_L03_0039B418 */
