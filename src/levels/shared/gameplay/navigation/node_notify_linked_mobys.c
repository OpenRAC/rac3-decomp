#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0041D4B8 */
extern u8 *moby_array __attribute__((section(".data")));
extern void (**class_vtable_get(s32, s32, s32))(void *, void *, void *);

/* node_notify_linked_mobys: Calls a class interface handler on each of the 8 mobys a node links to (pVar starts with 8 moby indices, -1 for none): key 0x4027572 when a2 is not 0, else 0x4027571. The handler gets the linked moby, a1 and this moby.
 * @param a0 the node moby.
 * @param a1 passed to the handlers.
 * @param a2 selects the key.
 */
void node_notify_linked_mobys(u8 *node, void *arg, s32 select) {
    s32 *p = *(s32 **)(node + 0x68);
    s32 i;
    u8 *linked;
    void (**handler)(void *, void *, void *);

    for (i = 7; i >= 0; ) {
        s32 index = *p;
        i--;
        p++;
        if (index >= 0) {
            linked = moby_array + (index << 8);
            if (select != 0) {
                handler = class_vtable_get(*(s16 *)(linked + 0xAA), 0x4027572, 4);
                if (handler != 0) {
                    (*handler)(linked, arg, node);
                }
            } else {
                handler = class_vtable_get(*(s16 *)(linked + 0xAA), 0x4027571, 4);
                if (handler != 0) {
                    (*handler)(linked, arg, node);
                }
            }
        }
    }
}
/* localdecomp:end func_L40_0041D4B8 */
