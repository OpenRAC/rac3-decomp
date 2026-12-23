#include "common.h"

/* localdecomp:start func_L30_00350050 */
__asm__(".extern D_L30_001DD6F0, 1");
extern u8 D_L30_001DD6F0;
__asm__(".extern D_L30_001DD700, 4");
extern s32 D_L30_001DD700;
__asm__(".extern D_L30_001DD704, 4");
extern f32 D_L30_001DD704;
__asm__(".extern D_L30_001DD714, 4");
extern f32 D_L30_001DD714;
__asm__(".extern D_L30_001DD710, 4");
extern f32 D_L30_001DD710;
__asm__(".extern D_L30_001DD6FC, 4");
extern f32 D_L30_001DD6FC;
__asm__(".extern D_L30_001DD6F8, 4");
extern s32 D_L30_001DD6F8;
__asm__(".extern D_L30_001DD6F4, 4");
extern s32 D_L30_001DD6F4;
__asm__(".extern D_L30_001DD6EC, 4");
extern s32 D_L30_001DD6EC;
__asm__(".extern D_L30_001DD6E8, 4");
extern s32 D_L30_001DD6E8;
extern u8 *D_L30_0021F26C __attribute__((section(".data")));
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
typedef int q_00350050 __attribute__((mode(TI)));

/* Particle update callback that keeps a sprite on the emitting moby: it sets the position from
   that moby, grows the size as the particle ages and fades the color. Bit 0 of the data halfword
   at +0xC selects a second variant, raised and with its own colors. */
void func_L30_00350050(u8 *particle, u8 *data) {
    u8 *owner;
    s32 is_variant;
    f32 age_phase;
    f32 size_scale;
    s32 color_from;
    s32 color_to;
    s32 owner_valid;

    if (data == 0) {
        return;
    }
    owner = *(u8 **)data;
    owner_valid = *(s32 *)(data + 4);
    if (owner == 0 || owner_valid == 0) {
        return;
    }
    is_variant = *(u16 *)(data + 0xC) & 1;
    if ((*(u16 *)(data + 0xA) & 1) && is_variant) {
        particle[3] = D_L30_001DD6F0;
        particle[2] = D_L30_0021F26C[D_L30_001DD700];
    }
    age_phase = func_L03_0034B440(1, 0, 0, (f32)*(s16 *)(particle + 0xA), (f32)*(s16 *)(data + 8), 1.0f);
    *(q_00350050 *)(particle + 0x10) = *(q_00350050 *)(owner + 0x10);
    if (is_variant) {
        *(f32 *)(particle + 0x14) += D_L30_001DD704;
    }
    size_scale = D_L30_001DD714 * (1.0f - age_phase);
    if (1.0f < size_scale) {
        size_scale = 1.0f;
    }
    *(f32 *)(particle + 0xC) = size_scale * D_L30_001DD710 * 210000.0f;
    if (is_variant) {
        color_from = D_L30_001DD6F8;
        color_to = D_L30_001DD6F4;
        *(f32 *)(particle + 0xC) *= D_L30_001DD6FC;
    } else {
        color_from = D_L30_001DD6EC;
        color_to = D_L30_001DD6E8;
    }
    *(s32 *)(particle + 4) = func_0038DBD8(color_from, color_to, age_phase);
    particle[8] = data[0xE];
}
/* localdecomp:end func_L30_00350050 */
