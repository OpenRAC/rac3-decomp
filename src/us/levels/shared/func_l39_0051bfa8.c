#include "common.h"

/* NTSC-U counterpart of func_L39_0051C2F8 (src/levels/shared/L39_0051C2F8.c). */
/* localdecomp:start func_L39_0051BFA8 */
#include "vu0.h"

typedef struct {
    char _p0[0x20];
    u8 f20;
    char _p21[0x68 - 0x21];
    void *f68;
    char _p6C[0xAA - 0x6C];
    s16 fAA;
    char _pAC[0xF0 - 0xAC];
    vu0_q fF0;
} OwnerAxisEffectOwner;
typedef struct {
    OwnerAxisEffectOwner *f0;
    f32 f4;
    s32 f8;
    f32 fC;
} OwnerAxisEffectVars;
typedef struct {
    char _p0[0x10];
    f32 f10[4];
    char _p20[0x23 - 0x20];
    u8 f23;
    char _p24[0x2C - 0x24];
    f32 f2C;
    char _p30[0x68 - 0x30];
    OwnerAxisEffectVars *f68;
    char _p6C[0xF0 - 0x6C];
    vu0_q fF0;
} OwnerAxisEffectMoby;

extern s32 func_00388398(void *);
extern void func_003BD360(s32);
extern void func_003888C8(void *, void *, void *);

void func_L39_0051BFA8(OwnerAxisEffectMoby *self) {
    OwnerAxisEffectVars *v = self->f68;
    OwnerAxisEffectOwner *o;
    void *b;

    v->f4 += 0.26666668f;
    if (func_00388398(&v->f8) || v->f4 >= 8.8f || (o = v->f0) == 0 || o->fAA != 0xA5D
        || o->f20 == 0xFE || o->f20 == 0xFD) {
        func_003BD360((s32)self);
        return;
    }
    b = o->f68;
    qzero(self->f10);
    self->f10[1] = -v->f4;
    func_003888C8(self->f10, self->f10, (u8 *)v->f0 + 0xC0);
    vec_add_ba(self->f10, self->f10, b);
    self->fF0 = v->f0->fF0;
    if (v->f4 > 8.0f) {
        self->f23 = (1.0f - (v->f4 - 8.0f) * 10.0f) * 127.0f;
    }
    self->f2C = v->fC * 0.1f + v->fC * v->f4 * 0.125f;
}
/* localdecomp:end func_L39_0051BFA8 */
