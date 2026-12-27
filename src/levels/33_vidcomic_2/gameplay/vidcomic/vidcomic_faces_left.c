#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L33_003534E0 */
extern f32 angle_sub(f32 a, f32 b);
extern f32 vidcomic_blob_yaw_neg_x;
__asm__(".extern D_L33_001DD97C, 4");
extern f32 vidcomic_blob_yaw_pos_x;
__asm__(".extern D_L33_001DD980, 4");

/* Returns 1 if the moby's yaw is nearer the angle for facing -x (left) than the one for facing
   +x. */
s32 vidcomic_faces_left(struct Moby *moby) {
    f32 left_gap = fabs_asm(angle_sub(moby->rotation.z, vidcomic_blob_yaw_neg_x));
    f32 right_gap = fabs_asm(angle_sub(vidcomic_blob_yaw_pos_x, moby->rotation.z));
    return left_gap < right_gap;
}
/* localdecomp:end func_L33_003534E0 */

/* localdecomp:start func_L33_00353540 */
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

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 color;
    /* 0x08 */ s8 roll;
    /* 0x09 */ u8 pad9;
    /* 0x0A */ s16 frames_left;
    /* 0x0C */ f32 size;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} VidcomicBlobRisingParticle;
typedef struct {
    /* 0x00 */ u8 *owner;
    /* 0x04 */ s32 active;
    /* 0x08 */ s16 lifetime;
    /* 0x0A */ u16 flags;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 padD;
    /* 0x0E */ u16 roll_params;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 velocity_z;
    /* 0x18 */ s32 start_color;
    /* 0x1C */ s32 end_color;
} VidcomicBlobRisingData;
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
    vu0_v4 offset;

    if (data == 0) {
        return;
    }
    owner = data->owner;
    active = data->active;
    if (owner != 0 && active != 0) {
        roll_params = data->roll_params;
        roll_range = vidcomic_blob_rising_roll_range * (f32)data->lifetime * (f32)(roll_params >> 8) * 0.00390625f;
        base_roll = (f32)(roll_params & 0xFF);
        end_size = lerp(vidcomic_blob_rising_end_size_min, vidcomic_blob_rising_end_size_max, (f32)data->unk_0C * 0.00390625f);
        if (data->flags & 1) {
            one = 1.0f;
            angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
            radius = rand_range(0.0f, ((struct Moby *)owner)->bsphere.w * 0.00048828125f);
            offset.x = fast_cos(angle) * radius;
            offset.z = fast_sin(angle) * radius;
            offset.y = 0.0f;
            vec_add_ba(&particle->unk_10, owner + 0x10, &offset);
            particle->unk_14 += rand_range(-vidcomic_blob_rising_y_jitter, vidcomic_blob_rising_y_jitter);
            data->velocity_z = rand_range(0.0f, vidcomic_blob_rising_start_speed_z_max);
            data->start_color = colour_lerp(vidcomic_blob_rising_start_color_a, vidcomic_blob_rising_start_color_b, rand_range(0.0f, one));
            data->end_color = colour_lerp(vidcomic_blob_rising_end_color_a, vidcomic_blob_rising_end_color_b, rand_range(0.0f, one));
        }
        data->velocity_z += vidcomic_blob_rising_accel_z;
        end_roll = base_roll + roll_range;
        particle->unk_18 += data->velocity_z;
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
