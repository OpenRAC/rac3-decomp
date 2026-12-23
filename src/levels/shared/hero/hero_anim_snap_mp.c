#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0062B670 */
typedef struct { u8 pad[16]; u8 b16; } Info_00628E98;
typedef struct { u8 pad[72]; Info_00628E98 *info[1]; } Tbl_00628E98;
typedef struct { u8 pad0[36]; Tbl_00628E98 *tbl; u8 pad1[24]; u8 b64; u8 b65; u8 b66; u8 b67; s32 w68; } MpHeroAnimMoby;
typedef struct { u8 pad[9508]; MpHeroAnimMoby *sub; } Obj_00628E98;
extern void moby_anim_keys(MpHeroAnimMoby *);
/* Puts the hero's moby on a keyframe of a sequence at once, with no blend; the next keyframe is
   clamped to the sequence's length. */
void hero_anim_snap_mp(Obj_00628E98 *ratchet, s32 sequence, s32 keyframe) {
    MpHeroAnimMoby *moby = ratchet->sub;
    s32 last_keyframe;
    moby->b65 = keyframe + 1;
    moby->b64 = keyframe;
    last_keyframe = moby->tbl->info[sequence]->b16 - 1;
    if (last_keyframe < moby->b65) moby->b65 = last_keyframe;
    moby->b66 = sequence;
    moby->b67 = sequence;
    moby->w68 = 0;
    moby_anim_keys(moby);
}
/* localdecomp:end func_L39_0062B670 */

/* localdecomp:start func_L39_0062B6D8 */
typedef struct { u8 pad[16]; u8 b16; } MpHeroAnimSequenceInfo;
typedef struct { u8 pad[72]; MpHeroAnimSequenceInfo *info[1]; } MpHeroAnimClassTable;
typedef struct { u8 pad0[36]; MpHeroAnimClassTable *tbl; u8 pad1[27]; u8 b67; } Sub_0062B6D8;
typedef struct { u8 pad[0x630]; s32 w630; s32 w634; u8 pad2[0x2524-0x638]; Sub_0062B6D8 *sub; } MpHeroAnimLoopOwner;
/* Sets a pending animation event on the hero (+0x630, at keyframe +0x634) when its id is not
   negative and the current sequence has that keyframe. */
void hero_anim_set_loop_mp(MpHeroAnimLoopOwner *ratchet, s32 event, s32 keyframe) {
    if (event >= 0) {
        Sub_0062B6D8 *moby = ratchet->sub;
        if (keyframe < moby->tbl->info[moby->b67]->b16) {
            ratchet->w630 = event;
            ratchet->w634 = keyframe;
        }
    }
}
/* localdecomp:end func_L39_0062B6D8 */

/* localdecomp:start func_L39_0062B718 */
/* Clears the hero's pending animation event. */
void hero_anim_clear_loop_mp(u8 *ratchet) {
    *(s32 *)(ratchet + 0x638) = 0;
    *(s32 *)(ratchet + 0x630) = -1;
}
/* localdecomp:end func_L39_0062B718 */

/* localdecomp:start func_L39_0062B728 */
/* Stores a value at the hero's +0x638, probably the progress of the pending animation event; -1
   stores 4. */
void hero_anim_exit_loop_mp(void *ratchet, s32 value) {
    *(s32 *)((u8 *)ratchet + 0x638) = (s32) ((~value != 0) ? value : 4);
}
/* localdecomp:end func_L39_0062B728 */
