#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} Class19E1Interface;

/* localdecomp:start func_L12_003E6160 */

extern Class19E1Interface *class_vtable_get_kind0(s32, s32);
extern void moby_remove(void *);

/* Removes the moby: if the word at pvars +0x30 is set, hands it to class 0x19E1's routines (the
   second only when b is non-zero), else deletes it. */
void shield_l12_remove(u8 *moby, s32 run_second) {
    if (*(s32 *)(*(u8 **)(moby + 0x68) + 0x30) != 0) {
        Class19E1Interface *handlers = class_vtable_get_kind0(6625, 108);
        handlers->f0(moby);
        if (run_second) {
            handlers->f4(moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L12_003E6160 */
