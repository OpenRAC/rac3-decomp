#include "common.h"

/* localdecomp:start func_L03_003AE810 */
extern u8 D_L03_001E1C50[];
extern s32 func_00381FF0(s32);
extern void func_L03_0044DC40(u8 *, s32, s32, s32, s32);
/* Writes the hit counter, hits so far out of the number the current round needs, into the HUD
   text buffer D_L03_001E1C50. */
void func_L03_003AE810(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    s32 hits = *(s32 *)(vars + 80);
    vars = vars + 496 + *(s32 *)(vars + 44) * 32;
    if (vars[26] < hits) {
        hits = vars[26];
    }
    func_L03_0044DC40(D_L03_001E1C50, func_00381FF0(4269), hits, vars[26], -1);
}
/* localdecomp:end func_L03_003AE810 */

/* localdecomp:start func_L03_003AE880 */
typedef struct { u8 pad[0x28]; s32 x28; s32 x2C; } V_3ACF48;
typedef struct { u8 pad[0x68]; V_3ACF48 *x68; } O_3ACF48;
extern u8 D_L03_001E1C90[];
extern s32 func_00381FF0(s32);
extern void func_L03_0044DC40(u8 *, s32, s32, s32, s32);
/* Writes the round counter, current round out of the round count, into the HUD text buffer
   D_L03_001E1C90. */
void func_L03_003AE880(O_3ACF48 *moby) {
    V_3ACF48 *vars = moby->x68;
    s32 round_number = vars->x2C + 1;
    if (vars->x28 < round_number) {
        round_number = vars->x28;
    }
    func_L03_0044DC40(D_L03_001E1C90, func_00381FF0(5072), round_number, vars->x28, -1);
}
/* localdecomp:end func_L03_003AE880 */
