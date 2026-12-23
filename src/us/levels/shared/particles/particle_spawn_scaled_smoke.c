#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00469210 (src/levels/shared/L01_00465878.c). */
#include "common.h"
#include "vu0.h"
extern u8 *particle_alloc(s32);
extern u8 func_0013D3E0(void);
#include "vu0.h"
#include "vu0.h"
extern u8 *particle_alloc(s32);
extern u8 func_0013D3E0(void);
#include "vu0.h"
extern u8 *particle_alloc(s32);
#include "vu0.h"
extern u8 *particle_alloc(s32);
extern u32 colour_from_floats(f32 r, f32 g, f32 b, f32 a);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern u8 *particle_alloc(s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00465BB8 */
#include "vu0.h"
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C */
    vu0_q position;                /* 0x10 */
} ScaledSmokeParticle;
typedef struct {
    vu0_q velocity;                /* 0x20 */
    f32 phase;                     /* 0x30 */
    s16 t34;                       /* 0x34 */
    s16 t36;                       /* 0x36 */
    u8 kind;                       /* 0x38 */
    u8 scale;                      /* 0x39 */
    u8 pad3A[2];
    s32 value;                     /* 0x3C */
} ScaledSmokeVars;
extern u8 *particle_split_smoke_textures_us[];
extern u8 *particle_alloc(s32);
extern u32 colour_from_floats(f32, f32, f32, f32);
extern f32 func_0037E2A8(void);
extern u8 func_0013D3E0(void);
extern f32 func_0037E250(f32, f32);

u8 *particle_spawn_scaled_smoke(vu0_q *position, vu0_q *velocity, u8 type, s32 value, u8 size, s32 render) {
    ScaledSmokeParticle *p = (ScaledSmokeParticle *)particle_alloc(0x28);
    ScaledSmokeVars *d;
    if (p) {
        p->position = *position;
        d = (ScaledSmokeVars *)((u8 *)p + 0x20);
        d->velocity = *velocity;
        p->rgba = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        p->flags = 0;
        p->render2 = ((render >> 5) << 4) + 4;
        p->render = 0x44;
        d->phase = func_0037E2A8();
        p->spin = (s32)(d->phase * 256.0f);
        p->texture = particle_split_smoke_textures_us[0][func_0013D3E0() & 7];
        d->scale = size;
        d->kind = type;
        d->t34 = 0;
        d->t36 = 0;
        if (type < 5) {
            p->size = func_0037E250((d->scale * 0.03125f) * 21000.0f, (d->scale * 0.03125f) * 30000.0f);
            p->life = 18 - ((s32 (*)(void))func_0013D3E0)() % 15;
        } else {
            p->size = (d->scale * 0.03125f) * 30000.0f;
            p->life = 18;
        }
        d->value = value;
    }
    return (u8 *)p;
}
/* localdecomp:end func_L01_00465BB8 */
