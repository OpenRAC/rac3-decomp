#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0036AA60 (src/levels/shared/L01_00363E68.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
#include "vu0.h"
extern void func_003A4F28(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && *(u8 **)(slot_00366400(h) + 0xDC) == (self) && slot_00366400(h)[0xD0] != 0) { \
        func_003A4F28(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || *(u8 **)(slot_00366400(h) + 0xDC) != (self) || slot_00366400(h)[0xD0] == 0)
#include "vu0.h"
typedef struct {
    u8 pad[0x1200];
    u8 *p1200;
    u8 pad2[0x24];
    s32 mode1228;
} RefractorHeldItemView;
extern RefractorHeldItemView hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef struct {
    u8 p0[0x80];
    s128 x80;
    u8 p90[0x1210 - 0x90];
    s32 x1210;
    u8 p1214[0x1220 - 0x1214];
    s32 x1220;
    u8 p1224[0x16B0 - 0x1224];
    s32 x16B0;
    u8 p16B4[0x25C0 - 0x16B4];
    u8 *x25C0;
    s32 x25C4;
    u8 p25C8[0x25ED - 0x25C8];
    u8 x25ED;
    u8 p25EE[0x2874 - 0x25EE];
    s16 x2874;
} H_00369700;
#define H369700 (*(H_00369700 *)&D_001A4BE0)
#include "vu0.h"

/* localdecomp:start func_L01_00369B98 */
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; s128 pos; u8 state; u8 p21[15];
    u8 opacity; u8 mode; u16 distance; u16 flags; u8 p36[0x32];
    void *data;
} ShockRayMoby;
typedef struct {
    s128 pos; u8 p10[0x10]; s128 velocity; s32 p30;
    s32 arg; s32 time; f32 step; u8 p40[0x10]; s128 target; f32 value;
} ShockRayVars;
ShockRayMoby *shock_blaster_ray_spawn(s128 *a, s128 *b, s128 *c, s32 arg, f32 value) {
    extern ShockRayMoby *func_003BCFB0(s32, s32);
    extern void func_00388830(void *, void *, f32);
    extern void shock_blaster_ray_end_us(void *);
    s128 v;
    s128 *position;
    ShockRayMoby *m;
    ShockRayVars *d;
    m = func_003BCFB0(0x1862, 0x80);
    if (m) {
        d = m->data;
        position = &m->pos;
        m->opacity = 255;
        m->state = 0;
        m->distance = 255;
        m->mode = 1;
        m->flags |= 0x41;
        func_00388830(&d->velocity, b, 0.13333334f);
        d->pos = *a;
        m->pos = *c;
        func_00388830(&v, &d->velocity, -1.5f);
        vec_add_ab(&d->target, a, &v);
        d->value = value;
        d->arg = arg;
        d->step = 0.0666666701f;
        d->time = 15;
        shock_blaster_ray_end_us(position);
    }
    return m;
}

/* localdecomp:end func_L01_00369B98 */
