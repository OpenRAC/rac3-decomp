#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"

/* declared by functions of L39_00550D48.c, which this file was cut from */
extern s32 sniper_trail_update_mp(struct Moby *);

/* localdecomp:start func_L39_00551918 */
extern u8 sniper_trail_points_mp[];
extern f32 angle_add(f32, f32);
extern void sniper_trail_place_point_mp(u8 *rec, s32 index);
extern s32 timer_tick_short(void *p);

/* Spins every point of the shot's trail by its own rate and scrolls the trail texture, wrapping
   within 4 units. Returns nonzero while the trail's timer has not run out. */
s32 sniper_trail_update_mp(struct Moby *moby) {
    struct SniperVars *shot = moby->pvar;
    struct SniperTrailRec *trail = (struct SniperTrailRec *)(sniper_trail_points_mp + shot->slot * 0x12C0);
    s32 count = shot->count;
    s32 i = 0;
    struct SniperTrailRec *rec;
    f32 scroll;
    if (count > 0) {
        rec = trail;
        do {
            rec->angle = angle_add(rec->angle, rec->angle2);
            sniper_trail_place_point_mp((u8 *)trail, i);
            rec = (struct SniperTrailRec *)((u8 *)rec + 0x30);
            i++;
        } while (i < count);
    }
    scroll = shot->scroll;
    if (scroll > 7.0f) {
        shot->scroll = 0.0f;
    } else if (scroll < -7.0f) {
        shot->scroll = 0.0f;
    }
    scroll = shot->scroll - 0.07500000298f;
    shot->scroll = scroll;
    if (scroll <= -4.0f)
        shot->scroll = scroll + 4.0f;
    return timer_tick_short(shot->unk_32) == 0;
}
/* localdecomp:end func_L39_00551918 */
