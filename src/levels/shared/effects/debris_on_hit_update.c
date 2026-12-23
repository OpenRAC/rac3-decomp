#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0039D9D0 */
extern s32 damage_queue_get(u8 *, s32, s32);
extern void func_L01_00451FE0(u8 *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_remove(u8 *);
extern u8 zero_vector[];

/* When anything hits the moby, throws its debris pieces and removes it. */
void debris_on_hit_update(u8 *moby) {
    if (damage_queue_get(moby, -1, 0)) {
        func_L01_00451FE0(moby, 255, zero_vector, 255, 180, 0, 0, 35, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L03_0039D9D0 */
