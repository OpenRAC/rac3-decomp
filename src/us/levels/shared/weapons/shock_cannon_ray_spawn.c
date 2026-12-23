#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00389B00 (src/levels/shared/L01_00386B38.c). */
#include "common.h"
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_003887F8 */
#include "vu0.h"
typedef struct {
    s128 position;             /* 0x00 */
    u8 pad_10[0x10];
    vu0_v4 velocity;           /* 0x20 */
    u8 pad_30[4];
    s32 owner;                 /* 0x34 */
    s32 life;                  /* 0x38 */
    f32 fade;                  /* 0x3C */
    u8 pad_40[0x10];
    vu0_v4 back;               /* 0x50 */
    f32 value;                 /* 0x60 */
} ShockRayVars;
typedef struct ShockRayMoby {
    u8 pad_0[0x10];
    s128 pos;                  /* 0x10 */
    u8 b20;                    /* 0x20 */
    u8 pad_21[0xF];
    u8 b30;                    /* 0x30 */
    u8 b31;                    /* 0x31 */
    u16 h32;                   /* 0x32 */
    u16 h34;                   /* 0x34 */
    u8 pad_36[0x68 - 0x36];
    ShockRayVars *vars;       /* 0x68 */
} ShockRayMoby;
extern u8 *func_003BCFB0(s32, s32);
extern void func_00388830(void *, void *, f32);
extern void shock_cannon_hit_sparks(void *);

ShockRayMoby *shock_cannon_ray_spawn_us(s128 *position, void *direction, s128 *rotation, s32 owner, f32 value)
{
    ShockRayMoby *moby = (ShockRayMoby *)func_003BCFB0(0x1883, 0x80);
    if (moby != 0) {
        ShockRayVars *vars = moby->vars;
        s128 *pos = &moby->pos;
        vu0_v4 back;
        moby->b30 = 0xFF;
        moby->b20 = 0;
        moby->h32 = 0xFF;
        moby->b31 = 1;
        moby->h34 |= 0x41;
        func_00388830(&vars->velocity, direction, 0.13333334f);
        vars->position = *position;
        moby->pos = *rotation;
        func_00388830(&back, &vars->velocity, -1.5f);
        vec_add_ab(&vars->back, position, &back);
        vars->value = value;
        vars->owner = owner;
        vars->fade = 0.0500000007f;
        vars->life = 20;
        shock_cannon_hit_sparks(pos);
    }
    return moby;
}
/* localdecomp:end func_L01_003887F8 */
