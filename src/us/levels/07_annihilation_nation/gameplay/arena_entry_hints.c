#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L07_003BFAF8 */
extern u8 story_flags_us[];
extern u8 item_owned_1e_us[];
extern u16 D_001A8070[];
extern u8 hero_position_us[];
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void help_show(s32, s32);
extern s32 sound_stream_queue_add(s32, s32, s32, s32);

/* Checks whether the moby's target is reached with `point_in_cuboid_us`; the first time it is, calls
 * `help_show` (0xB8F) when a flag is clear, and plays sound 0x73 once, marking bit 0 of a
 * global byte. */
void arena_entry_hints_us(struct Moby *a0) {
    struct Arena2Vars *s2;
    struct StoryFlag *s1;
    u8 s0;

    s0 = 0xFF;
    s2 = a0->pvar;
    if (item_owned_1e_us[0] == 0) {
        if (D_001A8070[0] == 0) {
            s0 = point_in_cuboid_us(hero_position_us, s2->cuboid_index, 0);
            if (s0 != 0) {
                help_show(0xB8F, 0x32);
            }
        }
    }
    s1 = story_flags_us;
    if (s1->unk_8F != 0) {
        if ((s1->unk_D9 ^ 1) & 1) {
            if (s0 == 0xFF) {
                s0 = point_in_cuboid_us(hero_position_us, s2->cuboid_index, 0);
            }
            if (s0 != 0) {
                sound_stream_queue_add(0x73, 0, 0, 0x78);
                s1->unk_D9 |= 1;
            }
        }
    }
}
/* localdecomp:end func_L07_003BFAF8 */
