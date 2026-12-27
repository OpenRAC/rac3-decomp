#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xB0];
    /* 0xB0 */ f32 height;
} GadgebotSetTargetHeightVarsView;


/* localdecomp:start func_L19_00349AF0 */
/* Stores a height in the moby's pvars; the caller passes the difference between two z positions. */
void gadgebot_set_target_height(struct Moby *moby, f32 height) {
    ((GadgebotSetTargetHeightVarsView *)moby->pvar)->height = height;
}
/* localdecomp:end func_L19_00349AF0 */
