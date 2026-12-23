#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003916E8 (src/levels/shared/L01_003916E8.c). */
#include "common.h"
extern u8 weapon_table_l01_us[];
extern u8 hero_us[];
extern u8 item_weapon_rows_us[];

/* localdecomp:start func_L01_003902E0 */
#include "vu0.h"
typedef struct { u8 pad[0x1200]; u8 *object; u8 pad1204[0x24]; s32 index; } WeaponUpgradeHeroView;
typedef struct { u8 pad; u8 type; u8 rest[0xEE]; } WeaponUpgradeRowType;
extern f32 weapon_upgrade_spark_inner_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE02C, 4");
extern f32 weapon_upgrade_spark_outer_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE030, 4");
void weapon_upgrade_fx_sparks_spawn_us(void) {
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_sparkle(void *, s32, s32, s32, s32, void *, f32, f32, f32, s32);
    vu0_v4 zero, origin, pos;
    s32 type = ((WeaponUpgradeRowType *)(item_weapon_rows_us[((WeaponUpgradeHeroView *)hero_us)->index]*240 + (s32)weapon_table_l01_us))->type;
    s32 color1, color2, i, alpha;
    f32 radius, azimuth;
    u8 *p;
    u8 *p2;
    qzero(&zero);
    if (type==1) { color1=0x7F2020; color2=0xFF4040; }
    else if (type==2) { color1=0x20207F; color2=0x4040FF; }
    else if (type==3) { color1=0x20407F; color2=0x4080FF; }
    else { color1=0x20207F; color2=0x4040FF; }
    *(vu0_q *)&origin = *(vu0_q *)(((WeaponUpgradeHeroView *)hero_us)->object + 0x10);
    for (i=0; i<5; i++) {
        radius=func_0037E250(0.01f,0.8f);
        azimuth=func_0037E2A8();
        func_0037E4B8(&pos,radius,azimuth,func_0037E250(0.0f,3.1415927f));
        vec_add_ab(&pos, &pos, &origin);
        alpha=func_0037E208(0,111);
        p=particle_spawn_sparkle(&pos,(func_0037E208(12,20)),color1|(alpha<<24),0,1,&zero,weapon_upgrade_spark_inner_size_us*0.5f,weapon_upgrade_spark_inner_size_us,0.0f,0);
        if (p) p[9]=0x74;
        p2=particle_spawn_sparkle(&pos,(func_0037E208(12,20)),color2|(alpha<<24),1,1,&zero,weapon_upgrade_spark_outer_size_us*0.5f,weapon_upgrade_spark_outer_size_us,0.0f,0);
        if (p2) p2[9]=0x74;
    }
}
/* localdecomp:end func_L01_003902E0 */
