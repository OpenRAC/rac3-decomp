#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemy.h"

/* localdecomp:start func_L03_0043FC00 */
extern struct DamageRecord *moby_damage_record(void *);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);

/*
 * Throws debris pieces off a moby (`crate_debris_spawn`), unless its damage record has the value
 * 2.
 */
void moby_debris_throw(struct Moby *moby, s32 piece_mask, u8 *base_velocity, s32 a3, s32 a4, f32 speed_min, f32 speed_max, f32 rise_min, f32 rise_max, u8 a5, f32 f4, f32 f5,
                       s32 a6, s32 a7, f32 f6) {
    struct DamageRecord *record = moby_damage_record(moby);
    if (record != 0 && record->life_state == 2) {
        return;
    }
    crate_debris_spawn(moby, piece_mask, base_velocity, speed_min, speed_max, rise_min, rise_max, a5, f4, f5, a6, a7, 0, 0, -1.0f, f6, a3, a4);
}
/* localdecomp:end func_L03_0043FC00 */
