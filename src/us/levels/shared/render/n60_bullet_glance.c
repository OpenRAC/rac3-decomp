#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
extern f32 angle_add_us(f32 a, f32 b);

/* localdecomp:start func_L01_0035BDC8 */
extern vu0_v4 D_L01_001E2A40_0035BDC8;
extern struct ItemWeaponRows item_weapon_rows_us;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 zero_vector_us_l01[8];
/* Effects where an N60 Storm bullet strikes at pos: eight embers thrown towards the camera's
   side; from V3 also eight glares, and from V4 five particle bursts. */
void n60_bullet_glance_us(vu0_v4 *pos) {
    extern f32 fast_atan2_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 rand_int_us(s32, s32);
    extern void particle_spawn_glare_us(void *, void *, s32, f32);
    extern void particle_spawn_burst(void *, s32, u32, s32, s32, void *, s32, s32, s32, s32, f32, f32);
    vu0_v4 direction, velocity, spawn;
    s32 i, j, kind;
    f32 heading, scale, angle, azimuth, amount;
    f32 lifetime;
    vec_sub_ab(&direction, &D_L01_001E2A40_0035BDC8, pos);
    heading=fast_atan2_us(direction.x,direction.y);
    for (i=0;i<8;i++) {
        scale=rand_range_us(0.5f,1.0f);
        kind=(s32)rand_range_signed_us(1.0f,2.0f);
        rand_range_us(0.05f,0.2f);
        lifetime=210000.0f;
        angle=rand_range_us(0.0f,DEG_TO_RAD(80.0f));
        azimuth=angle_add_us(heading,rand_range_signed_us(0.0f,DEG_TO_RAD(80.0f)));
        dir_from_angles_us(&velocity,scale*NTSC_FRAME_TIME,azimuth,angle);
        spawn.x=pos->x+rand_range_signed_us(0.0f,0.1f);
        spawn.y=pos->y+rand_range_signed_us(0.0f,0.1f);
        spawn.z=pos->z+rand_range_signed_us(0.0f,0.1f);
        amount=rand_range_us(0.05f,0.2f);
        particle_spawn_ember_us(&spawn,&velocity,30,127,0x7F7F7F,kind,amount*lifetime,500.0f,1.0f,0.0f,1.0f);
    }
    if (((struct WeaponRow *)((u8 *)weapon_table_l01_us+item_weapon_rows_us.player*0xF0))->level>=2) {
        vec_sub_ab(&velocity, &D_L01_001E2A40_0035BDC8, pos);
        vec_set_length_us(&velocity,&velocity,rand_range_us(0.05f,0.1f));
        for (j=0;j<8;j++) {
            velocity.x+=rand_range_us(-0.03f,0.03f);
            velocity.y+=rand_range_us(-0.03f,0.03f);
            velocity.z+=rand_range_us(0.0f,0.03f);
            particle_spawn_glare_us(pos,&velocity,(rand_int_us(25,40)),0.00405555591f);
        }
    }
    if (((struct WeaponRow *)((u8 *)weapon_table_l01_us+item_weapon_rows_us.player*0xF0))->level>=3) {
        particle_spawn_burst(pos,40,0x64FFFFFF,2,4,zero_vector_us_l01,0,1,6,1,0.1f,1.04999995f);
        particle_spawn_burst(pos,30,0x3C3882F7,2,0,zero_vector_us_l01,0,0,6,1,0.4f,2.04999995f);
        particle_spawn_burst(pos,40,0x323882F7,0,2,zero_vector_us_l01,0,4,6,1,0.15f,1.64999998f);
        particle_spawn_burst(pos,27,0x3C0045F7,2,0,zero_vector_us_l01,3,0,6,1,0.5f,2.34999990f);
        particle_spawn_burst(pos,27,0x1E0045F7,1,-2,zero_vector_us_l01,3,4,6,1,0.3f,1.75f);
    }
}
/* localdecomp:end func_L01_0035BDC8 */
