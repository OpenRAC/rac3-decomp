#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/enemy_streak_shot_spawn.h"

typedef int Q __attribute__((mode(TI)));
typedef int U64 __attribute__((mode(DI)));
typedef struct { u8 pad[0x30]; u8 a,b; short c; u16 flags; u16 pad36; U64 data; } M;

/* localdecomp:start func_L09_00350968 */
/* PAL port of the NTSC-U match src/us/levels/func_L09_0034FFC0.c */

extern u8 *moby_spawn(int,int);
extern void mat3_from_euler_vu0(void *,void *);
extern float rand_range(float,float);
extern u8 *particle_spawn_sparkle(void *,int,int,int,int,void *,float,float,float,int);
extern u8 zero_vector[8];
/* Spawns the shot moby (class 0xF7A) for an owner with a velocity, start position and damage
   value, lit like the owner, and throws two bursts of sparkles. Returns the moby, or 0 if none
   was free. */
u8 *enemy_streak_shot_spawn(u8 *owner, Q *velocity, Q *position, float damage) {
    u8 *moby=moby_spawn(0xF7A,0x80);
    u8 *pvars;
    float flash_size;
    u16 flags;
    if(moby) {
        ((M *)moby)->a=255;
        ((M *)moby)->c=255;
        ((M *)moby)->b=1;
        moby[0x20]=0;
        flags=((M *)moby)->flags|0x41;
        ((M *)moby)->data=((M *)owner)->data;
        pvars=*(u8 **)(moby+0x68);
        *(Q *)(moby+0x10)=*position;
        ((M *)moby)->flags=flags;
        *(Q *)pvars=*velocity;
        *(u8 **)(pvars+0x10)=owner;
        *(float *)(pvars+0x14)=damage;
        *(float *)(pvars+0x20)=0.15f;
        ((M *)moby)->flags|=0x208;
        *(Q *)(moby+0xF0)=*(Q *)(owner+0xF0);
        mat3_from_euler_vu0(moby+0xC0,moby+0xF0);
        ((M *)moby)->flags|=0x100;
        moby[0x23]=128;
        *(float *)(moby+0x2C)=0.0001f;
        *(int *)(pvars+0x24)=0;
        flash_size=rand_range(4.0f,6.0f);
        particle_spawn_sparkle(moby+0x10,12,0x80103080,0,10,zero_vector,flash_size*0.3f,flash_size,0.0f,0);
        particle_spawn_sparkle(moby+0x10,12,-1,1,-10,zero_vector,flash_size*0.04f,flash_size*0.4f,0.0f,0);
    }
    return moby;
}
/* localdecomp:end func_L09_00350968 */

/* localdecomp:start func_L09_00350B30 */
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern void enemy_streak_shot_draw(u8 *, s32, f32, s32, f32, f32, s32, s32, u8 *);

/* Draw callback of the shot: calls `enemy_streak_shot_draw` twice, first in color 0x80103080 at a size
   taken from the moby's scale, then in white at half that size. */
void enemy_streak_shot_draw_callback(u8 *moby) {
    f32 size = *(f32 *)(moby + 0x2C) * 90.0f;
    enemy_streak_shot_draw(moby + 0x10, 0x80103080, size, rand_int(0x5F, 0x6F), rand_angle(), 1.0f, 0x1C, 2, moby);
    {
        f32 half_size = *(f32 *)(moby + 0x2C) * 90.0f * 0.5f;
        enemy_streak_shot_draw(moby + 0x10, -1, half_size, rand_int(0x6F, 0x7F), rand_angle(), 1.0f, 8, 2, moby);
    }
}
/* localdecomp:end func_L09_00350B30 */
