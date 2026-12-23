#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_003E6308 */
typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} DestructibleRemoveHandlers;

extern DestructibleRemoveHandlers *class_vtable_get_kind0(s32, s32);
extern void moby_remove(void *);

/* Removes a destroyed object: if pvar +0x150 is nonzero, hands it to class 0x19E1's handlers
   (the second only when b is set), otherwise deletes the moby. */
void destructible_l04_remove(u8 *moby, s32 mark) {
    if (*(s32 *)(*(u8 **)(moby + 0x68) + 0x150) != 0) {
        DestructibleRemoveHandlers *handlers = class_vtable_get_kind0(6625, 108);
        handlers->f0(moby);
        if (mark) {
            handlers->f4(moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_003E6308 */
