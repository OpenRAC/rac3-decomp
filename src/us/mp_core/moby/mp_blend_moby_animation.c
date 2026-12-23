#include "common.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_0029A8B8 (src/mp_core/moby/state.c): it does not clear +0x44 when the set and the target are the same and bit 2 of +0x60 is set */

/* localdecomp:start func_U_0029A890 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 p10[0x10]; u8 n; u8 f11; } MobyAnimSequenceUs;
typedef struct { u8 p0[0x48]; MobyAnimSequenceUs *e[1]; } MobyModelSequencesUs;
typedef struct {
    u8 p0[0x24]; MobyModelSequencesUs *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; f32 f44; f32 f48; f32 f4C; void *f50; void *f54; u8 p58[8]; u8 f60; u8 p61[0xB]; u8 f6C;
    u8 p6D[0x13]; u128_t f80; u8 p90[0x19]; u8 fA9;
} MobyAnimationStateUs;
extern u128_t mp_saved_pose_vectors_us[];
extern void func_U_0029A7B8();
extern void func_U_0029C2E0_0029A8B8(void *, s32, u16);
extern s32 func_U_0029C4F8();
extern void func_U_0029C688();
extern void func_U_0029C3D8();

void mp_blend_moby_animation_us(MobyAnimationStateUs *p, s32 idx, s32 lim, s32 frames) {
    s32 r;
    if (lim >= p->f24->e[idx]->n) lim = p->f24->e[idx]->n - 1;
    if (frames <= 0) {
        func_U_0029A7B8(p, idx, lim);
        return;
    }
    if (lim >= 1 && lim <= 11) func_U_0029C2E0_0029A8B8(p, idx, lim);
    if (p->f44 > 0.025f || p->f50 != 0 || p->f54 != 0) {
        r = func_U_0029C4F8(p);
        if (r >= 0) {
            func_U_0029C688(p, r | 0x300);
            mp_saved_pose_vectors_us[r] = p->f80;
            if (p->f42 != 0xFF) p->fA9 = p->f42;
            p->f42 = 0xFF;
            p->f40 = r;
        }
    }
    p->f41 = lim;
    p->f43 = idx;
    func_U_0029C3D8(p);
    p->f48 = 1.0f;
    p->f44 = 0.0f;
    p->f4C = 1.0f / (f32)frames;
    p->f60 &= 0xFD;
    p->f6C = p->f24->e[idx]->f11;
}
/* localdecomp:end func_U_0029A890 */
TEXT_PADDING(4);
