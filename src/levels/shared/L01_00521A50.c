#include "common.h"

typedef struct V_3E6C80 { u8 pad[0x10]; s32 (*fn)(void *, s32); } V_3E6C80;
typedef struct S_3E6CE8 S_3E6CE8;
typedef struct { u8 pad[0x10]; s32 (*fn)(S_3E6CE8 *, s32); } V_3E6CE8;
struct S_3E6CE8 { u8 pad[8]; V_3E6CE8 *vt; u8 p2[0x4A-0xC]; s16 h4A; };
typedef struct { s32 pad[4]; s32 (*fn)(void *, s32); } V_3E7900;
typedef struct { s32 pad[4]; s32 (*fn)(void *, void *); } V_3E7F20;
typedef struct V_3E8670 { u8 pad[0x14]; s32 (*fn)(void *, s32); } V_3E8670;
typedef struct { u8 pad[0x18]; void (*fn)(void *, s32); } V_3E86C8;

/* localdecomp:start func_L01_00521A50 */

/* Calls the callback at +0x34 of the object, if it has one, with the second argument. Always
   returns 0. */
s32 func_L01_00521A50(void *object, s32 arg) {
    void (*callback)(s32) = *(void (**)(s32))((u8 *)object + 0x34);
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_L01_00521A50 */

/* localdecomp:start func_L01_00521A80 */
extern void func_L01_00521C88_00521A80();
extern char D_L01_001DC0C0[];

/* Destructor of a GUI element class: restores the base class's vtable (D_L01_001DC0C0) and, when
   bit 0 of the flags is set, frees the object. */
void func_L01_00521A80(u8 *element, s32 destroy_flags) { *(u8 **)(element + 8) = D_L01_001DC0C0; if (destroy_flags & 1) func_L01_00521C88_00521A80(element); }
/* localdecomp:end func_L01_00521A80 */
