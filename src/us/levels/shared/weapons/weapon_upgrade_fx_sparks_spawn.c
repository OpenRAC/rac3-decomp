#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"
extern u8 weapon_table_l01_us[];
extern struct Hero hero_us;
extern u8 item_weapon_rows_us[];

/* localdecomp:start func_L01_003902E0 */
#include "vu0.h"
extern f32 weapon_upgrade_spark_inner_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE02C, 4");
extern f32 weapon_upgrade_spark_outer_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE030, 4");
/* Spawns five pairs of particles at random points around the hero's held object, colored by the
   current weapon row's type. */
void weapon_upgrade_fx_sparks_spawn_us(void) {
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern u8 *particle_spawn_sparkle(void *, s32, s32, s32, s32, void *, f32, f32, f32, s32);
    vu0_v4 zero, origin, pos;
    s32 type = ((WeaponUpgradeRowType *)(item_weapon_rows_us[((struct Hero *)(&hero_us))->item_slots[0].item]*240 + weapon_table_l01_us))->type;
    s32 color1, color2, i, alpha;
    f32 radius, azimuth;
    u8 *p;
    u8 *p2;
    qzero(&zero);
    if (type==1) { color1=0x7F2020; color2=0xFF4040; }
    else if (type==2) { color1=0x20207F; color2=0x4040FF; }
    else if (type==3) { color1=0x20407F; color2=0x4080FF; }
    else { color1=0x20207F; color2=0x4040FF; }
    origin = hero_us.item_slots[0].moby->position;
    for (i=0; i<5; i++) {
        radius=rand_range_us(0.01f,0.8f);
        azimuth=rand_angle_us();
        dir_from_angles_us(&pos,radius,azimuth,rand_range_us(0.0f,3.1415927f));
        vec_add_ab(&pos, &pos, &origin);
        alpha=rand_int_us(0,111);
        p=particle_spawn_sparkle(&pos,(rand_int_us(12,20)),color1|(alpha<<24),0,1,&zero,weapon_upgrade_spark_inner_size_us*0.5f,weapon_upgrade_spark_inner_size_us,0.0f,0);
        if (p) p[9]=0x74;
        p2=particle_spawn_sparkle(&pos,(rand_int_us(12,20)),color2|(alpha<<24),1,1,&zero,weapon_upgrade_spark_outer_size_us*0.5f,weapon_upgrade_spark_outer_size_us,0.0f,0);
        if (p2) p2[9]=0x74;
    }
}
/* localdecomp:end func_L01_003902E0 */
