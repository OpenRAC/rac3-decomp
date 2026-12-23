#include "common.h"

/* localdecomp:start func_L30_00359760 */
typedef struct {
    u8 pad[0x10BE4];
    u16 shown_count;
} Big_00358658;
typedef struct {
    u8 pad[64];
    s32 a;
    s32 help_cuboid;
} Vars_00358658;
typedef struct {
    u8 pad[104];
    Vars_00358658 *vars;
} Moby_00358658;
extern u8 D_001A4C60[];
extern Big_00358658 D_001A7E18;
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_0041A5B0(s32, s32);
extern void func_L01_0041BE28(s32, s32);
/* Level 34 event: when the hero enters the cuboid at pvars +0x44, shows a help message once. */
void func_L30_00359760(Moby_00358658 *controller) {
    Vars_00358658 *vars = controller->vars;
    func_00382380(D_001A4C60, vars->a, 0);
    if (func_00382380(D_001A4C60, vars->help_cuboid, 0) == 0) return;
    if (D_001A7E18.shown_count != 0) return;
    if (func_L01_0041A5B0(5715, 315) == 0) func_L01_0041BE28(5715, 315);
    if (D_001A7E18.shown_count == 0) D_001A7E18.shown_count = 1;
}
/* localdecomp:end func_L30_00359760 */

/* localdecomp:start func_L30_00359808 */
extern s32 D_00142BC0[];
extern u8 D_L30_001E8DC0[];
extern void func_00392B20(void *, s32);
extern s32 func_00392C78(void *);
/* Level 34 start-up: plays the level's opening scene unless its seen bit is already set, and
   marks the controller as waiting for it. */
void func_L30_00359808(u8 *controller) {
    u8 *vars = *(u8 **)(controller + 104);
    unsigned long seen_bits;
    seen_bits = D_00142BC0[1];
    if (!((seen_bits >> 5) & 1)) {
        func_00392B20(D_L30_001E8DC0, 37);
        func_00392C78(D_L30_001E8DC0);
        *(s32 *)(vars + 212) = 1;
    }
}
/* localdecomp:end func_L30_00359808 */
