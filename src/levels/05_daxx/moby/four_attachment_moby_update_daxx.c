#include "common.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_00361940 */
extern void moby_set_state(s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern void moby_attachments_place(void *, void *);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);

/* Update of a moby with four attachments: on its first frame it builds their transforms, sets a
   byte on each and moves to state 1. While the moby is triggered it keeps the attachments
   placed. */
void four_attachment_moby_update_daxx(struct Moby *moby) {
    struct FourAttachmentMobyUpdateDaxxVars *pvars;
    u8 *attachment_flag;
    s32 i;

    pvars = moby->pvar;
    if (moby->state == 0) {
        moby_build_attachment_transforms(moby, pvars, 4, -1, -1, pvars->shrub_group, 7, 0);
        i = 3;
        attachment_flag = &pvars->unk_00[317];
        do {
            *attachment_flag = 1;
            i -= 1;
            attachment_flag -= 0x50;
        } while (i >= 0);
        moby_set_state((s32) moby, 1, -1);
    }
    if (moby_is_triggered(moby)) {
        moby_attachments_place(moby, pvars);
    }
}
/* localdecomp:end func_L05_00361940 */
