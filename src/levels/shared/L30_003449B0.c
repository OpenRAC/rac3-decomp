#include "common.h"

/* declared by functions of L30_00344610.c, which this file was cut from */
extern s32 D_L30_001DF2C0;
extern s32 func_L01_004561B8(void *);
extern void func_003A52A0(s32, s32, void *);
extern f32 func_L03_0034B148(s32, s32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_004AA7E8(void *, s32);

/* localdecomp:start func_L30_003449B0 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003449B0;

typedef struct {
    u8 pad0[0x130];
    V4_003449B0 position;
    V4_003449B0 start;
    V4_003449B0 end;
    f32 progress;
    f32 speed;
    u8 pad168[0x170 - 0x168];
    f32 acceleration;
    u8 pad174[0x178 - 0x174];
    f32 max_speed;
    s32 f17C;
    s32 timer;
    u8 pad184[0x18C - 0x184];
    s32 f18C;
    s32 f190;
    u8 pad194[0x1A4 - 0x194];
    f32 f1A4;
    f32 f1A8;
} S_003449B0;

extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0B0(f32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L30_00343798(u8 *, f32);
extern s32 func_L05_00328FF8(u8 *);
extern s32 D_L30_001DCEDC; __asm__(".extern D_L30_001DCEDC, 4");
extern f32 D_L30_001DCED8; __asm__(".extern D_L30_001DCED8, 4");

/* Update of a platform that shakes when stood on (state 8), accelerates to its end point (6),
   explodes and disappears (7), grows back at the start (10) and waits for the hero again (9). */
void func_L30_003449B0(u8 *moby) {
    S_003449B0 *pvars = *(S_003449B0 **)(moby + 0x68);
    V4_003449B0 travel;
    V4_003449B0 remaining;
    f32 phase;
    u8 *p;
    vu0_q qa, qb, qc, qd;

    switch (moby[0x20]) {
    case 6:
        if (func_L01_004561B8(moby)) {
            *(f32 *)(moby + 0xF4) = 0.0f;
            pvars->speed = 0.0f;
            pvars->progress = 0.0f;
            if (*(s16 *)(moby + 0xAA) == 0x19B9) {
                func_003A52A0(2, 0, moby);
            }
            if (*(s16 *)(moby + 0xAA) == 0x1745) {
                func_003A52A0(5, 0, moby);
            }
        }
        pvars->speed += pvars->acceleration;
        if (pvars->max_speed < pvars->speed) {
            pvars->speed = pvars->max_speed;
        }
        pvars->progress += pvars->speed;
        if (1.0f < pvars->progress) {
            pvars->progress = 1.0f;
        }
        vec_sub_ba(&travel, &pvars->end, &pvars->start);
        func_0038CE20(&travel, &travel, pvars->progress);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->start));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(travel));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pvars->position) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(pvars->end));
        __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(pvars->position));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qc) : "j"(qc), "j"(qd));
        __asm__("sqc2 %1, %0" : "=m"(remaining) : "j"(qc));
        if (func_0038CE68(&travel, &remaining) < 0.0f || func_0038CEA8(&remaining) < 0.001f) {
            func_L01_004450F0(moby, 7, -1);
        }
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            if (*(s16 *)(moby + 0xAA) == 0x1745) {
                func_003A52A0(2, 0, moby);
            }
            if (*(s16 *)(moby + 0xAA) == 0x19B9) {
                func_003A52A0(3, 0, moby);
            }
            pvars->timer = pvars->f18C;
            func_L01_003303B8(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            *(s32 *)(moby + 0x98) = 0;
            func_L01_004AA7E8(moby, 1);
        }
        if (func_0038CAD0(&pvars->timer)) {
            func_L01_004450F0(moby, 10, -1);
        }
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            pvars->timer = pvars->f17C;
            if (*(s16 *)(moby + 0xAA) == 0x1745) {
                func_003A52A0(3, 0, moby);
            }
            if (*(s16 *)(moby + 0xAA) == 0x19B9) {
                func_003A52A0(1, 0, moby);
            }
        }
        pvars->progress = 0.0f;
        func_L30_00343798(moby, pvars->progress);
        phase = (f32)D_L30_001DF2C0 / (f32)D_L30_001DCEDC;
        phase -= cvtsw_asm(cvtws_asm(phase));
        *(f32 *)(moby + 0xF4) = D_L30_001DCED8 * func_0038D0B0(phase * 6.2831855f);
        if (func_0038CAD0(&pvars->timer)) {
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 9:
        pvars->progress = 0.0f;
        func_L30_00343798(moby, pvars->progress);
        if (func_L05_00328FF8(moby)) {
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    case 10:
        if (func_L01_004561B8(moby)) {
            pvars->position = pvars->start;
            pvars->timer = pvars->f190;
            pvars->progress = 0.0f;
            if (*(s16 *)(moby + 0xAA) == 0x1745) {
                func_003A52A0(1, 0, moby);
            }
            *(u16 *)(moby + 0x34) &= ~0x41;
            p = *(u8 **)(moby + 0x24);
            *(u16 *)(moby + 0x34) |= *(u16 *)(p + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(p + 0x10);
        }
        if (pvars->progress < 0.25f) {
            *(s32 *)(moby + 0x98) = 0;
        } else {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        pvars->f1A8 = pvars->f1A4 = pvars->progress = func_L03_0034B148(pvars->timer, pvars->f190, 0.0f);
        if (func_0038CAD0(&pvars->timer)) {
            pvars->f1A8 = pvars->f1A4 = 1.0f;
            func_L01_004450F0(moby, 9, -1);
        }
        break;
    }
}
/* localdecomp:end func_L30_003449B0 */
