#include "common.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L41_0041AA98 */
typedef struct {float x,y,z,w;} __attribute__((aligned(16))) V;
typedef struct {int quality;} Settings;
extern Settings *local_player_count_ptr_us;
extern int D_L41_0024145C;
extern u8 *D_L41_0029B39C[];
extern u32 D_001DBFF0_sda,D_001DBFEC_sda;
__asm__(".extern D_001DBFF0_sda, 4");
__asm__(".extern D_001DBFEC_sda, 4");
extern void vec_random_direction_length(void *,float,float);
extern float rand_range_mp_us(float,float);
extern int rand_below_mp_us(int),rand_int_mp_us(int,int);
extern u8 *particle_spawn_sprite(void *,void *,int,u32,int,int,int,float,float,float,int);

/* Spawns count smoke-style particles (a third as many at high quality) at pos, with random velocity
 * and size in the given ranges, a colour picked per level id and a random texture byte, using
 * `particle_spawn_sprite`. */
void smoke_puff_burst(void *pos,int count,float rate,float sizeMin,float sizeMax,float speedMin,float speedMax,float zMin,float zMax) {
    V velocity;
    int i;
    u32 color;
    u8 *p;
    float size;
    if(local_player_count_ptr_us->quality>=3)count/=3;
    for(i=0;i<count;i++) {
        vec_random_direction_length(&velocity,speedMin*(1.0f/60.0f),speedMax*(1.0f/60.0f));
        velocity.z=rand_range_mp_us(zMin,zMax)*(1.0f/60.0f);
        size=rand_range_mp_us(sizeMin,sizeMax);
        color=rand_below_mp_us(3)?D_001DBFF0_sda:D_001DBFEC_sda;
        switch(D_L41_0024145C) {
        case 0x2A: case 0x34:
            color=rand_below_mp_us(3)?0x273538:0x263438;break;
        case 0x29: case 0x2D: case 0x33: case 0x37:
            color=rand_below_mp_us(3)?0x282720:0x272418;break;
        }
        p=particle_spawn_sprite(pos,&velocity,rand_int_mp_us(90,150),color,-2,127,127,size*210000.0f,size*210000.0f,rate*0.00027777778450399637f,0);
        if(p) {
            int index=rand_below_mp_us(3);
            u8 texture=D_L41_0029B39C[0][index+10];
            p[3]=0x44;
            p[2]=texture;
        }
    }
}
/* localdecomp:end func_L41_0041AA98 */
