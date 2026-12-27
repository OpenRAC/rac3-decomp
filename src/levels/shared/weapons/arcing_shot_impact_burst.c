#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/weapons/arcing_shot_impact_burst.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"


extern vu0_v4 camera_position;
extern struct WeaponRow weapon_table_l01[];

/* localdecomp:start func_L01_0031E3B8 */
extern Config particle_type_textures[];
extern ArcingShotImpactBurstView hero_gravity_down[];
extern u8 item_weapon_rows[];
/* Impact burst: five smoke puffs and two glows near position. It first moves the caller's
   position 0.3 toward the camera. flag picks the particle settings for a hit on a moby rather
   than on the world, and the glow color depends on the weapon's level. */
void arcing_shot_impact_burst(struct ArcingShotImpactBurstPosition *position, s32 unused, s32 flag, u8 *source) {
    extern f32 rand_range(f32,f32);
    extern f32 rand_range_signed(f32,f32);
    extern void vec_scale(f32 *,void *,f32);
    extern struct ArcingShotImpactParticle *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(f32 *,f32,f32,f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 rand_int(s32,s32);
    extern u8 *particle_spawn_glow(void *,void *,s32,s32,f32,f32,s32,s32,s32,s32,s32);
    f32 velocity[4], at[4], smoke[4];
    s32 i;
    s32 j;
    s32 life;
    s32 color_index;
    f32 size, heading, angle;
    struct ArcingShotImpactParticle *particle;
    u8 *glow;
    for(i=0;i<5;i++) {
        vec_scale(velocity,hero_gravity_down,-(rand_range(0.1f,1.5f)*0.020000001f));
        life=rand_range_signed(1.0f,2.0f);
        size=rand_range(0.15f,0.35f)*210000.0f;
        at[0]=position->unk_00+rand_range_signed(0.0f,0.1f);
        at[1]=position->unk_04+rand_range_signed(0.0f,0.1f);
        at[2]=position->unk_08+rand_range_signed(0.0f,0.1f);
        particle=particle_spawn_smoke(&at,0.0f,1.0f,1.01f,size,life,velocity,0x7F101010,0);
        if(particle) {
            struct ArcingShotImpactRecord *v=(u8 *)particle+0x20;
            particle->unk_0A=75;
            particle->unk_03=0x44;
            particle->unk_09=0x44;
            v->unk_1C=4.0f;
            v->unk_04=3;
            v->unk_0A=0x30;
            v->unk_0B=particle->unk_0A;
        }
    }
    color_index=1;
    if(((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[0x7F]].level>=4) color_index=3;
    for(j=0;j<2;j++) {
        angle=rand_range(-0.9599310755729675f,-1.3962634f);
        heading=rand_angle();
        dir_from_angles(velocity,rand_range(0.0f,0.5f)*0.020000001f,heading,angle);
        vec_sub_ab(at, &camera_position, position);
        vec_set_length(at,at,0.3f);
        vec_add_ba(position, position, at);
        size=rand_range(50000.0f,75000.0f);
        smoke[0]=position->unk_00+rand_range_signed(0.0f,0.02f);
        smoke[1]=position->unk_04+rand_range_signed(0.0f,0.02f);
        smoke[2]=position->unk_08+rand_range_signed(0.0f,0.02f);
        if(flag) {
            glow=particle_spawn_glow(smoke,velocity,0x78FFFFFF,0x101E1E1E,size,0.1f,rand_int(8,17),1,1,-1,1);
            if(glow) glow[2]=particle_type_textures[0].colors[color_index];
        } else {
            glow=particle_spawn_glow(smoke,velocity,0x78FFFFFF,0x101E1E1E,size,0.1f,rand_int(21,50),1,1,-1,1);
            if(glow) glow[2]=particle_type_textures[0].colors[color_index];
        }
    }
}
/* localdecomp:end func_L01_0031E3B8 */
