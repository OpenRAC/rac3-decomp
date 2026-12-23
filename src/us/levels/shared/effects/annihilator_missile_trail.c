#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00399B18 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
#include "vu0.h"
typedef int s128_003985C0 __attribute__((mode(TI)));
typedef struct {
    u8 pad[112];
    f32 f112;
    u8 pad2[124];
} WeaponStatsRow;
#include "vu0.h"
extern s32 func_0013D3E0(void);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E208(s32, s32);
extern void func_003886E8(f32 *, f32 *, f32);
#include "vu0.h"
extern WeaponStatsRow weapon_table_l01_us[];
extern void func_003886E8(f32 *, f32 *, f32);
extern void annihilator_missile_trail_us();
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_003886E8(f32 *, f32 *, f32);
extern u8 annihilator_weapon_row_us[];
extern WeaponStatsRow weapon_table_l01_us[];


/* localdecomp:start func_L01_00398688 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_00399B18;
typedef struct { u8 pad[0x5C]; u8 *type; } MissileTrailTextureView;
extern MissileTrailTextureView particle_type_textures_us;
extern f32 hero_gravity_down_us[];
void annihilator_missile_trail_us(u8 *obj, s128_003985C0 *position) {
    extern void func_00388830(Vec4_00399B18 *, Vec4_00399B18 *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_0013D3E0(void);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    vu0_v4 origin, velocity, current, step;
    s32 count, kind, i;
    s32 life, texture, mode;
    u32 color;
    f32 speed;
    f32 drift;
    u8 *particle;
    u32 blue;
    f32 length;
    origin = *(vu0_v4 *)position;
    length = *(f32 *)(*(u8 **)(obj+0x68)+0x18);
    current = origin;
    count = (s32)(length / 0.15f);
    vec_sub_ab(&step, obj+0x10, &origin);
    func_00388830((Vec4_00399B18 *)&step, (Vec4_00399B18 *)&step, length / count);
    kind = weapon_table_l01_us[annihilator_weapon_row_us[0]].pad[1];
    for (i=0; i<count; i++) {
        mode = (s32)rand_range_signed(1.0f,3.0f);
        drift = func_0037E250(0.2f,1.0f);
        func_003886E8((f32 *)&velocity,hero_gravity_down_us,-(drift*0.0166666675f));
        life = func_0037E208(30,55);
        speed = func_0037E250(200.0f,1000.0f);
        if (func_0013D3E0() & 2) {
            texture=64;
            color=0;
            speed+=speed;
        } else {
            blue = 0x104080;
            texture=80;
            color=0x7F7F7F;
            if (kind) color=blue;
        }
        particle=particle_spawn_ember_us(&current,&velocity,(life),texture,color,mode,31500.002f,speed,1.0f,0.0f,0.0f);
        vec_add_ab(&current,&current,&step);
        if (particle) {
            particle[2]=*particle_type_textures_us.type;
            particle[3]=texture==80?0x48:0x44;
        }
    }
}
/* localdecomp:end func_L01_00398688 */
