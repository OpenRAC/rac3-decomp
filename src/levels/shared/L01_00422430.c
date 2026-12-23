#include "common.h"

/* localdecomp:start func_L01_00422430 */
extern u8 D_L01_001D6A3D;

/* Records a quick-select button tap (D_L01_001D6A3D). */
void func_L01_00422430(void) {
    D_L01_001D6A3D = 1;
}
/* localdecomp:end func_L01_00422430 */

/* localdecomp:start func_L01_00422440 */
extern u8 D_L01_001D6A3D;

/* Returns the quick-select tap flag. */
u8 func_L01_00422440(void) {
    return D_L01_001D6A3D;
}
/* localdecomp:end func_L01_00422440 */

/* localdecomp:start func_L01_00422448 */
extern u8 D_L01_001D6A3D;

/* Clears the quick-select tap flag. */
void func_L01_00422448(void) { D_L01_001D6A3D = 0; }
/* localdecomp:end func_L01_00422448 */

/* localdecomp:start func_L01_00422450 */
extern s32 D_L01_001D6A40;

/* Sets the quick-select hold state back to idle (0). */
void func_L01_00422450(void) { D_L01_001D6A40 = 0; }
/* localdecomp:end func_L01_00422450 */
