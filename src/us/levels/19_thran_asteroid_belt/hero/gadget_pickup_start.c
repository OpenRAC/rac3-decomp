#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003D9B70 (src/levels/19_thran_asteroid_belt/L19_003D98E0.c): 8 -> 10; 50 -> 60 */
#include "vu0.h"
extern u8 hero_us[];
typedef struct { u8 pad[0x24]; s32 i24; u8 pad28[0x6C - 0x28]; s32 i6C; u8 pad70[6]; s16 h76; u8 pad78[0x94 - 0x78]; s32 i94; s16 h98; u8 pad9A[4]; s16 h9E; } GadgetPickupStreamStateUs;
extern GadgetPickupStreamStateUs sound_stream_state_us;
extern s32 D_L19_001DF05C_003D7638;
extern void moby_set_state(void *, s32, s32);
extern void gadget_pickup_start_us(u8 *);
extern void hero_anim_set(s32, s32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void hero_teleport(void *, void *, s32, s32);

/* localdecomp:start func_L19_003D7638 */
typedef int u128_t_3D9B70 __attribute__((mode(TI)));
extern u8 hero_us[];
extern u8 mirror_mode_enabled_us;
extern s32 D_L19_001DF05C_003D7638;
extern GadgetPickupStreamStateUs sound_stream_state_us;
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern void func_00385B60(s32);
extern void hero_restore_character(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void func_0039DAE0(s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Sets up a cutscene moby: places the camera and hero at positions around the moby, starts a
 * scripted camera and a hero anim, sets a global flag and a 60-frame counter, and moves the moby to
 * state 2. */
void gadget_pickup_start_us(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x68);
    f32 v[4];
    f32 w[4];
    f32 v2[4];
    f32 w2[4];
    u8 *h;

    a0[0x31] = 1;
    *(u16 *)(a0 + 0x34) &= 0xFFFE;
    *(f32 *)(a0 + 0x2C) = *(f32 *)(*(u8 **)(a0 + 0x24) + 0x24);
    v[0] = func_00388960(*(f32 *)(q + 0x10)) * 2.5f;
    v[1] = func_00388978(*(f32 *)(q + 0x10)) * 2.5f;
    v[2] = 0.0f;
    vec_add_ab(v, v, q);
    qzero(w);
    w[2] = func_00389380(*(f32 *)(q + 0x10), 3.1415927f);
    func_00385B60(10);
    h = hero_us;
    if (h[0x25E4] == 3) {
        hero_restore_character(0);
    }
    hero_teleport(v, w, 0x74, 0);
    v2[0] = func_00388960(*(f32 *)(q + 0x10)) * 1.25f;
    v2[1] = func_00388978(*(f32 *)(q + 0x10)) * 1.25f;
    v2[2] = 0.0f;
    v2[0] = v2[0] + func_00388960(func_00389380(*(f32 *)(q + 0x10), 1.5707964f)) * 4.0f;
    v2[1] = v2[1] + func_00388978(func_00389380(*(f32 *)(q + 0x10), 1.5707964f)) * 4.0f;
    vec_add_ab(v2, v2, q);
    v2[2] = v2[2] + 1.0f;
    qzero(w2);
    w2[2] = func_003893C8(*(f32 *)(q + 0x10), 1.5707964f);
    camera_scripted_set(0, v2, w2, 1, 0, 0);
    camera_scripted_set_position(0, v2);
    camera_scripted_set_angles(0, w2);
    *(u128_t_3D9B70 *)(a0 + 0x10) = *(u128_t_3D9B70 *)(h + 0x80);
    *(u128_t_3D9B70 *)(a0 + 0xF0) = *(u128_t_3D9B70 *)(h + 0x90);
    if (a0[0x43] != 1) {
        func_003BE4F0(a0, 1, 2, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled_us != 0) {
        *(u16 *)(a0 + 0x34) |= 0x8000;
    }
    h[0x25F0] = 1;
    D_L19_001DF05C_003D7638 = 1;
    *(s16 *)(q + 0x14) = 0x3C;
    if (sound_stream_state_us.i6C == 0) {
        if (sound_stream_state_us.i24 == -1 && sound_stream_state_us.i94 == 0) {
            func_0039DAE0(0xEB8, 0);
        }
    }
    moby_set_state(a0, 2, -1);
}
/* localdecomp:end func_L19_003D7638 */
