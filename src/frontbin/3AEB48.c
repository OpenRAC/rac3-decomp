#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003AEB48(void *, s32);
extern void func_003AEC40(u8 *, s32, f32);
extern void func_003AAF00(void *, s32);
/* --- end of declarations from other files --- */

/* declarations of 3AD328.c's earlier functions */
typedef struct {
    char pad_0[0x18];   
    f32 float_field;    
    char pad_1C[0xC];   
    char byte_flag;     
} InitContext;
extern void func_003AD500(InitContext* ctx);
extern void func_003AD590(u8 *p, s32 a);
extern u8 *func_003AD608(u8 *p);

/* localdecomp:start func_003AEB48 */

/* Stores `value` in the panel; if its flag at +0xB3C was set, clears it, hides the wheel
   highlight and snaps the six wheel tweens to their end in the forward direction. */
void func_003AEB48(void *panel, s32 value) {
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
        func_003AAF00(panel + 0x628, 0);
        tween1 = panel + 0x870;
        func_003AD590(tween0, 1);
        tween2 = panel + 0x8F8;
        func_003AD590(tween1, 1);
        tween3 = panel + 0x980;
        func_003AD590(tween2, 1);
        tween4 = panel + 0xA08;
        func_003AD590(tween3, 1);
        tween5 = panel + 0xA90;
        func_003AD590(tween4, 1);
        func_003AD590(tween5, 1);
        func_003AD500(tween0);
        func_003AD500(tween1);
        func_003AD500(tween2);
        func_003AD500(tween3);
        func_003AD500(tween4);
        func_003AD500(tween5);
    }
}
/* localdecomp:end func_003AEB48 */

/* PAL candidate for func_003AEC40 (US draft func_003A9698). The US decompilation
   called the PAL function func_003825F8 as "func_0037E368"; PAL retail calls
   func_003825F8 at 0x3825F8. */


/* localdecomp:start func_003AEC40 */
typedef struct { u8 p0[0x1C4]; u32 f1C4; } S_3A9698;
extern S_3A9698 *D_001D52FC[];
extern s32 func_003825F8(s32, s32, s32, s32, s32, s32);
extern s32 func_003AAEB8();
extern s32 func_003AB390();
extern void func_003AAF00();
/* Updates the quick-select highlight: gives it the pulsing color from func_003825F8 and
   animation time `time`, and shows it when `visible` is set. The pulse is restarted while a
   direction button (mask 0xF000) is set. */
void func_003AEC40(u8 *panel, s32 visible, f32 time) {
    s32 *color;
    f32 *anim_time;
    u8 *highlight;
    if ((D_001D52FC[0]->f1C4 & 0xF000) != 0) {
        func_003825F8(0, 0, 1, 0, 1, 0);
    }
    highlight = panel + 0x628;
    color = func_003AAEB8(highlight);
    *color = func_003825F8(0x331465B7, 0x706EC8FF, 0x14, 0, 0, 0);
    anim_time = func_003AB390(highlight);
    *anim_time = time;
    func_003AAF00(highlight, visible);
}
/* localdecomp:end func_003AEC40 */

LINKER_REMNANT("asm/remnants", func_003AED00);

/* localdecomp:start func_003AED10 */
/* Constructor of the whole in-game GUI: four sets of 26 bar widgets, one more bar, four weapon
   panels, a sprite and five message boxes. */
u8 *func_003AED10(u8 *hud) {
    u8 *item; u8 *bar_set; s32 i, j, k;
    bar_set = hud;
    for (j = 3; j != -1; j--) {
        item = bar_set;
        for (k = 25; k != -1; k--) { func_003AB468(item); item += 0x3C; }
        bar_set += 0x618;
    }
    func_003AB468(hud + 0x1860);
    item = hud + 0x18A0;
    for (i = 3; i != -1; i--) { func_003AD608(item); item += 0xB50; }
    func_003AB738(hud + 0x45E0);
    item = hud + 0x4610;
    for (i = 3; i != -1; i--) { func_003ABF70(item); item += 0x230; }
    func_003ABF70(hud + 0x4ED0);
    return hud;
}
/* localdecomp:end func_003AED10 */
