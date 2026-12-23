#include "common.h"

/* localdecomp:start func_L20_003F9568 */
#include "vu0.h"
extern u8 D_001E2E80[];
extern u8 D_001E9BE0[];
extern u8 D_001D66B0;
extern u8 D_00220258[];
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_00382580(void *, f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L20_003EAA70(void *, void *, void *);
extern void func_003C2880(void *);
extern void func_L01_004AA7E8(u8 *, s32);

/* Update for a lobbed energy ball. In state 0 it grows while flying under gravity, throwing
   glows and sparks; when it hits something, state 1 shakes the camera, bursts into particles,
   spawns a shockwave ring and removes the moby. */
void func_L20_003F9568(u8 *moby) {
    vu0_v4 pos;
    vu0_v4 velocity;
    vu0_v4 spark_velocity;
    u8 *pvars;
    u8 *particle;
    u8 *sprite;
    s32 n;
    s32 i;
    f32 size;
    u8 *camera;

    pvars = *(u8 **)(moby + 0x68);
    *(s32 *)(moby + 0x98) = 0;
    *(s16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    func_L01_004AA7E8(moby, 1);
    *(s16 *)(moby + 0x96) += 1;
    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        pos = *(vu0_v4 *)(moby + 0x10);
        vec_add_ab(moby + 0x10, moby + 0x10, pvars + 0x10);
        *(f32 *)(pvars + 0x18) -= *(f32 *)(pvars + 4);
        if (func_003D3CB0(&pos, moby + 0x10, 2, *(void **)(moby + 0xB8), 0) != 0) {
            *(vu0_v4 *)(moby + 0x10) = *(vu0_v4 *)D_001E9BE0;
            *(f32 *)(moby + 0x18) += 0.5f;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        camera = D_001E2E80;
        *(f32 *)(camera + 0x40) = 0.1f;
        *(s32 *)(camera + 0x48) = 0x4B;
        *(f32 *)(camera + 0x20) = 0.2f;
        *(s32 *)(camera + 0x28) = 0x32;
        *(s32 *)(camera + 0x2C) = 0;
        for (i = 0; i < 300; i++) {
            u8 *effects = D_00220258;
            pos = *(vu0_v4 *)(moby + 0x10);
            func_00382580(&velocity, 0.6f, 0.70000005f);
            sprite = func_L01_004713C8(&pos, &velocity, 0x32, 0, func_L01_00443A18(2.0f, 3.0f), 0x7F, 0x7F, func_003824E0(0.8f, 1.25f) * 210000.0f * *(f32 *)pvars,
                                  *(f32 *)pvars * 2100.0f, 0.0f, 6);
            if (sprite != 0) {
                sprite[3] = 0x44;
                sprite[2] = (*(u8 **)(effects + 0xD4))[0];
            }
            sprite = func_L01_004713C8(&pos, &velocity, 0x32, 0x7C0030, func_L01_00443A18(2.0f, 3.0f), 0x30, 0x30, func_003824E0(0.8f, 1.25f) * 210000.0f * 1.25f * *(f32 *)pvars,
                                  *(f32 *)pvars * 4200.0f, 0.0f, 0);
            if (sprite != 0) {
                sprite[3] = 0x44;
                sprite[2] = (*(u8 **)(effects + 0xD4))[0];
            }
        }
        func_L20_003EAA70(*(void **)(moby + 0xB8), &D_001D66B0, moby + 0x10);
        func_003C2880(moby);
        return;
    }
    *(f32 *)pvars += 0.017f;
    if (*(f32 *)pvars > 1.0f) {
        *(f32 *)pvars = 1.0f;
    }
    size = *(f32 *)pvars * 262500.0f;
    pos = *(vu0_v4 *)(moby + 0x10);
    if (func_00382468(2)) {
        n = func_L01_00443A18(1.0f, -1.0f);
        particle = func_L01_0046A610(&pos, &D_001D66B0, 0xC, 6, 0x7C0030, n, size * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[2] = (*(u8 **)(D_00220258 + 0x170))[1];
        }
    }
    velocity.x = pos.x + func_L01_00443A18(0.0f, 0.04f);
    velocity.y = pos.y + func_L01_00443A18(0.0f, 0.04f);
    velocity.z = pos.z + func_L01_00443A18(0.0f, 0.04f);
    if (func_00382468(2)) {
        vu0_v4 *pos_ptr = &velocity;
        n = func_L01_00443A18(1.0f, -1.0f);
        particle = func_L01_0046A610(pos_ptr, &D_001D66B0, 0xC, 0x7F, 0x7C0030, n, size * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
            particle[2] = (*(u8 **)(D_00220258 + 0x170))[0];
        }
    }
    for (i = 0; i < 6; i++) {
        u8 *effects = D_00220258;
        func_00382580(&spark_velocity, *(f32 *)pvars * 0.10000001f, *(f32 *)pvars * 0.14000001f);
        sprite = func_L01_004713C8(&pos, &spark_velocity, 0xC, 0, func_L01_00443A18(2.0f, 5.0f), 0x7F, 0x7F, func_003824E0(0.8f, 1.25f) * 210000.0f * *(f32 *)pvars,
                              *(f32 *)pvars * 2100.0f, 0.00584f, 6);
        if (sprite != 0) {
            sprite[3] = 0x44;
            sprite[2] = (*(u8 **)(effects + 0xD4))[0];
        }
        sprite = func_L01_004713C8(&pos, &spark_velocity, 0xC, 0, func_L01_00443A18(2.0f, 5.0f), 0x30, 0x30, func_003824E0(0.8f, 1.25f) * 210000.0f * 3.0f * *(f32 *)pvars,
                              *(f32 *)pvars * 4200.0f, 0.00584f, 0);
        if (sprite != 0) {
            sprite[3] = 0x44;
            sprite[2] = (*(u8 **)(effects + 0xD4))[0];
        }
    }
}
/* localdecomp:end func_L20_003F9568 */
