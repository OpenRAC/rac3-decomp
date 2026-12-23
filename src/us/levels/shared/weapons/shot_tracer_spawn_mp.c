#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0054D5F8 (src/levels/shared/L39_0054D5F8.c). */
/* localdecomp:start func_L39_0054CCE0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0054D5F8;
typedef struct {
    u8 p0[0x18]; u8 *w18; u8 p1C[0x20 - 0x1C]; V4_0054D5F8 v20; u8 p30[0x34 - 0x30]; s32 w34; s32 w38; f32 f3C;
    u8 p40[0x50 - 0x40]; V4_0054D5F8 v50;
} P_0054D5F8;
typedef struct {
    u8 p0[0x10]; V4_0054D5F8 pos; u8 b20; u8 p21[0x30 - 0x21]; u8 b30; u8 b31; s16 h32; u16 h34;
    u8 p36[0x68 - 0x36]; P_0054D5F8 *p68; u8 p6C[0xB8 - 0x6C]; s32 wB8;
} O_0054D5F8;

extern u8 *func_003BCFB0(s32, s32);
extern void func_00388830(void *, void *, f32);
extern void shot_impact_sparks_mp(void *, u8 *);

void *func_L39_0054CCE0(V4_0054D5F8 *arg0, V4_0054D5F8 *arg1, V4_0054D5F8 *arg2, s32 arg3, s32 arg4, u8 *arg5) {
    V4_0054D5F8 tmp;
    O_0054D5F8 *obj;
    P_0054D5F8 *p;
    V4_0054D5F8 *pos;

    obj = (O_0054D5F8 *)func_003BCFB0(0x1093, 0x80);
    if (obj != 0) {
        p = obj->p68;
        obj->wB8 = arg4;
        obj->b20 = 0;
        obj->b30 = 0xFF;
        obj->h32 = 0xFF;
        obj->b31 = 1;
        obj->h34 |= 0x41;
        pos = &obj->pos;
        func_00388830(&p->v20, arg1, 0.13333334f);
        *(vu0_q *)pos = *(vu0_q *)arg2;
        func_00388830(&tmp, &p->v20, -1.5f);
        vec_add_ab(&p->v50, arg0, &tmp);
        p->w34 = arg3;
        p->w18 = arg5;
        p->f3C = 0.05f;
        p->w38 = 20;
        shot_impact_sparks_mp(pos, arg5);
    }
    return obj;
}
/* localdecomp:end func_L39_0054CCE0 */
