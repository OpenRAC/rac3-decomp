#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0041FE30 */
extern void func_L01_0041C9E8(void);
extern s32 hud_reset_countdown;
extern s32 D_L01_001D6A00[];
extern s32 D_L01_001D69FC[];
/* Resets the HUD widget slots and sets `hud_reset_countdown` to 1, D_L01_001D6A00 to -1 and
   D_L01_001D69FC to 0. */
void hud_reset_begin(void) {
    func_L01_0041C9E8();
    hud_reset_countdown = 1;
    D_L01_001D6A00[0] = -1;
    D_L01_001D69FC[0] = 0;
}
/* localdecomp:end func_L01_0041FE30 */

/* localdecomp:start func_L01_0041FE68 */
extern s32 hud_reset_countdown;

/* Counts `hud_reset_countdown` down by one until it reaches 0. */
void hud_reset_countdown_tick(void) {
    if (hud_reset_countdown != 0) {
        hud_reset_countdown -= 1;
    }
}
/* localdecomp:end func_L01_0041FE68 */
