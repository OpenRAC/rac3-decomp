#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "vu0.h"

/* localdecomp:start func_L01_0037E620 */
extern f32 angle_add(f32, f32);
extern u8 flux_scope_beam_start[8];
extern u8 flux_scope_beam_ring_settings[];
extern void fx_beam_rings(void *beam, void *numbers);

/* Draw callback for a Flux Rifle beam: advances its spin phase by one degree and draws the beam
   line from the shared start and end points and ring settings. */
void flux_scope_beam_draw(u8 *beam) {
    u8 *pvars = *(u8 **)(beam + 0x68);

    *(f32 *)(pvars + 0x30) = angle_add(*(f32 *)(pvars + 0x30), 0.017453292f);
    fx_beam_rings(flux_scope_beam_start, flux_scope_beam_ring_settings);
}
/* localdecomp:end func_L01_0037E620 */

/* localdecomp:start func_L01_0037E670 */
typedef struct { u8 pad_0; u8 level; u8 pad_2[0xEE]; } FluxSparkWeaponRow;
typedef struct { u8 pad[0x160]; u8 *p160; u8 pad2[8]; u8 *p16C; } FluxSparkTextureTable;
extern u8 item_weapon_rows[];
extern FluxSparkWeaponRow weapon_table_l01[];
extern FluxSparkTextureTable particle_type_textures;
extern u8 flux_scope_beam_end[8];
extern u8 zero_vector;
extern f32 func_L01_004439C0(f32, f32);
extern s32 func_L01_00443978(s32, s32);
extern void func_L01_0040E398(void *, void *, void *, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Draw callback that scatters 40 sparks at random places along the Flux Rifle beam's line. Their
   color and particle texture follow the rifle's level. */
void flux_scope_beam_sparks(void) {
    f32 position[4];
    u32 colour;
    s32 i;
    s32 life;
    s32 spin;
    f32 start_size;
    u8 *particle;
    FluxSparkWeaponRow *weapon_row;
    FluxSparkWeaponRow *first_row;

    first_row = &weapon_table_l01[item_weapon_rows[0x6F]];
    colour = 0x40FF20;
    if (first_row->level == 1)
        colour = 0x404040;
    if (first_row->level == 2)
        colour = 0x4080FF;
    if (first_row->level == 3)
        colour = 0x404040;
    if (first_row->level >= 4)
        colour = 0x808080;
    for (i = 0x27; i >= 0; i--) {
        func_L01_0040E398(position, flux_scope_beam_start, flux_scope_beam_end, func_L01_004439C0(0.0f, 0.75f));
        life = (func_L01_00443978(10, 15) * 5 + 2) / 6;
        spin = func_L01_00443978(-5, 5);
        start_size = func_L01_004439C0(0.125f, 0.5f) * 210000.0f;
        particle = particle_spawn_sprite(position, &zero_vector, life, colour, spin, 0x2F, 0, start_size,
                              func_L01_004439C0(0.35f, 0.75f) * 210000.0f, 0.0f, 0);
        if (particle) {
            particle[2] = particle_type_textures.p160[0];
            weapon_row = &weapon_table_l01[item_weapon_rows[0x6F]];
            if (weapon_row->level == 1)
                particle[2] = particle_type_textures.p16C[1];
            weapon_row = &weapon_table_l01[item_weapon_rows[0x6F]];
            if (weapon_row->level == 2)
                particle[2] = particle_type_textures.p160[0];
            weapon_row = &weapon_table_l01[item_weapon_rows[0x6F]];
            if (weapon_row->level == 3)
                particle[2] = particle_type_textures.p16C[3];
            if (weapon_table_l01[item_weapon_rows[0x6F]].level >= 4)
                particle[2] = particle_type_textures.p16C[3];
        }
    }
}
/* localdecomp:end func_L01_0037E670 */
