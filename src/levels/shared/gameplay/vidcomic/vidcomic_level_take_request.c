#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L30_00358618 */
extern void moby_set_state(void *, s32, s32);
extern u8 story_flags[];
/* Takes a pending level request from the byte at `story_flags` + 0x52 and clears it: 1, 2 or 3 put
   the controller in state 5 (completion), 4 or 2. */
void vidcomic_level_take_request(void *controller) {
    struct StoryFlag *progress = story_flags;
    if (progress->unk_52 == 1) {
        moby_set_state(controller, 5, -1);
    }
    if (progress->unk_52 == 2) {
        moby_set_state(controller, 4, -1);
    }
    if (progress->unk_52 == 3) {
        moby_set_state(controller, 2, -1);
    }
    progress->unk_52 = 0;
}
/* localdecomp:end func_L30_00358618 */
