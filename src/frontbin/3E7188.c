#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003E72B8(s32);
extern void func_003E7188();
extern void func_003E71E0(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003E7188 */
extern f32 D_00225900[];
extern f32 D_001DA940;
extern s32 D_001DA944;
extern s32 D_001D55E8;
extern void func_003873C0();
extern void func_003A9440(s32, unsigned long);
/* Prepares for GUI drawing: saves the view's value at D_00225900+0xB0 (probably the horizontal
   half-angle tangent), sets it to 0.62, rebuilds the projection, sets GS register 0x47 and saves
   the current font. */
void func_003E7188(void) {
    D_001DA940 = D_00225900[0xB0/4];
    D_00225900[0xB0/4] = 0.62f;
    func_003873C0();
    func_003A9440(0x47, 0x33001);
    D_001DA944 = D_001D55E8;
}
/* localdecomp:end func_003E7188 */

/* localdecomp:start func_003E71E0 */
extern s32 D_001DA944;
extern f32 D_001DA940;
extern f32 D_002259B0[];
extern void func_0038E150();
extern void func_003873C0();
/* Undoes the GUI drawing setup: reselects the saved font, restores the saved view value and
   rebuilds the projection. */
void func_003E71E0(void) {
    func_0038E150(D_001DA944);
    D_002259B0[0] = D_001DA940;
    func_003873C0();
}
/* localdecomp:end func_003E71E0 */

extern void func_00389240();
/* localdecomp:start func_003E7218 */
/* Calls func_00389240 with 0, which resets the per-frame effect texture state. */
void func_003E7218(void) {
    func_00389240(0);
}
/* localdecomp:end func_003E7218 */

extern void func_00389370();
/* localdecomp:start func_003E7238 */
/* Calls func_00389370, which flushes the queued GIF drawing. */
void func_003E7238(void) {
    func_00389370();
}
/* localdecomp:end func_003E7238 */

LINKER_REMNANT("asm/remnants", func_003E7258);

extern f32 D_001D9698;
extern f32 D_001D969C;
extern f32 D_001D96A0;
extern f32 D_001D96A4;
extern f32 D_001D96A8;
extern f32 D_001D96AC;
/* localdecomp:start func_003E7268 */
/* Ported from rac4-decomp/src/game/00501988.c. */
__asm__(".extern D_001D9698, 4");
__asm__(".extern D_001D969C, 4");
__asm__(".extern D_001D96A0, 4");
__asm__(".extern D_001D96A4, 4");
__asm__(".extern D_001D96A8, 4");
__asm__(".extern D_001D96AC, 4");
extern f32 D_001D9698;
extern f32 D_001D969C;
extern f32 D_001D96A0;
extern f32 D_001D96A4;
extern f32 D_001D96A8;
extern f32 D_001D96AC;
/* Recomputes the GUI's two scale factors: screen width over reference width, and screen height
   over reference height. */
void func_003E7268(void) {
    f32 screen_width = D_001D9698;
    f32 reference_width = D_001D96A0;
    f32 screen_height = D_001D969C;
    f32 reference_height = D_001D96A4;
    D_001D96A8 = screen_width / reference_width;
    D_001D96AC = screen_height / reference_height;
}
/* localdecomp:end func_003E7268 */

/* PAL candidate for func_003E72A0 (US draft of rac3-uya-decomp func_003E1D50).

   Retail reaches D_001D96A8/D_001D96AC through $gp (lwc1 $f0, -0x3208($gp)),
   which is SN's assembler (Ps2EeAs) using $gp for a global it knows to be
   small. Ps2EeAs is single pass, so the size has to be known before the use:
   gcc's own .extern hints come at the end of the file, too late. The size
   hints below (the project's documented Option A pattern) tell Ps2EeAs the
   two globals are 4-byte objects before the function is assembled. */

/* localdecomp:start func_003E72A0 */
__asm__(".extern D_001D96A8, 4");
__asm__(".extern D_001D96AC, 4");
extern f32 D_001D96A8;
extern f32 D_001D96AC;
/* Returns the GUI's horizontal and vertical screen scale factors. */
void func_003E72A0(f32 *out_x_scale, f32 *out_y_scale) { *out_x_scale = D_001D96A8; *out_y_scale = D_001D96AC; }
/* localdecomp:end func_003E72A0 */

/* localdecomp:start func_003E72B8 */
__asm__(".extern D_001D9688, 4");
__asm__(".extern D_001D968C, 4");
__asm__(".extern D_001D9690, 4");
__asm__(".extern D_001D9694, 4");
__asm__(".extern D_001D96B0, 4");
__asm__(".extern D_001D96B4, 4");
extern f32 D_001D9688;
extern f32 D_001D968C;
extern s32 D_001D9690;
extern s32 D_001D9694;
extern f32 D_001D96B0;
extern f32 D_001D96B4;
extern void func_00390C88(f32 *, f32 *, s32);
/* Sets up the GUI's screen metrics for video mode 0 (512 x 416) or 1 (512 x 448): the screen and
   reference sizes, the scale factors and two screen-relative values derived from what
   func_00390C88 returns (probably font metrics). */
void func_003E72B8(s32 mode) {
    f32 metrics[2];
    D_001D9688 = 1.0f;
    D_001D968C = 1.0f;
    D_001D9690 = 0;
    D_001D9694 = 0;
    D_001D9698 = 512.0f;
    switch (mode) {
    case 0:
        D_001D96A0 = 512.0f;
        D_001D969C = 416.0f;
        D_001D96A4 = 416.0f;
        break;
    case 1:
        D_001D96A0 = 512.0f;
        D_001D969C = 448.0f;
        D_001D96A4 = 448.0f;
        break;
    }
    func_003E7268();
    metrics[1] = metrics[0] = 0.0f;
    func_00390C88(&metrics[0], &metrics[1], 1);
    D_001D96B0 = metrics[0] * 1.0769231f / D_001D969C;
    D_001D96B4 = (metrics[1] + metrics[0] * 0.5f) * 1.0769231f / D_001D969C;
}
/* localdecomp:end func_003E72B8 */
