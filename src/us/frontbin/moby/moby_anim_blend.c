#include "common.h"
#include "names/us/frontbin.h"
#include "vu0.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `moby_anim_blend` in src/frontbin/moby/moby_anim_cut.c: uses the same
 * transition as boot_elf's func_U_003C3CB0.
 */
/* localdecomp:start func_U_003BE4F0 */




extern vu0_q anim_pose_slot_data_us[];
extern void moby_anim_cut(void *, s32, s32);
extern void moby_play_triggers_until(void *, s32, u16);
extern s32 anim_pose_slot_claim(void *);
extern void capture_moby_blend_pose(void *, s32);
extern void moby_anim_keys(void *);

/* Blends a moby from its current pose to a keyframe of a sequence over the given number of ticks
   and resets its animation speed to 1. With no ticks it switches at once. If a blend is already
   under way, the current pose is captured first and blended from. */
void moby_anim_blend(struct Moby *p, s32 idx, s32 lim, s32 frames) {
    s32 r;
    if (lim >= p->pclass->sequences[idx]->frame_count) lim = p->pclass->sequences[idx]->frame_count - 1;
    if (frames <= 0) {
        moby_anim_cut(p, idx, lim);
        return;
    }
    if (lim >= 1 && lim <= 11) moby_play_triggers_until(p, idx, lim);
    if (p->anim_time > 0.025f || p->anim_layer != 0 || p->first_joint_layer != 0) {
        r = anim_pose_slot_claim(p);
        if (r >= 0) {
            capture_moby_blend_pose(p, r | 0x300);
            anim_pose_slot_data_us[r] = *(vu0_q *)&p->bsphere_class;
            if (p->prev_seq != 0xFF) p->prev_seq2 = p->prev_seq;
            p->prev_seq = 0xFF;
            p->prev_key = r;
        }
    }
    p->cur_key = lim;
    p->cur_seq = idx;
    moby_anim_keys(p);
    p->anim_speed = 1.0f;
    p->anim_time = 0.0f;
    p->anim_step = 1.0f / (f32)frames;
    p->anim_flags &= 0xFD;
    p->loop_sound = p->pclass->sequences[idx]->sound;
}
/* localdecomp:end func_U_003BE4F0 */
