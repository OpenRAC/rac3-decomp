#include "common.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

/* localdecomp:start func_L31_00349350 */
extern f32 vidcomic_target_height_margin;

/* Returns 1 if the point's height is below the moby's z plus a margin, so the hero is not far
   above it. */
s32 vidcomic_target_on_level(void *moby, void *point) {
    s32 result;

    result = 1;
    if (!((*(f32 *)((u8 *)point + 8)) < ((*(f32 *)((u8 *)moby + 0x18)) + vidcomic_target_height_margin))) {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L31_00349350 */
