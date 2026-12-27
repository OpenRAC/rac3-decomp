#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_0062B670 */
typedef struct {
    /* 0x00 */ u8 pad[16];
    /* 0x10 */ u8 b16;
} MpHeroAnimSequenceInfo;
typedef struct {
    /* 0x00 */ u8 pad[72];
    /* 0x48 */ MpHeroAnimSequenceInfo *info[1];
} MpHeroAnimClassTable;
typedef struct {
    /* 0x00 */ u8 pad0[36];
    /* 0x24 */ MpHeroAnimClassTable *tbl;
    /* 0x28 */ u8 pad1[24];
    /* 0x40 */ u8 keyframe;
    /* 0x41 */ u8 last_keyframe;
    /* 0x42 */ u8 sequence;
    /* 0x43 */ u8 sequence2;
    /* 0x44 */ s32 w68;
} MpHeroAnimMoby;
typedef struct {
    /* 0x0000 */ u8 pad[9508];
    /* 0x2524 */ MpHeroAnimMoby *sub;
} Obj;
extern void moby_anim_keys(MpHeroAnimMoby *);
/* Puts the hero's moby on a keyframe of a sequence at once, with no blend; the next keyframe is
   clamped to the sequence's length. */
void hero_anim_snap_mp(Obj *ratchet, s32 sequence, s32 keyframe) {
    MpHeroAnimMoby *moby = ratchet->sub;
    s32 last_keyframe;
    moby->last_keyframe = keyframe + 1;
    moby->keyframe = keyframe;
    last_keyframe = moby->tbl->info[sequence]->b16 - 1;
    if (last_keyframe < moby->last_keyframe) moby->last_keyframe = last_keyframe;
    moby->sequence = sequence;
    moby->sequence2 = sequence;
    moby->w68 = 0;
    moby_anim_keys(moby);
}
/* localdecomp:end func_L39_0062B670 */

/* localdecomp:start func_L39_0062B6D8 */
typedef struct {
    /* 0x00 */ u8 pad0[36];
    /* 0x24 */ MpHeroAnimClassTable *tbl;
    /* 0x28 */ u8 pad1[27];
    /* 0x43 */ u8 info_index;
} Sub;
/* Sets a pending animation event on the hero (+0x630, at keyframe +0x634) when its id is not
   negative and the current sequence has that keyframe. */
void hero_anim_set_loop_mp(struct MpHero *ratchet, s32 event, s32 keyframe) {
    if (event >= 0) {
        Sub *moby = ratchet->body_moby;
        if (keyframe < moby->tbl->info[moby->info_index]->b16) {
            ratchet->anim_loop_frame = event;
            ratchet->queued_anim_frame = keyframe;
        }
    }
}
/* localdecomp:end func_L39_0062B6D8 */

/* localdecomp:start func_L39_0062B718 */
/* Clears the hero's pending animation event. */
void hero_anim_clear_loop_mp(struct MpHero *ratchet) {
    ratchet->queued_frame_request = 0;
    ratchet->anim_loop_frame = -1;
}
/* localdecomp:end func_L39_0062B718 */

/* localdecomp:start func_L39_0062B728 */
/* Stores a value at the hero's +0x638, probably the progress of the pending animation event; -1
   stores 4. */
void hero_anim_exit_loop_mp(struct MpHero *ratchet, s32 value) {
    ratchet->queued_frame_request = (s32) ((~value != 0) ? value : 4);
}
/* localdecomp:end func_L39_0062B728 */
