#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_collision_records.h"
#include "vu0.h"
#include "structs/collision_types.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_0035A1B8 */
extern u8 whip_scorch_marks_us[];
extern void vec_copy_unless_flag(void *, void *);
extern void game_spring(f32 *, f32, f32 *, f32, f32, f32);
extern s32 timer_tick_us(s32 *);

/* Updates the 25-record table: for each active record scrolls two vec4 values and two positions
 * (wrapping at -8), and runs a fade-in, 60-frame hold and fade-out state using game_spring and
 * timer_tick. */
void whip_scorch_update_us(void)
{
    int index, axis;
    struct WhipScorchMark *record;
    float *position, *velocity, value, cur;

    char *base = whip_scorch_marks_us;

    for (index = 0; index < 25; index++) {
        record = (index * 0x530 + base);
        if (record->unk_514 != 1)
            continue;
        velocity = (float *)&record->unk_00[1264];
        position = (float *)&record->unk_00[1280];
        for (axis = 0; axis < 2; axis++) {
            vec_copy_unless_flag((s8 *)&record->unk_00[32] + axis * 16, (s8 *)&record->unk_00[32] + axis * 16);
            cur = position[axis];
            value = cur + velocity[axis];
            position[axis] = value;
            if (value <= -8.0f)
                position[axis] = value + 8.0f;
        }
        if (record->unk_518 == 0) {
            game_spring(&record->unk_510, 0.5f, (float *)record->unk_51C, 0.00200000009f, 0.000199999995f, 0.0199999996f);
            cur = record->unk_510;
            if (cur == 0.5f) {
                record->unk_518 = 2;
                record->timer = 60;
            }
        } else if (record->unk_518 == 1) {
            game_spring(&record->unk_510, 0.0f, (float *)record->unk_51C, 0.00200000009f, 0.000199999995f, 0.0199999996f);
            cur = record->unk_510;
            if (cur == 0.0f)
                record->unk_514 = 0;
        } else if (timer_tick_us(&record->timer)) {
            record->unk_518 = 1;
        }
    }
}
/* localdecomp:end func_L01_0035A1B8 */
