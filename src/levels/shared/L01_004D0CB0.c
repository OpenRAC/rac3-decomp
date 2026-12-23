#include "common.h"

/* localdecomp:start func_L01_004D0CB0 */
extern u32 *func_L01_004CC758_004D0CB0(u8 *);

/* Returns the alpha byte, still in the top 8 bits, of the color of the widget at +0x2BC. */
u32 func_L01_004D0CB0(u8 *panel) {
    return *func_L01_004CC758_004D0CB0(panel + 700) & 0xFF000000;
}
/* localdecomp:end func_L01_004D0CB0 */
