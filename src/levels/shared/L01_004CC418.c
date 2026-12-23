#include "common.h"

/* localdecomp:start func_L01_004CC418 */
extern void func_L01_00521C88_004CC418();

extern u8 D_L01_001DB198[];
/* Destructor of the base widget class: restores its vtable and frees the memory when bit 0 of
   flags is set. */
void func_L01_004CC418(u8 *object, s32 flags) { *(u8 **)object = D_L01_001DB198; if (flags & 1) func_L01_00521C88_004CC418(object); }
/* localdecomp:end func_L01_004CC418 */
