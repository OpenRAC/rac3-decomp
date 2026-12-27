#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_003586F8 */
#include "vu0.h"


extern u8 camera_position[];
extern u8 arcing_shot_weapon_row[];
extern u8 weapon_table_l01[];
extern WhipEmberTextureTable particle_type_textures;
extern f32 fast_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Throws three embers from position, fanned around the bearing towards the camera, with a
   texture picked by the Plasma Whip's level. */
void whip_link_hit_sparks(f32 *position) {
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 view_yaw;
    f32 speed;
    f32 elevation;
    f32 yaw;
    s32 n;
    s32 life;
    s32 i;
    s32 color_index;
    s32 level;
    u8 *weapon_row;
    f32 size;
    struct Particle *ember;

    vec_sub_ab(to_camera, camera_position, position);
    view_yaw = fast_atan2(to_camera[0], to_camera[1]);
    color_index = 0;
    weapon_row = weapon_table_l01 + arcing_shot_weapon_row[0] * 0xF0;
    level = weapon_row[1];
    if (level != 0 && level != 1) {
        if (level == 2 || level == 3) {
            color_index = 1;
        } else {
            color_index = level >= 4;
        }
    }
    for (i = 0; i < 3; i++) {
        speed = rand_range(0.1f, 3.5f);
        life = (rand_int(7, 15) * 5 + 2) / 6;
        n = rand_range_signed(1.0f, 2.0f);
        size = rand_range(0.01f, 0.1f) * 210000.0f;
        elevation = rand_range(0.0f, 1.3962634f);
        yaw = angle_add(view_yaw, rand_range_signed(0.0f, 1.3962634f));
        dir_from_angles(velocity, 0.020000001f * speed, yaw, elevation);
        pos[0] = position[0] + rand_range_signed(0.0f, 0.3f);
        pos[1] = position[1] + rand_range_signed(0.0f, 0.3f);
        pos[2] = position[2] + rand_range_signed(0.0f, 0.3f);
        ember = particle_spawn_ember(pos, velocity, life, 0x7F, 0x7F7F7F, n, size, 500.0f, 1.0f, 0.0f, 2.0f);
        if (ember != 0) {
            ember->texture = particle_type_textures.tbl[color_index];
        }
    }
}
/* localdecomp:end func_L01_003586F8 */
