#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
/* localdecomp:start func_L39_00521728 */
extern char zero_vector_mp_us[8];
extern struct ParticleTextureTable particle_texture_table_mp_us[];
extern void vec_scale_us(void *,void *,float);
extern float rand_range_signed_mp_us(float,float);
extern int rand_below_mp_us(int);
extern unsigned char *particle_spawn_flame(void *,void *,int,int,int,int,int,float,float,float,int);

/* Spawns a line of nine particle pairs along the moby's trail with random jitter and colour, each a
 * small particle and a larger glow, via particle_spawn_flame. */
void mp_twin_gun_muzzle_flash_us(struct Moby *moby) {
    vu0_v4 pos,offset,step,particle; struct MpTwinVars *data=moby->pvar; float scale, factor, large, jitter; int i,color; unsigned char *q;
    if(data->unk_64) pos=data->origin_0;
    else pos=data->origin_10;
    scale=0.2f;
    vec_scale_us(&offset,&moby->matrix[1],-0.1f);
    vec_add_ab(&pos,&pos,&offset);
    vec_scale_us(&step,&moby->matrix[2],0.15f);
    vec_add_ab(&pos,&pos,&step);
    vec_scale_us(&step,&moby->matrix[2],-0.033333335f);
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
        if(q) q[2]=*particle_texture_table_mp_us[0].unk_D4;
        vec_add_ab(&pos,&pos,&step);
    }
}
/* localdecomp:end func_L39_00521728 */
