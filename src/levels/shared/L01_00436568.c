#include "common.h"

/* localdecomp:start func_L01_00436568 */
/* Does nothing; used where a callback is required. */
void func_L01_00436568(void) {

}
/* localdecomp:end func_L01_00436568 */

/* localdecomp:start func_L01_00436570 */
extern char *D_L01_001D67C8;
extern void func_L01_004D23E8(char *);

/* Calls func_L01_004D23E8 on the HUD panel at +0x1FCA8 of D_L01_001D67C8, if that object exists. */
void func_L01_00436570(void) {
    char *hud = D_L01_001D67C8;
    if (hud != 0) {
        func_L01_004D23E8(hud + 0x1FCA8);
    }
}
/* localdecomp:end func_L01_00436570 */

/* localdecomp:start func_L01_004365A0 */
extern char *D_L01_001D67C8;
extern void func_L01_004D24C0(char *);

/* Calls func_L01_004D24C0, which draws the HUD panel at +0x1FCA8 of D_L01_001D67C8, if that
   object exists. */
void func_L01_004365A0(void) {
    char *hud = D_L01_001D67C8;
    if (hud != 0) {
        func_L01_004D24C0(hud + 0x1FCA8);
    }
}
/* localdecomp:end func_L01_004365A0 */

/* localdecomp:start func_L01_004365D0 */
/* Does nothing; used where a callback is required. */
void func_L01_004365D0(void) {

}
/* localdecomp:end func_L01_004365D0 */

/* localdecomp:start func_L01_004365D8 */
extern char *D_L01_001D67C8;
extern void func_L01_004CE670(u8 *, s32, s32, s32, s32);

/* Shows the localized format string `text_id`, filled with `arg`, in HUD label `label` for
   `frames` frames (-1 for the default). */
void func_L01_004365D8(s32 text_id, s32 arg, s32 frames, s32 label) {
    u8 *hud = (*(u8 * *)&D_L01_001D67C8);
    if (hud != 0) {
        func_L01_004CE670(&hud[0x1FCA8], label, text_id, arg, frames);
    }
}
/* localdecomp:end func_L01_004365D8 */

/* localdecomp:start func_L01_00436620 */
extern char *D_L01_001D67C8;
extern s32 func_L01_004CE720(u8 *, s32);

/* Returns whether HUD label `label` is still showing. */
s32 func_L01_00436620(s32 label) {
    u8 *hud = (*(u8 * *)&D_L01_001D67C8);
    if (hud != 0) {
        return func_L01_004CE720(hud + 0x1FCA8, label);
    }
    return 0;
}
/* localdecomp:end func_L01_00436620 */

/* localdecomp:start func_L01_00436660 */
extern char *D_L01_001D67C8;
typedef struct {
    u8 pad[0x1FCA8];
    u8 sub[4];
} Unk00433628;

extern void func_L01_004CE758(void *, s32, s32, s32);

/* Shows the string `text` in HUD label `label` for `frames` frames (-1 for the default). */
void func_L01_00436660(s32 text, s32 frames, s32 label) {
    if ((*(Unk00433628 * *)&D_L01_001D67C8) != 0) {
        func_L01_004CE758((*(Unk00433628 * *)&D_L01_001D67C8)->sub, label, text, frames);
    }
}
/* localdecomp:end func_L01_00436660 */

/* localdecomp:start func_L01_004366A0 */
extern char *D_L01_001D67C8;
extern void func_L01_004CDEA8(u8 *, s32, s32);

/* Shows `text` in the HUD's message box for `frames` frames (-1 for 300). */
void func_L01_004366A0(s32 text, s32 frames) {
    u8 *hud = (*(u8 * *)&D_L01_001D67C8);
    if (hud != 0) {
        func_L01_004CDEA8(hud + 0x1FCA8, text, frames);
    }
}
/* localdecomp:end func_L01_004366A0 */

/* localdecomp:start func_L01_004366E0 */
extern char *D_L01_001D67C8;
extern void func_L01_004CDF10(char *);

/* Hides the HUD's message box, if the HUD exists. */
void func_L01_004366E0(void) {
    char *hud = D_L01_001D67C8;
    if (hud != 0) {
        func_L01_004CDF10(hud + 0x1FCA8);
    }
}
/* localdecomp:end func_L01_004366E0 */

/* localdecomp:start func_L01_00436710 */
/* Does nothing; used where a callback is required. */
void func_L01_00436710(void) {

}
/* localdecomp:end func_L01_00436710 */

/* localdecomp:start func_L01_00436718 */
extern int D_00143950[];
extern void func_003AAE60(int);

/* Calls func_003AAE60 with 1 if D_00143950 is nonzero, else 0. The argument is ignored. */
void func_L01_00436718(int unused)
{
    func_003AAE60(D_00143950[0] != 0);
}
/* localdecomp:end func_L01_00436718 */

/* localdecomp:start func_L01_00436740 */
extern char D_L01_001EA940[];
extern char *D_L01_001D67C8;
extern int D_001CD0C0[];
extern int D_001D545C;
extern int D_00143950[];
extern void *func_0011A264(void *, int, int);
extern void func_L01_00436718(int a0);
extern s32 func_L01_00521C90(int, int);
extern char *func_003AF0B8(int *, int);
extern void func_L01_00436568_00436740(void);
extern void func_L01_004365A0(void);
extern void func_L01_00436570(void);
extern void func_L01_00436710_00436740(void);
typedef struct {
    char pad[0x4DCC];
    void *cb1;
    void *cb2;
} SubBf_00436740;

/* Creates the HUD object: fills its arena with 0xCD, clears part of the pad state, constructs
   the object at D_L01_001D67C8 and installs its two callbacks (empty ones in level 0x1F5). */
void func_L01_00436740(void)
{
    char *arena_info = D_L01_001EA940;
    char *hud;
    func_0011A264(*(void **)(arena_info + 0x84), 0xCD, 0x40000);
    D_001CD0C0[104] = 0;
    D_001CD0C0[105] = 0;
    D_001CD0C0[106] = 0;
    D_001CD0C0[107] = 0;
    D_001CD0C0[108] = 0;
    D_001CD0C0[109] = 0;
    D_001CD0C0[110] = 0;
    D_001CD0C0[111] = 0;
    D_001CD0C0[112] = 0;
    D_001CD0C0[113] = 0;
    D_001CD0C0[114] = 0;
    D_001CD0C0[115] = 0;
    func_L01_00436718(D_00143950[0]);
    hud = func_003AF0B8(func_L01_00521C90(0x24F10, *(int *)(arena_info + 0x84)), 0x40000);
    D_L01_001D67C8 = hud;
    if (D_001D545C == 0x1F5) {
        ((SubBf_00436740 *)(hud + 0x20000))->cb1 = func_L01_00436568_00436740;
        ((SubBf_00436740 *)(hud + 0x20000))->cb2 = func_L01_00436710_00436740;
    } else {
        ((SubBf_00436740 *)(hud + 0x20000))->cb1 = func_L01_004365A0;
        ((SubBf_00436740 *)(hud + 0x20000))->cb2 = func_L01_00436570;
    }
}
/* localdecomp:end func_L01_00436740 */
