#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_effects_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L30_00359878 */
extern struct HeroPosition hero_position[];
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
    s32 unk_98;
    u8 pad9c[0x64];
} VidcomicLevel35Moby;

/* Level 35 event: during the first 30 frames, if the hero is within 10 units of the moby named
   at pvars +4, hides it and stops its sounds. */
void vidcomic_level35_update(struct Moby *controller) {
    struct VidcomicLevel35Vars *vars = controller->pvar;

    point_in_cuboid(hero_position, vars->cuboid_index, 0);
    if (vars->moby_index != 0 && frame_counter < 30) {
        if (vec_distance(&hero_position->moby->position, ((VidcomicLevel35Moby *)moby_array)[vars->moby_index].pos) < 10.0f) {
            ((VidcomicLevel35Moby *)moby_array)[vars->moby_index].flags |= 0x41;
            ((VidcomicLevel35Moby *)moby_array)[vars->moby_index].flags &= 0xEFFF;
            ((VidcomicLevel35Moby *)moby_array)[vars->moby_index].unk_98 = 0;
            moby_sounds_stop(&((VidcomicLevel35Moby *)moby_array)[vars->moby_index], 1);
            ((VidcomicLevel35Moby *)moby_array)[vars->moby_index].flags |= 2;
        }
    }
}
/* localdecomp:end func_L30_00359878 */
