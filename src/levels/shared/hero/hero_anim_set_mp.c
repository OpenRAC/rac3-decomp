#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00629DE0.c, which this file was cut from */
typedef int q128 __attribute__((mode(TI)));

/* localdecomp:start func_L39_0062B4A8 */
typedef struct { u8 pad[17]; u8 b11; } AnimSequenceInfo;
typedef struct { u8 pad[72]; AnimSequenceInfo *info[1]; } MobyClassSequences;
typedef struct {
    u8 pad0[36];
    MobyClassSequences *tbl;
    u8 pad28[0x40 - 0x28];
    u8 b40; u8 b41; u8 b42; u8 b43;
    f32 f44;
    u8 pad48[0x6C - 0x48];
    u8 b6C;
    u8 pad6D[0x7E - 0x6D];
    u8 b7E;
    u8 pad7F[0xA9 - 0x7F];
    u8 bA9;
} HeroMoby;
typedef struct {
    u8 pad0[0x610];
    f32 f610;
    f32 f614;
    s32 w618;
    s32 w61C;
    s32 w620;
    s32 w624;
    u8 pad628[0x1A05 - 0x628];
    u8 b1A05;
    u8 pad1A06[0x2448 - 0x1A06];
    s32 w2448;
    u8 pad244C[0x2524 - 0x244C];
    HeroMoby *sub;
} HeroMpAnimView;
extern q128 anim_pose_slot_vectors[];
extern s32 anim_pose_slot_claim(void *);
extern void capture_moby_blend_pose(void *, s32);
extern void mp_flush_cache(s32);
extern void moby_anim_keys(void *);
extern void moby_play_triggers_until(void *, s32, u16);
extern void hero_anim_clear_loop_mp(void *);
extern void hero_fire_anim_stop_mp(void *);

/* Starts an animation sequence on the hero's moby from a given keyframe, blending over blend
   ticks from the pose it was in (a negative blend picks a blend curve), and resets the hero's
   animation speed. */
void hero_anim_set_mp(HeroMpAnimView *ratchet, s32 sequence, s32 keyframe, s32 flags, f32 blend) {
    HeroMoby *moby = ratchet->sub;
    s32 pose_slot;
    if (ratchet->w618 & 2) {
        moby->f44 = 0;
    }
    pose_slot = anim_pose_slot_claim(moby);
    if (pose_slot >= 0) {
        capture_moby_blend_pose(moby, pose_slot | 0x300);
        mp_flush_cache(0);
        anim_pose_slot_vectors[pose_slot] = *(q128 *)moby;
        if (moby->b42 != 0xFF) {
            moby->bA9 = moby->b42;
        }
        anim_pose_slot_vectors[pose_slot] = *(q128 *)((u8 *)moby + 0x80);
        moby->b42 = 0xFF;
        moby->b40 = pose_slot;
    }
    moby->b41 = keyframe;
    moby->b43 = sequence;
    moby_anim_keys(moby);
    if ((u32)(keyframe - 1) < 11 && !(flags & 8)) {
        moby_play_triggers_until(moby, sequence, keyframe);
    }
    ratchet->f610 = 1.0f;
    if (blend > 0.0f) {
        ratchet->f614 = 1.0f / blend;
        moby->f44 = 0;
        ratchet->w620 = -1;
    } else {
        ratchet->f614 = 1.0f;
        ratchet->w624 = 0;
        ratchet->w620 = (s32)-blend - 1;
        moby->f44 = 0;
    }
    hero_anim_clear_loop_mp(ratchet);
    moby->b6C = moby->tbl->info[sequence]->b11;
    if (flags & 0x10) {
        moby->b7E |= 4;
    } else {
        moby->b7E &= ~4;
    }
    ratchet->w61C = 1;
    if (ratchet->b1A05 == 0 && sequence != ratchet->w2448) {
        hero_fire_anim_stop_mp(ratchet);
    }
}
/* localdecomp:end func_L39_0062B4A8 */
