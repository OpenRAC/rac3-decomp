#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_00320F08 */
extern u8 D_00142CA5[];
extern u32 D_00142C50[];
extern u32 help_slot_278_levels[];
extern u32 help_slot_163_levels[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 hero_position[];
extern s32 game_mode_current;
extern s32 D_L16_001E6EF0 __attribute__((section(".data")));
extern s16 *moby_group_table[];
extern u8 *moby_array;
__asm__(".extern D_L16_001E015C, 16");
extern s32 moby_group_max_id_kerwan;
extern s32 frame_counter;
extern s32 level_change_source_level;
extern void help_show(s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void ship_sequence_skip(void);

/* Update of a level controller: asks for two help messages when their conditions hold, hides a
   moby group in a certain cutscene or once a game bit is set, and early on may skip the
   departure sequence. */
void level16_script_update(struct Moby *moby) {
    s32 *pvars = moby->pvar;
    struct Moby *member;
    s16 *entry;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        moby->state = 1;
    }
    if (moby->state != 1) {
        return;
    }
    if (D_00142CA5[0] != 0 && !(help_slot_278_levels[0] & (1 << level_current))) {
        help_show(0x1428, 0x116);
    }
    if (point_in_cuboid(hero_position, pvars[0], 0) != 0 && !(help_slot_163_levels[0] & (1 << level_current))) {
        help_show(0xCFC, 0xA3);
    }
    if (pvars[2] != -1) {
        if ((game_mode_current == 2 && D_L16_001E6EF0 == 3) || (D_00142C50[0] & 0x10000)) {
            entry = moby_group_table[pvars[2]];
            while ((pvars[2] & 0xFF) != 0xFF && pvars[2] <= moby_group_max_id_kerwan && entry != 0 && (entry[-1] >= 0 || entry == moby_group_table[pvars[2]])) {
                member = (struct Moby *)(moby_array + ((*(u16 *)entry & 0x7FFF) << 8));
                if (member == 0) break;
                member->collision = 0;
                member->mode_flags = (member->mode_flags | 0x41) & ~0x1000;
                moby_sounds_stop(member, 1);
                entry++;
            }
        }
    }
    if (frame_counter < 0x1E && level_change_source_level == 0x1A) {
        ship_sequence_skip();
    }
}
/* localdecomp:end func_L16_00320F08 */
