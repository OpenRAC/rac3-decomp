#include "common.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003FB570 */
extern void walker_step_in_place(void);
extern s32 walker_frame_move_to(char *, char *);

/* Moves the moby's walker for this frame: in place when pvar 0x3DA is 0, otherwise through the
   frame-relative move with the moby's own position as the goal. */
void soldier_bot_l20_walker_move(char *moby)
{
    if (*(short *)(*(char **)(moby + 0x68) + 0x3DA) == 0) {
        walker_step_in_place();
    } else {
        walker_frame_move_to(moby, moby + 0x10);
    }
}
/* localdecomp:end func_L20_003FB570 */
