#include "common.h"
#include "names/variants/levels/shared/l01_004cc418.h"

/* localdecomp:start func_L01_004CC418 */
extern void placement_delete();

extern u8 D_L01_001DB198[];
/* Destructor of the base widget class: restores its vtable and frees the memory when bit 0 of
   flags is set. */
void func_L01_004CC418(u8 *object, s32 flags) { *(u8 **)object = D_L01_001DB198; if (flags & 1) placement_delete(object); }
/* localdecomp:end func_L01_004CC418 */
