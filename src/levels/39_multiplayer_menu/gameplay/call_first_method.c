#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00517068 */
typedef struct {
    char _p0[0xC];
    void (**unk_0C)(void);
} T1_00517068;

/* from rac4-decomp's func_L00_005285D8 */
/* Calls the first function of the table of an object. Parameter arg0 is the object. */
void call_first_method(T1_00517068 *arg0) {
    (*arg0->unk_0C)();
}
/* localdecomp:end func_L39_00517068 */
