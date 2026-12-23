#include "common.h"

/* localdecomp:start func_L01_004991B8 */
/* Sets the list widget's byte at +0xA9, which its update uses to show or hide element 0x4F00B3. */
void func_L01_004991B8(u8 *list, u8 visible) {
    list[169] = visible;
}
/* localdecomp:end func_L01_004991B8 */
