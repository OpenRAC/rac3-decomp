#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_0035F138 */
#include "vu0.h"
extern u8 nitro_weapon_row_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 *particle_type_textures_us[];
/* One frame of the Nitro blast's debris effects: three rising smoke puffs tinted by the gun's
   level, and a ray particle in a small random direction. */
void nitro_blast_smoke_us(struct NitroBlastSmokeRecord *obj) {
    extern void gravity_direction_us(void *,void *,s32);
    extern f32 rand_range_us(f32,f32);
    extern f32 rand_angle_us(void);
    extern void dir_from_angles_us(void *,f32,f32,f32);
    extern f32 rand_range_signed_us(f32,f32);
    extern s32 rand_int_us(s32,s32);
    extern u8 *particle_spawn_glow_us(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
    extern void rand_direction_us(void *,f32,f32);
    extern void vec_set_length_us(void *,void *,f32);
    extern void *particle_spawn_ray_us(void *,void *,s32,f32);
    vu0_v4 scratch,vel,pos;
    s32 i,kind;
    f32 yaw,pitch,scale;
    u8 *p;
    s32 color;
    gravity_direction_us(&obj->pos,&scratch,1);
    kind=((struct WeaponRow *)(nitro_weapon_row_us[0]*sizeof(struct WeaponRow)+(s32)weapon_table_l01_us))->level;
    for(i=2;i>=0;i--) {
        pitch=rand_range_us(-0.9599310755729675f,-1.3962633609771729f);
        yaw=rand_angle_us();
        dir_from_angles_us(&vel,rand_range_us(0.0f,0.5f)*0.0166666675f,yaw,pitch);
        scale=rand_range_us(0.65f,0.85f)*210000.0f;
        pos.x=obj->pos.x+rand_range_signed_us(0.0f,0.3f);
        pos.y=obj->pos.y+rand_range_signed_us(0.0f,0.3f);
        pos.z=obj->pos.z+rand_range_signed_us(0.0f,0.3f);
        color=0x28323232;
        if(kind>=2) color=(color&0xFF000000)|0x204080;
        p=particle_spawn_glow_us(&pos,&vel,color,0x08101010,scale,0.5f,rand_int_us(15,25),1,1,-1,1);
        if(p) {
            p[2]=particle_type_textures_us[0x5b][1];
            if(kind==2) p[2]=particle_type_textures_us[0x5b][3];
            if(kind==3) p[2]=particle_type_textures_us[0x5b][3];
        }
    }
    rand_direction_us(&vel,0.0f,0.025f);
    vec_add_ab(&vel,&vel,&obj->pos);
    vec_sub_ab(&pos,&obj->pos,&vel);
    vec_set_length_us(&pos,&pos,-0.0125000011f);
    particle_spawn_ray_us(&vel,&pos,20,5.0f);
}
/* localdecomp:end func_L01_0035F138 */
