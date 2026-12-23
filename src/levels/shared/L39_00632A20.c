#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct { u8 pad[288]; u8 sub[4020 - 288]; f32 f; } S630;

typedef struct { u8 pad0[0xFB0]; f32 f0FB0; u8 pad1[0x2468 - 0xFB4]; f32 f2468; } S_00633160;

typedef struct {
    u8 pad0[0x474];
    s32 mode;
    s32 kind;
    u8 pad1[0x142F - 0x47C];
    u8 alternate;
    u8 pad2[0x1A07 - 0x1430];
    u8 special;
    u8 pad3[0x2468 - 0x1A08];
    f32 speed;
} View_00633428;

/* localdecomp:start func_L39_00632A20 */
#include "vu0.h"
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_00632298(void *, void *, void *, f32);
extern void func_L39_00632558(void *, void *, void *, f32);
typedef struct { vu0_q q; } vu0_s_00632A20;
/* Stores the xyz sum of the two source vectors to dst. */
static __inline__ void vec_add_c_00632A20(void *dst, void *a, void *b) {
    vu0_q left = ((vu0_s_00632A20 *)a)->q, right = ((vu0_s_00632A20 *)b)->q, sum;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(sum) : "j"(left), "j"(right));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_s_00632A20 *)dst) : "j"(sum));
}
/* Copies the vector copy_src to copy_dst and stores the xyz sum of dst and add back to dst. */
static __inline__ void vec_add_copy_00632A20(void *dst, void *add, void *copy_dst, void *copy_src) {
    vu0_q addend, sum, qc;
    __asm__("lqc2 %0, %1" : "=j"(addend) : "m"(*(vu0_s_00632A20 *)add));
    __asm__("lqc2 %0, %1" : "=j"(sum) : "m"(*(vu0_s_00632A20 *)dst), "j"(addend), "j"(addend));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(sum) : "j"(addend));
    __asm__("lqc2 %1, %3\n\tsqc2 %1, %0\n\tsqc2 %4, %2" : "=m"(*(vu0_s_00632A20 *)copy_dst), "+j"(addend), "=m"(*(vu0_s_00632A20 *)dst) : "m"(*(vu0_s_00632A20 *)copy_src), "j"(sum));
}
/* Applies gravity of the given strength to the velocity in, writing to out: straight down world
   z, against the ground normal in gravity mode 1, or along the down direction in mode 2. */
void func_L39_00632A20(u8 *hero, vu0_v4 *out, vu0_v4 *in, f32 gravity)
{
    vu0_v4 gravity_step;
    vu0_v4 up_part;

    switch (hero[0x1A06]) {
    case 0:
        out->z = in->z - gravity;
        break;
    case 1:
        func_0038CF68(&gravity_step, hero + 0x230, -gravity);
        func_L39_00632298(hero, &up_part, in, 0.0f);
        func_L39_00632558(hero, out, out, 0.0f);
        {
            vu0_v4 tmp;
            vec_add_copy_00632A20(out, &up_part, &tmp, &gravity_step);
            vec_add_c_00632A20(out, out, &tmp);
        }
        break;
    case 2:
        func_0038CF68(&gravity_step, hero + 0x250, gravity);
        func_L39_00632298(hero, &up_part, in, 0.0f);
        func_L39_00632558(hero, out, out, 0.0f);
        {
            vu0_v4 tmp;
            vec_add_copy_00632A20(out, &up_part, &tmp, &gravity_step);
            vec_add_c_00632A20(out, out, &tmp);
        }
        break;
    }
}
/* localdecomp:end func_L39_00632A20 */
