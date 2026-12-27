#include "common.h"
#include "names/us/boot_elf.h"
#include "vu0.h"
#include "structs/moby_types.h"

extern void moby_anim_keys();

/* localdecomp:start func_U_003C3CB0 */
extern vu0_q anim_pose_slot_data_us[];
extern void func_U_003C7110_003C3CB0(void *, s32, u16);
extern s32 anim_pose_slot_claim();
extern void capture_moby_blend_pose();
/* Blends a moby from its current pose to a keyframe of a sequence over the given number of ticks
   and resets its animation speed to 1. With no ticks it switches at once. If a blend is already
   under way, the current pose is captured first and blended from. */
void moby_anim_blend_boot_us(MobyBlendState *p, s32 idx, s32 lim, s32 frames) {
    s32 r;
    if (lim >= p->unk_24->e[idx]->n) lim = p->unk_24->e[idx]->n - 1;
    if (frames <= 0) {
        moby_anim_cut(p, idx, lim);
        return;
    }
    if (lim >= 1 && lim <= 11) func_U_003C7110_003C3CB0(p, idx, lim);
    if (p->unk_44 > 0.025f || p->unk_50 != 0 || p->unk_54 != 0) {
        r = anim_pose_slot_claim(p);
        if (r >= 0) {
            capture_moby_blend_pose(p, r | 0x300);
            anim_pose_slot_data_us[r] = p->unk_80;
            if (p->unk_42 != 0xFF) p->unk_A9 = p->unk_42;
            p->unk_42 = 0xFF;
            p->pose_slot = r;
        }
    }
    p->keyframe = lim;
    p->sequence = idx;
    moby_anim_keys(p);
    p->unk_48 = 1.0f;
    p->unk_44 = 0.0f;
    p->unk_4C = 1.0f / (f32)frames;
    p->unk_60 &= 0xFD;
    p->unk_6C = p->unk_24->e[idx]->unk_11;
}
/* localdecomp:end func_U_003C3CB0 */
TEXT_PADDING(4);
