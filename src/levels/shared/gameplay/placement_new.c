#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00521C88 */
/* Does nothing; the element destructors call it to free an object. */
void placement_delete(void) {

}
/* localdecomp:end func_L01_00521C88 */

/* localdecomp:start func_L01_00521C90 */
extern s32 placement_new(s32, s32);
extern s32 placement_new();

/* Placement new: ignores the size and returns the memory it was given. */
s32 placement_new(s32 size, s32 memory) {
    return memory;
}
/* localdecomp:end func_L01_00521C90 */

/* localdecomp:start func_L01_00521C98 */
extern s32 *func_L01_00521C98(s32 *);

/* Clears the first word of the object and returns the object. */
s32 *func_L01_00521C98(s32 *object) {
    *object = 0;
    return object;
}
/* localdecomp:end func_L01_00521C98 */

LINKER_REMNANT("asm/levels", func_L01_00521CA8);
