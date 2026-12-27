#include "common.h"
#include "names/us/frontbin.h"
#include "vu0.h"

/*
 * NTSC-U version of `moby_anim_blend` in src/frontbin/moby/moby_anim_cut.c: uses the same
 * transition as boot_elf's func_U_003C3CB0.
 */
/* localdecomp:start func_U_003BE4F0 */

typedef struct {
    u8 pad[0x10];
    u8 n;
    u8 unk_11;
} T_003BE4F0;

typedef struct {
    u8 pad[0x48];
    T_003BE4F0 *e[1];
} MobyAnimClass;

typedef struct {
    u8 unk_00[0x24];
    MobyAnimClass *unk_24;
    u8 unk_28[0x18];
    u8 unk_40;
    u8 unk_41;
    u8 unk_42;
    u8 unk_43;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    void *unk_50;
    void *unk_54;
    u8 unk_58[8];
    u8 unk_60;
    u8 unk_61[0xB];
    u8 unk_6C;
    u8 unk_6D[0x13];
    vu0_q unk_80;
    u8 unk_90[0x19];
    u8 unk_A9;
} AnimBlendMobyFront;

extern vu0_q anim_pose_slot_data_us[];
extern void moby_anim_cut(void *, s32, s32);
extern void moby_play_triggers_until(void *, s32, u16);
extern s32 anim_pose_slot_claim(void *);
extern void capture_moby_blend_pose(void *, s32);
extern void moby_anim_keys(void *);

/* Blends a moby from its current pose to a keyframe of a sequence over the given number of ticks
   and resets its animation speed to 1. With no ticks it switches at once. If a blend is already
   under way, the current pose is captured first and blended from. */
void moby_anim_blend(AnimBlendMobyFront *p, s32 idx, s32 lim, s32 frames) {
    s32 r;
    if (lim >= p->unk_24->e[idx]->n) lim = p->unk_24->e[idx]->n - 1;
    if (frames <= 0) {
        moby_anim_cut(p, idx, lim);
        return;
    }
    if (lim >= 1 && lim <= 11) moby_play_triggers_until(p, idx, lim);
    if (p->unk_44 > 0.025f || p->unk_50 != 0 || p->unk_54 != 0) {
        r = anim_pose_slot_claim(p);
        if (r >= 0) {
            capture_moby_blend_pose(p, r | 0x300);
            anim_pose_slot_data_us[r] = p->unk_80;
            if (p->unk_42 != 0xFF) p->unk_A9 = p->unk_42;
            p->unk_42 = 0xFF;
            p->unk_40 = r;
        }
    }
    p->unk_41 = lim;
    p->unk_43 = idx;
    moby_anim_keys(p);
    p->unk_48 = 1.0f;
    p->unk_44 = 0.0f;
    p->unk_4C = 1.0f / (f32)frames;
    p->unk_60 &= 0xFD;
    p->unk_6C = p->unk_24->e[idx]->unk_11;
}
/* localdecomp:end func_U_003BE4F0 */
