#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"



/* localdecomp:start func_L39_00632A20 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
typedef struct {
    /* 0x00 */ vu0_q q;
} GravityQuadword;
/* Stores the xyz sum of the two source vectors to dst. */
static __inline__ void vec_add_c_00632A20(void *dst, GravityQuadword *a, GravityQuadword *b) {
    vu0_q left = a->q, right = b->q, sum;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(sum) : "j"(left), "j"(right));
    __asm__("sqc2 %1, %0" : "=m"(*(GravityQuadword *)dst) : "j"(sum));
}
/* Copies the vector copy_src to copy_dst and stores the xyz sum of dst and add back to dst. */
static __inline__ void vec_add_copy_00632A20(void *dst, void *add, void *copy_dst, void *copy_src) {
    vu0_q addend, sum, qc;
    __asm__("lqc2 %0, %1" : "=j"(addend) : "m"(*(GravityQuadword *)add));
    __asm__("lqc2 %0, %1" : "=j"(sum) : "m"(*(GravityQuadword *)dst), "j"(addend), "j"(addend));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(sum) : "j"(addend));
    __asm__("lqc2 %1, %3\n\tsqc2 %1, %0\n\tsqc2 %4, %2" : "=m"(*(GravityQuadword *)copy_dst), "+j"(addend), "=m"(*(GravityQuadword *)dst) : "m"(*(GravityQuadword *)copy_src), "j"(sum));
}
/* Applies gravity of the given strength to the velocity in, writing to out: straight down world
   z, against the ground normal in gravity mode 1, or along the down direction in mode 2. */
void hero_apply_gravity_mp(struct MpHero *ratchet, vu0_v4 *out, vu0_v4 *in, f32 gravity)
{
    vu0_v4 gravity_step;
    vu0_v4 up_part;

    switch (ratchet->gravity_mode) {
    case 0:
        out->z = in->z - gravity;
        break;
    case 1:
        vec_set_length(&gravity_step, &ratchet->ground_normal, -gravity);
        hero_set_flat_length_mp(ratchet, &up_part, in, 0.0f);
        hero_set_up_component_mp(ratchet, out, out, 0.0f);
        {
            vu0_v4 tmp;
            vec_add_copy_00632A20(out, &up_part, &tmp, &gravity_step);
            vec_add_c_00632A20(out, out, &tmp);
        }
        break;
    case 2:
        vec_set_length(&gravity_step, &ratchet->gravity_dir, gravity);
        hero_set_flat_length_mp(ratchet, &up_part, in, 0.0f);
        hero_set_up_component_mp(ratchet, out, out, 0.0f);
        {
            vu0_v4 tmp;
            vec_add_copy_00632A20(out, &up_part, &tmp, &gravity_step);
            vec_add_c_00632A20(out, out, &tmp);
        }
        break;
    }
}
/* localdecomp:end func_L39_00632A20 */
