#include "common.h"

/* localdecomp:start func_L39_0051C2F8 */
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
} O_0051C2F8;
typedef struct {
    O_0051C2F8 *f0;
    f32 f4;
    s32 f8;
    f32 fC;
} V_0051C2F8;
typedef struct {
    char _p0[0x10];
    f32 f10[4];
    char _p20[0x23 - 0x20];
    u8 f23;
    char _p24[0x2C - 0x24];
    f32 f2C;
    char _p30[0x68 - 0x30];
    V_0051C2F8 *f68;
    char _p6C[0xF0 - 0x6C];
    vu0_q fF0;
} M_0051C2F8;

extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern void func_0038D000(void *, void *, void *);

/* Update of an effect attached to a class 0xA5D moby: it travels along the owner's local axis,
   keeps the owner's rotation, grows, fades past distance 8 and is removed at 8.8, on timeout or
   when the owner is gone. */
void func_L39_0051C2F8(M_0051C2F8 *moby) {
    V_0051C2F8 *pvars = moby->f68;
    O_0051C2F8 *owner;
    void *owner_pvars;

    pvars->f4 += 0.32000002f;
    if (func_0038CAD0(&pvars->f8) || pvars->f4 >= 8.8f || (owner = pvars->f0) == 0 || owner->fAA != 0xA5D
        || owner->f20 == 0xFE || owner->f20 == 0xFD) {
        func_003C2880(moby);
        return;
    }
    owner_pvars = owner->f68;
    qzero(moby->f10);
    moby->f10[1] = -pvars->f4;
    func_0038D000(moby->f10, moby->f10, (u8 *)pvars->f0 + 0xC0);
    vec_add_ba(moby->f10, moby->f10, owner_pvars);
    moby->fF0 = pvars->f0->fF0;
    if (pvars->f4 > 8.0f) {
        moby->f23 = (1.0f - (pvars->f4 - 8.0f) * 10.0f) * 127.0f;
    }
    moby->f2C = pvars->fC * 0.1f + pvars->fC * pvars->f4 * 0.125f;
}
/* localdecomp:end func_L39_0051C2F8 */
