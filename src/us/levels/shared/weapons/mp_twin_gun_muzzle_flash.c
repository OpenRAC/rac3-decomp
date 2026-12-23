#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
/* localdecomp:start func_L39_00521728 */
extern char zero_vector_mp_us[8];
typedef struct { char pad[0xd4]; unsigned char *value; } EffectData;
extern EffectData particle_texture_table_mp_us[];
extern void func_003886E8(void *,void *,float);
extern float rand_range_signed_mp_us(float,float);
extern int rand_below_mp_us(int);
extern unsigned char *particle_spawn_flame(void *,void *,int,int,int,int,int,float,float,float,int);

/* Spawns a line of nine particle pairs along the moby's trail with random jitter and colour, each a
 * small particle and a larger glow, via particle_spawn_flame. */
void mp_twin_gun_muzzle_flash(void *moby) {
    vu0_v4 pos,offset,step,particle; void *data=*(void **)((char *)moby+0x68); float scale, factor, large, jitter; int i,color; unsigned char *q;
    if(*(short *)((char *)data+0x64)) *(vu0_q *)&pos=*(vu0_q *)data;
    else *(vu0_q *)&pos=*(vu0_q *)((char *)data+0x10);
    scale=0.2f;
    func_003886E8(&offset,(char *)moby+0xd0,-0.1f);
    vec_add_ab(&pos,&pos,&offset);
    func_003886E8(&step,(char *)moby+0xe0,0.15f);
    vec_add_ab(&pos,&pos,&step);
    func_003886E8(&step,(char *)moby+0xe0,-0.033333335f);
    jitter=0.15f;
    for(i=8;i>=0;i--) {
        particle.x=pos.x+rand_range_signed_mp_us(0.0f,jitter);
        particle.y=pos.y+rand_range_signed_mp_us(0.0f,jitter);
        particle.z=pos.z+rand_range_signed_mp_us(0.0f,jitter);
        color=rand_below_mp_us(255);
        factor=scale*210000.0f;
        particle_spawn_flame(&particle,zero_vector_mp_us,4,0x808080,color,127,127,factor,factor,0.0f,1);
        large=262500.0f;
        q=particle_spawn_flame(&pos,zero_vector_mp_us,4,0x203080,color,16,16,large,large,0.0f,1);
        if(q) q[2]=*particle_texture_table_mp_us[0].value;
        vec_add_ab(&pos,&pos,&step);
    }
}
/* localdecomp:end func_L39_00521728 */
