#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/items_refill_ammo_callback.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

/* localdecomp:start func_L01_003B2DC8 */
extern void items_refill_ammo();

/* Calls `items_refill_ammo` without arguments. */
void items_refill_ammo_callback(void) {
    items_refill_ammo();
}
/* localdecomp:end func_L01_003B2DC8 */
