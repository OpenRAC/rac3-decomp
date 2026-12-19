#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012D3F8 */
/* libkernl: patch IOP memory from the address/value table when the IOP is not yet up; 2.9-ee-991111 */
typedef struct { u32 a; u32 v; } P_124FB8;

extern void func_0012D390(u32, u32);
extern void func_0012D3A0(u32, void *, s32);
extern u32 func_0012D3E8(u32);
extern void func_001264E0(s32);
extern P_124FB8 D_0019F358[];
extern u8 D_0019EBF0[];
extern u8 D_0019F330[];

void func_0012D3F8(void) {
    u32 i;

    if (*(volatile u32 *)0x10001810 & 0x100) {
        return;
    }
    func_0012D390(D_0019F358[0].a, D_0019F358[0].v);
    func_0012D3A0(0x80076000, D_0019EBF0, 0x740);
    func_0012D3A0(0x82000, D_0019F330, 0x28);
    func_001264E0(0);
    func_001264E0(2);
    func_0012D390(D_0019F358[1].a, D_0019F358[1].v);
    for (i = 2; i < 8; i++) {
        func_0012D390(D_0019F358[i].a, func_0012D3E8(D_0019F358[i].a));
    }
}
/* localdecomp:end func_0012D3F8 */
TEXT_FILL(1);
