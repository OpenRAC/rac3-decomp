#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003CFCA0 */
extern s32 func_L01_00447490(u8 *, s32, s32);
extern void func_L03_003D02A0(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* If func_L01_00447490 returns a record for the moby (probably a hit on it), breaks it apart
   with func_L03_003D02A0, leaving class 7825. */
void func_L03_003CFCA0(u8 *moby) {
    if (func_L01_00447490(moby, -1, 0)) {
        func_L03_003D02A0(moby, 7, 0, 7825, 1, 1, 1, 0, 0x80C08020, 0.0f, 0.2f);
    }
}
/* localdecomp:end func_L03_003CFCA0 */

/* localdecomp:start func_L03_003CFD10 */
extern s32 func_L01_00447490(u8 *, s32, s32);
extern void func_L03_003D02A0(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* If func_L01_00447490 returns a record for the moby (probably a hit on it), breaks it apart
   with func_L03_003D02A0, leaving class 7832. */
void func_L03_003CFD10(u8 *moby) {
    if (func_L01_00447490(moby, -1, 0)) {
        func_L03_003D02A0(moby, 7, 0, 7832, 0, 1, 1, 0, 0xC050C020, 0.0f, 1.5f);
    }
}
/* localdecomp:end func_L03_003CFD10 */

/* localdecomp:start func_L03_003CFD80 */
extern void func_003A4F28(s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_00382468(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern void func_L01_004637C8(void *, void *, u32, u32, s32, s32, s32, s32);
extern u8 D_001A30B0[];

/* While in state 0, keeps a sound playing and emits a smoke puff from just above the moby,
   drifting against its facing, every frame; after 250 frames it stops the sound and switches to
   state 1. */
void func_L03_003CFD80(u8 *moby) {
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 back_offset;
    s32 *sound_slot = *(s32 **)(moby + 0x68);
    s32 life_jitter;
    u8 *slot;
    if (moby[0x20] != 0) {
        return;
    }
    (*(u16 *)(moby + 0x96))++;
    if (*(u16 *)(moby + 0x96) >= 0xFB) {
        if (*sound_slot != -1) {
            slot = D_001A30B0 + (*sound_slot << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                func_003A4F28(*sound_slot);
            }
        }
        *sound_slot = -1;
        func_L01_004450F0(moby, 1, -1);
        return;
    }
    if (*sound_slot == -1 || (slot = D_001A30B0 + (*sound_slot << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0) {
        *sound_slot = func_003A52A0(0, 4, moby);
    }
    life_jitter = func_00382468(30);
    *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
    func_0038CF68(&back_offset, moby + 0xC0, -0.3f);
    vec_add_ab(&pos, &pos, &back_offset);
    pos.z += 0.9f;
    qzero(&velocity);
    func_0038CF68(&velocity, moby + 0xC0, -0.030000001f);
    func_003C4C18(&velocity, 0.014f);
    velocity.z += 0.040000003f;
    func_L01_004637C8(&pos, &velocity, 0x80808080, 0x202020, 0x2A, life_jitter + 0x1E, life_jitter + 0x5A, 1);
}
/* localdecomp:end func_L03_003CFD80 */

/* localdecomp:start func_L03_003CFF40 */
extern s32 func_L01_00447490(u8 *, s32, s32);
extern void func_L03_003D02A0(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* If func_L01_00447490 returns a record for the moby (probably a hit on it), breaks it apart
   with func_L03_003D02A0, leaving class 7834. */
void func_L03_003CFF40(u8 *moby) {
    if (func_L01_00447490(moby, -1, 0)) {
        func_L03_003D02A0(moby, 7, 0, 7834, 1, 1, 1, 0, 0xC050C020, 0.0f, 1.0f);
    }
}
/* localdecomp:end func_L03_003CFF40 */
