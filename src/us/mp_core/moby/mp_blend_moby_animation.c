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
    /* 0x24 */ MobyModelSequencesUs *unk_24;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ void *unk_50;
    /* 0x54 */ void *unk_54;
    /* 0x58 */ u8 unk_58[8];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0xB];
    /* 0x6C */ u8 unk_6C;
    /* 0x6D */ u8 unk_6D[0x13];
    /* 0x80 */ vu0_q unk_80;
    /* 0x90 */ u8 unk_90[0x19];
    /* 0xA9 */ u8 unk_A9;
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
    if (lim >= p->unk_24->e[idx]->n) lim = p->unk_24->e[idx]->n - 1;
    if (frames <= 0) {
        func_U_0029A7B8(p, idx, lim);
        return;
    }
    if (lim >= 1 && lim <= 11) func_U_0029C2E0_0029A8B8(p, idx, lim);
    if (p->unk_44 > 0.025f || p->unk_50 != 0 || p->unk_54 != 0) {
        r = func_U_0029C4F8(p);
        if (r >= 0) {
            func_U_0029C688(p, r | 0x300);
            mp_saved_pose_vectors_us[r] = p->unk_80;
            if (p->unk_42 != 0xFF) p->unk_A9 = p->unk_42;
            p->unk_42 = 0xFF;
            p->unk_40 = r;
        }
    }
    p->unk_41 = lim;
    p->unk_43 = idx;
    func_U_0029C3D8(p);
    p->unk_48 = 1.0f;
    p->unk_44 = 0.0f;
    p->unk_4C = 1.0f / (f32)frames;
    p->unk_60 &= 0xFD;
    p->unk_6C = p->unk_24->e[idx]->unk_11;
}
/* localdecomp:end func_U_0029A890 */
TEXT_PADDING(4);
