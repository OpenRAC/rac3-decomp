#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0031E3B8 (src/levels/shared/L01_0031E3B8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0031DF08 */
typedef struct {
    u8 pad0[0x6C];
    f32 scale;
    u8 pad70[0x80];
} EffectRow_0031DF08;

typedef struct {
    u8 id;
    u8 color;
    u8 pad[238];
} ParticleColorRow_0031DF08;

extern EffectRow_0031DF08 weapon_table_l01_us[];
extern vu0_v4 D_L01_001E2A40_0031DF08;

typedef int Q_0031E3B8 __attribute__((mode(TI)));
typedef union { Q_0031E3B8 q; f32 f[4]; } Vec_0031E3B8;
typedef struct { u8 pad[0x16C]; u8 *colors; } Config_0031E3B8;
extern Config_0031E3B8 particle_type_textures_us[];
extern Vec_0031E3B8 hero_gravity_down_us[];
extern u8 item_weapon_rows_us[];

void arcing_shot_impact_burst_us(u8 *position, s32 unused, s32 flag, u8 *owner) {
    extern f32 func_0037E250(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern void func_003886E8(f32 *, void *, f32);
    extern u8 *func_L01_004633E8_0031DF08(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern f32 func_0037E2A8(void);
    extern void func_0037E4B8(f32 *, f32, f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_glow_us(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
    f32 velocity[4], at[4], smoke[4];
    s32 i;
    s32 j;
    s32 life;
    s32 color;
    f32 size, heading, angle;
    u8 *particle;
    u8 *smk;
    for (i = 0;i < 5; i++) {
        func_003886E8(velocity, hero_gravity_down_us, -(func_0037E250(0.1f, 1.5f) * (1.0f / 60.0f)));
        life = rand_range_signed(1.0f, 2.0f);
        size = func_0037E250(0.15f, 0.35f) * 210000.0f;
        at[0] = *(f32 *)(position) + rand_range_signed(0.0f, 0.1f);
        at[1] = *(f32 *)(position + 4) + rand_range_signed(0.0f, 0.1f);
        at[2] = *(f32 *)(position + 8) + rand_range_signed(0.0f, 0.1f);
        particle = func_L01_004633E8_0031DF08(&at, 0.0f, 1.0f, 1.01f, size, life, velocity, 0x7F101010, 0);
        if (particle) {
            u8 *v = particle + 0x20;
            *(s16 *)(particle + 0xA) = 90;
            particle[3] = 0x44;
            particle[9] = 0x44;
            *(f32 *)(v + 0x1C) = 5.0f;
            *(s32 *)(v + 4) = 3;
            v[0xA] = 0x30;
            v[0xB] = particle[0xA];
        }
    }
    color = 1;
    if (((ParticleColorRow_0031DF08 *)weapon_table_l01_us)[item_weapon_rows_us[0x7F]].color >= 4) {
        color = 3;
    }
    for (j = 0;j < 2; j++) {
        angle = func_0037E250(-0.9599310755729675f, -1.3962634f);
        heading = func_0037E2A8();
        func_0037E4B8(velocity, func_0037E250(0.0f, 0.5f) * (1.0f / 60.0f), heading, angle);
        vec_sub_ab(at, &D_L01_001E2A40_0031DF08, position);
        func_00388830(at, at, 0.3f);
        vec_add_ba(position, position, at);
        size = func_0037E250(50000.0f, 75000.0f);
        smoke[0] = *(f32 *)(position) + rand_range_signed(0.0f, 0.02f);
        smoke[1] = *(f32 *)(position + 4) + rand_range_signed(0.0f, 0.02f);
        smoke[2] = *(f32 *)(position + 8) + rand_range_signed(0.0f, 0.02f);
        if (flag) {
            smk = particle_spawn_glow_us(smoke, velocity, 0x78FFFFFF, 0x101E1E1E, size, 0.1f, func_0037E208(10, 20), 1, 1, -1, 1);
            if (smk) {
                smk[2] = particle_type_textures_us[0].colors[color];
            }
        } else {
            smk = particle_spawn_glow_us(smoke, velocity, 0x78FFFFFF, 0x101E1E1E, size, 0.1f, func_0037E208(25, 60), 1, 1, -1, 1);
            if (smk) {
                smk[2] = particle_type_textures_us[0].colors[color];
            }
        }
    }
}
/* localdecomp:end func_L01_0031DF08 */
