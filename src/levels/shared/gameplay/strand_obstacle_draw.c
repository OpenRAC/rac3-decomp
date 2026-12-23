#include "common.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_003357A0 */
typedef struct {
    u8 pad0[0x38];
    s32 w38;
    u8 pad3C[4];
    s32 a40[2][2];
    f32 f50[2][2];
    s32 a60[2][2];
    f32 f70[2][2];
    u8 pad80[0xDC - 0x80];
    s32 wDC;
} StrandObstacleDrawVars;
typedef struct {
    u8 b[0x100];
} StrandPointRow;
extern StrandPointRow strand_point_rows[];
extern void beam_ribbon_draw(void *, StrandPointRow *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* from rac2-decomp's func_L03_0038AA20 */
void strand_obstacle_draw(u8 *m) {
    StrandObstacleDrawVars *p = *(StrandObstacleDrawVars **)(m + 0x68);
    s32 i;

    for (i = 0; i < 4; i++) {
        beam_ribbon_draw(m, &strand_point_rows[p->wDC + i], p->w38, p->a40[0][0], p->a60[0][0], p->a40[0][1], p->a60[0][1],
                          p->f50[0][0], p->f70[0][0], p->f50[0][1], p->f70[0][1], 0.9f);
        beam_ribbon_draw(m, &strand_point_rows[p->wDC + i + 4], p->w38, p->a40[1][0], p->a60[1][0], p->a40[1][1], p->a60[1][1],
                          p->f50[1][0], p->f70[1][0], p->f50[1][1], p->f70[1][1], 0.1f);
    }
}
/* localdecomp:end func_L19_003357A0 */
