#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003C7EF0 */
void moby_sounds_stop(s32, s32);
extern u8 story_flag_b9[];

/* Keeps the moby shown only while the flag byte `story_flag_b9` is set: it restores the draw flags
   and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. Probably a
   display that appears once something has been earned. */
void phoenix_story_flag_b9_display_update(void *moby) {
    if (*(u8 *)((u8 *)moby + 0x20) == 0) {
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    if (story_flag_b9[0] != 0) {
        void *moby_class = *(void **)((u8 *)moby + 0x24);
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) & 0xFFBE);
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | (*(u16 *)((u8 *)moby_class + 0x44) & 0x1000));
        *(s32 *)((u8 *)moby + 0x98) = *(s32 *)((u8 *)moby_class + 0x10);
    } else {
        *(s32 *)((u8 *)moby + 0x98) = 0;
        *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
        moby_sounds_stop((s32) moby, 1);
    }
}
/* localdecomp:end func_L03_003C7EF0 */

/* localdecomp:start func_L03_003C7F78 */
extern unsigned char story_flag_ba[];

/* Keeps the moby shown only while the flag byte `story_flag_ba` is set: it restores the draw flags
   and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. Probably a
   display that appears once something has been earned. */
void phoenix_story_flag_ba_display_update(unsigned char *moby) {
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
    }
    if (story_flag_ba[0] != 0) {
        unsigned char *moby_class = *(unsigned char **)(moby + 0x24);
        unsigned short flags = *(unsigned short *)(moby + 0x34) & 0xFFBE;
        *(unsigned short *)(moby + 0x34) = flags;
        *(unsigned short *)(moby + 0x34) = flags | (*(unsigned short *)(moby_class + 0x44) & 0x1000);
        *(int *)(moby + 0x98) = *(int *)(moby_class + 0x10);
    } else {
        *(int *)(moby + 0x98) = 0;
        *(unsigned short *)(moby + 0x34) = ((*(unsigned short *)(moby + 0x34) | 0x41) & 0xEFFF);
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
void phoenix_story_flag_bb_display_update(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    if (story_flag_bb[0] != 0) {
        void *moby_class = *(void **)((u8 *)moby + 0x24);
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) & 0xFFBE);
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | (*(u16 *)((u8 *)moby_class + 0x44) & 0x1000));
        *(s32 *)((u8 *)moby + 0x98) = *(s32 *)((u8 *)moby_class + 0x10);
    } else {
        *(s32 *)((u8 *)moby + 0x98) = 0;
        *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
        moby_sounds_stop((s32) moby, 1);
    }
}
/* localdecomp:end func_L03_003C8000 */

/* localdecomp:start func_L03_003C8088 */
void moby_sounds_stop(s32, s32);
extern u8 story_flag_bc[];

/* On its first update, hides the moby and stops its sounds if the flag byte `story_flag_bc` is clear;
   afterwards it does nothing. */
void phoenix_story_flag_bc_hide_once(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        if (story_flag_bc[0] == 0) {
            *(s32 *)((u8 *)moby + 0x98) = 0;
            *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
            moby_sounds_stop((s32) moby, 1);
        }
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
}
/* localdecomp:end func_L03_003C8088 */

/* localdecomp:start func_L03_003C80E8 */
void moby_sounds_stop(s32, s32);
extern u8 story_flag_bd[];

/* On its first update, hides the moby and stops its sounds if the flag byte `story_flag_bd` is clear;
   afterwards it does nothing. */
void phoenix_story_flag_bd_hide_once(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        if (story_flag_bd[0] == 0) {
            *(s32 *)((u8 *)moby + 0x98) = 0;
            *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
            moby_sounds_stop((s32) moby, 1);
        }
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
}
/* localdecomp:end func_L03_003C80E8 */

/* localdecomp:start func_L03_003C8148 */
void moby_sounds_stop(s32, s32);
extern u8 story_flag_be[];

/* Keeps the moby shown only while the flag byte `story_flag_be` is set: it restores the draw flags
   and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. Probably a
   display that appears once something has been earned. */
void phoenix_story_flag_be_display_update(void *moby) {
    u8 *moby_class;

    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    if (story_flag_be[0] != 0) {
        u16 flags = *(u16 *)((u8 *)moby + 0x34);
        moby_class = *(u8 **)((u8 *)moby + 0x24);
        flags &= 0xFFBE;
        *(u16 *)((u8 *)moby + 0x34) = flags;
        flags |= (*(u16 *)(moby_class + 0x44)) & 0x1000;
        *(u16 *)((u8 *)moby + 0x34) = flags;
        *(s32 *)((u8 *)moby + 0x98) = *(s32 *)(moby_class + 0x10);
    } else {
        *(s32 *)((u8 *)moby + 0x98) = 0;
        *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
        moby_sounds_stop((s32) moby, 1);
    }
}
/* localdecomp:end func_L03_003C8148 */
