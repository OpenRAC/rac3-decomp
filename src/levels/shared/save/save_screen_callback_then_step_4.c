#include "common.h"

/* localdecomp:start func_L01_00432978 */
extern s32 D_L01_001D4CEC[];
extern s32 D_L01_001D4CE8[];

/* Sets D_L01_001D4CE8 to 4 unless bit 0x40 of D_L01_001D4CEC is set. */
void func_L01_00432978(void) {
    if ((D_L01_001D4CEC[0] & 0x40) == 0) {
        D_L01_001D4CE8[0] = 4;
    }
}
/* localdecomp:end func_L01_00432978 */

/* localdecomp:start func_L01_004329A0 */
extern void (*D_L01_001D759C)(void);
extern s32 D_L01_001D4CEC[];
extern s32 D_L01_001D4CE8[];

/* Runs the one-shot callback at D_L01_001D759C, if any, and clears it; then sets D_L01_001D4CE8
   to 4 unless bit 0x40 of D_L01_001D4CEC is set. */
void func_L01_004329A0(void) {
    if (D_L01_001D759C != 0) {
        D_L01_001D759C();
        D_L01_001D759C = 0;
    }
    if ((D_L01_001D4CEC[0] & 0x40) == 0) {
        D_L01_001D4CE8[0] = 4;
    }
}
/* localdecomp:end func_L01_004329A0 */
