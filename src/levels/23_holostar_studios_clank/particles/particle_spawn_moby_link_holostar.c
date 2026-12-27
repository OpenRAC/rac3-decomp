#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    s32 color;
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    s32 unk_0C;
    vu0_v4 pos;
    vu0_v4 unk_20;
    void *target;
} MobyLinkParticle;

/* localdecomp:start func_L23_00449BD8 */
#include "vu0.h"
extern u8 *particle_alloc(s32);
extern void vec_scale(void *, void *, f32);
extern s32 moby_link_particle_life;

/* Spawns a type 0x1F particle that starts a quarter of the way from the target's position to
   `pos`, keeps `pos` and the target, and takes `color` as its color. */
void particle_spawn_moby_link_holostar(s32 color, vu0_v4 *pos, struct Moby *target) {
    MobyLinkParticle *particle;
    vu0_v4 start;
    vu0_v4 offsets[2], temp;

    start = *pos;
    particle = (MobyLinkParticle *)particle_alloc(0x1F);
    if (particle != 0) {
        vec_sub_ba(&temp, &start, &target->position);
        offsets[0] = offsets[1] = temp;
        vec_scale(offsets, offsets, 0.25f);
        vec_add_ba(&temp, &target->position, offsets);
        particle->pos = offsets[1] = temp;
        particle->unk_20 = start;
        particle->target = target;
        particle->unk_0C = color & 0xFFFFFF;
        particle->color = color;
        particle->unk_09 = 0x74;
        particle->unk_03 = 0x44;
        particle->unk_01 = 2;
        particle->unk_0A = (moby_link_particle_life * 5 + 2) / 6;
    }
}
/* localdecomp:end func_L23_00449BD8 */
