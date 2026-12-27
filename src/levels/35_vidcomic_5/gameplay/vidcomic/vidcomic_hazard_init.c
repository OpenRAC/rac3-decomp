#include "common.h"
#include "names/levels/data_35.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_5.h"
#include "structs/moby.h"

/* localdecomp:start func_L35_003A5F00 */
extern struct Moby *vidcomic_moby_base_l35;
extern u8 *cuboid_table;
__asm__(".extern D_L35_001DF980, 4");
extern s32 vidcomic_spline_table[];
extern void moby_set_state(void *, s32, s32);

/* Initializes the rising hazard: scales its four rise speeds by 0.02, sets the start height,
   activates the linked moby, resolves its linked cuboid and second table entry, and moves to
   state 1. */
void vidcomic_hazard_init(struct Moby *moby) {
    struct VidcomicHazardL35Vars *pvars;
    f32 *speed;
    s32 i;
    struct Moby *linked_moby;
    f32 start_height;

    moby->update_dist = 0xFF;
    pvars = moby->pvar;
    moby->draw_dist = 0;
    speed = (f32 *)&pvars->unk_00[16];
    for (i = 3; i >= 0; i--) {
        *speed = *speed * 0.020000001f;
        speed++;
    }
    start_height = pvars->start_height;
    linked_moby = &vidcomic_moby_base_l35[pvars->vidcomic_moby_base_index];
    pvars->height = start_height;
    pvars->unk_58 = 0;
    linked_moby->in_view = 1;
    linked_moby->mode_flags &= ~1;
    if (pvars->cuboid_index != -1) {
        pvars->unk_60 = cuboid_table + pvars->cuboid_index * 0x80;
    }
    if (pvars->vidcomic_spline_index != -1) {
        pvars->unk_68 = vidcomic_spline_table[pvars->vidcomic_spline_index];
    }
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L35_003A5F00 */
