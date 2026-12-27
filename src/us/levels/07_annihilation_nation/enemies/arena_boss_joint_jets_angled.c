#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L07_003B5B18 */
typedef union {
    vu0_q q;
    f32 f[4];
} ArenaBossAngledJetVecUs;
__asm__(".extern D_L07_001DE4C0,4");
extern ArenaBossAngledJetVecUs arena_boss_angled_jet_params_us __attribute__((section(".sdata")));
/* Sprays three jet particles from a joint of the moby: the direction is the reverse of the
   joint's third axis, turned by angle about its second axis, and the particles start offset units
   along it. */
void arena_boss_joint_jets_angled_us(void *a, s32 b, f32 scale, f32 amount) {
    extern void moby_joint_matrix_us(void *,s32,void *);
    extern void vec_rotate_axis_us(void *,void *,void *,f32);
    extern void vec_set_length_us(void *,void *,f32);
    extern void vec_jitter_us(void *,f32);
    extern f32 rand_range_us(f32,f32);
    extern void vec_scale_us(void *,void *,f32);
    extern void particle_spawn_jet(s32,void *,void *,void *,s32);
    ArenaBossAngledJetVecUs matrix[4],dir,scaled,pos,p,vel;
    ArenaBossAngledJetVecUs *color=&arena_boss_angled_jet_params_us;
    s32 i;
    moby_joint_matrix_us(a,b,matrix);
    vec_neg(&dir,&matrix[2]);
    vec_rotate_axis_us(&dir,&dir,&matrix[1],amount);
    vec_set_length_us(&dir,&dir,1.0f);
    vec_scale_us(&scaled,&dir,scale);
    vec_add_ab(&pos,&matrix[3],&scaled);
    for(i=0;i<3;i++) {
        p.q=pos.q;
        vec_jitter_us(&p,0.1f);
        vec_scale_us(&vel,&dir,rand_range_us(0.1666666716337204f, 0.20000001788139343f));
        particle_spawn_jet(0,&p,&vel,color,i<2);
        color++;
    }
}
/* localdecomp:end func_L07_003B5B18 */
