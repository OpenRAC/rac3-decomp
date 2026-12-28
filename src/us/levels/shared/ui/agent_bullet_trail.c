#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern struct WeaponRow weapon_table_l01_us[];
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/weapon.h"
extern f32 vec_length_us(void *);


/* localdecomp:start func_L01_0035E2F8 */
#include "vu0.h"
extern struct ItemWeaponRows item_weapon_rows_us;
extern struct ParticleTypeTextures particle_type_textures_us;
extern vu0_v4 hero_gravity_down_us;
/* Draws the trail of an agent's bullet: a short-lived ember particle every 0.1 u from its
   previous position towards the current one, colored by the gun's level. */
void agent_bullet_trail_us(struct Moby *moby,vu0_q *start,vu0_q *end) {
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *out,void *in,f32 length);
    extern f32 rand_range_signed_us(f32,f32);
    extern f32 rand_range_us(f32,f32);
    extern void vec_scale_us(vu0_q *,vu0_q *,f32);
    extern s32 rand_int_us(s32,s32);
    extern s32 random_next_us(void);
    extern u8 *particle_spawn_ember_us(vu0_v4 *,vu0_v4 *,s32,s32,u32,s32,f32,f32,f32,f32,f32);
    vu0_v4 a,b,velocity,current,step;
    s32 i;
    s32 count;
    s32 kind,life,alpha;
    u32 color;
    u8 type;
    u8 *particle;
    f32 length;
    f32 speed;
    *(vu0_q *)&a=*start;
    *(vu0_q *)&b=*end;
    length=vec_length_us(moby->pvar);
    current=b;
    count=(s32)(length/0.1f);
    vec_sub_ab(&step, &a, &b);
    vec_set_length_us(&step,&step,length/(f32)count);
    i=0;
    while (i<count-2) {
        kind=(s32)rand_range_signed_us(1.0f,3.0f);
        speed=rand_range_us(0.1f,0.2f);
        vec_scale_us((vu0_q *)&velocity,(vu0_q *)&hero_gravity_down_us,-(speed*NTSC_FRAME_TIME));
        life=rand_int_us(3,6);
        if (random_next_us()&2) {alpha=0x40;color=0x4080FF;} else {alpha=0x60;color=0x4080FF;}
        type=((struct WeaponRow *)(item_weapon_rows_us.player_57*sizeof(struct WeaponRow)+(s32)weapon_table_l01_us))->level;
        if (type>=3) {
            if (random_next_us()&2) {alpha=0x40;color=0x407FFF;}
            else {alpha=0x60;color=0x4040FF;}
        } else if (type==2) {
            if (random_next_us()&2) {alpha=0x40;color=0x4080FF;}
            else {alpha=0x60;color=0x4080FF;}
        } else if (type==1) {
            if (random_next_us()&2) {alpha=0x40;color=0x407F7F;}
            else {alpha=0x60;color=0x40AFAF;}
        }
        particle=particle_spawn_ember_us(&current,&velocity,(life),alpha,color,kind,63000.00390625f,10000.0f,1.0f,0.0f,0.0f);
        vec_add_ab(&current, &current, &step);
        if (particle) {
            particle[2]=particle_type_textures_us.id[0];
            particle[3]=alpha==0x40?0x48:0x44;
        }
        i++;
    }
}
/* localdecomp:end func_L01_0035E2F8 */
