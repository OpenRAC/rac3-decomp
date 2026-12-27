#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L24_00351FD8 */
extern s32 coll_hit_moby[];
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Returns 1 when nothing blocks the line from just above the moby to the point at pvars+0x220,
   or the only thing hit is the moby at pvars+0x230. */
s32 walker_target_line_clear(struct Moby *moby) {
    f32 from[4];
    f32 to[4];
    struct WalkerTargetLineClearVars *pvars = moby->pvar;

    *(vu0_q *)from = *(vu0_q *)&moby->position;
    from[2] += 1.0f;
    *(vu0_q *)to = *(vu0_q *)&pvars->unk_220;
    if (coll_line(from, to, 0x10, moby, 0) == 0) {
        return 1;
    }
    if (coll_hit_moby[0] != 0) {
        if (coll_hit_moby[0] == pvars->unk_230) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L24_00351FD8 */
