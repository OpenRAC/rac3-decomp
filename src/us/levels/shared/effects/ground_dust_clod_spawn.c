#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D79D0 (src/levels/shared/L01_003D7168.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003D5EC0 */
#include "vu0.h"
extern s32 explosion_spark_color_alt_us;
extern s32 explosion_spark_color_us;
extern s32 level_current_veldin;
extern u8 *particle_type_textures_us[];
__asm__(".extern D_L01_001DF494, 4");
__asm__(".extern D_L01_001DF498, 4");
__asm__(".extern D_L01_001D545C, 16");
void explosion_spark_sprites_spawn_us(u8 *obj, void *parent) {
    extern void vec_random_direction_length(void *,f32,f32);
    extern f32 func_L01_004408C0_003D5EC0(f32,f32);
    extern void func_003886E8(void *,void *,f32);
    extern s32 func_L01_00440848_003D5EC0(s32);
    extern s32 func_L01_00440878_003D5EC0(s32,s32);
    extern u8 *particle_spawn_sprite(void *,void *,s32,s32,s32,s32,s32,f32,f32,f32,s32);
    vu0_v4 velocity, extra;
    s32 i;
    s32 color;
    f32 size, rotation;
    u8 *particle;
    u8 *data=*(u8 **)(obj+0x68);
    for(i=1;i>=0;i--) {
        vec_random_direction_length(&velocity,0.0166666675f,0.0416666679f);
        if(data[0xBE]==0) {
            velocity.z=fabs_asm(velocity.z)+func_L01_004408C0_003D5EC0(*(f32 *)(data+0xA4)*3.5f,*(f32 *)(data+0xA4)*5.25f)*0.0166666675f;
        } else {
            func_003886E8(&extra,data,func_L01_004408C0_003D5EC0(*(f32 *)(data+0xA4)*3.5f,*(f32 *)(data+0xA4)*5.25f)*0.0166666675f);
            vec_add_ab(&velocity,&extra,&velocity);
        }
        rotation=15.6f;
        size=func_L01_004408C0_003D5EC0(0.06f,0.22f);
        color=func_L01_00440848_003D5EC0(3)?explosion_spark_color_us:explosion_spark_color_alt_us;
        switch(level_current_veldin) {
        case 32:
            color=func_L01_00440848_003D5EC0(3)?0x364E4E:0x688383;
            rotation=*(f32 *)(data+0xA8);
            break;
        case 41: color=func_L01_00440848_003D5EC0(3)?0x605129:0x5A523E;break;
        case 42: color=func_L01_00440848_003D5EC0(3)?0x263438:0x273538;break;
        }
        particle=particle_spawn_sprite(parent,&velocity,(func_L01_00440878_003D5EC0(90,150)),color,-2,127,127,size*210000.0f,size*210000.0f,rotation*0.000277777785f,0);
        if(particle) {
            particle[2]=particle_type_textures_us[0x61][func_L01_00440848_003D5EC0(3)+10];
            particle[3]=68;
        }
    }
}
/* localdecomp:end func_L01_003D5EC0 */
