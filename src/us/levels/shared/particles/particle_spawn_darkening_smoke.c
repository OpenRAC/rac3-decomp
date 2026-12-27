#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_0046F808 */

extern struct WeaponRow weapon_table_l01_us[];
extern u8 lava_gun_weapon_row_us[];
extern u8 *darkening_smoke_textures_us[];
/* a later block of the file declares it u8; the casts here read the full word */
extern u8 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern Particle *particle_alloc(s32 type);

/*
 * A type 0x6D particle, the Lava struct WeaponRow stream's smoke: it starts orange (blue-shifted at V5) and
 * darkens, its size scale x 2.5.
 */
Particle *particle_spawn_darkening_smoke_us(vu0_v4 *position, vu0_v4 *velocity, f32 scale, s32 render) {
    Particle *particle = particle_alloc(0x6D);
    DarkeningSmokeData *data;

    if (particle != 0) {
        data = &particle->data.darkening_smoke;
        particle->position = *position;
        particle->blend = render;
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->spin = rand_below_us(0xFF);
        particle->timer = (rand_int_us(5, 0x32));
        data->velocity = *velocity;
        particle->size = scale * 210000.0f * 2.5f;
        if ((weapon_table_l01_us + lava_gun_weapon_row_us[0])->level >= 4) {
            data->alpha = rand_int_us(0xA0, 0xC0);
            particle->texture = *darkening_smoke_textures_us[0];
            particle->color = colour_lerp_us(0x803030, 0x7F7F7F, rand_range_us(0.0f, 0.5f)) | (data->alpha << 24);
        } else {
            data->alpha = rand_int_us(0x40, 0x80);
            particle->texture = *darkening_smoke_textures_us[0];
            particle->color = colour_lerp_us(0x103080, 0, rand_range_us(0.0f, 0.5f)) | (data->alpha << 24);
        }
    }
    return particle;
}
/* localdecomp:end func_L01_0046F808 */
