#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005455C8 (src/levels/shared/L39_00545498.c) */
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);

/* localdecomp:start func_L39_00544D38 */
#include "vu0.h"

extern f32 hover_bomb_gravity_us;
__asm__(".extern D_L39_0024AFDC, 4");
extern void func_003BDA38(void *, s32, void *);
extern f32 func_00388770(void *);
extern void func_003886E8(void *, void *, f32);
extern u8 *func_L39_00537208(void *, void *, void *, void *, s32, u32);
extern s32 shot_event_send(void *, s32, void *, s32, void *);

void hover_vehicle_drop_bomb(u8 *o, u8 *v, u32 t) {
    u8 *ex;
    u8 *r;
    f32 p[4] __attribute__((aligned(16)));
    f32 d[4] __attribute__((aligned(16)));
    f32 f;
    f32 spd;
    f32 s;
    f32 *dp;

    ex = *(u8 **)(o + 0x68);
    if (*(s32 *)(*(u8 **)(ex + 0x384) + 0x2DC) != 0) {
        func_003BDA38(o, ex[0x381] + 0xD, p);
        f = p[2] - ((f32 *)v)[2];
        vec_sub_ba(d, v, p);
        d[2] = 0.0f;
        spd = sqrt_asm((f + f) / hover_bomb_gravity_us);
        f = func_00388770(d);
        s = f / spd;
        if (0.0f < f) {
            s = s / f;
            func_003886E8(d, d, s);
        } else {
            qzero(d);
        }
        r = func_L39_00537208(o, *(u8 **)(*(u8 **)(ex + 0x384) + 0x2DC), p, d, 1, t);
        if (r != 0) {
            if (t == 0xFFFFFFFF) {
                if (*(s32 *)(*(u8 **)(ex + 0x384) + 0x2DC) != 0) {
                    *(s32 *)(*(u8 **)(r + 0x68) + 0x74) = shot_event_send(*(u8 **)(*(u8 **)(ex + 0x384) + 0x2DC), 9, r, 0, v);
                }
                *(s32 *)(ex + 0x3B8) = 0x2D;
            }
            ex[0x381] ^= 1;
        }
    }
}
/* localdecomp:end func_L39_00544D38 */
