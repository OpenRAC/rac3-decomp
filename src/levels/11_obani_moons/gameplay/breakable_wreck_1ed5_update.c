#include "common.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L11_003BDD28 */
extern s32 damage_queue_get(void *, s32, s32);
extern void gravity_up(void *, void *);
extern void breakable_destroy(void *, s32, void *, s32, s32, s32, s32, s32, u32, f32, f32);

/* Update of a breakable object: once it is hit, breaks it into pieces (mask 7) and leaves a
   class 0x1ED5 moby in its place. */
void breakable_wreck_1ed5_update(struct Moby *moby) {
    u8 up[16];

    gravity_up(&moby->position, up);
    if (damage_queue_get(moby, -1, 0) != 0) {
        breakable_destroy(moby, 7, up, 1, 0x1ED5, 1, 1, 1, 0x80302020, 1.5f, 0.6f);
    }
}
/* localdecomp:end func_L11_003BDD28 */
