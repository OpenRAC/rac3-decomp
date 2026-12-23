#include "common.h"

/* localdecomp:start func_L01_0047DA90 */
extern s8 D_L01_001D8224;

/* Sets D_L01_001D8224, which makes the next opening of the pause menu play level sound 0x12. */
void func_L01_0047DA90(void) {
    D_L01_001D8224 = 1;
}
/* localdecomp:end func_L01_0047DA90 */

/* localdecomp:start func_L01_0047DAA0 */
extern u8 D_L01_001D8225_0047DAA0;

/* Raises the request to close the menu (D_L01_001D8225). */
void func_L01_0047DAA0(void) {
    D_L01_001D8225_0047DAA0 = 1;
}
/* localdecomp:end func_L01_0047DAA0 */

/* localdecomp:start func_L01_0047DAB0 */
extern u8 D_L01_001D672D[];
extern u8 D_L01_001D8225;

/* Returns the menu close request flag. The request is dropped first while D_L01_001D672D is set. */
u8 func_L01_0047DAB0(void) {
    if (D_L01_001D672D[0] != 0) {
        D_L01_001D8225 = 0;
    }
    return D_L01_001D8225;
}
/* localdecomp:end func_L01_0047DAB0 */

/* localdecomp:start func_L01_0047DAC8 */
extern u8 D_L01_001D8225;

/* Clears the menu close request. */
void func_L01_0047DAC8(void) {
    D_L01_001D8225 = 0;
}
/* localdecomp:end func_L01_0047DAC8 */
