#include "common.h"

/* declared by functions of L39_0053DA40.c, which this file was cut from */
extern void func_003C2880(void *);

/* localdecomp:start func_L39_0053E740 */
/* Log: matched after 4 rounds. The switch (not an if chain) gives retail's block layout; D_L39_00242930 needs
 * section(".sdata") to be loaded with one la per call; the callee func_L01_00446780 is declared with its floats first
 * (same registers as the int-first form, but it reorders the argument set-up the way retail has it). */
#include "vu0.h"

typedef struct {
    vu0_v4 f0;
    s32 f10;
    f32 f14;
    u8 pad18[0xC];
    s32 f24;
} S_0053E740;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 f10;
    u8 f20;
    u8 pad21[0x47];
    S_0053E740 *f68;
    u8 pad6C[0x3E];
    u16 fAA;
    u8 padAC[0x14];
    vu0_v4 fC0;
    vu0_v4 fD0;
    vu0_v4 fE0;
} O_0053E740;

typedef struct {
    u8 pad0[0x1A];
    u16 f1A;
    u8 pad1C[0x14];
} C_0053E740;

extern s32 D_L39_0025F758 __attribute__((section(".data")));
extern f32 D_L39_00242930[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AE20, 4");
__asm__(".extern D_L39_0024AE40, 4");
__asm__(".extern D_L39_0024AE44, 4");
extern f32 D_L39_0024AE20;
extern s32 D_L39_0024AE40;
extern s32 D_L39_0024AE44;

extern void func_L01_00446780(f32, f32, f32, void *, void *, s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_L01_0046B458(void *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);
extern void func_003C2880(void *);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_L01_00404A10(void *, void *);
extern void func_L39_0053EA08(void);

/* Update of a projectile: flies it by its velocity, explodes it with area damage when it hits
   something or after 240 frames, spins it, and in state 1 leaves sparkles and removes it. */
void func_L39_0053E740(O_0053E740 *moby) {
    S_0053E740 *pvars = moby->f68;
    vu0_v4 next_pos;
    C_0053E740 damage_record;
    vu0_v4 v40;
    vu0_v4 v50;
    f32 size;

    pvars->f24 = pvars->f24 + 1;
    if (pvars->f24 > 240) {
        func_L01_00446780(0.6f, pvars->f14, 0.0f, moby, &moby->f10, 0x10001, 0, 1, 0);
        func_L01_004450F0(moby, 1, -1);
    }
    switch (moby->f20) {
    case 0:
        vec_add_ba(&next_pos, &moby->f10, &pvars->f0);
        func_L01_00446760(&damage_record, moby, 1, pvars->f14, pvars);
        damage_record.f1A = moby->fAA;
        if (func_003D3CB0(&moby->f10, &next_pos, 0, moby, &damage_record) != 0 || func_L01_003FB640(&moby->f10, 0, moby, 0.3f) != 0) {
            if (D_L39_0025F758 == 0 || D_L39_0025F758 != pvars->f10) {
                func_L01_00446780(0.6f, pvars->f14, 0.0f, moby, &moby->f10, 0x10001, 0, 1, 0);
                func_L01_004450F0(moby, 1, -1);
                return;
            }
        }
        moby->f10 = next_pos;
        func_0038CE20(&v40, pvars, -0.5f);
        qzero(&v50);
        break;
    case 1:
        size = func_L39_005B4410(8.0f, 10.0f);
        func_L01_0046B458(&moby->f10, 12, D_L39_0024AE40, 0, 10, D_L39_00242930, size * 0.3f, size, 0.0f, 0);
        func_L01_0046B458(&moby->f10, 12, D_L39_0024AE44, 1, -10, D_L39_00242930, size * 0.04f, size * 0.4f, 0.0f, 0);
        func_003C2880(moby);
        return;
    }
    func_0038D890(&moby->fE0, &moby->fE0, &moby->fD0, D_L39_0024AE20 * 0.017453292f);
    func_0038D890(&moby->fC0, &moby->fC0, &moby->fD0, D_L39_0024AE20 * 0.017453292f);
    func_L01_00404A10(func_L39_0053EA08, moby);
}
/* localdecomp:end func_L39_0053E740 */
