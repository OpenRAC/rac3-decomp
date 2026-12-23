#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00347838 (src/levels/shared/L01_00344C70.c): its counts and rates are not
 * scaled for 50 Hz (no (n * 5 + 2) / 6, 0.00405555591f for 0.00584f, 0x15 for 0x11, 0x1E for 0x19). */
#include "vu0.h"

typedef struct {
    u8 a;
    u8 b;
    u8 pad[238];
} WeaponLevelRow;
extern u8 hero_us[];
extern void fe_func_0038CF68(void *out, void *in, f32 s);
typedef struct {
    vu0_v4 dir;
    void *owner;
    s32 flags;
    u8 b18, b19;
    u16 classid;
    f32 radius;
    s32 mode;
} MiniturretGloveVars;

/* localdecomp:start func_L01_00346EF0 */
extern WeaponLevelRow weapon_table_l01_us[];
typedef struct { u8 pad[0x70]; f32 f70; u8 rest[0x7C]; } Row_00347838;
extern vu0_v4 D_L01_001E2A40_00346EF0;
extern f32 zero_vector_us_l01;
extern u8 item_weapon_rows_us[];
extern void fe_func_003C5180(void *, void *, s32);
extern void blast_pieces_spawn_us(void *, void *, void *, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_003824E0(f32, f32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);
extern void fe_func_003D4D00(void *, s32, s32, void *, f32);
extern void particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);

void flux_shot_landing_us(u8 *m, void *pos) {
    vu0_v4 p;
    vu0_v4 dir;
    MiniturretGloveVars ray;
    u8 *vars = *(u8 **)(m + 0x68);
    vu0_v4 *pp;

    p = *(vu0_v4 *)pos;
    pp = &p;
    if ((item_weapon_rows_us[0x6F] + weapon_table_l01_us)->b != 0) {
        s32 i;
        u8 *hero;
        if ((item_weapon_rows_us[0x6F] + weapon_table_l01_us)->b > 2) {
            fe_func_003C5180(pp, &dir, 1);
            blast_pieces_spawn_us(m, &dir, pp, 0.0f, 0.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x1010001,
                              4.0f, 2.0f, 9.0f, 1.0f, 15.0f);
        }
        if ((item_weapon_rows_us[0x6F] + weapon_table_l01_us)->b == 1) {
            func_L01_0032FE90(pp, 0, 40, 20, 30, 40, 0, 0, 0.2f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000,
                              0xFF8F00, 0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        }
        if ((item_weapon_rows_us[0x6F] + weapon_table_l01_us)->b == 2) {
            func_L01_0032FE90(pp, 0, 40, 20, 30, 40, 0, 2, 0.3f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 0x10000, 0, 0x388EFF, 0xF7637F, 0xFF7F00, 0xFF2000,
                              0xFF8F00, 0x3064FF, 0x7FFFA060, 0x28FF007F, 0xFF647F, 0);
        }
        if ((item_weapon_rows_us[0x6F] + weapon_table_l01_us)->b == 3) {
            func_L01_0032FE90(pp, 0, 40, 20, 30, 40, 50, 2, 0.4f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x110000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                              0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        if ((item_weapon_rows_us[0x6F] + weapon_table_l01_us)->b > 3) {
            func_L01_0032FE90(pp, 0, 40, 20, 30, 40, 50, 2, 0.5f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x110000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                              0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        vec_sub_ba(&dir, &D_L01_001E2A40_00346EF0, m + 0x10);
        fe_func_0038CF68(&dir, &dir, fe_func_003824E0(0.1f, 0.2f));
        for (i = 0; i < 2; i++) {
            dir.x += fe_func_003824E0(-0.05f, 0.05f);
            dir.y += fe_func_003824E0(-0.05f, 0.05f);
            dir.z += fe_func_003824E0(-0.05f, 0.05f);
            particle_spawn_glare_us(&p, &dir, fe_func_00382498(25, 40), 0.00405555591f);
        }
        ray.flags = 0x1010000;
        ray.mode = 1;
        ray.owner = m;
        ray.radius = ((Row_00347838 *)weapon_table_l01_us)[item_weapon_rows_us[0x6F]].f70;
        *(vu0_q *)&ray.dir = *(vu0_q *)vars;
        fe_func_0038CF68(&ray, &ray, 1.0f);
        ray.dir.w = 5627.925f;
        ray.b18 = 3;
        ray.b19 = 2;
        ray.classid = *(u16 *)(m + 0xAA);
        hero = hero_us;
        fe_func_003D4D00(&p, 1, *(s32 *)(hero + 0x25C0), &ray, 2.0f);
    } else {
        s32 i;
        vec_sub_ba(&dir, &D_L01_001E2A40_00346EF0, &p);
        fe_func_0038CF68(&dir, &dir, fe_func_003824E0(0.075f, 0.15f));
        for (i = 0; i < 10; i++) {
            dir.x += fe_func_003824E0(-0.05f, 0.05f);
            dir.y += fe_func_003824E0(-0.05f, 0.05f);
            dir.z += fe_func_003824E0(-0.05f, 0.05f);
            particle_spawn_glare_us(&p, &dir, fe_func_00382498(25, 40), 0.00405555591f);
        }
        particle_spawn_sparkle(&p, 0x15, 5.25f, 0.1f, 0xBF408020, 2, 1, &zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(&p, 0x15, 3.75f, 0.1f, 0xBF40A020, 2, -1, &zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(&p, 0x15, 2.625f, 0.1f, 0xC0FFFFFF, 2, 1, &zero_vector_us_l01, 0.0f, 1);
        particle_spawn_sparkle(&p, 0x15, 1.875f, 0.1f, 0xB0FFFFFF, 2, -1, &zero_vector_us_l01, 0.0f, 1);
        particle_spawn_burst(&p, 0x1E, 1.08f, 0.84000003f, 0x46787878, 2, 2, &zero_vector_us_l01, 0, 2, 6, 1);
        particle_spawn_burst(&p, 0x1E, 2.0400002f, 0.84000003f, 0x46787878, 2, -1, &zero_vector_us_l01, 1, 2, 6, 1);
        particle_spawn_burst(&p, 0x1E, 2.4f, 1.8000001f, 0x2D787878, 2, 1, &zero_vector_us_l01, 1, 2, 6, 1);
    }
}
/* localdecomp:end func_L01_00346EF0 */
