#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003C7EF0 */
void moby_sounds_stop(s32, s32);
extern u8 story_flag_b9[];

/* Keeps the moby shown only while the flag byte `story_flag_b9` is set: it restores the draw flags
   and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. Probably a
   display that appears once something has been earned. */
void phoenix_story_flag_b9_display_update(struct Moby *moby) {
    if (moby->state == 0) {
        moby->state = 1U;
    }
    if (story_flag_b9[0] != 0) {
        struct MobyClass *moby_class = moby->pclass;
        moby->mode_flags = (u16) ((moby->mode_flags) & 0xFFBE);
        moby->mode_flags = (u16) ((moby->mode_flags) | (moby_class->mode_flags & 0x1000));
        moby->collision = moby_class->collision;
    } else {
        moby->collision = 0;
        moby->mode_flags = (u16) (((moby->mode_flags) | 0x41) & 0xEFFF);
        moby_sounds_stop((s32) moby, 1);
    }
}
/* localdecomp:end func_L03_003C7EF0 */

/* localdecomp:start func_L03_003C7F78 */
extern unsigned char story_flag_ba[];

/* Keeps the moby shown only while the flag byte `story_flag_ba` is set: it restores the draw flags
   and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. Probably a
   display that appears once something has been earned. */
void phoenix_story_flag_ba_display_update(struct Moby *moby) {
    if (moby->state == 0) {
        moby->state = 1;
    }
    if (story_flag_ba[0] != 0) {
        struct MobyClass *moby_class = moby->pclass;
        unsigned short flags = moby->mode_flags & 0xFFBE;
        moby->mode_flags = flags;
        moby->mode_flags = flags | (moby_class->mode_flags & 0x1000);
        moby->collision = moby_class->collision;
    } else {
        moby->collision = 0;
        moby->mode_flags = ((moby->mode_flags | 0x41) & 0xEFFF);
        moby_sounds_stop((s32) moby, 1);
    }
}
/* localdecomp:end func_L03_003C7F78 */

/* localdecomp:start func_L03_003C8000 */
void moby_sounds_stop(s32, s32);
extern u8 story_flag_bb[];

/* Keeps the moby shown only while the flag byte `story_flag_bb` is set: it restores the draw flags
   and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. Probably a
   display that appears once something has been earned. */
void phoenix_story_flag_bb_display_update(struct Moby *moby) {
    if ((moby->state) == 0) {
        moby->state = 1U;
    }
    if (story_flag_bb[0] != 0) {
        struct MobyClass *moby_class = moby->pclass;
        moby->mode_flags = (u16) ((moby->mode_flags) & 0xFFBE);
        moby->mode_flags = (u16) ((moby->mode_flags) | (moby_class->mode_flags & 0x1000));
        moby->collision = moby_class->collision;
    } else {
        moby->collision = 0;
        moby->mode_flags = (u16) (((moby->mode_flags) | 0x41) & 0xEFFF);
        moby_sounds_stop((s32) moby, 1);
    }
}
/* localdecomp:end func_L03_003C8000 */

/* localdecomp:start func_L03_003C8088 */
void moby_sounds_stop(s32, s32);
extern u8 story_flag_bc[];

/* On its first update, hides the moby and stops its sounds if the flag byte `story_flag_bc` is clear;
   afterwards it does nothing. */
void phoenix_story_flag_bc_hide_once(struct Moby *moby) {
    if ((moby->state) == 0) {
        if (story_flag_bc[0] == 0) {
            moby->collision = 0;
            moby->mode_flags = (u16) (((moby->mode_flags) | 0x41) & 0xEFFF);
            moby_sounds_stop((s32) moby, 1);
        }
        moby->state = 1U;
    }
}
/* localdecomp:end func_L03_003C8088 */

/* localdecomp:start func_L03_003C80E8 */
void moby_sounds_stop(s32, s32);
extern u8 story_flag_bd[];

/* On its first update, hides the moby and stops its sounds if the flag byte `story_flag_bd` is clear;
   afterwards it does nothing. */
void phoenix_story_flag_bd_hide_once(struct Moby *moby) {
    if ((moby->state) == 0) {
        if (story_flag_bd[0] == 0) {
            moby->collision = 0;
            moby->mode_flags = (u16) (((moby->mode_flags) | 0x41) & 0xEFFF);
            moby_sounds_stop((s32) moby, 1);
        }
        moby->state = 1U;
    }
}
/* localdecomp:end func_L03_003C80E8 */

/* localdecomp:start func_L03_003C8148 */
void moby_sounds_stop(s32, s32);
extern u8 story_flag_be[];

/* Keeps the moby shown only while the flag byte `story_flag_be` is set: it restores the draw flags
   and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. Probably a
   display that appears once something has been earned. */
void phoenix_story_flag_be_display_update(struct Moby *moby) {
    struct MobyClass *moby_class;

    if ((moby->state) == 0) {
        moby->state = 1U;
    }
    if (story_flag_be[0] != 0) {
        u16 flags = moby->mode_flags;
        moby_class = moby->pclass;
        flags &= 0xFFBE;
        moby->mode_flags = flags;
        flags |= (moby_class->mode_flags) & 0x1000;
        moby->mode_flags = flags;
        moby->collision = moby_class->collision;
    } else {
        moby->collision = 0;
        moby->mode_flags = (u16) (((moby->mode_flags) | 0x41) & 0xEFFF);
        moby_sounds_stop((s32) moby, 1);
    }
}
/* localdecomp:end func_L03_003C8148 */
