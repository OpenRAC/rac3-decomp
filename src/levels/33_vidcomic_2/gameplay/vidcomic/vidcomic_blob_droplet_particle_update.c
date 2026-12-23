#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L33_003523C0 */
/* Caller aliases distinguish NTSC-U objects from other callers' same-name data. */
#include "vu0.h"
typedef struct {
    u8 pad0[0x60];
    f32 velocity_x;
    u8 pad64[4];
    f32 velocity_z;
    u8 pad6C[0x3C];
    s32 fA8;
} VidcomicBlobVars;

typedef struct {
    u8 pad0[0xC];
    f32 fC;
    u8 pad10[0x10];
    u8 state;
    u8 pad21[0x47];
    VidcomicBlobVars *vars;
    u8 pad6C[0x3E];
    s16 oclass;
} VidcomicBlobMoby;

typedef struct {
    u8 pad0[4];
    s32 color;
    s8 roll;
    u8 pad9;
    s16 frames_left;
    f32 size;
    vu0_v4 pos;
} VidcomicBlobDropletParticle;

typedef struct {
    VidcomicBlobMoby *owner;
    s32 active;
    s16 lifetime;
    u16 flags;
    s16 fC;
    u16 roll_params;
    f32 velocity_x;
    f32 velocity_z;
} VidcomicBlobDropletSource;

extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_color_between(s32, s32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern f32 vidcomic_blob_goo_burst_speed[2];
__asm__(".extern D_L33_001DDAE0, 8");
extern f32 vidcomic_blob_goo_burst_velocity_scale;
__asm__(".extern D_L33_001DD964, 4");
extern f32 vidcomic_blob_droplet_spawn_radius;
__asm__(".extern D_L33_001DDB98, 4");
extern f32 vidcomic_blob_droplet_hit_velocity_scale;
__asm__(".extern D_L33_001DDB9C, 4");
extern s32 vidcomic_blob_droplet_color_a;
__asm__(".extern D_L33_001DDBA0, 4");
extern s32 vidcomic_blob_droplet_color_b;
__asm__(".extern D_L33_001DDBA4, 4");
extern f32 vidcomic_blob_droplet_roll_rate;
__asm__(".extern D_L33_001DDBA8, 4");
extern f32 vidcomic_blob_droplet_size_max;
__asm__(".extern D_L33_001DDBAC, 4");
extern f32 D_L33_001DDBB0_003523C0;
__asm__(".extern D_L33_001DDBB0_003523C0, 4");
extern f32 vidcomic_blob_droplet_gravity;
__asm__(".extern D_L33_001DDBBC, 4");
extern f32 vidcomic_blob_droplet_speed_variation;
__asm__(".extern D_L33_001DDBC8, 4");
extern f32 vidcomic_blob_droplet_y_jitter;
__asm__(".extern D_L33_001DDBCC, 4");

/* Particle update for droplets coming off a splitting blob: on the first frame starts around its
   joint 2, taking the blob's motion when it is hit or dying or flying outward when it bursts;
   then falls, fades in with age, rolls and shrinks. */
void vidcomic_blob_droplet_particle_update(VidcomicBlobDropletParticle *particle, VidcomicBlobDropletSource *data) {
    vu0_v4 offset;
    vu0_v4 burst_velocity;
    VidcomicBlobMoby *owner;
    VidcomicBlobVars *pvars;
    s32 active;
    u16 roll_params;
    f32 base_roll;
    f32 end_roll;

    if (data == 0) return;
    owner = data->owner;
    pvars = owner->vars;
    active = data->active;
    if (owner == 0) return;
    if (active == 0) return;

    if (data->flags & 1) {
        f32 angle;
        f32 radius;
        u8 state;

        angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        radius = vidcomic_blob_droplet_spawn_radius * owner->fC * rand_range(0.0f, 1.0f) * 0.0009765625f;
        moby_point_position(owner, 2, &particle->pos);
        offset.x = fast_cos(angle) * radius;
        offset.z = fast_sin(angle) * radius;
        offset.y = 0.0f;
        vec_add_ab(&particle->pos, &particle->pos, &offset);
        particle->pos.y += rand_range(-vidcomic_blob_droplet_y_jitter, vidcomic_blob_droplet_y_jitter);
        state = owner->state;
        if (state == 2 || state == 4) {
            data->velocity_x = pvars->velocity_x * vidcomic_blob_droplet_hit_velocity_scale * rand_range(1.0f - vidcomic_blob_droplet_speed_variation, vidcomic_blob_droplet_speed_variation + 1.0f);
            data->velocity_z = pvars->velocity_z * vidcomic_blob_droplet_hit_velocity_scale * rand_range(1.0f - vidcomic_blob_droplet_speed_variation, vidcomic_blob_droplet_speed_variation + 1.0f);
        } else if (state == 0x42) {
            f32 k;
            vec_set_length(&burst_velocity, &offset, vidcomic_blob_goo_burst_speed[0x1761 - owner->oclass]
                * rand_range(1.0f - vidcomic_blob_droplet_speed_variation, vidcomic_blob_droplet_speed_variation + 1.0f));
            k = vidcomic_blob_goo_burst_velocity_scale;
            data->velocity_x = burst_velocity.x + k * pvars->velocity_x;
            data->velocity_z = burst_velocity.z + k * pvars->velocity_z;
        }
        if (pvars->fA8 == 0) {
            particle->color = rand_color_between(vidcomic_blob_droplet_color_a, vidcomic_blob_droplet_color_b);
        } else {
            particle->color = 0x80000000;
        }
        particle->size = rand_range(D_L33_001DDBB0_003523C0, vidcomic_blob_droplet_size_max);
    }

    data->velocity_z -= vidcomic_blob_droplet_gravity * ((f32)((data->fC & 0xFF00) >> 8) * 0.00390625f);
    particle->pos.x += data->velocity_x;
    particle->pos.z += data->velocity_z;
    particle->color = (particle->color & 0xFFFFFF) | ((s32)((f32)particle->frames_left * 128.0f / (f32)data->lifetime) << 24);
    roll_params = data->roll_params;
    base_roll = (f32)(roll_params & 0xFF);
    end_roll = base_roll + vidcomic_blob_droplet_roll_rate * (f32)data->lifetime * (f32)(roll_params >> 8) * 0.00390625f;
    particle->roll = (s32)lerp(base_roll, end_roll, progress_ease_in(particle->frames_left, data->lifetime, 0.0f)) % 256;
    particle->size = particle->size * ((f32)particle->frames_left / (f32)(particle->frames_left + 1));
}
/* localdecomp:end func_L33_003523C0 */
