#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of PAL func_L07_003B7408. */
/* localdecomp:start func_L07_003B5B18 */
typedef union { vu0_q q; f32 f[4]; } ArenaBossAngledJetVecUs;
__asm__(".extern D_L07_001DE4C0,4");
extern ArenaBossAngledJetVecUs arena_boss_angled_jet_params_us __attribute__((section(".sdata")));
void arena_boss_joint_jets_angled_us(void *a, s32 b, f32 scale, f32 amount) {
    extern void func_003BD9A0(void *,s32,void *);
    extern void func_00389158(void *,void *,void *,f32);
    extern void func_00388830(void *,void *,f32);
    extern void func_003BF6A8(void *,f32);
    extern f32 func_0037E250(f32,f32);
    extern void func_003886E8(void *,void *,f32);
    extern void particle_spawn_jet(s32,void *,void *,void *,s32);
    ArenaBossAngledJetVecUs matrix[4],dir,scaled,pos,p,vel;
    ArenaBossAngledJetVecUs *color=&arena_boss_angled_jet_params_us;
    s32 i;
    func_003BD9A0(a,b,matrix);
    vec_neg(&dir,&matrix[2]);
    func_00389158(&dir,&dir,&matrix[1],amount);
    func_00388830(&dir,&dir,1.0f);
    func_003886E8(&scaled,&dir,scale);
    vec_add_ab(&pos,&matrix[3],&scaled);
    for(i=0;i<3;i++) {
        p.q=pos.q;
        func_003BF6A8(&p,0.1f);
        func_003886E8(&vel,&dir,func_0037E250(0.1666666716337204f, 0.20000001788139343f));
        particle_spawn_jet(0,&p,&vel,color,i<2);
        color++;
    }
}
/* localdecomp:end func_L07_003B5B18 */
