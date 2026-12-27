#include "common.h"
#include "names/us/mp_core.h"
#include "vu0.h"

/* NTSC-U version of func_0029A8B8 (src/mp_core/moby/state.c): it does not clear +0x44 when the set and the target are the same and bit 2 of +0x60 is set */

/* localdecomp:start func_U_0029A890 */
typedef struct {
    /* 0x00 */ u8 p10[0x10];
    /* 0x10 */ u8 n;
    /* 0x11 */ u8 unk_11;
} MobyAnimSequenceUs;
typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ MobyAnimSequenceUs *e[1];
} MobyModelSequencesUs;
typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ MobyModelSequencesUs *pclass;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 prev_key;
    /* 0x41 */ u8 cur_key;
    /* 0x42 */ u8 prev_seq;
    /* 0x43 */ u8 cur_seq;
    /* 0x44 */ f32 anim_time;
    /* 0x48 */ f32 anim_speed;
    /* 0x4C */ f32 anim_step;
    /* 0x50 */ void *anim_layer;
    /* 0x54 */ void *first_joint_layer;
    /* 0x58 */ u8 unk_58[8];
    /* 0x60 */ u8 anim_flags;
    /* 0x61 */ u8 unk_61[0xB];
    /* 0x6C */ u8 loop_sound;
    /* 0x6D */ u8 unk_6D[0x13];
    /* 0x80 */ vu0_q bsphere_class;
    /* 0x90 */ u8 unk_90[0x19];
    /* 0xA9 */ u8 prev_seq2;
} MobyAnimationStateUs;
extern vu0_q mp_saved_pose_vectors_us[];
extern void func_U_0029A7B8();
extern void func_U_0029C2E0_0029A8B8(void *, s32, u16);
extern s32 func_U_0029C4F8();
extern void func_U_0029C688();
extern void func_U_0029C3D8();

/* Blend the moby into a target sequence and frame over the specified number of frames. A
   nonpositive duration selects the frame immediately. */
void mp_blend_moby_animation_us(MobyAnimationStateUs *p, s32 idx, s32 lim, s32 frames) {
    s32 r;
    if (lim >= p->pclass->e[idx]->n) lim = p->pclass->e[idx]->n - 1;
    if (frames <= 0) {
        func_U_0029A7B8(p, idx, lim);
        return;
    }
    if (lim >= 1 && lim <= 11) func_U_0029C2E0_0029A8B8(p, idx, lim);
    if (p->anim_time > 0.025f || p->anim_layer != 0 || p->first_joint_layer != 0) {
        r = func_U_0029C4F8(p);
        if (r >= 0) {
            func_U_0029C688(p, r | 0x300);
            mp_saved_pose_vectors_us[r] = p->bsphere_class;
            if (p->prev_seq != 0xFF) p->prev_seq2 = p->prev_seq;
            p->prev_seq = 0xFF;
            p->prev_key = r;
        }
    }
    p->cur_key = lim;
    p->cur_seq = idx;
    func_U_0029C3D8(p);
    p->anim_speed = 1.0f;
    p->anim_time = 0.0f;
    p->anim_step = 1.0f / (f32)frames;
    p->anim_flags &= 0xFD;
    p->loop_sound = p->pclass->e[idx]->unk_11;
}
/* localdecomp:end func_U_0029A890 */
TEXT_PADDING(4);
