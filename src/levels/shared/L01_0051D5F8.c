#include "common.h"
#include "names/levels/level_01.h"
#include "names/variants/levels/shared/l01_0051d5f8.h"

/* localdecomp:start func_L01_0051D5F8 */
/* Does nothing. */
void func_L01_0051D5F8(void) {

}
/* localdecomp:end func_L01_0051D5F8 */

/* localdecomp:start func_L01_0051D600 */
extern void placement_delete();
extern char gui_l01_element_vtable[];

/* Destructor of a GUI element class: restores the base class's vtable (`gui_l01_element_vtable`) and, when
   bit 0 of the flags is set, frees the object. */
void func_L01_0051D600(u8 *element, s32 destroy_flags) { *(u8 **)(element + 8) = gui_l01_element_vtable; if (destroy_flags & 1) placement_delete(element); }
/* localdecomp:end func_L01_0051D600 */

LINKER_REMNANT("asm/levels", func_L01_0051E060);
