#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0031B4F8 (src/levels/shared/L01_00314158.c). */
#include "common.h"
typedef struct { u8 pad[20]; s32 id; u8 pad2[8]; } E_31ABE0;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern E_31ABE0 D_L01_00274600_0031B0A0[];
extern E_31ABE0 D_L01_00274600_0031B0A0[];
extern E_31ABE0 D_L01_00274600_0031B0A0[];
extern E_31ABE0 D_L01_00274600_0031B0A0[];

/* localdecomp:start func_L01_0031B0A0 */
/* localdecomp:start func_L01_0031B0A0 */
#include "vu0.h"
typedef struct { u8 c[8]; } AcidDripColors;
extern u8 D_L01_001DC860_0031B0A0[];
extern void func_003BFC18(void *, void *, s32);
extern void func_003886E8(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern int func_0013D3E0(void);
typedef struct { u8 pad[20]; f32 *owner; u8 pad2[8]; } Acid_0031B4F8;
extern E_31ABE0 D_L01_00274600_0031B0A0[];

void acid_mod_fx_us(void) {
    s32 i;
    for (i = 0; i < 30; i++) {
        if (D_L01_00274600_0031B0A0[i].id != 0) {
            Acid_0031B4F8 *e = (Acid_0031B4F8 *)&D_L01_00274600_0031B0A0[i];
            vu0_v4 pos;
            vu0_v4 p;
            vu0_v4 vel;
            s32 j;
            f32 *o;
            func_003BFC18((u8 *)e->owner + 0x10, &pos, 1);
            func_003886E8(&pos, &pos, e->owner[3] * 0.00097649999f * 0.8f);
            o = e->owner;
            pos.x += o[0] * 0.00097649999f;
            pos.y += o[1] * 0.00097649999f;
            pos.z += o[2] * 0.00097649999f;
            for (j = 0; j < 3; j++) {
                f32 s, a, b;
                s32 n;
                u8 *r;
                AcidDripColors cols;
                qzero(&vel);
                vel.z = func_0037E250(0.0166666675f, 0.0250000022f);
                s = e->owner[3] * 0.00097649999f * func_0037E250(0.5f, 0.75f);
                a = func_0037E2A8();
                b = func_0037E2A8();
                func_0037E4B8(&p, s, a, b);
                o = e->owner;
                p.x += o[0] * 0.00097649999f;
                p.y += o[1] * 0.00097649999f;
                p.z += o[2] * 0.00097649999f;
                n = func_0037E208(1, 5);
                r = particle_spawn_smoke_us(&p, 0.0f, 1.0f, 1.01f, func_0037E250(0.25f, 1.0f) * 210000.0f, n, &vel, 0x802040, 1);
                cols = *(AcidDripColors *)D_L01_001DC860_0031B0A0;
                if (r != 0) {
                    u8 *q = r + 0x20;
                    s32 k = func_0013D3E0() % 2;
                    u8 c = cols.c[k * 4];
                    *(s16 *)(r + 0xA) = 0x23;
                    r[3] = c;
                    r[9] = 0x44;
                    *(f32 *)(q + 0x1C) = 5.0f;
                    *(s32 *)(q + 4) = 3;
                    q[0xA] = func_0037E208(0x40, 0x80);
                    q[0xB] = r[0xA];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0031B0A0 */
