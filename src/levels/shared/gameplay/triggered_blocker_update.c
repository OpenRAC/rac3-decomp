#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L19_0030D818 */
void moby_set_state(void *, s32, s32);
s32 moby_is_triggered(void *);
void moby_sounds_stop(void *, s32);

/* An invisible blocker that follows the moby's triggered flag: hidden with no collision at
   first, solid while triggered, and passable again once the flag clears. */
void triggered_blocker_update(struct Moby *moby) {
    u8 state;

    state = moby->state;
    switch (state) {                              /* irregular */
    case 0:
        moby_set_state(moby, 1, -1);
        moby->collision = 0;
        moby->mode_flags = (u16) (((moby->mode_flags) | 0x41) & 0xEFFF);
        moby_sounds_stop(moby, 1);
        return;
    case 1:
        if (moby_is_triggered(moby) != 0) {
            moby_set_state(moby, 2, -1);
            moby->collision = (s32) (moby->pclass->collision);
            return;
        }
        return;
    case 2:
        if (moby_is_triggered(moby) == 0) {
            moby_set_state(moby, 1, -1);
            moby->collision = 0;
        }
        break;
    }
}
/* localdecomp:end func_L19_0030D818 */

/* localdecomp:start func_L19_0030D8F8 */
extern s32 point_in_cuboid(s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ s32 cuboid_index;
} MobyCuboidHasPointVarsView;


/* Returns whether a point lies inside the cuboid whose index is at pvar +0x70 of the moby. */
s32 moby_cuboid_has_point(struct Moby *moby, s32 point) {
    return point_in_cuboid(point, ((MobyCuboidHasPointVarsView *)moby->pvar)->cuboid_index, 0) != 0;
}
/* localdecomp:end func_L19_0030D8F8 */
