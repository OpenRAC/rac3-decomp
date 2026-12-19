#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00128FE0 */
extern s32 func_00126DD0(s32);
extern s32 func_00125F90(s32, s32);
extern s32 D_001C3854[];
extern s32 D_0019DD08[];
void func_00128FE0(void) {
    func_00126DD0(5);
    func_00125F90(5, D_001C3854[0]);
    D_0019DD08[0] = 0;
}
/* localdecomp:end func_00128FE0 */

/* localdecomp:start func_00129018 */
typedef struct {
    void *f0;
    void *f4;
    s32 f8;
    void *fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 *f1C;
} S_1218B8;
extern S_1218B8 D_001C3858;
typedef struct { s32 a; s32 b; void *c; } E_00121B70;
void func_00129018(s32 id, s32 a, s32 b) {
    if (id < 0) {
        u32 i = id & 0x7FFFFFFF;
        E_00121B70 *t = D_001C3858.fC;
        t[i].a = a;
        t[i].b = b;
        ((E_00121B70 *)D_001C3858.fC)[i].c = CpuGetGp();
    } else {
        E_00121B70 *t = (E_00121B70 *)D_001C3858.f14;
        t[id].a = a;
        t[id].b = b;
        ((E_00121B70 *)D_001C3858.f14)[id].c = CpuGetGp();
    }
}
/* localdecomp:end func_00129018 */

/* localdecomp:start func_00129090 */
typedef struct { s32 a; s32 b; s32 c; } E_121BE8;
extern E_121BE8 *D_001C3864[];
extern E_121BE8 *D_001C386C[];
void func_00129090(s32 i) {
    if (i < 0) {
        D_001C3864[0][i & 0x7FFFFFFF].a = 0;
    } else {
        D_001C386C[0][i].a = 0;
    }
}
/* localdecomp:end func_00129090 */
