#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern s32 frame_counter;
extern f32 fast_cos(f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_set_state(void *, s32, s32);

/* declared by functions of L30_00350EF0.c, which this file was cut from */
extern u8 vidcomic_flame_trail_emitter;
extern void vidcomic_flame_particle_update(u8 *, u8 *);

/* localdecomp:start func_L30_003510C8 */
#include "vu0.h"
typedef int q_003510C8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003510C8;
typedef struct {
    u8 p0[0x10];
    V_003510C8 pos;   /* 0x10 */
    u8 p20[0x68 - 0x20];
    u8 *vars;         /* 0x68 */
} VidcomicFlameMoby;
typedef struct {
    VidcomicFlameMoby *moby; /* 0x0 */
    void *p4;
    s16 h8;
    u16 hA;
    u8 pC[4];
    f32 f10;
    f32 f14;
    f32 f18;
} VidcomicFlameData;
typedef struct {
    u8 p0[4];
    s32 i4;
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    V_003510C8 v10;
    V_003510C8 v20;
    u8 p30[0x3C - 0x30];
    f32 f3C;
} VidcomicFlameParticle;
typedef struct { u8 p0[0x18]; void *hit; } VidcomicFlameCollResult;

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
extern VidcomicFlameCollResult coll_result;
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

/* Particle update callback for a flamethrower flame. It starts near the moby and flies roughly
   along the aim angle; now and then it tests for world collision and damages what it hits, and
   it leaves trailing particles behind as it goes. */
void vidcomic_flame_particle_update(u8 *particle, u8 *data) {
    VidcomicFlameParticle *flame = (VidcomicFlameParticle *)particle;
    VidcomicFlameData *flame_data = (VidcomicFlameData *)data;
    VidcomicFlameMoby *moby;
    u8 *vars;
    void *data_valid;
    f32 t;
    V_003510C8 *flame_pos;
    V_003510C8 next_pos;
    V_003510C8 velocity;

    if (flame_data == 0) return;
    moby = flame_data->moby;
    data_valid = flame_data->p4;
    vars = moby->vars;
    if (moby == 0) return;
    if (data_valid == 0) return;
    if (flame_data->hA & 1) {
        V_003510C8 off;
        f32 ang;
        f32 dir;
        f32 s;
        ang = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        *(q_003510C8 *)&flame->v10 = *(q_003510C8 *)&moby->pos;
        off.x = fast_cos(ang) * vidcomic_flame_spawn_radius;
        off.z = fast_sin(ang) * vidcomic_flame_spawn_radius;
        off.y = 0.0f;
        vec_add_ba(&flame->v10, &flame->v10, &off);
        dir = angle_add(angle_wrap_front(rand_range(-vidcomic_flame_aim_spread, vidcomic_flame_aim_spread)), *(f32 *)(vars + 0x18));
        flame_data->f18 = rand_range(0.0f, 1.0f);
        s = rand_range(vidcomic_flame_speed_max, vidcomic_flame_speed_min);
        velocity.x = fast_cos(dir) * s;
        velocity.z = fast_sin(dir) * s;
        velocity.y = 0.0f;
        flame_data->f14 = velocity.z;
        flame_data->f10 = velocity.x;
        flame_data->h8 += (s32)(5.0f / s);
        flame->hA = flame_data->h8;
    }
    flame_pos = &flame->v10;
    t = progress_ease_in(flame->hA, flame_data->h8, 0.0f);
    *(q_003510C8 *)&next_pos = *(q_003510C8 *)flame_pos;
    next_pos.x += flame_data->f10;
    next_pos.z += flame_data->f14;
    /* Each particle checks collision on one frame in 16, chosen by its address, to spread the
       cost. */
    if ((frame_counter & 0xF) == (((s32)flame >> 8) & 0xF) &&
        coll_line(flame_pos, &next_pos, 1, moby, 0) != 0 && coll_result.hit != 0) {
        qzero(&velocity);
        velocity.x = flame_data->f10;
        velocity.z = flame_data->f14;
        vidcomic_ball_damage((s32)flame_data->moby, (u8 *)&velocity, 0, -1, (s32)flame_pos, 0, vidcomic_flame_trail_damage, vidcomic_flame_damage_radius);
    }
    *(q_003510C8 *)&flame->v10 = *(q_003510C8 *)&next_pos;
    flame_data->f18 += lerp(vidcomic_flame_trail_spawn_rate_start, vidcomic_flame_trail_spawn_rate_end, t);
    if (flame_data->f18 >= 1.0f) {
        VidcomicFlameParticle *n;
        f32 ang;
        f32 s;
        ang = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        s = rand_range(0.0f, lerp(vidcomic_flame_trail_speed_start, vidcomic_flame_trail_speed_end, t));
        flame_data->f18 -= 1.0f;
        n = particle_l30_spawn_custom(moby, &vidcomic_flame_trail_emitter, rand_int(*(s16 *)(&vidcomic_flame_trail_emitter + 2), *(s16 *)&vidcomic_flame_trail_emitter), vidcomic_flame_trail_emitter_texture_index);
        if (n != 0) {
            velocity.x = fast_cos(ang) * s;
            velocity.z = fast_sin(ang) * s;
            velocity.y = 0.0f;
            n->v10.x = velocity.x + flame->v10.x;
            n->v10.y = flame->v10.y;
            n->v10.z = velocity.z + flame->v10.z;
            n->v20.x = n->v10.x;
            n->v20.y = n->v10.y;
            n->v20.z = n->v10.z;
            n->f3C = flame_data->f10 * vidcomic_flame_trail_drift_scale;
        }
    }
    flame_data->f14 += vidcomic_flame_gravity;
    flame->i4 = colour_lerp((f32)flame->hA / (f32)flame_data->h8, vidcomic_flame_end_color, vidcomic_flame_start_color);
    flame->i4 = (flame->i4 & 0xFFFFFF) + ((s32)(progress_ease_in(flame_data->h8 - flame->hA, flame_data->h8, vidcomic_flame_fade_ease) * 128.0f) << 24);
    flame->b8 = 0;
    flame->fC = vidcomic_flame_size;
}
/* localdecomp:end func_L30_003510C8 */
