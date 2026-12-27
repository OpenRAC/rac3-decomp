#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

extern u8 hero_position_us[];
extern s32 point_in_cuboid_us(void *, s32, s32);

/* localdecomp:start func_L03_003C9AF8 */
extern u8 phoenix_announcer_line_index[];
extern u8 item_owned_1e_us[];
extern s32 phoenix_announcer_line_crew_bits_us[];
extern s32 crew_present_mask_us;
__asm__(".extern D_L03_001DE898, 16");
__asm__(".extern D_00142757, 16");
__asm__(".extern D_00142CBE, 16");
extern void moby_set_state(void *, s32, s32);
extern void moby_change_state(void *, s32, s32);
extern s32 rand_int_us(s32, s32);
extern void phoenix_announcer_check_skill_points_us(void *);

/* Steps a moby: on the first call initialises its fields and picks a random timer, then picks state
 * 1 to 4 from hero point-in-cuboid tests and calls moby_set_state with it. */
void phoenix_announcer_update_state_us(struct Moby *a0) {
    struct PhoenixAnnouncerVars *s;
    s32 v;
    s32 i;
    s = a0->pvar;
    if (a0->state == 0) {
        a0->update_dist = 0xFF;
        s->enabled_mask = 0x3F;
        i = phoenix_announcer_line_index[0];
        if ((((crew_present_mask_us >> phoenix_announcer_line_crew_bits_us[i]) ^ 1) & 1) != 0) {
            s->advance_pending = 1;
        }
        moby_set_state(a0, 1, -1);
        v = rand_int_us(0x4B0, 0x960);
        s->line_timer = v;
    }
    v = 1;
    if (item_owned_1e_us[0] != 0) {
        if (point_in_cuboid_us(hero_position_us, s->quiet_cuboid, 0) != 0) {
            v = 2;
        } else if (point_in_cuboid_us(hero_position_us, s->cuboid_index, 0) != 0) {
            v = 3;
        }
    }
    if (point_in_cuboid_us(hero_position_us, s->timing_cuboid, 0) != 0) {
        v = 4;
    }
    moby_change_state(a0, v, -1);
    phoenix_announcer_check_skill_points_us(a0);
}
/* localdecomp:end func_L03_003C9AF8 */
