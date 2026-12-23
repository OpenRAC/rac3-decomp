#include "common.h"

/* declared by functions of L32_003C4E00.c, which this file was cut from */
void func_L01_004450F0(void *, s32, s32);
void func_L32_003C50B0(void *);
extern f32 D_L32_001DF3A4;
extern s32 func_L01_004561B8(u8 *);
extern u8 D_L32_001D66B0[] __attribute__((section(".sdata")));
extern u8 D_001A30B0[];

/* localdecomp:start func_L32_003C50B0 */
#include "vu0.h"
extern s32 func_L01_004561B8(u8 *);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_L01_004AAC98(s32, s32, s32, s32);
extern void func_L30_0034CF28(void *, void *, s32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern u8 D_001A30B0[];
extern u8 D_L32_001D66B0[] __attribute__((section(".sdata")));
extern vu0_v4 D_001A4C60;
extern u8 *D_L32_001E9998 __attribute__((section(".data")));
extern s32 D_L32_001DF9C0;
__asm__(".extern D_L32_001DF9C0, 16");
extern s32 D_L32_001DF3AC;
extern const f32 D_L32_001DF3A8_3C50B0;
extern f32 D_L32_001DF3A4;
extern s32 D_L32_001DF3DC;
extern f32 D_L32_001DF398;
extern f32 D_L32_001DF390;
extern f32 D_L32_001DF3BC;
extern f32 D_L32_001DF3B0;
extern f32 D_L32_001DF428;

/* State 2 of the orb, the chase: pulses its size, keeps its sound and light, accelerates toward
   the hero and moves with collision. It explodes when it touches the hero's body or a moby of
   class 0x19D1. */
void func_L32_003C50B0(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars;
    u8 *sound_slot;
    u8 *hit_moby;
    s32 slot;
    vu0_v4 to_hero;

    pvars = *(u8 **)(moby + 0x68);
    func_L01_004561B8(moby);
    *(f32 *)(pvars + 0x10) = func_003C4088(D_L32_001DF3A8_3C50B0, D_L32_001DF3A4,
        func_L03_0034B440(1, 0, 5, (f32)D_L32_001DF9C0, (f32)D_L32_001DF3AC, 1.0f));

    slot = *(s32 *)(pvars + 0x20);
    if (slot == -1) {
        *(s32 *)(pvars + 0x20) = func_L01_004AAC98(10, 4, (s32)moby, 0x19D1);
    } else {
        sound_slot = D_001A30B0 + (slot << 7);
        if (*(s32 *)(sound_slot + 0xDC) != (s32)moby || *(u8 *)(sound_slot + 0xD0) == 0) {
            *(s32 *)(pvars + 0x20) = func_L01_004AAC98(10, 4, (s32)moby, 0x19D1);
        }
    }
    func_L30_0034CF28(moby + 0x10, pvars + 0x14, D_L32_001DF3DC, D_L32_001DF398, 0.0f);
    vec_sub_ba(&to_hero, &D_001A4C60, moby + 0x10);
    func_0038CF68(&to_hero, &to_hero, D_L32_001DF390);
    vec_add_ba(pvars, pvars, &to_hero);
    func_L30_0034D1E8(moby, moby + 0x10, pvars, D_L32_001D66B0, *(f32 *)(pvars + 0x10), *(f32 *)(pvars + 0x10),
                      D_L32_001DF3BC, D_L32_001DF3BC, D_L32_001DF3B0, 0.0f, 1, 0, 0, 1);
    *(f32 *)(pvars + 0x1C) = func_0038DAB8(*(f32 *)(pvars + 0x1C), D_L32_001DF428);
    if (func_L01_003FB640(moby + 0x10, 1, moby, D_L32_001DF3A8_3C50B0) != 0) {
        hit_moby = D_L32_001E9998;
        if (hit_moby != 0) {
            if (*(s16 *)(hit_moby + 0xAA) == *(s16 *)(*(u8 **)((u8 *)&D_001A4C60 + 0x2540) + 0xAA) ||
                *(s16 *)(hit_moby + 0xAA) == 0x19D1) {
                func_L01_004450F0(moby, 1, -1);
            }
        }
    }
}
/* localdecomp:end func_L32_003C50B0 */
