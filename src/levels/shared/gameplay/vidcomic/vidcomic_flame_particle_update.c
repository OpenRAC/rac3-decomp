#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern s32 frame_counter;
extern f32 fast_cos(f32);

/* declared by functions of L30_00350EF0.c, which this file was cut from */
extern u8 vidcomic_flame_trail_emitter;
extern void vidcomic_flame_particle_update(u8 *, u8 *);

/* localdecomp:start func_L30_003510C8 */
#include "vu0.h"
typedef struct {
    struct Moby *moby; /* 0x0 */
    void *data_valid;
    s16 total;
    u16 unk_0A;
    u8 unk_0C[4];
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
} VidcomicFlameData;
typedef struct {
    u8 unk_00[4];
    s32 color;
    u8 unk_08;
    u8 unk_09;
    s16 total;
    f32 unk_0C;
    vu0_v4 position;
    vu0_v4 unk_20;
    u8 unk_30[0x3C - 0x30];
    f32 unk_3C;
} VidcomicFlameParticle;

__asm__(".extern D_L30_001DD860, 4");
__asm__(".extern D_L30_001DD864, 4");
__asm__(".extern D_L30_001DD874, 4");
__asm__(".extern D_L30_001DD878, 4");
__asm__(".extern D_L30_001DD87C, 4");
__asm__(".extern D_L30_001DD880, 4");
__asm__(".extern D_L30_001DD884, 4");
__asm__(".extern D_L30_001DD890, 4");
__asm__(".extern D_L30_001DD898, 4");
__asm__(".extern D_L30_001DD8A0, 4");
__asm__(".extern D_L30_001DD8A4, 4");
__asm__(".extern D_L30_001DD8A8, 4");
__asm__(".extern D_L30_001DD8E0, 4");
__asm__(".extern D_L30_001DD8E4, 4");
__asm__(".extern D_L30_001DD8E8, 4");
__asm__(".extern D_L30_001DD8EC, 4");
extern f32 vidcomic_flame_trail_damage;
extern f32 vidcomic_flame_aim_spread;
extern f32 vidcomic_flame_damage_radius;
extern u32 vidcomic_flame_start_color;
extern u32 vidcomic_flame_end_color;
extern f32 vidcomic_flame_fade_ease;
extern f32 vidcomic_flame_gravity;
extern f32 vidcomic_flame_size;
extern f32 vidcomic_flame_spawn_radius;
extern f32 vidcomic_flame_speed_max;
extern f32 vidcomic_flame_speed_min;
extern f32 vidcomic_flame_trail_drift_scale;
extern f32 vidcomic_flame_trail_speed_end;
extern f32 vidcomic_flame_trail_speed_start;
extern f32 vidcomic_flame_trail_spawn_rate_start;
extern f32 vidcomic_flame_trail_spawn_rate_end;
extern s32 vidcomic_flame_trail_emitter_texture_index;
extern struct CollResult coll_result;
__asm__(".extern D_L30_001DF2C0, 16");
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);
extern VidcomicFlameParticle *particle_l30_spawn_custom(void *, void *, s32, s32);
extern s32 colour_lerp(f32, u32, u32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 angle;
} VidcomicFlameParticleUpdateVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 unk_02;
} VidcomicFlameParticleUpdateVidcomicFlameTrailEmitter;


/* Particle update callback for a flamethrower flame. It starts near the moby and flies roughly
   along the aim angle; now and then it tests for world collision and damages what it hits, and
   it leaves trailing particles behind as it goes. */
