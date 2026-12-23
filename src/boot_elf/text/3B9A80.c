#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003B9B68(void);
extern s32 func_003B9A88(void);
extern s32 func_003B9AB8();
extern void func_003B9A90();
extern void func_003B9C48(void);
/* --- end of declarations from other files --- */

/* declarations of 3B8DF0.c's earlier functions */
extern void func_003A5748(s32, s32, s32);
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E7BF0(s32, s32, s32);
extern s32 func_003E9628(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8200(s32, s32);
extern s32 func_003E89E8(s32, s32);
extern s32 func_003E8700(s32, s32);
extern s32 func_003823D0();
extern s32 func_003B9650(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
extern void func_00382490(void);
extern void func_003AF7C0(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);

extern f32 D_001D8BA0, D_001D8BA4, D_001D8BA8, D_001D8BAC, D_001D8BB0, D_001D8BB4;
extern f32 D_001D8B60[2];
extern f32 D_001D8B64[];
extern f32 D_001D8B68[];
extern f32 D_001D8B6C[];
extern void func_003BB348(s32, void *, void *);
extern s32 func_003B5418(s32);
extern s32 func_003E92A8(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E94F0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E9628(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8F50(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E89E8(s32, s32);
extern s32 func_003E7BF0(s32, s32, s32);
extern s32 func_003E8200(s32, s32);
extern s32 func_003E8700(s32, s32);
/* localdecomp:start func_003B9A80 */
extern s32 D_001D8BC0;
/* Clears the yes/no prompt's result. */
void func_003B9A80(void) {
    D_001D8BC0 = 0;
}
/* localdecomp:end func_003B9A80 */

/* localdecomp:start func_003B9A88 */
extern s32 D_001D8BC0;
/* Returns the prompt's result: 0 none yet, 1 confirmed, 2 canceled. */
s32 func_003B9A88(void) {
    return D_001D8BC0;
}
/* localdecomp:end func_003B9A88 */

/* localdecomp:start func_003B9A90 */
extern s32 D_001D8BD4;
extern s32 D_001D8BD8;
/* Sets the pad button masks that confirm and cancel the prompt. The confirm mask defaults to
   cross (0x40) when 0xFFFF is passed; the cancel mask is always replaced by the second argument,
   so passing 0xFFFF there lets any button cancel. */
void func_003B9A90(s32 confirm_mask, s32 cancel_mask) {
    D_001D8BD4 = 0x40;
    D_001D8BD8 = 0x10;
    if (confirm_mask != 0xFFFF) {
        D_001D8BD4 = confirm_mask;
    }
    D_001D8BD8 = cancel_mask;
}
/* localdecomp:end func_003B9A90 */

/* localdecomp:start func_003B9AB8 */
extern void func_003B9A80(void);
extern void func_003B9A90(s32, s32);
extern void func_003B9B58(s32, s32);
extern s32 D_001D8BBC;
extern s32 D_001D8BB8;
extern s32 D_001D8BC4;
extern s32 D_001D8BC8;
extern s32 D_001D8BCC;
extern s8 D_001D8BD0;
/* Opens the prompt if none is open: style 0 has confirm and cancel, style 1 only confirm. A
   label of 0 is replaced by a default string when drawn. Returns 1 if it opened. */
s32 func_003B9AB8(s32 style, s32 confirm_label, s32 cancel_label, s32 body_text, s32 draw_flag) {
    if (D_001D8BBC != 1) {
        return 0;
    }
        D_001D8BBC = 0;
        func_003B9A80();
        D_001D8BB8 = style;
        D_001D8BC4 = confirm_label;
        D_001D8BC8 = cancel_label;
        D_001D8BCC = body_text;
        D_001D8BD0 = draw_flag;
        func_003B9B58(0x60, 0x1A0);
        func_003B9A90(0xFFFF, 0xFFFF);
    return 1;
}
/* localdecomp:end func_003B9AB8 */

extern s32 D_001D8BDC;
extern s32 D_001D8BE0;

/* localdecomp:start func_003B9B58 */
extern s32 D_001D8BDC;
extern s32 D_001D8BE0;
/* Sets the two horizontal extents of the prompt box, probably its left and right edges in
   pixels. */
void func_003B9B58(s32 left, s32 right) { D_001D8BDC = left; D_001D8BE0 = right; }
/* localdecomp:end func_003B9B58 */

/* localdecomp:start func_003B9B68 */
extern void func_00382490(void);
extern void func_003A5748(s32, s32, s32);
extern s32 D_001D8BBC;
extern s32 D_001D8BB8;
extern void * D_001D52FC;
extern void *D_001D52FC_003B9B68[];
extern s32 D_001D8BD4;
extern s32 D_001D8BC0;
extern s32 D_001D8BD8;
/* Handles input for the open prompt: confirm or cancel closes it, records the result and plays a
   sound. Returns 1 while it was open on entry, 0 if it is closed. */
s32 func_003B9B68(void) {
    s32 style;
    s32 pressed;
    if (D_001D8BBC == 1) {
        return 0;
    }
    func_00382490();
    style = D_001D8BB8;
    switch (style) {
    case 0:
        pressed = *(s32 *)((u8 *)D_001D52FC + 0x1C4);
        if (pressed & D_001D8BD4) {
            D_001D8BC0 = 1;
            D_001D8BBC = 1;
            func_003A5748(4, 0, 0);
        } else if (pressed & D_001D8BD8) {
            D_001D8BBC = 1;
            D_001D8BC0 = 2;
            func_003A5748(4, 0, 0);
        }
        break;
    case 1:
        if (*(s32 *)((u8 *)D_001D52FC_003B9B68[0] + 0x1C4) & D_001D8BD4) {
            D_001D8BC0 = style;
            func_003A5748(0x12, 0, 0);
            D_001D8BBC = style;
        }
        break;
    }
    return 1;
}
/* localdecomp:end func_003B9B68 */

/* localdecomp:start func_003B9C48 */
extern s32 D_001D8BC0;
extern s32 D_001D8BBC;
/* Closes the prompt and clears its result. */
void func_003B9C48(void) {
    D_001D8BC0 = 0;
    D_001D8BBC = 1;
}
/* localdecomp:end func_003B9C48 */
