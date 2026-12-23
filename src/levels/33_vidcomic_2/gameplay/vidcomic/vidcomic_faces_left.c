#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L33_003534E0 */
extern f32 angle_sub(f32 a, f32 b);
extern f32 vidcomic_blob_yaw_neg_x;
__asm__(".extern D_L33_001DD97C, 4");
extern f32 vidcomic_blob_yaw_pos_x;
__asm__(".extern D_L33_001DD980, 4");

/* Returns 1 if the moby's yaw is nearer the angle for facing -x (left) than the one for facing
   +x. */
s32 vidcomic_faces_left(u8 *moby) {
    f32 left_gap = fabs_asm(angle_sub(*(f32 *)(moby + 0xF8), vidcomic_blob_yaw_neg_x));
    f32 right_gap = fabs_asm(angle_sub(vidcomic_blob_yaw_pos_x, *(f32 *)(moby + 0xF8)));
    return left_gap < right_gap;
}
/* localdecomp:end func_L33_003534E0 */

/* localdecomp:start func_L33_00353540 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00353540;
extern f32 vidcomic_blob_rising_roll_range;
__asm__(".extern D_L33_001DDBF4, 4");
extern f32 vidcomic_blob_rising_end_size_max;
__asm__(".extern D_L33_001DDBF8, 4");
extern f32 vidcomic_blob_rising_end_size_min;
__asm__(".extern D_L33_001DDBFC, 4");
extern f32 vidcomic_blob_rising_start_size;
__asm__(".extern D_L33_001DDC00, 4");
extern f32 vidcomic_blob_rising_start_speed_z_max;
__asm__(".extern D_L33_001DDC08, 4");
extern f32 vidcomic_blob_rising_y_jitter;
__asm__(".extern D_L33_001DDC10, 4");
extern f32 vidcomic_blob_rising_accel_z;
__asm__(".extern D_L33_001DDBE4, 4");
extern f32 vidcomic_blob_rising_fade_ease;
__asm__(".extern D_L33_001DDBD0, 4");
extern s32 vidcomic_blob_rising_start_color_a;
__asm__(".extern D_L33_001DDBE0, 4");
extern s32 vidcomic_blob_rising_start_color_b;
__asm__(".extern D_L33_001DDBDC, 4");
extern s32 vidcomic_blob_rising_end_color_a;
__asm__(".extern D_L33_001DDBD8, 4");
extern s32 vidcomic_blob_rising_end_color_b;
__asm__(".extern D_L33_001DDBD4, 4");

typedef struct { s32 f0, color; s8 roll; u8 pad9; s16 frames_left; f32 size, f10, f14, f18, f1C; } VidcomicBlobRisingParticle;
typedef struct { u8 *owner; s32 f4; s16 lifetime; u16 flags; u8 fC, padD; u16 roll_params; s32 f10; f32 velocity_z; s32 start_color, end_color; } VidcomicBlobRisingData;
/* Particle update for a rising particle around the owner (used by the effect a blob shows after
   a class 0x173F hit): starts on a random point of a disc, accelerates along z and animates
   size, color, alpha and roll. */
void vidcomic_blob_rising_particle_update(VidcomicBlobRisingParticle *particle, VidcomicBlobRisingData *data) {
    extern f32 rand_range(f32, f32);
    extern f32 angle_wrap_front(f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 lerp(f32, f32, f32);
    extern f32 progress_ease_in(f32, s32, s32);
    u8 *owner;
    s32 active;
    u16 roll_params;
    f32 one, roll_range, base_roll, end_size, end_roll, progress, angle, radius;
    V_00353540 offset;

    if (data == 0) {
        return;
    }
    owner = data->owner;
    active = data->f4;
    if (owner != 0 && active != 0) {
        roll_params = data->roll_params;
        roll_range = vidcomic_blob_rising_roll_range * (f32)data->lifetime * (f32)(roll_params >> 8) * 0.00390625f;
        base_roll = (f32)(roll_params & 0xFF);
        end_size = lerp(vidcomic_blob_rising_end_size_min, vidcomic_blob_rising_end_size_max, (f32)data->fC * 0.00390625f);
        if (data->flags & 1) {
            one = 1.0f;
            angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
            radius = rand_range(0.0f, *(f32 *)(owner + 0xC) * 0.00048828125f);
            offset.x = fast_cos(angle) * radius;
            offset.z = fast_sin(angle) * radius;
            offset.y = 0.0f;
            vec_add_ba(&particle->f10, owner + 0x10, &offset);
            particle->f14 += rand_range(-vidcomic_blob_rising_y_jitter, vidcomic_blob_rising_y_jitter);
            data->velocity_z = rand_range(0.0f, vidcomic_blob_rising_start_speed_z_max);
            data->start_color = colour_lerp(vidcomic_blob_rising_start_color_a, vidcomic_blob_rising_start_color_b, rand_range(0.0f, one));
            data->end_color = colour_lerp(vidcomic_blob_rising_end_color_a, vidcomic_blob_rising_end_color_b, rand_range(0.0f, one));
        }
        data->velocity_z += vidcomic_blob_rising_accel_z;
        end_roll = base_roll + roll_range;
        particle->f18 += data->velocity_z;
        progress = progress_ease_in(0.0f, particle->frames_left, data->lifetime);
        particle->size = lerp(vidcomic_blob_rising_start_size, end_size, progress);
        progress = progress_ease_in(0.0f, particle->frames_left, data->lifetime);
        particle->color = colour_lerp(data->start_color, data->end_color, progress);
        progress = progress_ease_in(vidcomic_blob_rising_fade_ease, data->lifetime - particle->frames_left, data->lifetime);
        particle->color = (particle->color & 0xFFFFFF) + ((s32)(progress * 128.0f) << 24);
        progress = progress_ease_in(0.0f, particle->frames_left, data->lifetime);
        particle->roll = (s32)lerp(base_roll, end_roll, progress) % 256;
    }
}
/* localdecomp:end func_L33_00353540 */
