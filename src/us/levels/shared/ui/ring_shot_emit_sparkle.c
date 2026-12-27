#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L03_003B7270 */
extern float rand_range_us(float,float);
extern int rand_below_us(int);
extern u8 D_L03_001D66B0_003B7270;
extern u8 *particle_spawn_sparkle(void *,int,float,float,u32,int,int,void *,float,int);

/* Spawns a sparkle particle at the moby's position with a random size (1.0 to 2.0), a fixed colour,
 * and a random sign of 1 or -1. */
void ring_shot_emit_sparkle_us(u8 *o) {
 float f=rand_range_us(1.0f,2.0f);
 int n=rand_below_us(2);
 if(!n)--n;
 particle_spawn_sparkle(o+0x10,20,f*0.3f,f,0x88202080,0,n,&D_L03_001D66B0_003B7270,0.0f,0);
}
/* localdecomp:end func_L03_003B7270 */
