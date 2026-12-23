#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00318AF8 (src/levels/shared/L01_00314158.c). */
#include "common.h"
typedef struct { u8 pad[0x44]; s32 active; u8 pad48[8]; } E_L01_00272780_00318408;
#include "vu0.h"
#include "vu0.h"
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
#include "vu0.h"
#include "vu0.h"
extern f32 func_0037E2A8(void);
extern E_L01_00272780_00318408 D_L01_00272800[];
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
#include "vu0.h"


/* localdecomp:start func_U_L01_003186A8 */
#include "vu0.h"
typedef struct {
    vu0_q pos;
    vu0_q vel;
    f32 f20, f24, f28, f2C;
    s32 value;
    s32 pad34;
    s32 color;
    s32 time, duration;
    s32 owner;
    u8 pad48[8];
} LevelUpSpark;
extern E_L01_00272780_00318408 D_L01_00272800[];
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E2A8(void);
extern f32 rand_range_signed(f32, f32);

void func_U_L01_003186A8(u8 *obj, vu0_q *position, s32 value)
{
    s32 *vars = *(s32 **)(obj + 0x68);
    s32 i;

    for (i = 0; i < 64; i++) {
        if (((LevelUpSpark *)D_L01_00272800)[i].owner == 0) {
            LevelUpSpark *p = &((LevelUpSpark *)D_L01_00272800)[i];
            p->owner = (s32)obj;
            p->value = value;
            p->pos = *position;
            qzero(&p->vel);
            if (vars[6] != 0)
                p->color = 0x204060;
            else
                p->color = 0x800000;
            p->f20 = func_0037E250(0.1f, 0.3f);
            p->f24 = func_0037E250(0.4f, 0.5f);
            p->duration = p->time = (func_0037E208(25, 40));
            p->f2C = func_0037E2A8();
            p->f28 = rand_range_signed(180.0f, 360.0f) * 0.017453292f * 0.0166666675f;
            vars[0]++;
            return;
        }
    }
}
/* localdecomp:end func_U_L01_003186A8 */
