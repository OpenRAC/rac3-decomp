#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00517068 */
typedef struct {
    char _p0[0xC];
    void (**fC)(void);
} T1_00517068;

/* from rac4-decomp's func_L00_005285D8 */
/* call_first_method: Calls the first function of the table at +0xC of an object.
 * Parameter arg0 is the object. */
void call_first_method(T1_00517068 *arg0) {
    (*arg0->fC)();
}
/* localdecomp:end func_L39_00517068 */
