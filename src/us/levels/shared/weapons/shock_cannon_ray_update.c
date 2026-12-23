#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00389C28 (src/levels/shared/L01_00386B38.c). */
#include "common.h"
#include "vu0.h"
extern u8 zero_vector_us_l01[8];
extern s32 func_00388398(void *);
extern void func_003886C0(void *, void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_type_textures_us[];
extern void func_00388830(void *, void *, f32);

/* localdecomp:start func_L01_00388920 */
#include "vu0.h"
typedef struct { vu0_v4 old, normal, copy, center, spawn; } ShockRayWork;
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern u8 *sparkle_textures_us[];
extern u8 *particle_type_textures_us[];
void shock_cannon_ray_update_us(u8 *obj) {
    extern void func_003BFC18(void *, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 func_00388398(void *);
    extern void func_003BD360(u8 *);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_0037E1D8(s32);
    extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void shock_cannon_ray_draw(void *);
    extern void draw_callback_add(void (*)(void *), void *);
    extern f32 func_0037E250(f32, f32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    ShockRayWork w;
    u8 *vars=*(u8 **)(obj+0x68);
    u8 *p;
    s32 spin, life, i;
    f32 t, angle, size;
    *(vu0_q *)&w.old=*(vu0_q *)(obj+0x10);
    func_003BFC18(obj+0x10,&w.normal,1);
    *(vu0_q *)&w.copy=*(vu0_q *)(obj+0x10);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(obj+0x10,obj+0x10);
        vec_copy_unless_flag(vars+0x50,vars+0x50);
        vec_copy_unless_flag(vars,vars);
    }
    if (obj[0x20]==0) {
        vec_add_ab(vars+0x50, vars+0x50, vars+0x20);
        if (func_00388398(vars+0x38)) {
            func_003BD360(obj);
            return;
        }
        func_00388830(&w.center,vars+0x20,-0.5f);
        vec_add_ab(&w.center, obj+0x10, &w.center);
        spin=func_0037E1D8(255);
        hero_ground_carry_check();
        p=particle_spawn_flame(&w.center,zero_vector_us_l01,2,0x802020,spin,32,16,420000.0f,420000.0f,0.0f,2);
        if (p) p[2]=*sparkle_textures_us[0];
        spin=(spin+128)%255;
        p=particle_spawn_flame(&w.center,zero_vector_us_l01,2,0x802020,spin,32,16,420000.0f,420000.0f,0.0f,2);
        if (p) p[2]=*sparkle_textures_us[0];
        draw_callback_add(shock_cannon_ray_draw,obj);
        for (i = 0; i < 2; ++i) {
            u8 *first;
            u8 *second;
            t=func_0037E250(0.0f,1.0f);
            func_003886C0(&w.spawn,vars,&w.center,t);
            spin=func_0037E1D8(255);
            angle=-(*(f32 *)(vars+0x60)*180.0f/3.1415927f);
            t*=20.0f;
            t-=angle;
            angle*=0.01f;
            life=t;
            size=1.8f-angle*5.0f;
            if (life>=10) life=9;
            else if (life<2) life=2;
            w.spawn.x+=rand_range_signed(0.0f,0.04f);
            w.spawn.y+=rand_range_signed(0.0f,0.04f);
            w.spawn.z+=rand_range_signed(0.0f,0.04f);
            first=particle_spawn_flame(&w.spawn,vars+0x20,life,0x808080,spin,48,0,size*210000.0f,size*0.2f*210000.0f,0.0f,2);
            if (first) first[2]=particle_type_textures_us[91][1];
            size*=0.5f;
            second=particle_spawn_flame(&w.spawn,vars+0x20,life,0x808080,spin,48,0,size*210000.0f,size*0.2f*210000.0f,0.0f,2);
            if (second) second[2]=particle_type_textures_us[91][1];
        }
    }
    if (*(f32 *)(obj+0x10)<2.0f || *(f32 *)(obj+0x10)>1021.0f ||
        *(f32 *)(obj+0x14)<2.0f || *(f32 *)(obj+0x14)>1021.0f ||
        *(f32 *)(obj+0x18)<2.0f || *(f32 *)(obj+0x18)>1021.0f) func_003BD360(obj);
}
/* localdecomp:end func_L01_00388920 */
