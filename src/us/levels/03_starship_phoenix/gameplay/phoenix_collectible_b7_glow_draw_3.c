#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003C6388 (src/levels/03_starship_phoenix/L03_003C5E10.c): 8 -> 10; 50 -> 60 */
#include "vu0.h"

/* localdecomp:start func_L03_003C4508 */
typedef int u128_t __attribute__((mode(TI)));
#include "structs/phoenix_class.h"
extern u8 hero_us[];
extern u8 mirror_mode_enabled_us;
extern s32 phoenix_collectible_pickup_active_us;
extern void func_003C26C8(void *);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern void func_00385B60(s32);
extern void hero_restore_character(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void func_0039FE80(s32, s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void func_0039DAE0(s32, s32);
extern void func_0039C710(void);

/* Starts a scripted scene at the moby: places the hero and camera around the moby's angle, plays a
 * sound, sets the hero animation, sets hero state 0x74, and sets the moby to state 2 with a 60
 * frame timer; may call func_0039DAE0 or func_0039C710 on save-data conditions. */
void phoenix_collectible_b7_pickup_start_us(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x68);
    f32 v[4];
    f32 w[4];
    f32 v2[4];
    f32 w2[4];
    u8 *h;
    *(s32 *)(a0 + 0x98) = 0;
    func_003C26C8(a0);
    v[0] = func_00388960(*(f32 *)(q + 0x2C)) * 2.5f;
    v[1] = func_00388978(*(f32 *)(q + 0x2C)) * 2.5f;
    v[2] = 0.0f;
    vec_add_ab(v, v, q + 0x20);
    qzero(w);
    w[2] = func_00389380(*(f32 *)(q + 0x2C), 3.1415927f);
    func_00385B60(10);
    h = hero_us;
    if (h[0x25E4] == 3) {
        hero_restore_character(0);
    }
    hero_teleport(v, w, 0x74, 0);
    func_0039FE80(0, 0, a0);
    v2[0] = func_00388960(*(f32 *)(q + 0x2C)) * 1.25f;
    v2[1] = func_00388978(*(f32 *)(q + 0x2C)) * 1.25f;
    v2[2] = 0.0f;
    v2[0] = v2[0] + func_00388960(func_00389380(*(f32 *)(q + 0x2C), 1.5707964f)) * 4.0f;
    v2[1] = v2[1] + func_00388978(func_00389380(*(f32 *)(q + 0x2C), 1.5707964f)) * 4.0f;
    vec_add_ab(v2, v2, q + 0x20);
    v2[2] = v2[2] + 1.0f;
    qzero(w2);
    w2[2] = func_003893C8(*(f32 *)(q + 0x2C), 1.5707964f);
    camera_scripted_set(0, v2, w2, 1, 0, 0);
    camera_scripted_set_position(0, v2);
    camera_scripted_set_angles(0, w2);
    *(u128_t *)(a0 + 0x10) = *(u128_t *)(h + 0x80);
    *(u128_t *)(a0 + 0xF0) = *(u128_t *)(h + 0x90);
    if (a0[0x43] != 1) {
        func_003BE4F0(a0, 1, 0, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled_us != 0) {
        *(u16 *)(a0 + 0x34) |= 0x8000;
    }
    h[0x25F0] = 1;
    phoenix_collectible_pickup_active_us = 1;
    a0[0x20] = 2;
    *(s32 *)(q + 0x7C) = 0x3C;
    if (sound_stream_state_us.i6C == 0) {
        if (sound_stream_state_us.i24 == -1 && sound_stream_state_us.i94 == 0) {
            func_0039DAE0(0xEB8, 0);
        }
    }
    if (sound_stream_state_us.h76 == 0 && sound_stream_state_us.h9E == 3 && sound_stream_state_us.h98 < 0x1B58) {
        func_0039C710();
    }
}
/* localdecomp:end func_L03_003C4508 */
