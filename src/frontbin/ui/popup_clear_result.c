#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003B97B0(void);
extern s32 func_003B96D0(void);
extern s32 func_003B9700();
extern void func_003B96D8();
extern void func_003B9890(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B96C8 */
extern s32 D_001D8BC0;
/* Clears the popup's result. */
void func_003B96C8(void) {
    D_001D8BC0 = 0;
}
/* localdecomp:end func_003B96C8 */

/* localdecomp:start func_003B96D0 */
extern s32 D_001D8BC0;
/* Returns the popup's result: 0 none yet, 1 confirmed, 2 canceled. */
s32 func_003B96D0(void) {
    return D_001D8BC0;
}
/* localdecomp:end func_003B96D0 */

/* localdecomp:start func_003B96D8 */
extern s32 D_001D8BD4;
extern s32 D_001D8BD8;
/* Sets the popup's button masks. A confirm mask of 0xFFFF keeps the default, Cross (0x40). The
   cancel mask is always the second argument, so passing 0xFFFF there lets any other button
   cancel. */
void func_003B96D8(s32 confirm_mask, s32 cancel_mask) {
    D_001D8BD4 = 0x40;
    D_001D8BD8 = 0x10;
    if (confirm_mask != 0xFFFF) {
        D_001D8BD4 = confirm_mask;
    }
    D_001D8BD8 = cancel_mask;
}
/* localdecomp:end func_003B96D8 */

/* localdecomp:start func_003B9700 */
extern void func_003B96C8(void);
extern void func_003B96D8(s32, s32);
extern void func_003B97A0(s32, s32);
extern s32 D_001D8BBC;
extern s32 D_001D8BB8;
extern s32 D_001D8BC4;
extern s32 D_001D8BC8;
extern s32 D_001D8BCC;
extern s8 D_001D8BD0;
/* Opens a popup of the given kind (0 has confirm and cancel, 1 only confirm) with optional left
   label, right label and body text (0 gives the default). Returns 0 if a popup is already open. */
s32 func_003B9700(s32 kind, s32 left_label, s32 right_label, s32 body, s32 flag) {
    if (D_001D8BBC != 1) {
        return 0;
    }
        D_001D8BBC = 0;
        func_003B96C8();
        D_001D8BB8 = kind;
        D_001D8BC4 = left_label;
        D_001D8BC8 = right_label;
        D_001D8BCC = body;
        D_001D8BD0 = flag;
        func_003B97A0(0x60, 0x1A0);
        func_003B96D8(0xFFFF, 0xFFFF);
    return 1;
}
/* localdecomp:end func_003B9700 */

extern s32 D_001D8BDC;
extern s32 D_001D8BE0;
/* localdecomp:start func_003B97A0 */
extern s32 D_001D8BDC;
extern s32 D_001D8BE0;
/* Sets the popup box's left and right edges. */
void func_003B97A0(s32 left, s32 right) { D_001D8BDC = left; D_001D8BE0 = right; }
/* localdecomp:end func_003B97A0 */

/* localdecomp:start func_003B97B0 */
extern void func_003820B0(void);
extern void func_003A5348(s32, s32, s32);
extern s32 D_001D8BBC;
extern s32 D_001D8BB8;
extern void * D_001D52FC;
extern void *D_001D52FC_003B97B0[];
extern s32 D_001D8BD4;
extern s32 D_001D8BC0;
extern s32 D_001D8BD8;
/* Per-frame input of the open popup: the confirm or cancel button stores the result, closes the
   popup and plays a sound. Returns 0 if no popup was open. */
s32 func_003B97B0(void) {
    s32 kind;
    s32 pressed;
    /* D_001D8BBC is 1 while no popup is open. */
    if (D_001D8BBC == 1) {
        return 0;
    }
    func_003820B0();
    kind = D_001D8BB8;
    switch (kind) {
    case 0:
        pressed = *(s32 *)((u8 *)D_001D52FC + 0x1C4);
        if (pressed & D_001D8BD4) {
            D_001D8BC0 = 1;
            D_001D8BBC = 1;
            func_003A5348(4, 0, 0);
        } else if (pressed & D_001D8BD8) {
            D_001D8BBC = 1;
            D_001D8BC0 = 2;
            func_003A5348(4, 0, 0);
        }
        break;
    case 1:
        if (*(s32 *)((u8 *)D_001D52FC_003B97B0[0] + 0x1C4) & D_001D8BD4) {
            D_001D8BC0 = kind;
            func_003A5348(0x12, 0, 0);
            D_001D8BBC = kind;
        }
        break;
    }
    return 1;
}
/* localdecomp:end func_003B97B0 */

/* localdecomp:start func_003B9890 */
extern s32 D_001D8BC0;
extern s32 D_001D8BBC;
/* Closes any popup and clears its result. */
void func_003B9890(void) {
    D_001D8BC0 = 0;
    D_001D8BBC = 1;
}
/* localdecomp:end func_003B9890 */
