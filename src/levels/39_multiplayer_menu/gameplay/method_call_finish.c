#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BigNumTopView;

/* localdecomp:start func_L39_004FCD30 */
typedef struct Type1 Type1;
typedef struct Type2 {
    char _p0[0x14];
    void (*f14)(Type1 *arg0);
} Type2;
struct Type1 {
    Type2 *f0;
};

/* from rac4-decomp's func_L00_0051EE28 */
/* method_call_finish: Calls the method at +0x14 of the object's method table with the object itself.
 * Parameter arg0 is the object. */
void method_call_finish(Type1 *obj) {
    obj->f0->f14(obj);
}
/* localdecomp:end func_L39_004FCD30 */
