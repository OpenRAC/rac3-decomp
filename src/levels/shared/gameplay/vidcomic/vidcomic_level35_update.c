#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00359878 */
extern u8 hero_position[];
extern s32 frame_counter;
extern u8 *moby_array;
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 vec_distance(void *, void *);
extern void moby_sounds_stop(void *, s32);

typedef struct {
    u8 pad0[0x10];
    u8 pos[0x24];
    u16 flags;
    u8 pad36[0x62];
    s32 x98;
    u8 pad9c[0x64];
} VidcomicLevel35Moby;

/* Level 35 event: during the first 30 frames, if the hero is within 10 units of the moby named
   at pvars +4, hides it and stops its sounds. */
void vidcomic_level35_update(u8 *controller) {
    u8 *vars = *(u8 **)(controller + 0x68);

    point_in_cuboid(hero_position, *(s32 *)(vars + 0x40), 0);
    if (*(s32 *)(vars + 4) != 0 && frame_counter < 30) {
        if (vec_distance(*(u8 **)(hero_position + 0x2540) + 0x10, ((VidcomicLevel35Moby *)moby_array)[*(s32 *)(vars + 4)].pos) < 10.0f) {
            ((VidcomicLevel35Moby *)moby_array)[*(s32 *)(vars + 4)].flags |= 0x41;
            ((VidcomicLevel35Moby *)moby_array)[*(s32 *)(vars + 4)].flags &= 0xEFFF;
            ((VidcomicLevel35Moby *)moby_array)[*(s32 *)(vars + 4)].x98 = 0;
            moby_sounds_stop(&((VidcomicLevel35Moby *)moby_array)[*(s32 *)(vars + 4)], 1);
            ((VidcomicLevel35Moby *)moby_array)[*(s32 *)(vars + 4)].flags |= 2;
        }
    }
}
/* localdecomp:end func_L30_00359878 */
