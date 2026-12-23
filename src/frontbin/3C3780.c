#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003C3800(void);
extern void func_003C3860(void);
extern void func_003C3780(s32, s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003C3860();
extern int func_003C38E0();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C3780 */
/* func_003C3780: from the US C of func_003BE260 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */
extern void *D_001DA498_003C3780;
extern void *D_001DA498_003C3780_x;
__asm__(".extern D_001DA498_003C3780_x, 16");
extern void func_003A9440(s32, unsigned long);
extern void func_11F0A0(s32);
extern void func_003C3690(void);
extern void *func_003CB3E0(s32, void *, s32, s32);
extern void func_003C3660(void);
/* Draws count mobys starting at mobys: restores the scratchpad table, calls func_003CB3E0 to
   extend the packet buffer at D_001DA498, saves the table and steps the buffer pointer back one
   quadword. */
void func_003C3780(s32 mobys, s32 count) {
    func_003A9440(0x47, 0x5360B);
    func_11F0A0(0);
    func_003C3690();
    D_001DA498_003C3780 = func_003CB3E0(mobys, D_001DA498_003C3780_x, count, 0);
    func_003C3660();
    D_001DA498_003C3780_x = (u8 *)D_001DA498_003C3780_x - 0x10;
}
/* localdecomp:end func_003C3780 */

/* func_003C3800: retail reaches the word at 0x001DA4E4 and the word at 0x001DA530
   through lui/lw in the destination register, not $gp: the assembler's expansion
   (see func_003C35F0 in this file).
   The pointer compared against &D_002FC1A0 is read from the global D_001DA530
   (through $gp) before the test and re-read after the call in the taken path. */

/* localdecomp:start func_003C3800 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 D_001DA4E4_003C3800;
extern u32 D_001DA530_003C3800;
__asm__(".extern D_001DA4E4_003C3800, 16");
__asm__(".extern D_001DA530_003C3800, 16");
extern void func_003C30C0(void);
extern void func_003C35F0(void);
extern void func_003C3288(void);
extern void func_003C33C8(void);
extern s32 D_001DA4E4[];
extern u8 *D_001DA530;
extern u8 D_002FC1A0[];
/* Finishes moby drawing: uploads the moby textures, runs the animation processor, builds the
   graphics setup chain if D_001DA4E4 is set, and builds any queued palette uploads. */
void func_003C3800(void) {
    u8 *palette_queue_end;
    func_003C30C0();
    func_003C35F0();
    palette_queue_end = D_001DA530;
    if (D_001DA4E4_003C3800 != 0) {
        func_003C3288();
        palette_queue_end = (u8 *)D_001DA530_003C3800;
    }
    if (palette_queue_end > D_002FC1A0) {
        func_003C33C8();
    }
}
/* localdecomp:end func_003C3800 */

extern void func_003C36C0();
extern void func_003C3800();
s32 func_003CB3E0_003C3860(s32, s32, s32, s32);
extern s32 D_001DA498;
extern s32 D_001DA49C;
extern s32 D_001DA4D4;
/* localdecomp:start func_003C3860 */
extern void func_003C36C0();
extern void func_003C3638();
extern void func_003C3800();
s32 func_003CB3E0_003C3860(s32, s32, s32, s32);
extern s32 D_001DA498;
extern s32 D_001DA49C_003C3860;
__asm__(".extern D_001DA49C_003C3860, 16");
extern s32 D_001DA4D4_003C3860;
__asm__(".extern D_001DA4D4_003C3860, 16");

/* Draws all mobys for the frame: setup, clearing of the scratchpad table, drawing from the moby
   array at D_001DA49C, then the finishing pass. A set D_001DA4D4 is cleared and changes the draw
   flags from 1 to 3 for this frame. */
void func_003C3860(void) {
    s32 draw_flags;

    func_003C36C0();
    func_003C3638();
    draw_flags = 1;
    if (D_001DA4D4_003C3860 != 0) {
        D_001DA4D4_003C3860 = 0;
        draw_flags = 3;
    }
    D_001DA498 = func_003CB3E0_003C3860(D_001DA49C_003C3860, D_001DA498, -1, draw_flags);
    func_003C3800();
}
/* localdecomp:end func_003C3860 */

LINKER_REMNANT("asm/remnants", func_003C38C0);

extern int D_001DA49C;
extern int D_001DA4A4;
/* localdecomp:start func_003C38E0 */
extern int D_001DA49C;
extern int D_001DA4A4;
/* Walks the moby array from D_001DA49C to D_001DA4A4 and returns the word at +0x24 (the class)
   of the last moby, or D_001DA4A4 itself if the array is empty. From rac4-decomp's
   func_0046D5C0. */
int func_003C38E0(void) {
    int moby = D_001DA49C;
    int last_class;
    for (last_class = D_001DA4A4; moby != D_001DA4A4; moby += 0x100) {
        last_class = *(int *)(moby + 0x24);
    }
    return last_class;
}
/* localdecomp:end func_003C38E0 */
