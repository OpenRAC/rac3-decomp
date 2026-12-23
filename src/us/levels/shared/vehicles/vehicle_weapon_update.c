#include "common.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L18_00353658 (src/levels/shared/L18_00353138.c): 21 -> 25 */
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);

/* localdecomp:start func_L18_00352A50 */
extern void func_003886E8(void *, void *, f32);
extern void reticle_marker_add(s32, u8 *, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void rumble_start_id(s32, s32);
extern void vehicle_fire_shot(u8 *, f32 *, u32);
extern s32 func_003883C8(u8 *);
extern u8 game_camera_block_l18_us[];
extern u8 *hero_pad_us;
extern s32 vehicle_fire_rumble_id_us;
__asm__(".extern D_L18_001DD360, 4");

static __inline__ u8 *Ent_00353658(s32 off) {
    return game_camera_block_l18_us + off;
}

void vehicle_weapon_update(u8 *a0) {
    f32 v[4];
    u8 *s;
    u8 *g;
    s32 x;
    s32 n;
    s32 m;

    g = hero_pad_us;
    *(s32 *)(a0 + 0x98) = 0;
    s = *(u8 **)(a0 + 0x68);
    func_003886E8(v, Ent_00353658(0x380), 250.0f);
    vec_add_ab(v, v, a0 + 0x10);
    reticle_marker_add(0, a0, 0xFF0FFF0F, v, 0x23, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    if (*(s32 *)(s + 0x3D4) > 0) {
        *(s32 *)(s + 0x3E4) = *(s32 *)(s + 0x3E4) + 1;
        if (*(s32 *)(s + 0x3E4) >= 0xB) {
            *(s32 *)(s + 0x3E4) = 0xA;
        }
    } else {
        *(s32 *)(s + 0x3E4) = 0;
    }
    if ((*(s32 *)(g + 0x1A0) & 0x28) != 0 && *(s16 *)(s + 0x37E) == 0 && *(s32 *)(s + 0x3D4) > 0 && *(s32 *)(s + 0x3E4) >= 3) {
        x = vehicle_fire_rumble_id_us;
        *(s32 *)(s + 0x3D8) = 0x19;
        rumble_start_id(x, 0);
        vehicle_fire_shot(a0, v, 0xFFFFFFFF);
    }
    func_003883C8(s + 0x37E);
    m = *(s32 *)(s + 0x3D8) - 1;
    *(s32 *)(s + 0x3D8) = m;
    if (m <= 0) {
        n = *(s32 *)(s + 0x3D4);
        if (n < 8) {
            *(s32 *)(s + 0x3D8) = 0x19;
            *(s32 *)(s + 0x3D4) = n + 1;
        }
    }
    *(s32 *)(a0 + 0x98) = *(s32 *)(*(u8 **)(a0 + 0x24) + 0x10);
}
/* localdecomp:end func_L18_00352A50 */
