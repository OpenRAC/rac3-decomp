#include "common.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L33_003A2838 (src/levels/33_vidcomic_2/L33_003A2838.c) */
/* localdecomp:start func_L33_003A1080 */
typedef struct VidcomicBreakable {
    s32 cls;
    s32 cls2;
    s32 f8;
} VidcomicBreakable;

extern u8 *hero_moby[];
extern u8 D_L33_001E27A0[];
extern u8 D_L33_001D66B0_003A1080;
extern s32 D_L33_001DEB40;
__asm__(".extern D_L33_001DEB40, 4");

extern void moby_set_class(void *, s32);
extern void func_003C2868(void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void func_00388830(void *, void *, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 func_0037E208(s32, s32);
extern void func_L02_00426140_003A1080(void *, void *, s32, s32, void *, f32, f32, f32, f32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

void vidcomic_breakable_update_us(u8 *moby) {
    VidcomicBreakable *pv = *(VidcomicBreakable **)(moby + 0x68);
    u8 v[16] __attribute__((aligned(16)));
    u8 *r;
    s32 flag;
    s16 t;
    s32 n;

    switch (moby[0x20]) {
    case 0:
        n = pv->cls;
        if (n != *(s16 *)(moby + 0xAA) && n > 0) {
            moby_set_class(moby, n);
            func_003C2868(moby);
            moby[0x40] = 0;
            moby[0x41] = 0;
            *(u16 *)(moby + 0x34) &= 0xFFFA;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        flag = 0;
        if (pv->f8 != 0) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            r = damage_queue_get(moby, 0x10000, 0);
            if (r != 0) {
                moby[0xA8] = 0xFF;
                if (0.0f < *(f32 *)(r + 0x2C)) {
                    t = *(s16 *)(*(u8 **)(r + 0x20) + 0xAA);
                    if (t == *(s16 *)(hero_moby[0] + 0xAA) || t == 0x173F || t == 0x1F01) {
                        flag = 1;
                    }
                }
            }
        }
        if (moby_is_triggered(moby) != 0 || flag != 0) {
            if (pv->cls == 0x1985) {
                class_sound_play(1, 0, moby, 0x1985);
            }
            if (pv->cls == 0x1C5D) {
                class_sound_play(0, 0, moby, 0x1C5D);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            func_00388830(v, D_L33_001E27A0, 0.011666666716337204f);
            func_0039FE80(0, 0, moby);
            func_L01_0044ED60(moby, 0x1F, v, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f,
                              0x50, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            if (*(s16 *)(moby + 0xAA) == 0x1907) {
                func_L02_00426140_003A1080(moby, moby + 0x10, func_0037E208(10, 13), 1, &D_L33_001D66B0_003A1080,
                                  1.5f, 3.0f, 1.75f, 2.5f, D_L33_001DEB40, 0, 0x46);
            }
            if (pv->cls2 >= 0) {
                moby_set_class(moby, pv->cls2);
                func_003C2868(moby);
                moby[0x41] = 0;
                moby[0x40] = 0;
                *(u16 *)(moby + 0x34) &= 0xFFFA;
            } else {
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
            }
        }
        break;
    }
}
/* localdecomp:end func_L33_003A1080 */
