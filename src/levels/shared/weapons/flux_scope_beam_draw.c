#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/weapons/flux_scope_beam_draw.h"
#include "pvars/shared_gameplay.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0037E620 */
extern f32 angle_add(f32, f32);
extern u8 flux_scope_beam_start[8];
extern u8 flux_scope_beam_ring_settings[];
extern void fx_beam_rings(void *beam, void *numbers);

/* Draw callback for a Flux Rifle beam: advances its spin phase by one degree and draws the beam
   line from the shared start and end points and ring settings. */
void flux_scope_beam_draw(struct Moby *beam) {
    struct FluxScopeBeamVars *pvars = beam->pvar;

    pvars->spin_phase = angle_add(pvars->spin_phase, DEG_TO_RAD(1.0f));
    fx_beam_rings(flux_scope_beam_start, flux_scope_beam_ring_settings);
}
/* localdecomp:end func_L01_0037E620 */

/* localdecomp:start func_L01_0037E670 */
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern FluxSparkTextureTable particle_type_textures;
extern u8 flux_scope_beam_end[8];
extern u8 zero_vector;
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec3_lerp(void *, void *, void *, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Draw callback that scatters 40 sparks at random places along the Flux Rifle beam's line. Their
   color and particle texture follow the rifle's level. */
void flux_scope_beam_sparks(void) {
    f32 position[4];
    u32 colour;
    s32 i;
    s32 life;
    s32 spin;
    f32 start_size;
    struct Particle *particle;
    struct WeaponRow *weapon_row;
    struct WeaponRow *first_row;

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
        vec3_lerp(position, flux_scope_beam_start, flux_scope_beam_end, rand_range(0.0f, 0.75f));
        life = (rand_int(10, 15) * 5 + 2) / 6;
        spin = rand_int(-5, 5);
        start_size = rand_range(0.125f, 0.5f) * 210000.0f;
        particle = particle_spawn_sprite(position, &zero_vector, life, colour, spin, 0x2F, 0, start_size,
                              rand_range(0.35f, 0.75f) * 210000.0f, 0.0f, 0);
        if (particle) {
            particle->texture = particle_type_textures.unk_160[0];
            weapon_row = &weapon_table_l01[item_weapon_rows[0x6F]];
            if (weapon_row->level == 1)
                particle->texture = particle_type_textures.unk_16C[1];
            weapon_row = &weapon_table_l01[item_weapon_rows[0x6F]];
            if (weapon_row->level == 2)
                particle->texture = particle_type_textures.unk_160[0];
            weapon_row = &weapon_table_l01[item_weapon_rows[0x6F]];
            if (weapon_row->level == 3)
                particle->texture = particle_type_textures.unk_16C[3];
            if (weapon_table_l01[item_weapon_rows[0x6F]].level >= 4)
                particle->texture = particle_type_textures.unk_16C[3];
        }
    }
}
/* localdecomp:end func_L01_0037E670 */
