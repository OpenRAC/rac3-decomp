#include "common.h"
#include "names/levels/level_39.h"
#include "structs/crypto_types.h"


/* localdecomp:start func_L39_004FCD30 */
typedef struct Type1 Type1;
typedef struct Type2 {
    char _p0[0x14];
    void (*unk_14)(Type1 *arg0);
} Type2;
struct Type1 {
    Type2 *unk_00;
};

/* from rac4-decomp's func_L00_0051EE28 */
/*
 * Calls the method of the object's method table with the object itself. Parameter arg0 is the
 * object.
 */
void method_call_finish(Type1 *obj) {
    obj->unk_00->unk_14(obj);
}
/* localdecomp:end func_L39_004FCD30 */
