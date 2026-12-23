#include "common.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_003BDE48 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BDE48;
extern void gravity_up(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void breakable_destroy(u8 *, s32, V4_3BDE48 *, s32, s32, s32, s32, s32, f32, f32, s32);

/* Update of a breakable object: once it is hit, breaks it into pieces (mask 3) and leaves a
   class 0x1EDD moby in its place. */
void breakable_wreck_1edd_update(u8 *moby)
{
    V4_3BDE48 up;

    gravity_up(moby + 0x10, &up);
    if (damage_queue_get(moby, -1, 0) != 0) {
        breakable_destroy(moby, 3, &up, 1, 0x1EDD, 1, 1, 1, 2.0f, 1.0f, 0x80302020);
    }
}
/* localdecomp:end func_L11_003BDE48 */
