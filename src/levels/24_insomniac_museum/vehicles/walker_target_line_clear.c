#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"

/* localdecomp:start func_L24_00351FD8 */
typedef int u128_t __attribute__((mode(TI)));
extern s32 coll_hit_moby[];
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Returns 1 when nothing blocks the line from just above the moby to the point at pvars+0x220,
   or the only thing hit is the moby at pvars+0x230. */
s32 walker_target_line_clear(u8 *moby) {
    f32 from[4];
    f32 to[4];
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(u128_t *)from = *(u128_t *)(moby + 0x10);
    from[2] += 1.0f;
    *(u128_t *)to = *(u128_t *)(pvars + 0x220);
    if (coll_line(from, to, 0x10, moby, 0) == 0) {
        return 1;
    }
    if (coll_hit_moby[0] != 0) {
        if (coll_hit_moby[0] == *(s32 *)(pvars + 0x230)) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L24_00351FD8 */
