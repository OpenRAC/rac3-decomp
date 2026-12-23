#include "common.h"

/* localdecomp:start func_L31_003A11E0 */
extern f32 D_L31_001DE748;
extern void func_L01_004AA7E8(u8 *, s32);
/* Initializes a shot: sets its scale (smaller for secondary shots, which also lose their
   collision and sounds) and two parameters at +0xC and +0xE of its pvars. */
void func_L31_003A11E0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    f32 scale = 1.0f;
    if (*(s32 *)(vars + 60) == 0) {
        scale = *(f32 *)(vars + 96);
    }
    *(f32 *)(moby + 44) = *(f32 *)(*(u8 **)(moby + 36) + 36) * D_L31_001DE748 * scale;
    if (*(s32 *)(vars + 60) == 0) {
        *(s32 *)(moby + 152) = 0;
        *(u16 *)(moby + 52) = (*(u16 *)(moby + 52) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
    }
    *(s16 *)(vars + 12) = 4;
    *(s16 *)(vars + 14) = 15;
}
/* localdecomp:end func_L31_003A11E0 */

/* localdecomp:start func_L31_003A1270 */
typedef struct {
    u8 pad[0x68];
    u8 *w68;
} Moby_0039FAB0;

extern void func_L30_0034DAC0(void *);
extern void func_003C2880(Moby_0039FAB0 *);

/* Removes a shot, first releasing its light if it is a primary one. */
void func_L31_003A1270(Moby_0039FAB0 *moby) {
    u8 *vars = moby->w68;
    if (*(s32 *)(vars + 60)) func_L30_0034DAC0(vars + 84);
    func_003C2880(moby);
}
/* localdecomp:end func_L31_003A1270 */
