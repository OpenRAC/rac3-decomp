/* NTSC-U counterpart of func_L01_0034C4E8 (src/levels/shared/L01_00348620.c). */
#include "common.h"
typedef struct {
    u8 pad0[24];
    s32 x18;
    u8 pad1[20];
} S_27F600;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0034BA90 */
extern vu0_q D_001A4BE0;
extern S_27F600 D_L01_0027F600[];
extern u8 *D_L01_001EEB00[];
typedef struct {
    s32 f0, color1, color2;
    f32 angle, power, period;
    u8 *moby;
    f32 timer;
    s32 f20, count, f28, f2C;
} Effect_0034C4E8;
void func_L01_0034BA90(u8 *self) {
    extern f32 func_00389380(f32, f32);
    extern s32 func_00388398(void *);
    extern s32 func_L01_0040BB20(void *);
    extern s32 func_003CF790(void *, s32, f32, void *, void *);
    extern f32 *func_0037E0B8(void *);
    extern s32 func_0013D3E0(void);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern void func_L01_0034C5F8(void *, void *, void *, void *, void *, s32, s32, s32, void *, f32);
    extern void func_L01_0034BEB8(u8 *s);
    extern f32 func_00388960(f32);
    extern s32 func_003894A0(s32, s32, f32);
    extern void func_L01_00438908(void *, s32, s32, s32);
    extern void func_L01_0034C870(void *);
    extern void func_L01_0034C508(s32);
    extern void func_L01_004026A0(void *, void *);
    vu0_v4 first, second;
    vu0_v4 *pf;
    vu0_v4 *ps;
    s32 i = 0;
    *(vu0_q *)(self + 0x10) = D_001A4BE0;
    do {
        s32 next = i + 1;
        if (D_L01_0027F600[i].x18 != 0) {
            Effect_0034C4E8 *p = (Effect_0034C4E8 *)&D_L01_0027F600[i];
            s32 dead;
            p->angle = func_00389380(p->angle, 0.209439531f);
            dead = 0;
            if (*(s8 *)(p->moby + 0x20) < 0) dead = 1;
            if (*(s32 *)(p->moby + 0x98) == 0) dead = 1;
            if (func_00388398(p)) dead = 1;
            if (func_L01_0040BB20(&p->timer)) {
                s32 n, j;
                p->timer = p->period;
                n = func_003CF790(p->moby + 0x10, 0, 8.0f, p->moby, 0);
                for (j = 0; j < n; j++) {
                    u8 *target = D_L01_001EEB00[j];
                    f32 *damage = func_0037E0B8(target);
                    if ((*(u16 *)(target + 0x34) & 0x1000) && target != 0 && target[0x20] != 0xFE && target[0x20] != 0xFD && target[0x31] != 0 && !(*(u16 *)(target + 0x34) & 2) && (*(u8 **)(target + 0x24))[0x46] == 5 && *(s16 *)(target + 0xAA) != 0x1AE6 && damage && damage[0] > 0.0f) {
                        pf = &first;
                        qzero(&first);
                        func_L01_0034C5F8(self, p->moby, target, pf, pf, 1, 10, 30, p, p->power);
                        func_L01_0034C5F8(self, p->moby, target, pf, pf, 0, 10, 30, p, 0.0f);
                        break;
                    }
                }
            }
            if (func_0013D3E0() % 11 == 0) {
                s32 life1, life2;
                ps = &second;
                func_0037E4B8(&first, *(f32 *)(p->moby + 0xC) * 0.0009765f * func_0037E250(0.3f, 0.65f), func_0037E2A8(), func_0037E2A8());
                func_0037E4B8(ps, *(f32 *)(p->moby + 0xC) * 0.0009765f * func_0037E250(0.3f, 0.65f), func_0037E2A8(), func_0037E2A8());
                life1 = func_0037E208(5, 15);
                life2 = func_0037E208(15, 30);
                func_L01_0034C5F8(self, p->moby, p->moby, &first, ps, 0, life1, life2, p, 0.0f);
            }
            if (dead) {
                func_L01_0034BEB8((u8 *)p);
                p->moby = 0;
            } else if (p->count == 0) {
                s32 color = func_003894A0(p->color1, p->color2, (func_00388960(p->angle) + 1.0f) * 0.5f);
                func_L01_00438908(p->moby, color & 255, (color >> 8) & 255, (color >> 16) & 255);
            } else p->count--;
        }
        i = next;
    } while (i < 30);
    func_L01_0034C870(self);
    func_L01_004026A0(func_L01_0034C508, self);
}
/* localdecomp:end func_L01_0034BA90 */
