#include "common.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L19_003357A0 */
typedef struct {
    u8 pad0[0x38];
    s32 point_count;
    u8 pad3C[4];
    s32 unk_40[2][2];
    f32 unk_50[2][2];
    s32 unk_60[2][2];
    f32 unk_70[2][2];
    u8 pad80[0xDC - 0x80];
    s32 unk_DC;
} StrandObstacleDrawVars;
extern StrandPointRow strand_point_rows[];
extern void beam_ribbon_draw(void *, StrandPointRow *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* from rac2-decomp's func_L03_0038AA20 */
void strand_obstacle_draw(struct Moby *m) {
    StrandObstacleDrawVars *p = m->pvar;
    s32 i;

    for (i = 0; i < 4; i++) {
        beam_ribbon_draw(m, &strand_point_rows[p->unk_DC + i], p->point_count, p->unk_40[0][0], p->unk_60[0][0], p->unk_40[0][1], p->unk_60[0][1],
                          p->unk_50[0][0], p->unk_70[0][0], p->unk_50[0][1], p->unk_70[0][1], 0.9f);
        beam_ribbon_draw(m, &strand_point_rows[p->unk_DC + i + 4], p->point_count, p->unk_40[1][0], p->unk_60[1][0], p->unk_40[1][1], p->unk_60[1][1],
                          p->unk_50[1][0], p->unk_70[1][0], p->unk_50[1][1], p->unk_70[1][1], 0.1f);
    }
}
/* localdecomp:end func_L19_003357A0 */
