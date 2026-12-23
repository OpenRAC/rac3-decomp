/* NTSC-U counterpart of func_L01_0031DE80 (src/levels/shared/L01_0031C1D0.c). */
#include "common.h"
typedef struct {
    u8 pad[104];
    s32 f68;
} Moby_0031BEF0;
#include "vu0.h"
#define CHK(m) ((m) != 0 && *(u8 **)((m) + 36) != 0 && (*(u8 **)((m) + 36))[70] == 18)
#include "vu0.h"
#include "vu0.h"
extern void func_L01_004C4AB8(s32);

/* localdecomp:start func_L01_0031D9D0 */
typedef int Q_0031DE80 __attribute__((mode(TI)));
typedef union { Q_0031DE80 q; f32 f[4]; } V_0031DE80;
void func_L01_0031D9D0(u8 *obj) {
    extern f32 func_0037E250(f32, f32);
    extern void func_L01_004C4190(u8 *, u8 *, f32);
    extern void func_L01_004C6EC8(u8 *, u8 *);
    extern void func_L01_004C4AD8(s32, u8 *, s32);
    extern void func_L01_0031DB28(u8 *, void *);
    extern s32 func_003894E8(void *, f32);
    extern s32 func_00388398(s32);
    extern void func_L01_004C4AB8(s32);
    extern void func_003BD360(Moby_0031BEF0 *);
    extern void func_L01_004026A0(void *, u8 *);
    extern void func_L01_0031DC98(u8 *);
    V_0031DE80 old, sphere;
    u8 *vars = *(u8 **)(obj + 0x68);
    switch (obj[0x20]) {
    case 0:
        obj[0x20] = 1;
    case 1:
        old.q = *(Q_0031DE80 *)(obj + 0x10);
        {
            Q_0031DE80 a, b, r;
            __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(Q_0031DE80 *)(obj + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(Q_0031DE80 *)vars));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(b), "j"(a));
            __asm__("sqc2 %1, %0" : "=m"(*(Q_0031DE80 *)(obj + 0x10)) : "j"(r));
        }
        func_L01_004C4190(obj + 0x10, vars, func_0037E250(4.0f, 7.0f) * 0.000277777785f);
        func_L01_004C6EC8(obj + 0x10, obj + 0x10);
        func_L01_004C4AD8(*(s32 *)(vars + 0x1C), vars, 0);
        func_L01_0031DB28(obj, &old);
        sphere.q = *(Q_0031DE80 *)(obj + 0x10);
        sphere.f[3] = 0.1f;
        if (func_003894E8(&sphere, 96.0f) > 0) {
            if (func_00388398((s32)(vars + 0x10))) obj[0x20] = 2;
            break;
        }
    case 2:
        func_L01_004C4AB8(*(s32 *)(vars + 0x1C));
        func_003BD360((Moby_0031BEF0 *)obj);
        return;
    }
    func_L01_004026A0(func_L01_0031DC98, obj);
}
/* localdecomp:end func_L01_0031D9D0 */
