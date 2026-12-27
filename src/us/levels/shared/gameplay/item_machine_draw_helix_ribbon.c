#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `item_machine_spawn_helix_sparks`: the particle fade rate is 0.0016 *
 * (25/30)^2 = 1/900 at 60 Hz.
 */
/* localdecomp:start func_L02_0039EBD8 */


extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 zero_vector_florana_us;
__asm__(".extern D_L02_001D66B0, 16");
extern u8 *particle_type_89_textures_florana_us[];

/*
 * Spawns a pair of particles at a random point of the machine's helix, one in the helix color and
 * a smaller pale one.
 */
void item_machine_spawn_helix_sparks_us(struct Moby *a0) {
    vu0_v4 pos;
    vu0_v4 v10;
    struct ItemMachineSpawnRecord *st;
    struct Particle *p;
    f32 r0;
    f32 base;
    f32 lin;
    f32 ang;
    f32 zup;
    f32 sz;
    s32 life;
    s32 color;
    s32 b5;
    s32 r;

    st = a0->pvar;
    r0 = rand_range_us(0.0f, st->progress);
    lin = st->helix_tighten * -0.79999995f + 0.9f;
    base = lin + (0.1f - lin) * r0;
    ang = rand_angle_us();
    zup = st->progress - 0.5f;
    if (zup < 0.0f) {
        zup = 0.0f;
    }
    *(vu0_q *)&v10 = 0;
    zup *= 3.0f;
    zup += r0 * 3.0f;
    v10.x = base * fast_sin_us(ang);
    v10.y = base * fast_cos_us(ang);
    v10.z = zup;
    pos = v10;
    vec_add_ab(&pos, &a0->position, &pos);
    life = rand_int_us(-10, 10) + 30;
    sz = rand_range_us(-0.1f, 0.1f) + 0.3f;
    color = st->blue << 16 | st->green << 8 | st->unk_14;
    b5 = 0;
    r = rand_below_us(2);
    p = particle_spawn_flame(&pos, &zero_vector_florana_us, life, color, r ? -1 : 1, 0x40, 0x20,
                          sz * 210000.0f, sz * 210000.0f, 0.0011111111f, 0);
    if (p != 0) {
        b5 = p->spin + 0x20;
        p->texture = *particle_type_89_textures_florana_us[0];
    }
    r = rand_below_us(2);
    p = particle_spawn_flame(&pos, &zero_vector_florana_us, life, 0xF7F7F7, r ? -1 : 1, 0x30, 0x30,
                          sz * 0.4f * 210000.0f, sz * 0.4f * 210000.0f, 0.0011111111f, 0);
    if (p != 0) {
        p->texture = *particle_type_89_textures_florana_us[0];
        p->spin = b5;
    }
}
/* localdecomp:end func_L02_0039EBD8 */
