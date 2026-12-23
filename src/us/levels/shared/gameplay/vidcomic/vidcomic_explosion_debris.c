#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L30_003B3A30. Particle lifetimes are already in 60 Hz frames. */
/* localdecomp:start func_L30_003B1CD0 */
extern u8 *D_L30_0021F098[];
extern s32 D_L30_001DED34_003B1CD0;
__asm__(".extern D_L30_001DED34_003B1CD0, 4");
extern s32 D_L30_001DED38_003B1CD0;
__asm__(".extern D_L30_001DED38_003B1CD0, 4");
extern f32 D_L30_001DED3C_003B1CD0;
__asm__(".extern D_L30_001DED3C_003B1CD0, 4");
extern f32 D_L30_001DED40_003B1CD0;
__asm__(".extern D_L30_001DED40_003B1CD0, 4");
extern f32 D_L30_001DED44_003B1CD0;
__asm__(".extern D_L30_001DED44_003B1CD0, 4");
extern s32 func_0037E208(s32, s32);
extern void func_0037E2F0(void *, f32, f32);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern u8 *particle_spawn_burst(u8 *position, s32 life, s32 colour, s32 a3, s32 spin, void *velocity, s32 t2,
                             s32 t3, s16 arg8, s32 arg9, f32 size, f32 start_size);

void func_L30_003B1CD0(struct Moby *moby, s32 n) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 velocity;
    vu0_v4 origin;
    vu0_q qa, qb, qr, pos;
    u8 *particle;
    s32 life;
    s32 i;

    for (i = 0; i < n; i++) {
        life = func_0037E208(D_L30_001DED34_003B1CD0 - 5, D_L30_001DED34_003B1CD0);
        func_0037E2F0(&start, D_L30_001DED3C_003B1CD0 * 0.7f, D_L30_001DED3C_003B1CD0);
        start.y = -fabs_asm(start.y);
        func_0037E2F0(&end, D_L30_001DED40_003B1CD0 * 0.7f, D_L30_001DED40_003B1CD0);

        /* Both endpoints are offsets from the same origin. */
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(start));
        __asm__("lqc2 %0, %1" : "=j"(pos) : "m"(moby->position));
        __asm__("sqc2 %1, %0" : "=m"(origin) : "j"(pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(pos));
        __asm__("sqc2 %1, %0" : "=m"(start) : "j"(qa));
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=j"(qb), "=j"(qa) : "m"(end), "m"(origin));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qb), "j"(qa));
        __asm__("sqc2 %1, %0" : "=m"(end) : "j"(qr));

        vec_sub_ab(&velocity, &end, &start);
        func_00388830(&velocity, &velocity, func_00388770(&velocity) / (f32)life * 1.3f);
        particle = particle_spawn_burst((u8 *)&start, life, D_L30_001DED38_003B1CD0, 0, 1, &velocity, 0, 0, 6, 0,
                                     D_L30_001DED44_003B1CD0 * 0.25f, D_L30_001DED44_003B1CD0);
        if (particle != 0) {
            particle[2] = D_L30_0021F098[0x5C][1];
        }
    }
}
/* localdecomp:end func_L30_003B1CD0 */
