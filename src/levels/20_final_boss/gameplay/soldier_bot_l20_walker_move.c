#include "common.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003FB570 */
extern void walker_step_in_place(void);
extern s32 walker_frame_move_to(struct Moby *, char *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x3DA];
    /* 0x3DA */ short unk_3DA;
} SoldierBotL20WalkerMoveVars;


/* Moves the moby's walker for this frame: in place when pvar 0x3DA is 0, otherwise through the
   frame-relative move with the moby's own position as the goal. */
void soldier_bot_l20_walker_move(struct Moby *moby)
{
    if (((SoldierBotL20WalkerMoveVars *)moby->pvar)->unk_3DA == 0) {
        walker_step_in_place();
    } else {
        walker_frame_move_to(moby, &moby->position);
    }
}
/* localdecomp:end func_L20_003FB570 */
