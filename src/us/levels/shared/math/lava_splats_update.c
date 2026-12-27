#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/moby.h"
#include "structs/shared_math_records.h"

/* localdecomp:start func_L39_00524168 */
extern f32 game_spring(f32 *, f32, f32 *, f32, f32, f32);
extern s32 timer_tick_us(void *);

/* Updates up to 10 records of the moby's table that are active: scrolls each record's two position
 * values by its velocity (wrapping at -8), and eases a value toward 0.5 or 0 with game_spring, then
 * switches the record's phase. */
void lava_splats_update_us(struct Moby *self)
{
    s32 i, axis;
    struct LavaSplatsRecord *rec;
    f32 *vel, *pos, v;
    struct LavaStreamVars *obj = self->pvar;

    for (i = 0; i < 10; i++) {
        rec = (struct LavaSplatsRecord *)(i * 0x530 + (s32)obj->unk_60);
        if (rec->unk_514 != 1)
            continue;
        vel = (f32 *)&rec->unk_00[1264];
        pos = (f32 *)&rec->unk_00[1280];
        for (axis = 0; axis < 2; axis++) {
            v = pos[axis] + vel[axis];
            pos[axis] = v;
            if (v <= -8.0f)
                pos[axis] = v + 8.0f;
        }
        if (rec->unk_518 == 0) {
            game_spring(&rec->unk_510, 0.5f, (f32 *)rec->unk_51C, 0.00200000009f, 0.000199999995f, 0.0199999996f);
            if (rec->unk_510 == 0.5f) {
                rec->unk_518 = 2;
                rec->timer = 60;
            }
        } else if (rec->unk_518 == 1) {
            game_spring(&rec->unk_510, 0.0f, (f32 *)rec->unk_51C, 0.00200000009f, 0.000199999995f, 0.0199999996f);
            if (rec->unk_510 == 0.0f)
                rec->unk_514 = 0;
        } else if (timer_tick_us(&rec->timer)) {
            rec->unk_518 = 1;
        }
    }
}
/* localdecomp:end func_L39_00524168 */
