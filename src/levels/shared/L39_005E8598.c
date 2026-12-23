#include "common.h"

/* localdecomp:start func_L39_005E8598 */
extern void func_L01_0047E7C8_005E8598(void *);
extern void func_003BA608(void *);
extern void func_003BA6D0(void *);
extern void func_003BA790(void *);
extern void func_003BACD8(void *);
extern void func_003BA430(void *);
extern void func_L39_005E74C8(void);
extern void func_L39_005E89A0(void *, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_00516D60(s32, s32);

/* Per-frame update of a list widget: animates and applies scrolling, refreshes positions, texts
   and panels, pulses the highlight, handles up and down when no scroll is in progress, and
   places the list and highlight elements. */
void func_L39_005E8598(u8 *list, s32 pressed) {
    func_L01_0047E7C8_005E8598(list);
    func_003BA608(list);
    func_003BA6D0(list);
    func_003BA790(list);
    func_003BACD8(list);
    func_003BA430(list);
    func_L39_005E74C8();
    if (*(s32 *)(list + 0x1C) == 0) {
        func_L39_005E89A0(list, pressed);
    }
    func_L01_00516470(0x4F00A8, *(f32 *)(list + 0x7C), *(f32 *)(list + 0x80));
    func_L01_00517538(0x4F00A8, *(f32 *)(list + 0x84), *(f32 *)(list + 0x88));
    func_L01_00516470(0x4F00B3, *(f32 *)(list + 0x7C), *(f32 *)(list + 0x80));
    func_L01_00517538(0x4F00B3, *(f32 *)(list + 0x84), *(f32 *)(list + 0x88));
    func_L01_00516D60(0x4F00B3, *(u8 *)(list + 0xA9));
    func_L01_00517538(0x4F00AF, *(f32 *)(list + 0x60), *(f32 *)(list + 0x64));
}
/* localdecomp:end func_L39_005E8598 */
