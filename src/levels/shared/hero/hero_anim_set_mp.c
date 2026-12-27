#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "vu0.h"

/* declared by functions of L39_00629DE0.c, which this file was cut from */

/* localdecomp:start func_L39_0062B4A8 */
typedef struct {
    /* 0x00 */ u8 pad[17];
    /* 0x11 */ u8 loop_sound;
} AnimSequenceInfo;
typedef struct {
    /* 0x00 */ u8 pad[72];
    /* 0x48 */ AnimSequenceInfo *info[1];
} MobyClassSequences;
extern vu0_q anim_pose_slot_vectors[];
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
void hero_anim_set_mp(struct MpHero *ratchet, s32 sequence, s32 keyframe, s32 flags, f32 blend) {
    struct Moby *moby = ratchet->body_moby;
    s32 pose_slot;
    if (ratchet->anim_flags & 2) {
        moby->anim_time = 0;
    }
    pose_slot = anim_pose_slot_claim(moby);
    if (pose_slot >= 0) {
        capture_moby_blend_pose(moby, pose_slot | 0x300);
        mp_flush_cache(0);
        anim_pose_slot_vectors[pose_slot] = *(vu0_q *)moby;
        if (moby->prev_seq != 0xFF) {
            moby->prev_seq2 = moby->prev_seq;
        }
        anim_pose_slot_vectors[pose_slot] = *(vu0_q *)&moby->bsphere_class;
        moby->prev_seq = 0xFF;
        moby->prev_key = pose_slot;
    }
    moby->cur_key = keyframe;
    moby->cur_seq = sequence;
    moby_anim_keys(moby);
    if ((u32)(keyframe - 1) < 11 && !(flags & 8)) {
        moby_play_triggers_until(moby, sequence, keyframe);
    }
    ratchet->anim_speed = 1.0f;
    if (blend > 0.0f) {
        ratchet->anim_key_rate = 1.0f / blend;
        moby->anim_time = 0;
        ratchet->anim_blend_curve = -1;
    } else {
        ratchet->anim_key_rate = 1.0f;
        ratchet->anim_blend_step = 0;
        ratchet->anim_blend_curve = (s32)-blend - 1;
        moby->anim_time = 0;
    }
    hero_anim_clear_loop_mp(ratchet);
    moby->loop_sound = ((MobyClassSequences *)moby->pclass)->info[sequence]->loop_sound;
    if (flags & 0x10) {
        moby->armor_tint |= 4;
    } else {
        moby->armor_tint &= ~4;
    }
    ratchet->anim_changing = 1;
    if (ratchet->unk_1A05 == 0 && sequence != ratchet->unk_2448) {
        hero_fire_anim_stop_mp(ratchet);
    }
}
/* localdecomp:end func_L39_0062B4A8 */
