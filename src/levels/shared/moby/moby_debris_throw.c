#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0043FC00 */
extern u8 *moby_damage_record(void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Throws debris pieces off a moby (func_L01_00451FE0), unless its damage record has the value 2
   at +0xE. */
void moby_debris_throw(void *moby, s32 piece_mask, u8 *base_velocity, s32 a3, s32 a4, f32 speed_min, f32 speed_max, f32 rise_min, f32 rise_max, u8 a5, f32 f4, f32 f5,
                       s32 a6, s32 a7, f32 f6) {
    u8 *record = moby_damage_record(moby);
    if (record != 0 && record[0xE] == 2) {
        return;
    }
    func_L01_00451FE0(moby, piece_mask, base_velocity, speed_min, speed_max, rise_min, rise_max, a5, f4, f5, a6, a7, 0, 0, -1.0f, f6, a3, a4);
}
/* localdecomp:end func_L03_0043FC00 */
