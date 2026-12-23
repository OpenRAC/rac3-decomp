#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00550D48.c, which this file was cut from */
extern s32 sniper_trail_update_mp(u8 *);

/* localdecomp:start func_L39_00551918 */
extern u8 sniper_trail_points_mp[];
extern f32 angle_add(f32, f32);
extern void sniper_trail_place_point_mp(u8 *rec, s32 index);
extern s32 timer_tick_short(void *p);

/* Spins every point of the shot's trail by its own rate and scrolls the trail texture, wrapping
   within 4 units. Returns nonzero while the trail's timer has not run out. */
s32 sniper_trail_update_mp(u8 *moby) {
    u8 *shot = *(u8 **)(moby + 0x68);
    u8 *trail = sniper_trail_points_mp + shot[0x3A] * 0x12C0;
    s32 count = *(s16 *)(shot + 0x30);
    s32 i = 0;
    u8 *rec;
    f32 scroll;
    if (count > 0) {
        rec = trail;
        do {
            *(f32 *)(rec + 0x20) = angle_add(*(f32 *)(rec + 0x20), *(f32 *)(rec + 0x28));
            sniper_trail_place_point_mp(trail, i);
            rec += 0x30;
            i++;
        } while (i < count);
    }
    scroll = *(f32 *)(shot + 0x48);
    if (scroll > 7.0f) {
        *(f32 *)(shot + 0x48) = 0.0f;
    } else if (scroll < -7.0f) {
        *(f32 *)(shot + 0x48) = 0.0f;
    }
    scroll = *(f32 *)(shot + 0x48) - 0.07500000298f;
    *(f32 *)(shot + 0x48) = scroll;
    if (scroll <= -4.0f)
        *(f32 *)(shot + 0x48) = scroll + 4.0f;
    return timer_tick_short(shot + 0x32) == 0;
}
/* localdecomp:end func_L39_00551918 */
