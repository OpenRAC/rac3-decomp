#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_enemies.h"

/* localdecomp:start func_L07_003B76D0 */
__asm__(".extern D_L07_001DE4F0,4");
extern struct ArenaBossJetParams arena_boss_jet_params_us __attribute__((section(".sdata")));
/* Sprays three jet particles from a joint of the moby, back along the joint's third axis tilted
   by 45 degrees. */
void arena_boss_joint_jets_us(void *o,s32 n) {
    extern void moby_joint_matrix_us(void *,s32,void *);
    extern void vec_rotate_axis_us(void *,void *,void *,f32);
    extern void vec_set_length_us(void *,void *,f32);
    extern void vec_jitter_us(void *,f32);
    extern f32 rand_range_us(f32,f32);
    extern void vec_scale_us(void *,void *,f32);
    extern void particle_spawn_jet(s32,void *,void *,void *,s32);
    struct ArenaBossJetParams matrix[4],dir,pos,vel;
    struct ArenaBossJetParams *color=&arena_boss_jet_params_us;
    s32 i;
    f32 speed;
    moby_joint_matrix_us(o,n,matrix);
    vec_neg(&dir,&matrix[2]);
    vec_rotate_axis_us(&dir,&dir,&matrix[1],0.7853981852531433f);
    vec_set_length_us(&dir,&dir,1.0f);
    for(i=0;i<3;i++) {
        pos.unk_00=matrix[3].unk_00;
        vec_jitter_us(&pos,0.1f);
        speed=rand_range_us(0.1666666716337204f, 0.20000001788139343f);
        vec_scale_us(&vel,&dir,speed);
        particle_spawn_jet(0,&pos,&vel,color,i<2);
        color++;
    }
}
/* localdecomp:end func_L07_003B76D0 */
