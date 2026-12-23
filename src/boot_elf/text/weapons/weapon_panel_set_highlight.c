#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003AEF00(void *, s32);
extern void func_003AEFF8(u8 *, s32, f32);
extern void func_003AB2B8(void *, s32);
extern void func_003AD948(u8 *p, s32 a);
extern void func_003AD948(u8 *, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AEF00 */

/* Stores `value` in the panel; if its flag at +0xB3C was set, clears it, hides the wheel
   highlight and snaps the six wheel tweens to their end in the forward direction. */
void func_003AEF00(void *panel, s32 value) {
    void *tween5;
    void *tween4;
    void *tween3;
    void *tween2;
    void *tween0;
    void *tween1;

    (*(s32 *)((u8 *)(panel) + 0xB38)) = value;
    if ((*(s32 *)((u8 *)(panel) + 0xB3C)) != 0) {
        (*(s32 *)((u8 *)(panel) + 0xB3C)) = 0;
        tween0 = panel + 0x7E8;
        func_003AB2B8(panel + 0x628, 0);
        tween1 = panel + 0x870;
        func_003AD948(tween0, 1);
        tween2 = panel + 0x8F8;
        func_003AD948(tween1, 1);
        tween3 = panel + 0x980;
        func_003AD948(tween2, 1);
        tween4 = panel + 0xA08;
        func_003AD948(tween3, 1);
        tween5 = panel + 0xA90;
        func_003AD948(tween4, 1);
        func_003AD948(tween5, 1);
        func_003AD8B8(tween0);
        func_003AD8B8(tween1);
        func_003AD8B8(tween2);
        func_003AD8B8(tween3);
        func_003AD8B8(tween4);
        func_003AD8B8(tween5);
    }
}
/* localdecomp:end func_003AEF00 */

/* Draft of func_003AEFF8 (from the US rac3-uya-decomp func_003AEE58), names moved to PAL
   addresses: the US symbol func_003829F8 is the PAL func_003829D8. */


/* localdecomp:start func_003AEFF8 */
typedef struct { u8 p0[0x1C4]; u32 f1C4; } S_3A9698;
extern S_3A9698 *D_001D52FC[];
extern s32 func_003829D8(s32, s32, s32, s32, s32, s32);
extern s32 func_003AB270();
extern s32 func_003AB748();
extern void func_003AB2B8();
/* Updates the quick-select highlight: gives it the pulsing color from func_003829D8 and
   animation time `time`, and shows it when `visible` is set. The pulse is restarted while a
   direction button (mask 0xF000) is set. */
void func_003AEFF8(u8 *panel, s32 visible, f32 time) {
    s32 *color;
    f32 *anim_time;
    u8 *highlight;
    if ((D_001D52FC[0]->f1C4 & 0xF000) != 0) {
        func_003829D8(0, 0, 1, 0, 1, 0);
    }
    highlight = panel + 0x628;
    color = func_003AB270(highlight);
    *color = func_003829D8(0x331465B7, 0x706EC8FF, 0x14, 0, 0, 0);
    anim_time = func_003AB748(highlight);
    *anim_time = time;
    func_003AB2B8(highlight, visible);
}
/* localdecomp:end func_003AEFF8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AF0B8);
