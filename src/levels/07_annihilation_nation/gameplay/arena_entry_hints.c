#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"


/* declared by functions of L07_003C0710.c, which this file was cut from */
extern u8 story_flags[];
extern u8 item_owned_1e_us[];

/* localdecomp:start func_L07_003C1430 */
extern u8 vidcomic_issue_3_available[];

/* Returns 1 for every challenge except the first, for which it returns the byte `vidcomic_issue_3_available`[0];
   the result screen uses it to decide whether it may move on. */
u8 arena_challenge_can_continue(s32 challenge) {
    u8 allowed;

    allowed = 1;
    if (challenge == 0) {
        allowed = vidcomic_issue_3_available[0];
    }
    return allowed;
}
/* localdecomp:end func_L07_003C1430 */

/* localdecomp:start func_L07_003C1448 */
extern u16 D_001A8070[];
extern u8 hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 help_show(s32, s32);
extern s32 sound_stream_queue_add(s32, s32, s32, s32);

/* While the terminal is idle, shows a help message and queues a voice line once each, when the
   hero enters the terminal's cuboid and the progress conditions hold. */
void arena_entry_hints(struct Moby *moby) {
    struct Arena2Vars *vars;
    struct StoryFlag *progress;
    u8 in_cuboid;

    in_cuboid = 0xFF;
    vars = moby->pvar;
    if (item_owned_1e_us[0] == 0) {
        if (D_001A8070[0] == 0) {
            in_cuboid = point_in_cuboid(hero_position, vars->cuboid_index, 0);
            if (in_cuboid != 0) {
                help_show(0xB8F, 0x32);
            }
        }
    }
    progress = story_flags;
    if (progress->unk_8F != 0) {
        if ((progress->unk_D9 ^ 1) & 1) {
            if (in_cuboid == 0xFF) {
                in_cuboid = point_in_cuboid(hero_position, vars->cuboid_index, 0);
            }
            if (in_cuboid != 0) {
                sound_stream_queue_add(0x73, 0, 0, 0x64);
                progress->unk_D9 |= 1;
            }
        }
    }
}
/* localdecomp:end func_L07_003C1448 */
