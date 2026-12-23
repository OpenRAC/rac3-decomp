#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L33_0034FC00 */
extern f32 vidcomic_glob_trail_start_radius;
__asm__(".extern D_L33_001DD814, 4");
extern s32 vidcomic_glob_trail_color_a;
__asm__(".extern D_L33_001DD818, 4");
extern s32 vidcomic_glob_trail_color_b;
__asm__(".extern D_L33_001DD81C, 4");
extern f32 vidcomic_glob_trail_accel_range;
__asm__(".extern D_L33_001DD820, 4");
extern f32 vidcomic_glob_trail_roll_rate;
__asm__(".extern D_L33_001DD830, 4");
extern f32 vidcomic_glob_trail_size_max;
__asm__(".extern D_L33_001DD834, 4");
extern f32 vidcomic_glob_trail_size_min;
__asm__(".extern D_L33_001DD838, 4");
extern f32 vidcomic_glob_trail_speed;
__asm__(".extern D_L33_001DD844, 4");
extern f32 vidcomic_glob_trail_speed_x_scale;
__asm__(".extern D_L33_001DD848, 4");

typedef struct {
    u8 pad0[4];
    s32 color;
    s8 roll;
    u8 pad9;
    s16 frames_left;
    f32 scale;
    vu0_v4 pos;
} GlobTrailDrop;

typedef struct {
    u8 *owner;
    s32 active;
    s16 lifetime;
    u16 flags;
    u8 padC[2];
    u16 roll_params;
    f32 velocity_x;
    f32 velocity_z;
    u8 pad18[4];
    f32 accel_z;
} GlobTrailDropData;

/* Particle update for the drops trailing a flying glob: on the first frame starts at a random
   point of the glob with a velocity that does not point along the glob's motion, then falls,
   fades in alpha with age, rolls and shrinks. */
