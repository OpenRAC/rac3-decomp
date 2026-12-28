#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00357B20 */
#include "vu0.h"


extern u8 D_L01_001E2A40_00357B20[];
extern u8 arcing_shot_weapon_row_us[];
extern u8 weapon_table_l01_us[];
extern WhipEmberTextureTable particle_type_textures_us;
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Throws three embers from position, fanned around the bearing towards the camera, with a texture
   picked by the Plasma Whip's level. */
void whip_link_hit_sparks_us(f32 *a0) {
    f32 d[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 angle;
    f32 r;
    f32 p;
    f32 t;
    s32 n;
    s32 life;
    s32 i;
    s32 k;
    s32 v;
    u8 *row;
    f32 size;
    struct Particle *e;

    vec_sub_ab(d, D_L01_001E2A40_00357B20, a0);
    angle = fast_atan2_us(d[0], d[1]);
    k = 0;
    row = weapon_table_l01_us + arcing_shot_weapon_row_us[0] * 0xF0;
    v = row[1];
    if (v != 0 && v != 1) {
        if (v == 2 || v == 3) {
            k = 1;
        } else {
            k = v >= 4;
        }
    }
    for (i = 0; i < 3; i++) {
        r = rand_range_us(0.1f, 3.5f);
        life = rand_int_us(7, 15);
        n = rand_range_signed_us(1.0f, 2.0f);
        size = rand_range_us(0.01f, 0.1f) * 210000.0f;
        p = rand_range_us(0.0f, DEG_TO_RAD(80.0f));
        t = angle_add_us(angle, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        dir_from_angles_us(vel, NTSC_FRAME_TIME * r, t, p);
        pos[0] = a0[0] + rand_range_signed_us(0.0f, 0.3f);
        pos[1] = a0[1] + rand_range_signed_us(0.0f, 0.3f);
        pos[2] = a0[2] + rand_range_signed_us(0.0f, 0.3f);
        e = particle_spawn_ember_us(pos, vel, life, 0x7F, 0x7F7F7F, n, size, 500.0f, 1.0f, 0.0f, 2.0f);
        if (e != 0) {
            e->texture = particle_type_textures_us.tbl[k];
        }
    }
}
/* localdecomp:end func_L01_00357B20 */
