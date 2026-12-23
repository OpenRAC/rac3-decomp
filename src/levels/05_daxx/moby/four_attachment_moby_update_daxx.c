#include "common.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_00361940 */
extern void moby_set_state(s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern void moby_attachments_place(void *, void *);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);

/* Update of a moby with four attachments: on its first frame it builds their transforms, sets a
   byte on each and moves to state 1. While the moby is triggered it keeps the attachments
   placed. */
void four_attachment_moby_update_daxx(void *moby) {
    u8 *pvars;
    u8 *attachment_flag;
    s32 i;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    if (*(u8 *)((u8 *)moby + 0x20) == 0) {
        moby_build_attachment_transforms(moby, pvars, 4, -1, -1, *(s32 *)(pvars + 0x140), 7, 0);
        i = 3;
        attachment_flag = pvars + 0x13D;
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