void vidcomic_glob_trail_particle_update(u8 *particle, u8 *particle_data) {
    extern void rand_direction(void *, f32, f32);
    extern f32 vec3_dot(void *, void *);
    extern void vec_split_along(void *, void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 lerp(f32, f32, f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 progress_ease_in(s32, s32, f32);
    extern f32 rand_range(f32, f32);
    GlobTrailDrop *drop = (GlobTrailDrop *)particle;
    GlobTrailDropData *data = (GlobTrailDropData *)particle_data;
    u8 *owner;
    u8 *owner_velocity;
    s32 active;
    f32 radius;
    f32 roll_range;
    f32 base_roll;
    vu0_v4 offset;
    vu0_v4 velocity;
    vu0_v4 across;
    vu0_v4 along;

    if (data == 0) {
        return;
    }
    owner = data->owner;
    active = data->active;
    if (owner == 0) {
        return;
    }
    if (active == 0) {
        return;
    }
    owner_velocity = *(u8 **)(owner + 0x68);
    if (data->flags & 1) {
        if (owner_velocity == 0) {
            drop->frames_left = 0;
            return;
        }
        radius = vidcomic_glob_trail_start_radius * *(f32 *)(owner + 0xC) * 0.0009765625f;
        rand_direction(&offset, radius, radius);
        *(vu0_q *)&velocity = *(vu0_q *)&offset;
        if (vec3_dot(&velocity, owner_velocity) < 0.0f) {
            vec_split_along(&velocity, owner_velocity, &along, &across);
            vec_scale(&along, &along, -1.0f);
            vec_add_ab(&velocity, &along, &across);
        }
        vec_add_ba(&drop->pos, &offset, owner + 0x10);
        velocity.x = velocity.x * vidcomic_glob_trail_speed_x_scale;
        vec_set_length(&velocity, &velocity, vidcomic_glob_trail_speed);
        data->velocity_z = velocity.z;
        data->velocity_x = velocity.x;
        data->accel_z = lerp(vidcomic_glob_trail_accel_range, -vidcomic_glob_trail_accel_range, velocity.z / vidcomic_glob_trail_speed * 0.5f + 0.5f);
        drop->color = colour_lerp(vidcomic_glob_trail_color_a, vidcomic_glob_trail_color_b, rand_range(0.0f, 1.0f));
        drop->scale = rand_range(vidcomic_glob_trail_size_min, vidcomic_glob_trail_size_max);
    }
    data->velocity_z += data->accel_z;
    drop->pos.x += data->velocity_x;
    drop->pos.z += data->velocity_z;
    drop->color = (drop->color & 0xFFFFFF) | ((s32)((f32)drop->frames_left / (f32)data->lifetime * 128.0f) << 24);
    roll_range = vidcomic_glob_trail_roll_rate * (f32)data->lifetime * (f32)(data->roll_params >> 8) * 0.00390625f;
    base_roll = (f32)(data->roll_params & 0xFF);
    drop->roll = (s32)lerp(base_roll, base_roll + (base_roll + roll_range), progress_ease_in(drop->frames_left, data->lifetime, 0.0f)) % 256;
    drop->scale = drop->scale * ((f32)drop->frames_left / (f32)(drop->frames_left + 1));
}
/* localdecomp:end func_L33_0034FC00 */

/* localdecomp:start func_L33_0034FEE8 */
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern void moby_set_state(void *, s32, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern s32 moby_play_sound(s32, s32, void *);
void vidcomic_glob_set_split(u8 *, f32, f32, s32, s32, s32, f32, f32, f32);
extern void vidcomic_debris_particle_update(u8 *, u8 *);
void vidcomic_glob_trail_particle_update(u8 *, u8 *);

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0034FEE8;

typedef struct {
    u8 obj[0x10];
    s32 val;
} GlobEmitter;

extern GlobEmitter vidcomic_glob_burst_emitter __attribute__((section(".sdata")));
extern GlobEmitter vidcomic_glob_trail_emitter __attribute__((section(".sdata")));
extern s32 vidcomic_glob_emitters_ready;
__asm__(".extern D_L33_001DD7D0, 4");
extern s32 D_L33_001DD7D4;
__asm__(".extern D_L33_001DD7D4, 4");
extern f32 vidcomic_glob_pitch_spread;
__asm__(".extern D_L33_001DD7DC, 4");
extern f32 vidcomic_glob_yaw_spread;
__asm__(".extern D_L33_001DD7E0, 4");
extern s32 vidcomic_glob_burst_max_life;
__asm__(".extern D_L33_001DD7F8, 4");
extern s32 vidcomic_glob_burst_min_life;
__asm__(".extern D_L33_001DD7FC, 4");
extern f32 vidcomic_glob_burst_rate;
__asm__(".extern D_L33_001DD80C, 4");
extern s32 vidcomic_glob_burst_texture;
__asm__(".extern D_L33_001DD810, 4");
extern s32 vidcomic_glob_trail_blend;
__asm__(".extern D_L33_001DD824, 4");
extern s32 vidcomic_glob_trail_max_life;
__asm__(".extern D_L33_001DD828, 4");
extern s32 vidcomic_glob_trail_min_life;
__asm__(".extern D_L33_001DD82C, 4");
extern f32 vidcomic_glob_trail_rate;
__asm__(".extern D_L33_001DD83C, 4");
extern s32 vidcomic_glob_trail_texture;
__asm__(".extern D_L33_001DD840, 4");

typedef struct {
    V_0034FEE8 src;
    u8 pad10[4];
    f32 gravity;
    s32 f18;
    void *owner;
    f32 radius;
    s32 sound_handle;
    f32 spin;
    u8 pad2C[0x10];
    s32 split_class;
} GlobVars;

typedef struct {
    u8 pad0[0x10];
    V_0034FEE8 pos;
    u8 pad20[3];
    u8 alpha;
    u8 *pclass;
    u8 pad28[4];
    f32 scale;
    u8 pad30[4];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    GlobVars *pvars;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xF0 - 0x9C];
    f32 rotX;
    f32 rotY;
    f32 rotZ;
} GlobMoby;

/* Spawns a glob (class 0x174B) at pos with the given velocity, owner, opacity, gravity, radius,
   size and spin; returns it or 0. A bouncy glob starts in state 2 with preset splitting,
   otherwise state 1, with a sound when asked. */
void *vidcomic_glob_spawn(void *position, void *velocity, void *owner, s32 bouncy, s32 play_sound, f32 opacity, f32 gravity, f32 radius, f32 size, f32 spin) {
    GlobMoby *glob;
    GlobVars *pvars;

    glob = (GlobMoby *)moby_spawn(0x174B, 0x80);
    if (glob == 0) {
        return 0;
    }
    moby_follow_parent((u8 *)glob, 0);
    glob->pos = *(V_0034FEE8 *)position;
    refresh_moby_spatial_bounds_from_basis(glob);
    glob->flags &= ~5;
    glob->rotX = angle_wrap_front(rand_range(-vidcomic_glob_pitch_spread, vidcomic_glob_pitch_spread));
    glob->rotY = angle_wrap_front(rand_range(0.0f, 6.2831855f));
    glob->rotZ = angle_wrap_front(rand_range(-vidcomic_glob_yaw_spread, vidcomic_glob_yaw_spread));
    glob->scale = size * *(f32 *)(glob->pclass + 0x24);
    glob->alpha = (s32)(opacity * 128.0f);
    if (glob->alpha < 0x7F) {
        glob->flags |= 8;
    }
    pvars = glob->pvars;
    *(vu0_q *)pvars = *(vu0_q *)velocity;
    pvars->gravity = gravity;
    pvars->f18 = D_L33_001DD7D4;
    pvars->owner = owner;
    pvars->radius = radius;
    pvars->sound_handle = -1;
    pvars->spin = spin;
    pvars->split_class = -1;
    glob->f98 = 0;
    moby_set_state(glob, 1, -1);
    if (vidcomic_glob_emitters_ready == 0) {
        particle_emitter_init(vidcomic_glob_burst_emitter.obj, vidcomic_glob_burst_max_life, vidcomic_glob_burst_min_life, vidcomic_glob_burst_rate, vidcomic_glob_burst_texture, (void *)vidcomic_debris_particle_update);
        particle_emitter_init(vidcomic_glob_trail_emitter.obj, vidcomic_glob_trail_max_life, vidcomic_glob_trail_min_life, vidcomic_glob_trail_rate, vidcomic_glob_trail_texture, (void *)vidcomic_glob_trail_particle_update);
        vidcomic_glob_emitters_ready = 1;
        vidcomic_glob_trail_emitter.val = vidcomic_glob_trail_blend;
    }
    if (bouncy) {
        vidcomic_glob_set_split((u8 *)glob, 0.5f, -0.008f, 3, 5, 0x174B, 0.4f, 0.3f, 0.7f);
        moby_set_state(glob, 2, -1);
    } else {
        if (play_sound) {
            moby_play_sound(0, 0, glob);
        }
        moby_set_state(glob, 1, -1);
    }
    return glob;
}
/* localdecomp:end func_L33_0034FEE8 */
