#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0037E670 (src/levels/shared/L01_0037E620.c). */
#include "common.h"
#include "vu0.h"
extern u8 flux_scope_beam_start_us[8];


/* localdecomp:start func_L01_0037D568 */
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0xEE]; } FluxSparkWeaponRow;
typedef struct { u8 pad[0x160]; u8 *p160; u8 pad2[8]; u8 *p16C; } FluxSparkTextureTable;
extern u8 item_weapon_rows_us[];
extern FluxSparkWeaponRow weapon_table_l01_us[];
extern FluxSparkTextureTable particle_type_textures_us;
extern u8 flux_scope_beam_end_us[8];
extern u8 zero_vector_us_l01;
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_003886C0(void *, void *, void *, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

void flux_scope_beam_sparks_us(void) {
    f32 v[4];
    u32 colour;
    s32 i;
    s32 life;
    s32 spin;
    f32 s1;
    u8 *p;
    FluxSparkWeaponRow *row;
    FluxSparkWeaponRow *r;

    r = &weapon_table_l01_us[item_weapon_rows_us[0x6F]];
    colour = 0x40FF20;
    if (r->kind == 1)
        colour = 0x404040;
    if (r->kind == 2)
        colour = 0x4080FF;
    if (r->kind == 3)
        colour = 0x404040;
    if (r->kind >= 4)
        colour = 0x808080;
    for (i = 0x27; i >= 0; i--) {
        func_003886C0(v, flux_scope_beam_start_us, flux_scope_beam_end_us, func_0037E250(0.0f, 0.75f));
        life = (func_0037E208(10, 15));
        spin = func_0037E208(-5, 5);
        s1 = func_0037E250(0.125f, 0.5f) * 210000.0f;
        p = particle_spawn_sprite(v, &zero_vector_us_l01, life, colour, spin, 0x2F, 0, s1,
                              func_0037E250(0.35f, 0.75f) * 210000.0f, 0.0f, 0);
        if (p) {
            p[2] = particle_type_textures_us.p160[0];
            row = &weapon_table_l01_us[item_weapon_rows_us[0x6F]];
            if (row->kind == 1)
                p[2] = particle_type_textures_us.p16C[1];
            row = &weapon_table_l01_us[item_weapon_rows_us[0x6F]];
            if (row->kind == 2)
                p[2] = particle_type_textures_us.p160[0];
            row = &weapon_table_l01_us[item_weapon_rows_us[0x6F]];
            if (row->kind == 3)
                p[2] = particle_type_textures_us.p16C[3];
            if (weapon_table_l01_us[item_weapon_rows_us[0x6F]].kind >= 4)
                p[2] = particle_type_textures_us.p16C[3];
        }
    }
}
/* localdecomp:end func_L01_0037D568 */
