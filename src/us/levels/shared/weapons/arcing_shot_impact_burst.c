#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "vu0.h"
#include "pvars/shared_weapons.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0031DF08 */

typedef struct {
    u8 id;
    u8 color;
    u8 pad[238];
} ParticleColorRow;

extern struct WeaponRow weapon_table_l01_us[];
extern vu0_v4 D_L01_001E2A40_0031DF08;

extern Config particle_type_textures_us[];
extern ArcingShotImpactBurstView hero_gravity_down_us[];
extern u8 item_weapon_rows_us[];

/* Impact burst: five smoke puffs and two glows near position. It first moves the caller's
   position 0.3 toward the camera. flag picks the particle settings for a hit on a moby rather
   than on the world, and the glow color depends on the weapon's level. */
void arcing_shot_impact_burst_us(struct HoloPulseVars *position, s32 unused, s32 flag, u8 *owner) {
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern void vec_scale_us(f32 *, void *, f32);
    extern struct ArcingShotImpactParticle *func_L01_004633E8_0031DF08(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern f32 rand_angle_us(void);
    extern void dir_from_angles_us(f32 *, f32, f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 rand_int_us(s32, s32);
    extern struct Particle *particle_spawn_glow_us(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
    f32 velocity[4], at[4], smoke[4];
    s32 i;
    s32 j;
    s32 life;
    s32 color;
    f32 size, heading, angle;
    struct ArcingShotImpactParticle *particle;
    struct Particle *smk;
    for (i = 0;i < 5; i++) {
        vec_scale_us(velocity, hero_gravity_down_us, -(rand_range_us(0.1f, 1.5f) * (1.0f / 60.0f)));
        life = rand_range_signed_us(1.0f, 2.0f);
        size = rand_range_us(0.15f, 0.35f) * 210000.0f;
        at[0] = *(f32 *)(position) + rand_range_signed_us(0.0f, 0.1f);
        at[1] = position->previous_pos_0.y + rand_range_signed_us(0.0f, 0.1f);
        at[2] = position->previous_pos_0.z + rand_range_signed_us(0.0f, 0.1f);
        particle = func_L01_004633E8_0031DF08(&at, 0.0f, 1.0f, 1.01f, size, life, velocity, 0x7F101010, 0);
        if (particle) {
            struct ArcingShotImpactRecord *v = particle->unk_20;
            particle->unk_0A = 90;
            particle->unk_03 = 0x44;
            particle->unk_09 = 0x44;
            v->unk_1C = 5.0f;
            v->unk_04 = 3;
            v->unk_0A = 0x30;
            v->unk_0B = particle->unk_0A;
        }
    }
    color = 1;
    if (((ParticleColorRow *)weapon_table_l01_us)[item_weapon_rows_us[0x7F]].color >= 4) {
        color = 3;
    }
    for (j = 0;j < 2; j++) {
        angle = rand_range_us(-DEG_TO_RAD(55.0f), -DEG_TO_RAD(80.0f));
        heading = rand_angle_us();
        dir_from_angles_us(velocity, rand_range_us(0.0f, 0.5f) * (1.0f / 60.0f), heading, angle);
        vec_sub_ab(at, &D_L01_001E2A40_0031DF08, position);
        vec_set_length_us(at, at, 0.3f);
        vec_add_ba(position, position, at);
        size = rand_range_us(50000.0f, 75000.0f);
        smoke[0] = *(f32 *)(position) + rand_range_signed_us(0.0f, 0.02f);
        smoke[1] = position->previous_pos_0.y + rand_range_signed_us(0.0f, 0.02f);
        smoke[2] = position->previous_pos_0.z + rand_range_signed_us(0.0f, 0.02f);
        if (flag) {
            smk = particle_spawn_glow_us(smoke, velocity, 0x78FFFFFF, 0x101E1E1E, size, 0.1f, rand_int_us(10, 20), 1, 1, -1, 1);
            if (smk) {
                smk->texture = particle_type_textures_us[0].colors[color];
            }
        } else {
            smk = particle_spawn_glow_us(smoke, velocity, 0x78FFFFFF, 0x101E1E1E, size, 0.1f, rand_int_us(25, 60), 1, 1, -1, 1);
            if (smk) {
                smk->texture = particle_type_textures_us[0].colors[color];
            }
        }
    }
}
/* localdecomp:end func_L01_0031DF08 */