void vidcomic_flame_particle_update(u8 *particle, u8 *data) {
    VidcomicFlameParticle *flame = (VidcomicFlameParticle *)particle;
    VidcomicFlameData *flame_data = (VidcomicFlameData *)data;
    struct Moby *moby;
    VidcomicFlameParticleUpdateVars *vars;
    void *data_valid;
    f32 t;
    vu0_v4 *flame_pos;
    vu0_v4 next_pos;
    vu0_v4 velocity;

    if (flame_data == 0) return;
    moby = flame_data->moby;
    data_valid = flame_data->data_valid;
    vars = moby->pvar;
    if (moby == 0) return;
    if (data_valid == 0) return;
    if (flame_data->unk_0A & 1) {
        vu0_v4 off;
        f32 ang;
        f32 dir;
        f32 s;
        ang = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        flame->position = moby->position;
        off.x = fast_cos(ang) * vidcomic_flame_spawn_radius;
        off.z = fast_sin(ang) * vidcomic_flame_spawn_radius;
        off.y = 0.0f;
        vec_add_ba(&flame->position, &flame->position, &off);
        dir = angle_add(angle_wrap_front(rand_range(-vidcomic_flame_aim_spread, vidcomic_flame_aim_spread)), vars->angle);
        flame_data->unk_18 = rand_range(0.0f, 1.0f);
        s = rand_range(vidcomic_flame_speed_max, vidcomic_flame_speed_min);
        velocity.x = fast_cos(dir) * s;
        velocity.z = fast_sin(dir) * s;
        velocity.y = 0.0f;
        flame_data->unk_14 = velocity.z;
        flame_data->unk_10 = velocity.x;
        flame_data->total += (s32)(5.0f / s);
        flame->total = flame_data->total;
    }
    flame_pos = &flame->position;
    t = progress_ease_in(flame->total, flame_data->total, 0.0f);
    next_pos = *flame_pos;
    next_pos.x += flame_data->unk_10;
    next_pos.z += flame_data->unk_14;
    /* Each particle checks collision on one frame in 16, chosen by its address, to spread the
       cost. */
    if ((frame_counter & 0xF) == (((s32)flame >> 8) & 0xF) &&
        coll_line(flame_pos, &next_pos, 1, moby, 0) != 0 && coll_result.moby != 0) {
        qzero(&velocity);
        velocity.x = flame_data->unk_10;
        velocity.z = flame_data->unk_14;
        vidcomic_ball_damage((s32)flame_data->moby, (u8 *)&velocity, 0, -1, (s32)flame_pos, 0, vidcomic_flame_trail_damage, vidcomic_flame_damage_radius);
    }
    *(vu0_q *)&flame->position = *(vu0_q *)&next_pos;
    flame_data->unk_18 += lerp(vidcomic_flame_trail_spawn_rate_start, vidcomic_flame_trail_spawn_rate_end, t);
    if (flame_data->unk_18 >= 1.0f) {
        VidcomicFlameParticle *n;
        f32 ang;
        f32 s;
        ang = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        s = rand_range(0.0f, lerp(vidcomic_flame_trail_speed_start, vidcomic_flame_trail_speed_end, t));
        flame_data->unk_18 -= 1.0f;
        n = particle_l30_spawn_custom(moby, &vidcomic_flame_trail_emitter, rand_int(*(s16 *)&((VidcomicFlameParticleUpdateVidcomicFlameTrailEmitter *)(&vidcomic_flame_trail_emitter))->unk_02, *(s16 *)&vidcomic_flame_trail_emitter), vidcomic_flame_trail_emitter_texture_index);
        if (n != 0) {
            velocity.x = fast_cos(ang) * s;
            velocity.z = fast_sin(ang) * s;
            velocity.y = 0.0f;
            n->position.x = velocity.x + flame->position.x;
            n->position.y = flame->position.y;
            n->position.z = velocity.z + flame->position.z;
            n->unk_20.x = n->position.x;
            n->unk_20.y = n->position.y;
            n->unk_20.z = n->position.z;
            n->unk_3C = flame_data->unk_10 * vidcomic_flame_trail_drift_scale;
        }
    }
    flame_data->unk_14 += vidcomic_flame_gravity;
    flame->color = colour_lerp((f32)flame->total / (f32)flame_data->total, vidcomic_flame_end_color, vidcomic_flame_start_color);
    flame->color = (flame->color & 0xFFFFFF) + ((s32)(progress_ease_in(flame_data->total - flame->total, flame_data->total, vidcomic_flame_fade_ease) * 128.0f) << 24);
    flame->unk_08 = 0;
    flame->unk_0C = vidcomic_flame_size;
}
/* localdecomp:end func_L30_003510C8 */
