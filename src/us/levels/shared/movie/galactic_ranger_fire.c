#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_movie.h"
#include "structs/moby.h"
#include "structs/shared_movie_records.h"
/* localdecomp:start func_L01_003C93E0 */
#include "vu0.h"
extern u8 zero_vector_us_l01[8];
extern void moby_point_position_us(s32, s32, void *);
extern f32 rand_range_us(f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void galactic_ranger_shot_spawn(void *, void *, void *, u32, u32, u32, u32, f32, f32);
extern void particle_spawn_ember_us(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);

/* Fires from the torso at the point in pvars +0x4A0, limited to 25 degrees either side of the
   facing, and spawns a muzzle spark. A random draw against the owner's pvar +0x84 picks an
   accurate shot or one at a point jittered by up to 0.2 on each axis. */
void galactic_ranger_fire_us(struct Moby *o) {
    vu0_v4 a, b, c;
    struct ClassL01_003c93e0Vars *st;
    struct GalacticRangerFireOwnerVars *own;
    f32 r;

    st = o->pvar;
    own = o->parent->parent->pvar;
    b = st->unk_4A0;
    moby_point_position_us(st->unk_550, 0, &a);
    r = rand_range_us(0.0f, 1.0f);
    if (r <= own->unk_84) {
        f32 ang, h;
        vec_sub_ab(&c, &b, &a);
        ang = angle_sub_us(fast_atan2_us(c.x, c.y), angle_add_us(st->unk_518, o->rotation.z));
        h = fast_atan2_us(vec_length_xy_us(&c), c.z);
        if (0.4363323152065277f < ang) {
            ang = 0.4363323152065277f;
        } else if (ang < -0.4363323152065277f) {
            ang = -0.4363323152065277f;
        }
        dir_from_angles_us(&c, 1.0f, angle_add_us(angle_add_us(st->unk_518, o->rotation.z), ang), h);
        galactic_ranger_shot_spawn(o, &a, &c, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, own->damage, 0.6499999761581421f);
    } else {
        f32 ang, h;
        b.x += rand_range_signed_us(0.0f, 0.2f);
        b.y += rand_range_signed_us(0.0f, 0.2f);
        b.z += rand_range_signed_us(0.0f, 0.2f);
        vec_sub_ab(&c, &b, &a);
        ang = angle_sub_us(fast_atan2_us(c.x, c.y), angle_add_us(st->unk_518, o->rotation.z));
        h = fast_atan2_us(vec_length_xy_us(&c), c.z);
        if (0.4363323152065277f < ang) {
            ang = 0.4363323152065277f;
        } else if (ang < -0.4363323152065277f) {
            ang = -0.4363323152065277f;
        }
        dir_from_angles_us(&c, 1.0f, angle_add_us(angle_add_us(st->unk_518, o->rotation.z), ang), h);
        galactic_ranger_shot_spawn(o, &a, &c, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 0.0f, 0.6499999761581421f);
    }
    particle_spawn_ember_us(&a, zero_vector_us_l01, 0x14, 0x50, 0xFF1010, 0, rand_range_us(8.0f, 10.0f) * 0.25f * 210000.0f, 600.0f, 0.949999988079071f, 0.0f, 0.0f);
}
/* localdecomp:end func_L01_003C93E0 */
