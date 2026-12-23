#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003BA358 (src/levels/shared/L01_003B84E8.c): 29 -> 35; 0.18 -> 0.15 */
#include "vu0.h"
extern f32 hero_position_z_us[];
extern s32 func_003883C8(void *);
extern void rail_group_member_glows_us(void *);

/* localdecomp:start func_L01_003B8B10 */
extern u8 D_L01_001E2A40_003B8B10[];
extern s32 D_001D545C_003B8B10;
__asm__(".extern D_001D545C_003B8B10, 16");
extern f32 func_003887C8(void *, void *);
extern s32 func_003894A0(s32, s32, f32);
extern s32 func_003883C8(void *);
extern u8 *particle_spawn_on_moby(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, f32, s32, s32);

void rail_group_member_glows_us(void *arg0)
{
    u8 *m = (u8 *)arg0;
    u8 *w = *(u8 **)(m + 0x68);

    if (*(s16 *)(m + 0xAA) == 0xD2C) {
        if (func_003883C8(w + 0x84) != 0) {
            *(s16 *)(w + 0x84) = 0x23;
            *(s32 *)(w + 0x9C) = *(s32 *)(w + 0x9C) == 0;
        }
        *(s32 *)(m + 0x78) = func_003894A0(*(s32 *)(m + 0x78), 0x50000046, 0.150000006f);
    }
    if (D_001D545C_003B8B10 == 13 && 89.0f < hero_position_z_us[0]) {
        return;
    }
    switch (*(s16 *)(m + 0xAA)) {
    case 0x9B0:
        {
        f32 dist = func_003887C8(D_L01_001E2A40_003B8B10, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            particle_spawn_on_moby(w + 0x30, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x50, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            particle_spawn_on_moby(w + 0x30, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x50, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C87:
        {
        f32 dist = func_003887C8(D_L01_001E2A40_003B8B10, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            particle_spawn_on_moby(w + 0x30, m, 0x405696FF, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x405696FF, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            particle_spawn_on_moby(w + 0x30, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1A78:
        {
        f32 dist = func_003887C8(D_L01_001E2A40_003B8B10, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            particle_spawn_on_moby(w + 0x30, m, 0x4096FF56, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x4096FF56, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            particle_spawn_on_moby(w + 0x30, m, 0x2096FF56, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x2096FF56, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C46:
        {
        f32 dist = func_003887C8(D_L01_001E2A40_003B8B10, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            particle_spawn_on_moby(w + 0x30, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f * 0.45f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f * 0.45f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            particle_spawn_on_moby(w + 0x30, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f * 0.25f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f * 0.25f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0xB13:
        {
        f32 dist = func_003887C8(D_L01_001E2A40_003B8B10, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            particle_spawn_on_moby(w + 0x30, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x40804040, -1, 0, *(f32 *)(w + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            particle_spawn_on_moby(w + 0x30, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x20804040, -1, 1, *(f32 *)(w + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1D94:
        {
        f32 dist = func_003887C8(D_L01_001E2A40_003B8B10, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            particle_spawn_on_moby(w + 0x30, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x50, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x60, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            particle_spawn_on_moby(w + 0x30, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x50, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x60, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x127D:
        {
        f32 dist = func_003887C8(D_L01_001E2A40_003B8B10, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            particle_spawn_on_moby(w + 0x30, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 210000.0f * 1.4f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x40202080, -1, 0, *(f32 *)(w + 0x88) * 210000.0f * 1.4f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            particle_spawn_on_moby(w + 0x30, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 210000.0f * 1.1f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x205696FF, -1, 1, *(f32 *)(w + 0x88) * 210000.0f * 1.1f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1290:
        {
        f32 dist = func_003887C8(D_L01_001E2A40_003B8B10, m + 0x10);
        if (dist < (f32)*(s32 *)(w + 0xA0)) {
            particle_spawn_on_moby(w + 0x30, m, 0x40804020, -1, 0, *(f32 *)(w + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x40804020, -1, 0, *(f32 *)(w + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x50, m, 0x40804020, -1, 0, *(f32 *)(w + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(w + 0xA0), 1.0f, 0, 0);
        }
        if (dist < (f32)*(s32 *)(w + 0xA4)) {
            particle_spawn_on_moby(w + 0x30, m, 0x20905010, -1, 1, *(f32 *)(w + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x40, m, 0x20905010, -1, 1, *(f32 *)(w + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(w + 0x50, m, 0x20905010, -1, 1, *(f32 *)(w + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(w + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    }
}
/* localdecomp:end func_L01_003B8B10 */
