#include "names/us/frontbin.h"
#include "structs/frontbin_records.h"
#include "common.h"
#include "structs/globals_render.h"
#include "structs/collision_types.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_U_0037FF90 */
#include "vu0.h"
extern struct CameraViews camera_views_us[];
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(s32, s32, f32);
extern f32 camera_shake_roll_frequency_degrees_us;
__asm__(".extern D_U_001D57B4, 4");
extern s32 timer_tick(void *);
extern f32 angle_wrap_front(f32);
extern void quaternion_from_axis_sine(void *, void *, f32);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} CameraView2Unk50;

/* Applies one of a player's camera shakes for this frame and counts its timer down; the amplitude
   fades as the timer runs out. Mode 0 moves the camera along its third axis (up), mode 1 along
   its first (forward), and mode 2 rolls it about the first axis with a decaying sine. struct CameraTransform type
   6 cancels the shake. */
void camera_shake_apply_us(s32 player, CameraShake *shake, s32 mode) {
    vu0_v4 v;
    vu0_v4 matrix[3];
    struct CameraView2 *entry = (struct CameraView2 *)&camera_views_us[player];
    f32 ratio, cube, elapsed, fade, angle;
    if ((u8 *)entry->unk_50 && ((CameraView2Unk50 *)entry->unk_50)->unk_86 == 6) {
        shake->timer = 0;
        shake->duration = 0;
    } else if (shake->timer != 0) {
        if (shake->duration < shake->timer) shake->duration = shake->timer;
        timer_tick(&shake->timer);
        ratio = (f32)shake->timer / (f32)shake->duration;
        switch (mode) {
        case 0:
            shake->value = shake->strength * fast_cos(angle_wrap_front((f32)shake->timer * 2.0f)) * ratio * ratio;
            vec_set_length((s32)&v, (s32)((u8 *)entry + 0x3A0), shake->value);
            vec_add_ab(entry, entry, &v);
            break;
        case 1:
            shake->value = shake->strength * fast_cos(angle_wrap_front((f32)shake->timer * 2.0f)) * ratio * ratio;
            vec_set_length((s32)&v, (s32)((u8 *)entry + 0x380), shake->value);
            vec_add_ab(entry, entry, &v);
            break;
        case 2:
            cube = ratio * ratio * ratio;
            elapsed = (f32)(shake->duration - shake->timer) / 60.0f;
            fade = elapsed * 6.0f;
            angle = camera_shake_roll_frequency_degrees_us * 0.01745329238474369f;
            if (fade > 1.0f) fade = 1.0f;
            shake->value = shake->strength * fast_sin(angle_wrap_front(elapsed * angle - angle * 10.0f)) * cube * fade;
            quaternion_from_axis_sine(&v, (u8 *)entry + 0x380, shake->value);
            front_mat3_from_quat(&v, matrix);
            matrix_multiply((u8 *)entry + 0x380, matrix, (u8 *)entry + 0x380);
            break;
        }
    } else {
        shake->duration = 0;
    }
}
/* localdecomp:end func_U_0037FF90 */
