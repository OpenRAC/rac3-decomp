#include "common.h"

/* localdecomp:start func_L01_00521B40 */
extern void func_L01_00521C88_00521B40();

extern u8 D_L01_001DC2A8[];
/* Destructor: sets the object's vtable to D_L01_001DC2A8 and, when bit 0 of the flags is set,
   frees the object. */
void func_L01_00521B40(u8 *object, s32 destroy_flags) { *(u8 **)object = D_L01_001DC2A8; if (destroy_flags & 1) func_L01_00521C88_00521B40(object); }
/* localdecomp:end func_L01_00521B40 */
