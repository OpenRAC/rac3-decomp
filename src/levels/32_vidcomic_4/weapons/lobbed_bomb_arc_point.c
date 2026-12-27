#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_enemies_records.h"


/* localdecomp:start func_L32_003B41E8 */
void math_lerp_vec4(void *, void *, void *, f32);

/* Writes the point of the projectile's arc at *progress: a straight line from start to end plus
   a parabolic rise in y and z. If *progress is closer than min_step to previous_t it is first
   pushed that far away, clamped to 0..1. */
void lobbed_bomb_arc_point(struct Moby *moby, struct SteerRecord *out_pos, f32 previous_t, f32 min_step, f32 *progress) {
    struct LobbedBombVars *pvars;
    vu0_q start;
    vu0_q end;
    f32 t;

    pvars = moby->pvar;
    if (fabs_asm(*progress - previous_t) < min_step) {
        if (*progress < previous_t) {
            t = previous_t - min_step;
        } else {
            t = previous_t + min_step;
        }
        *progress = t;
        if (1.0f < t) {
            *progress = 1.0f;
        } else if (t < 0.0f) {
            *progress = 0.0f;
        }
    }
    start = *(vu0_q *)&pvars->unk_00;
    end = *(vu0_q *)&pvars->target_pos;
    math_lerp_vec4(out_pos, &start, &end, *progress);
    out_pos->unk_00.y = out_pos->unk_00.y + pvars->arc_height * 4.0f * *progress * (1.0f - *progress);
    out_pos->unk_00.z = out_pos->unk_00.z + pvars->arc_height * 8.0f * *progress * (1.0f - *progress);
}
/* localdecomp:end func_L32_003B41E8 */

/* localdecomp:start func_L32_003B4310 */
extern f32 lobbed_bomb_trail_length;
extern s32 lobbed_bomb_emitters_ready;
extern s32 lobbed_bomb_trail_blend;
extern s32 lobbed_bomb_trail_particle_max_life;
extern s32 lobbed_bomb_trail_particle_min_life;
extern f32 lobbed_bomb_trail_particle_rate;
extern s32 lobbed_bomb_trail_particle_texture;
extern s32 lobbed_bomb_burst_blend;
extern s32 lobbed_bomb_burst_max_life;
extern s32 lobbed_bomb_burst_min_life;
extern f32 lobbed_bomb_burst_rate;
extern s32 lobbed_bomb_burst_texture;
extern u8 lobbed_bomb_trail_emitter[] __attribute__((section(".sdata")));
extern u8 lobbed_bomb_burst_emitter[] __attribute__((section(".sdata")));
extern s32 rand_int(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void lobbed_bomb_trail_particle_update(u8 *, u8 *);
extern void lobbed_bomb_burst_particle_update(u8 *, u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} LobbedBombTrailEmitterData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} LobbedBombBurstEmitterData;



/* Initializes the projectile: resets progress and spin, picks one of two colors at random, hides
   and silences the moby, and sets up the two shared particle emitters the first time. */
void lobbed_bomb_init(struct Moby *moby) {
    f32 trail_time = lobbed_bomb_trail_length;
    struct LobbedBombL32Vars *pvars = moby->pvar;

    pvars->unk_34 = 0;
    pvars->trail_time = trail_time;
    pvars->unk_40 = rand_int(0, 1);
    pvars->unk_44 = 0;
    pvars->unk_48 = 0;
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
    moby_sounds_stop(moby, 1);
    if (lobbed_bomb_emitters_ready == 0) {
        lobbed_bomb_emitters_ready = 1;
        particle_emitter_init(lobbed_bomb_trail_emitter, lobbed_bomb_trail_particle_max_life, lobbed_bomb_trail_particle_min_life, lobbed_bomb_trail_particle_rate, lobbed_bomb_trail_particle_texture, lobbed_bomb_trail_particle_update);
        ((LobbedBombTrailEmitterData *)lobbed_bomb_trail_emitter)->unk_10 = lobbed_bomb_trail_blend;
        particle_emitter_init(lobbed_bomb_burst_emitter, lobbed_bomb_burst_max_life, lobbed_bomb_burst_min_life, lobbed_bomb_burst_rate, lobbed_bomb_burst_texture, lobbed_bomb_burst_particle_update);
        ((LobbedBombBurstEmitterData *)lobbed_bomb_burst_emitter)->unk_10 = lobbed_bomb_burst_blend;
    }
}
/* localdecomp:end func_L32_003B4310 */
