#include "common.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BitSet_004FCA98;

/* localdecomp:start func_L39_004FCD58 */
typedef struct O_004FCD58 O_004FCD58;
typedef struct {
    u8 pad0[0x18];
    void (*f18)(O_004FCD58 *, s32, s32, s32, s32);
} V_004FCD58;
struct O_004FCD58 { V_004FCD58 *f0; };
typedef struct { u8 pad0[0xC]; V_004FCD58 *(*fC)(void); } D_004FCD58;
extern D_004FCD58 *func_L39_004DBA08(void);
extern s32 func_L39_004FC158(s32);
extern V_004FCD58 *(*func_L39_004FE608(s32, s32))(void);

/* method_select_and_call: Calls method +0x18 of an object (obj, a1, a2, a3, a4). When a2 is 1, the object already has a method table and a3 bit 0 is clear, it first replaces the method table: it looks up an implementation by the bit length of a1 (func_L39_004FE608 with 2) and falls back to the default one.
 * Parameters: obj the object, a1 a big number, a2, a3, a4 pass-through arguments. */
void func_L39_004FCD58(O_004FCD58 *obj, s32 bn, s32 op, s32 flags, s32 arg) {
    V_004FCD58 *(*default_ctor)(void) = func_L39_004DBA08()->fC;
    V_004FCD58 *(*chosen_ctor)(void);

    if (op == 1 && obj->f0 != 0 && !(flags & 1)) {
        chosen_ctor = func_L39_004FE608(func_L39_004FC158(bn), 2);
        if (chosen_ctor != 0) {
            obj->f0 = chosen_ctor();
        } else {
            obj->f0 = default_ctor();
        }
    }
    obj->f0->f18(obj, bn, op, flags, arg);
}
/* localdecomp:end func_L39_004FCD58 */
