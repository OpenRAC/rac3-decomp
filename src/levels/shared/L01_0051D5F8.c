#include "common.h"

/* localdecomp:start func_L01_0051D5F8 */
/* Does nothing. */
void func_L01_0051D5F8(void) {

}
/* localdecomp:end func_L01_0051D5F8 */

/* localdecomp:start func_L01_0051D600 */
extern void func_L01_00521C88_0051D600();
extern char D_L01_001DC0C0[];

/* Destructor of a GUI element class: restores the base class's vtable (D_L01_001DC0C0) and, when
   bit 0 of the flags is set, frees the object. */
void func_L01_0051D600(u8 *element, s32 destroy_flags) { *(u8 **)(element + 8) = D_L01_001DC0C0; if (destroy_flags & 1) func_L01_00521C88_0051D600(element); }
/* localdecomp:end func_L01_0051D600 */

LINKER_REMNANT("asm/levels", func_L01_0051E060);
