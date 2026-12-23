#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L30_00341D88.c, which this file was cut from */
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L30_00342980(u8 *);
extern void func_L30_00342A08(u8 *);

/* localdecomp:start func_L30_00342980 */
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 D_L30_001DCE2C;
__asm__(".extern D_L30_001DCE2C, 4");
extern u8 D_L30_001E9028[];

/* Probes for the ground with the moby's collision sphere. When the contact is no higher than the
   probe's center, snaps the moby's z to it and returns 1; otherwise returns 0. */
s32 func_L30_00342980(u8 *moby) {
    u128_t probe = *(u128_t *)(moby + 0x10);
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(f32 *)((u8 *)&probe + 8) += *(f32 *)(pvars + 0x74);
    if (func_L01_003FB640(&probe, 2, moby, *(f32 *)(pvars + 0x70) + D_L30_001DCE2C) != 0) {
        if (*(f32 *)D_L30_001E9028 <= *(f32 *)((u8 *)&probe + 8)) {
            *(f32 *)(moby + 0x18) = *(f32 *)D_L30_001E9028;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L30_00342980 */

/* localdecomp:start func_L30_00342A08 */
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void func_L01_00470668(void *, void *, s32, f32);
__asm__(".extern D_L30_001DCE44, 4");
extern f32 D_L30_001DCE44;

typedef struct {
    f32 x, y, z, w;
} V_00342A08;

/* The bomber's landing burst: spawns a ring of 48 smoke particles flying out from the moby in
   the x-y plane and, for about one in nine of them, a glare streak thrown upwards from nearby. */
void func_L30_00342A08(u8 *moby) {
    V_00342A08 ring_velocity __attribute__((aligned(16)));
    V_00342A08 glare_velocity __attribute__((aligned(16)));
    V_00342A08 glare_position __attribute__((aligned(16)));
    s32 i;
    s32 texture;
    u8 *particle;
    f32 angle;

    *(u128_t *)&ring_velocity = 0;
    *(u128_t *)&glare_velocity = 0;
    ring_velocity.w = 1.0f;
    glare_velocity.w = 1.0f;
    for (i = 0; i < 48; i++) {
        angle = (f32)i / 48.0f * 6.2831855f;
        ring_velocity.x = D_L30_001DCE44 * 0.020000001f * func_0038D0B0(angle);
        ring_velocity.y = D_L30_001DCE44 * 0.020000001f * func_0038D098(angle);
        texture = func_00382498(0, 2) - 1;
        particle = func_L01_004669B0(moby + 0x10, 0.1f, 1.0f, 1.0f, func_003824E0(0.25f, 1.0f) * 210000.0f, texture, &ring_velocity, 0x207F7F7F, 0);
        if (particle != 0) {
            u8 *particle_data = particle + 0x20;
            *(s16 *)(particle + 0xA) = 50;
            *(s32 *)(particle_data + 4) = 2;
            particle_data[0xA] = 0x20;
            particle_data[0xB] = particle[0xA];
        }
        if (func_00382468(9) != 0) {
            continue;
        }
        *(u128_t *)&glare_position = *(u128_t *)(moby + 0x10);
        glare_velocity.x = ring_velocity.x * func_003824E0(1.0f, 3.0f);
        glare_velocity.y = ring_velocity.y * func_003824E0(1.0f, 3.0f);
        glare_velocity.z = func_003824E0(1.0f, 4.0f) * 0.020000001f;
        glare_position.x += func_L01_00443A18(0.0f, 0.4f);
        glare_position.y += func_L01_00443A18(0.0f, 0.4f);
        func_L01_00470668(&glare_position, &glare_velocity, (func_00382498(20, 30) * 5 + 2) / 6, 0.0f);
    }
}
/* localdecomp:end func_L30_00342A08 */

/* localdecomp:start func_L30_00342C80 */
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Spawns a moby of class 0x1398 (probably the vid-comic bomber enemy) at pos with the given
   velocity, with its class scale multiplied by scale and value stored in its pvars at +0x7C.
   Returns the moby, or 0 when none is free. */
u8 *func_L30_00342C80(void *pos, void *velocity, f32 scale, f32 value) {
    u8 *moby = func_003C24B0(0x1398, 0x80);
    u8 *pvars;

    if (moby == 0) {
        return 0;
    }
    *(u128_t *)(moby + 0x10) = *(u128_t *)pos;
    moby[0x30] = 0xFF;
    *(u16 *)(moby + 0x32) = 0x40;
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(moby + 0x2C) = scale * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(u128_t *)(pvars + 0x60) = *(u128_t *)velocity;
    *(f32 *)(pvars + 0x7C) = value;
    *(s32 *)(pvars + 0x84) = 3;
    func_L01_004450F0(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L30_00342C80 */
