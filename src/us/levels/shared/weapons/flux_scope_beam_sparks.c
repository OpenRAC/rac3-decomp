#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"
extern u8 flux_scope_beam_start_us[8];


/* localdecomp:start func_L01_0037D568 */
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern FluxSparkTextureTable particle_type_textures_us;
extern u8 flux_scope_beam_end_us[8];
extern u8 zero_vector_us_l01;
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Draw callback that scatters 40 sparks at random places along the Flux Rifle beam's line. Their
   color and particle texture follow the rifle's level. */
void flux_scope_beam_sparks_us(void) {
    f32 v[4];
    u32 colour;
    s32 i;
    s32 life;
    s32 spin;
    f32 s1;
    struct Particle *p;
    struct WeaponRow *row;
    struct WeaponRow *r;

    r = &weapon_table_l01_us[item_weapon_rows_us[0x6F]];
    colour = 0x40FF20;
    if (r->level == 1)
        colour = 0x404040;
    if (r->level == 2)
        colour = 0x4080FF;
    if (r->level == 3)
        colour = 0x404040;
    if (r->level >= 4)
        colour = 0x808080;
    for (i = 0x27; i >= 0; i--) {
        vec3_lerp_us(v, flux_scope_beam_start_us, flux_scope_beam_end_us, rand_range_us(0.0f, 0.75f));
        life = (rand_int_us(10, 15));
        spin = rand_int_us(-5, 5);
        s1 = rand_range_us(0.125f, 0.5f) * 210000.0f;
        p = particle_spawn_sprite_us(v, &zero_vector_us_l01, life, colour, spin, 0x2F, 0, s1,
                              rand_range_us(0.35f, 0.75f) * 210000.0f, 0.0f, 0);
        if (p) {
            p->texture = particle_type_textures_us.unk_160[0];
            row = &weapon_table_l01_us[item_weapon_rows_us[0x6F]];
            if (row->level == 1)
                p->texture = particle_type_textures_us.unk_16C[1];
            row = &weapon_table_l01_us[item_weapon_rows_us[0x6F]];
            if (row->level == 2)
                p->texture = particle_type_textures_us.unk_160[0];
            row = &weapon_table_l01_us[item_weapon_rows_us[0x6F]];
            if (row->level == 3)
                p->texture = particle_type_textures_us.unk_16C[3];
            if (weapon_table_l01_us[item_weapon_rows_us[0x6F]].level >= 4)
                p->texture = particle_type_textures_us.unk_16C[3];
        }
    }
}
/* localdecomp:end func_L01_0037D568 */
