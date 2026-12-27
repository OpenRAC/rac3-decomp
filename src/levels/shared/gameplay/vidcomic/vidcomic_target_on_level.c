#include "common.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L31_00349350 */
extern f32 vidcomic_target_height_margin;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} VidcomicTargetOnLevelPoint;


/* Returns 1 if the point's height is below the moby's z plus a margin, so the hero is not far
   above it. */
s32 vidcomic_target_on_level(struct Moby *moby, VidcomicTargetOnLevelPoint *point) {
    s32 result;

    result = 1;
    if (!((point->unk_08) < ((moby->position.z) + vidcomic_target_height_margin))) {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L31_00349350 */
