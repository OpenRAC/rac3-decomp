#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} PhoenixHingedCoverInitVars;



/* localdecomp:start func_L03_003A2328 */
void moby_set_state(s32, s32, s32);
/* On the moby's first frame, clears the opening amount at pvars+4 and goes to state 1. */
void phoenix_hinged_cover_init(struct Moby *moby) {
    if ((moby->state) == 0) {
        ((PhoenixHingedCoverInitVars *)moby->pvar)->unk_04 = 0;
        moby_set_state((s32) moby, 1, -1);
    }
}
/* localdecomp:end func_L03_003A2328 */

/* localdecomp:start func_L03_003A2360 */
extern unsigned char story_flags[];

/* Returns 1 if all progress flags 0xB0 to 0xBE are set. */
int phoenix_hinged_cover_flags_complete(void)
{
    int i;
    for (i = 0xB0; i < 0xBF; i++) {
        if (story_flags[i] == 0)
            return 0;
    }
    return 1;
}
/* localdecomp:end func_L03_003A2360 */
