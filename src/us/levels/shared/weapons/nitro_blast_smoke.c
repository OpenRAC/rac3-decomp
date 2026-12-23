#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0035FEC8 (src/levels/shared/L01_0035F480.c). */
#include "common.h"

/* localdecomp:start func_L01_0035F138 */
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_0035FEC8;
extern u8 nitro_weapon_row_us[];
typedef struct { u8 pad; u8 kind; u8 rest[238]; } Row_0035FEC8;
extern Row_0035FEC8 weapon_table_l01_us[];
extern u8 *particle_type_textures_us[];
void nitro_blast_smoke_us(u8 *obj) {
    extern void func_003BFC18(void *,void *,s32);
    extern f32 func_0037E250(f32,f32);
    extern f32 func_0037E2A8(void);
    extern void func_0037E4B8(void *,f32,f32,f32);
    extern f32 rand_range_signed(f32,f32);
    extern s32 func_0037E208(s32,s32);
    extern u8 *particle_spawn_glow_us(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
    extern void func_0037E2F0(void *,f32,f32);
    extern void func_00388830(void *,void *,f32);
    extern void *particle_spawn_ray_us(void *,void *,s32,f32);
    V_0035FEC8 scratch,vel,pos;
    s32 i,kind;
    f32 yaw,pitch,scale;
    u8 *p;
    s32 color;
    func_003BFC18(obj+16,&scratch,1);
    kind=((Row_0035FEC8 *)(nitro_weapon_row_us[0]*sizeof(Row_0035FEC8)+(s32)weapon_table_l01_us))->kind;
    for(i=2;i>=0;i--) {
        pitch=func_0037E250(-0.9599310755729675f,-1.3962633609771729f);
        yaw=func_0037E2A8();
        func_0037E4B8(&vel,func_0037E250(0.0f,0.5f)*0.0166666675f,yaw,pitch);
        scale=func_0037E250(0.65f,0.85f)*210000.0f;
        pos.x=*(f32 *)(obj+16)+rand_range_signed(0.0f,0.3f);
        pos.y=*(f32 *)(obj+20)+rand_range_signed(0.0f,0.3f);
        pos.z=*(f32 *)(obj+24)+rand_range_signed(0.0f,0.3f);
        color=0x28323232;
        if(kind>=2) color=(color&0xFF000000)|0x204080;
        p=particle_spawn_glow_us(&pos,&vel,color,0x08101010,scale,0.5f,func_0037E208(15,25),1,1,-1,1);
        if(p) {
            p[2]=particle_type_textures_us[0x5b][1];
            if(kind==2) p[2]=particle_type_textures_us[0x5b][3];
            if(kind==3) p[2]=particle_type_textures_us[0x5b][3];
        }
    }
    func_0037E2F0(&vel,0.0f,0.025f);
    vec_add_ab(&vel,&vel,obj+16);
    vec_sub_ab(&pos,obj+16,&vel);
    func_00388830(&pos,&pos,-0.0125000011f);
    particle_spawn_ray_us(&vel,&pos,20,5.0f);
}
/* localdecomp:end func_L01_0035F138 */
