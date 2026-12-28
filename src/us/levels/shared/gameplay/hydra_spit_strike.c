#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_00321580 */
#include "vu0.h"


extern s32 hydra_arc_count_us;
extern struct HydraArcEnds hydra_arc_ends_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern struct Hero hero_us;
extern HydraSpitStrikeCamera D_L01_001E2A40_00321580[];
extern u8 coll_result_us[];
extern void vec_set_length_us(f32 *, s32, f32);
extern s32 coll_line_us(void *, void *, s32, u8 *, s32);
extern f32 rand_range_us(f32, f32);
extern void dir_from_angles_us(f32 *, f32, f32, f32);
extern u8 hero_gravity_down_us[];
extern u8 *particle_type_textures_us[];
extern vu0_v4 coll_hit_point_us_l01;
__asm__(".extern D_L01_001DC980, 4");
/* Strike of the Spitting Hydra's spit arcs: for each arc end within 60 units whose line from the
   gun hits something, it deals the weapon's damage and throws smoke and embers there. */
void hydra_spit_strike_us(struct Moby *self) {
    extern f32 vec_distance_squared(void *, void *);
    extern struct HydraSpitStrikeParticle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 ball_damage_pushed(u8 *, f32 *, s32, s32, s32, s32, f32, f32, f32);
    extern f32 fast_atan2_us(f32, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern struct HydraSpitStrikeParticle *particle_spawn_ember_us(f32 *, f32 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    HydraSpitDamage hit;
    vu0_v4 delta;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    struct HydraArcEnds *end;
    struct WeaponRow *weapon;
    struct CollResult *cam;
    struct HydraSpitStrikeParticle *particle;
    struct HydraSpitStrikeRecord *vars;
    u8 *mob;
    s32 i;
    s32 j;
    s32 spin;
    f32 angle;
    f32 size;
    f32 speed;
    f32 elevation;

    for (i = 0; i < hydra_arc_count_us; i++) {
        end = &hydra_arc_ends_us[i];
        hit.owner = self;
        hit.flags = 0x410000;
        hit.damage = weapon_table_l01_us[item_weapon_rows_us[0x47]].damage;
        hit.enabled = 1;
        vec_sub_ba(hit.vector, end, &self->position);
        vec_set_length_us(hit.vector, (s32)hit.vector, 0.7f);
        hit.class_id = self->oclass;
        hit.vector[3] = 5627.9248046875f;
        hit.kind = 1;
        hit.subtype = 1;
        if (vec_distance_squared(&self->position, end) < 3600.0f &&
            coll_line_us(&self->position, end, 0, mob = (u8 *)hero_us.body_moby, (s32)&hit) != 0) {
            weapon = &weapon_table_l01_us[item_weapon_rows_us[0x47]];
            if (((struct WeaponRow *)weapon)->level >= 4) {
                ball_damage_pushed(self, end->radius, 0x410000, 0, 1, 0, 2.0f, weapon->damage, 0.0f);
            } else {
                ball_damage_pushed(self, end->radius, 0x410000, 0, 1, 0, 1.0f, weapon->damage, 0.0f);
            }
            vec_sub_ab(&delta, &D_L01_001E2A40_00321580, &coll_hit_point_us_l01);
            angle = fast_atan2_us(delta.x, delta.y);
            cam = (struct CollResult *)coll_result_us;
            for (j = 0; j < 20; j++) {
                vec_scale_us(velocity, hero_gravity_down_us, -(rand_range_us(0.2f, 3.0f) * NTSC_FRAME_TIME));
                spin = rand_range_signed_us(1.0f, 2.0f);
                size = rand_range_us(0.3f, 0.75f) * 210000.0f;
                position[0] = cam->pos.x + rand_range_signed_us(0.0f, 0.2f);
                position[1] = cam->pos.y + rand_range_signed_us(0.0f, 0.2f);
                position[2] = cam->pos.z + rand_range_signed_us(0.0f, 0.2f);
                particle = particle_spawn_smoke_us(position, 0.0f, 1.0f, 1.01f, size, spin, velocity, 0x7F202020, 0);
                if (particle != 0) {
                    particle->unk_03 = 0x44;
                    particle->unk_0A = 90;
                    vars = particle->unk_20;
                    particle->unk_09 = 0x44;
                    vars->unk_1C = 5.0f;
                    vars->unk_04 = 3;
                    vars->unk_0A = 0x30;
                    vars->unk_0B = particle->unk_0A;
                }
                speed = rand_range_us(1.0f, 2.0f);
                elevation = rand_range_us(0.0f, DEG_TO_RAD(80.0f));
                size = angle_add_us(angle, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
                dir_from_angles_us(velocity, speed * NTSC_FRAME_TIME, size, elevation);
                position[0] = cam->pos.x + rand_range_signed_us(0.0f, 0.1f);
                position[1] = cam->pos.y + rand_range_signed_us(0.0f, 0.1f);
                position[2] = cam->pos.z + rand_range_signed_us(0.0f, 0.1f);
                size = rand_range_us(0.25f, 0.7f) * 210000.0f;
                particle = particle_spawn_ember_us(position, velocity, 30, 127, 0x7FFF8040, spin, size, 500.0f, 1.0f, 0.0f, 0.0f);
                if (particle != 0) {
                    particle->unk_02 = particle_type_textures_us[0x61][6];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00321580 */
