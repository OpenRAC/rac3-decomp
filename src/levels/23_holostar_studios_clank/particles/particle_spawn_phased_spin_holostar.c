#include "common.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/holostar_studios_clank_records.h"
#include "vu0.h"


extern struct ParticleSpawnPhasedRecord *particle_alloc(s32);
extern f32 rand_angle(void);
extern s32 rand_below(s32);
extern s32 phased_spin_start_color;
extern f32 phased_spin_start_size;
__asm__(".extern D_L23_001D7F50, 4");
__asm__(".extern D_L23_001D7F5C, 4");
extern u8 *phased_spin_textures_holostar __attribute__((section(".data")));

/* localdecomp:start func_L23_00456AA8 */
/* Spawns a type 0x7B particle at `position` with velocity `velocity` and size `size`, whose life
   is split into three phases of `phase1_frames`, `phase2_frames` and `phase3_frames` frames.
   Returns the particle or 0. */
struct ParticleSpawnPhasedRecord *particle_spawn_phased_spin_holostar(vu0_v4 *position, vu0_v4 *velocity, f32 size, s32 phase1_frames, s32 phase2_frames, s32 phase3_frames) {
    struct ParticleSpawnPhasedRecord *particle = particle_alloc(0x7B);
    struct ParticleSpawnPhasedRecord2 *data;
    if (particle) {
        data = &particle->unk_20;
        particle->unk_20 = *velocity;
        data->unk_18 = size * 210000.0f;
        data->phase1_frames = phase1_frames;
        data->phase2_frames = phase2_frames;
        data->phase3_frames = phase3_frames;
        data->unk_14 = 0;
        data->unk_12 = data->phase1_frames2 = data->phase1_frames;
        *(vu0_q *)&particle->unk_10 = *(vu0_q *)position;
        particle->unk_04 = phased_spin_start_color;
        particle->unk_01 = 0;
        particle->unk_09 = 0x44;
        particle->unk_03 = 0x48;
        particle->unk_08 = (s32)(rand_angle() * 256.0f);
        particle->unk_02 = phased_spin_textures_holostar[rand_below(2)];
        particle->unk_0A = phase1_frames + phase2_frames + phase3_frames + 4;
        particle->unk_0C = phased_spin_start_size;
    }
    return particle;
}
/* localdecomp:end func_L23_00456AA8 */
