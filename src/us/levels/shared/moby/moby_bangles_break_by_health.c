#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L01_00452B20 */
extern CameraYawView game_camera_us;
extern u8 bangle_debris_update_us[];
extern f32 D_L01_001D7CB0_00452B20;
__asm__(".extern D_L01_001D7CB0_00452B20, 4");
/* Breaks bangles off a moby as its health falls, throwing each as a piece. On first use it marks
   which bangles can break from the health thresholds. Returns 1 if any broke. */
s32 moby_bangles_break_by_health_us(struct Moby *obj, MobyBangleBreakState *state, MobyHealth *health) {
    extern void moby_class_bangles(struct Moby *, s32 *, s32 *);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern u8 *debris_moby_spawn_us(struct Moby *, s32, s32, s32, void *, void *, vu0_v4 *, s32, f32, f32, s32, s32, s32);
    extern void level_sound_play_us(s32, s32, s32);
    vu0_v4 velocity;
    s32 mask, unused;
    s32 result = 0;
    if (state->previous == 0.0f && health->value != 0.0f) {
        s32 i;
        f32 v;
        u8 threshold;
        moby_class_bangles(obj, &mask, &unused);
        v = health->value;
        if (v < 0.0f) v = 0.0f;
        threshold = (s32)(v / health->maximum * 255.0f);
        for (i = 0; i < 15; i++) {
            s32 bit = 1 << i;
            if ((bit & mask) && state->thresholds[i] && state->thresholds[i] < threshold) {
                obj->bangles |= bit;
            }
        }
    }
    if (health->value < state->previous) {
        s32 i, bit;
        f32 v;
        u8 threshold;
        v = health->value;
        if (v < 0.0f) v = 0.0f;
        threshold = (s32)(v / health->maximum * 255.0f);
        for (bit = 1, i = 0; i < 15; i++, bit <<= 1) {
            if ((obj->bangles & bit) && threshold < state->thresholds[i]) {
                f32 angle, speed;
                struct Moby *piece;
                angle = angle_add_us(rand_range_signed_us(90.0f, 120.0f) * 0.0174532924f, game_camera_us.yaw);
                speed = rand_range_us(2.0f, 4.0f) * 0.01666666753590107f;
                velocity.x = fast_cos_us(angle) * speed;
                velocity.y = fast_sin_us(angle) * speed;
                velocity.z = 0.0f;
                velocity.z = rand_range_us(5.0f, 8.0f) * 0.01666666753590107f;
                piece = debris_moby_spawn_us(obj, 1, obj->oclass, i, &obj->position, &obj->rotation, &velocity, 255, D_L01_001D7CB0_00452B20, 15.0f, 180, 0, 128);
                if (piece) piece->update = bangle_debris_update_us;
                obj->bangles &= ~bit;
                if (!result) level_sound_play_us(7, 0, 0);
                result = 1;
            }
        }
    }
    state->previous = health->value;
    return result;
}
/* localdecomp:end func_L01_00452B20 */
