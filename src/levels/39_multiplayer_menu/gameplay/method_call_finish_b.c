#include "common.h"
#include "names/levels/level_39.h"


/* localdecomp:start func_L39_00504A30 */
typedef struct S_504A30_B S_504A30_B;
typedef struct {
    char _p0[0x14];
    void (*unk_14)(S_504A30_B *arg0);
} S_504A30_A;
struct S_504A30_B {
    S_504A30_A *unk_00;
};

/* from rac4-decomp's func_L00_0051EE28 */
/*
 * Calls the method of the object's method table with the object itself (the same shape as
 * `method_call_finish`). Parameter arg0 is the object.
 */
void method_call_finish_b(S_504A30_B *obj) {
    obj->unk_00->unk_14(obj);
}
/* localdecomp:end func_L39_00504A30 */
