#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L18_003E9ED8 */
extern void (**class_vtable_get_kind0())(int);

/* Calls the first handler of class 6625 with the argument. */
void takeover_handler_call_first(int moby) {
    (*class_vtable_get_kind0(6625, 108))(moby);
}
/* localdecomp:end func_L18_003E9ED8 */
