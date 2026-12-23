#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D2AA0 */
#include "vu0.h"
extern s32 frame_count_mp;
extern vu0_v4 game_camera;
extern void vec_copy_unless_flag_mp(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick_short(void *);
extern void particle_free(s32);

/* Updates a type 99 particle: damps and pulls its velocity, wobbles it every tenth tick, and
   fades it over the last part of its life, in dark or light gray depending on the fade length.
   Frees it when its lifetime ends. */
void particle_update_gray_wobble_mp(u8 *particle) {
    u8 *data = particle + 0x20;
    vu0_v4 wobble;
    f32 phase;
    f32 strength;

    vec_copy_unless_flag_mp(particle + 0x10, particle + 0x10);
    vec_scale(data, data, 0.9f);
    *(f32 *)(data + 8) -= *(f32 *)(data + 0xC);
    vec_add_ab(particle + 0x10, particle + 0x10, particle + 0x20);
    if (frame_count_mp % 10 == 0) {
        phase = angle_add(*(f32 *)(data + 0x1C), 1.0f);
        *(f32 *)(data + 0x1C) = phase;
        strength = fast_sin(phase) * 0.0075f;
        vec_set_length(&wobble, &game_camera, strength);
        vec_add_ab(particle + 0x20, particle + 0x20, &wobble);
    }
    if (*(s16 *)(data + 0x14) >= 160) {
        if (*(s16 *)(particle + 0xA) < *(s16 *)(data + 0x14)) {
            *(u32 *)(particle + 4) = ((s32)((f32)*(s16 *)(particle + 0xA) / (f32)*(s16 *)(data + 0x14) * 128.0f) << 24) | 0x353535;
        } else {
            *(u32 *)(particle + 4) = 0x9F353535;
        }
    } else {
        if (*(s16 *)(particle + 0xA) < *(s16 *)(data + 0x14)) {
            *(u32 *)(particle + 4) = ((s32)((f32)*(s16 *)(particle + 0xA) / (f32)*(s16 *)(data + 0x14) * 64.0f) << 24) | 0x909090;
        } else {
            *(u32 *)(particle + 4) = 0x40909090;
        }
    }
    particle[8] += data[0x16];
    if (timer_tick_short(particle + 0xA)) {
        particle_free((s32)particle);
    }
}
/* localdecomp:end func_L39_005D2AA0 */
