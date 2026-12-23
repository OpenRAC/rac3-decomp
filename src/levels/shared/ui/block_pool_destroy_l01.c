#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/block_pool_destroy_l01.h"

/* localdecomp:start func_L01_00521B40 */
extern void placement_delete();

extern u8 block_pool_vtable_l01[];
/* Destructor: sets the object's vtable to `block_pool_vtable_l01` and, when bit 0 of the flags is set,
   frees the object. */
void block_pool_destroy_l01(u8 *object, s32 destroy_flags) { *(u8 **)object = block_pool_vtable_l01; if (destroy_flags & 1) placement_delete(object); }
/* localdecomp:end func_L01_00521B40 */
