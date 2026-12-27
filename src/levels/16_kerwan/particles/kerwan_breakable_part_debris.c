#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L16_003E2B18 */

void kerwan_breakable_pieces_throw(struct Moby *, vu0_q *, s32);

/* Throws pieces from one of three fixed offsets on the moby, chosen by an index from 1 to 3. */
void kerwan_breakable_part_debris(void *moby, s32 index) {
    vu0_v4 point;
    vu0_v4 offsets[3];

    *(vu0_q *)&offsets[0] = 0;
    *(vu0_q *)&offsets[1] = 0;
    *(vu0_q *)&offsets[2] = 0;
    offsets[0].x = 0.799f;
    offsets[0].y = -0.011f;
    offsets[0].z = 1.179f;
    offsets[1].x = -0.852f;
    offsets[1].y = -0.001f;
    offsets[1].z = 1.174f;
    offsets[2].x = -0.147f;
    offsets[2].y = 0.009f;
    offsets[2].z = 1.185f;
    if (index == 1) {
        vec_add_ba(&point, &((struct Moby *)moby)->position, &offsets[0]);
    }
    if (index == 2) {
        vec_add_ba(&point, &((struct Moby *)moby)->position, &offsets[1]);
    }
    if (index == 3) {
        vec_add_ba(&point, &((struct Moby *)moby)->position, &offsets[2]);
    }
    kerwan_breakable_pieces_throw(moby, (vu0_q *)&point, 7);
}
/* localdecomp:end func_L16_003E2B18 */

/* localdecomp:start func_L16_003E2C28 */

void kerwan_breakable_flutter_pieces_throw(struct Moby *, vu0_q *, s32, s32, s32, s32, s32, f32, f32);

/* Throws the given number of pieces of kinds 0x68 and 0x69 from half a unit above a point. */
void kerwan_breakable_pieces_throw(struct Moby *moby, vu0_q *point, s32 count) {
    vu0_q raised;
    f32 *fp;

    raised = *point;
    fp = (f32 *)&raised;
    fp[2] = fp[2] + 0.5f;
    kerwan_breakable_flutter_pieces_throw(moby, &raised, 0x68, 0x69, count, 0, 2, 1.0f, 0.6f);
}
/* localdecomp:end func_L16_003E2C28 */

/* localdecomp:start func_L16_003E2C88 */
#include "vu0.h"


extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *kerwan_particle_texture_lists[];

/* Spawns two dust or smoke sprites drifting upward from the point's x and y, at 1.179 above the
   object's height. */
void kerwan_breakable_dust(struct Moby *moby, vu0_q *point)
{
    f32 velocity[4];
    f32 pos[4];
    s32 i;
    f32 f20;
    s32 a2;
    struct Particle *particle;

    *(vu0_q *)pos = *point;
    pos[2] = moby->position.z + 1.179f;
    for (i = 1; i >= 0; i--) {
        vec_random_direction_length(velocity, 0.040000003f, 0.07000001f);
        f20 = fabs_asm(velocity[2]);
        velocity[2] = f20 + rand_range(1.0f, 2.5f) * 0.020000001f;
        f20 = rand_range(0.08f, 0.14f);
        a2 = (rand_int(0x5A, 0x96) * 5 + 2) / 6;
        particle = particle_spawn_sprite(pos, velocity, a2, 0x827770, -1, 0x7F, 0x7F, f20 * 210000.0f, f20 * 210000.0f, 0.0038400004f, 0);
        if (particle != 0) {
            particle->texture = kerwan_particle_texture_lists[0x61][rand_below(3) + 0xA];
            particle->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L16_003E2C88 */

/* localdecomp:start func_L16_003E2E30 */
extern u8 particle_type_texture_lists[];
extern s32 D_001DF3C0_sda;
__asm__(".extern D_001DF3C0_sda, 4");
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *unk_10;
} KerwanBreakablePartDebrisData;

typedef struct {
    /* 0x000 */ u8 pad_00[0x184];
    /* 0x184 */ u8 *unk_184;
} ParticleTypeTextureListsData;


/* Spawns one large spinning sprite and twenty small ones with random upward velocities at the
   point, 1.179 above the object's height. */
void kerwan_breakable_sparks(struct Moby *moby, vu0_q *point) {
    f32 velocity[4];
    vu0_v4 pos;
    struct Particle *particle;
    s32 i;

    *(vu0_q *)&pos = *point;
    pos.z = moby->position.z + 1.179f;
    vec_random_direction_length(velocity, 0.0300000012f, 0.0500000045f);
    velocity[2] = fabs_asm(velocity[2]) + rand_range(0.7f, 1.5f) * 0.020000001f;
    particle = particle_spawn_spinning_sprite(&pos, velocity, (rand_int(0x5A, 0x96) * 5 + 2) / 6, -1, D_001DF3C0_sda,
                          D_001DF3C0_sda & 0xFFFFFF, 16800.0f, 16800.0f, 5.6f, 0);
    if (particle != 0) {
        particle->texture = (((ParticleTypeTextureListsData *)particle_type_texture_lists)->unk_184)[rand_below(3) + 0xA];
        particle->blend = 0x44;
    }
    for (i = 0; i < 20; i++) {
        struct Particle *spark;

        vec_random_direction_length(velocity, 0.004f, 0.007f);
        velocity[2] = fabs_asm(velocity[2]) + rand_range(0.3f, 1.1f) * 0.020000001f;
        spark = particle_spawn_spinning_sprite(&pos, velocity, 0x32, -1, D_001DF3C0_sda, D_001DF3C0_sda & 0xFFFFFF, 25200.0f, 48300.0f,
                              0.0f, 0);
        if (spark != 0) {
            KerwanBreakablePartDebrisData *g = particle_type_texture_lists;

            spark->texture = *g->unk_10;
            spark->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L16_003E2E30 */

/* localdecomp:start func_L16_003E3068 */
extern void kerwan_breakable_part_debris(void *, s32);

/* Removes one breakable part: clears its bit in the moby's part mask, lowers the remaining part
   count and throws pieces for it. */
void kerwan_breakable_part_remove(struct Moby *moby, int part)
{
    moby->bangles &= ~(1 << part);
    ((u16 *)moby->pvar)[0x36 / 2]--;
    kerwan_breakable_part_debris(moby, part);
}
/* localdecomp:end func_L16_003E3068 */
