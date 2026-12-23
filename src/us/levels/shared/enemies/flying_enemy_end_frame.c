#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_003A5030 (src/levels/shared/L02_003A5030.c) */
/* localdecomp:start func_L02_003A3110 */
extern s32 func_00388398(void *);
extern s32 func_003883C8(void *);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void moby_bank_to_velocity_us(void *, void *, f32);
extern u8 camera_transform_florana_us[];
extern f32 flying_enemy_bob_amplitude_us, flying_enemy_bob_step_degrees_us;
__asm__(".extern D_L02_001DDD64, 4");
__asm__(".extern D_L02_001DDD68, 4");

void flying_enemy_end_frame_us(u8 *a0)
{
    u8 *p = *(u8 **)(a0 + 0x68);
    u16 value;

    func_00388398(p + 0x2D0);
    func_003883C8(p + 0x2D4);
    value = *(u16 *)(a0 + 0x96);
    if (value <= 0xFFFEu) {
        *(u16 *)(a0 + 0x96) = value + 1;
    }
    joint_layer_target_scale_by_flag_us(a0, p + 0x240, 1, 1, 2.5f);
    if (a0[0x31] != 0) {
        if (vec_distance_squared(camera_transform_florana_us, a0 + 0x10) < 576.0f) {
            moby_ground_probe(a0);
            a0[0x6F] = 0x16;
        }
    }
    moby_bob(a0, p + 0x308, p + 0x30C, flying_enemy_bob_amplitude_us, flying_enemy_bob_step_degrees_us * 0.017453292f * 0.0166666675f, -1.0f);
    moby_bank_to_velocity_us(a0, p + 0x110, *(f32 *)(p + 0x124));
}
/* localdecomp:end func_L02_003A3110 */
