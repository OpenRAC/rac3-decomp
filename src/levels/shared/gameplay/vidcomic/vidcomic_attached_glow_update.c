#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00350050 */
__asm__(".extern D_L30_001DD6F0, 1");
extern u8 vidcomic_attached_glow_variant_blend;
__asm__(".extern D_L30_001DD700, 4");
extern s32 vidcomic_attached_glow_variant_texture;
__asm__(".extern D_L30_001DD704, 4");
extern f32 vidcomic_attached_glow_variant_lift;
__asm__(".extern D_L30_001DD714, 4");
extern f32 vidcomic_attached_glow_shrink_scale;
__asm__(".extern D_L30_001DD710, 4");
extern f32 vidcomic_attached_glow_size;
__asm__(".extern D_L30_001DD6FC, 4");
extern f32 vidcomic_attached_glow_variant_size_scale;
__asm__(".extern D_L30_001DD6F8, 4");
extern s32 vidcomic_attached_glow_variant_color_from;
__asm__(".extern D_L30_001DD6F4, 4");
extern s32 vidcomic_attached_glow_variant_color_to;
__asm__(".extern D_L30_001DD6EC, 4");
extern s32 vidcomic_attached_glow_color_from;
__asm__(".extern D_L30_001DD6E8, 4");
extern s32 vidcomic_attached_glow_color_to;
extern u8 *vidcomic_attached_glow_texture_list __attribute__((section(".data")));
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
typedef int q_00350050 __attribute__((mode(TI)));

/* Particle update callback that keeps a sprite on the emitting moby: it sets the position from
   that moby, grows the size as the particle ages and fades the color. Bit 0 of the data halfword
   at +0xC selects a second variant, raised and with its own colors. */
void vidcomic_attached_glow_update(u8 *particle, u8 *data) {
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
        particle[3] = vidcomic_attached_glow_variant_blend;
        particle[2] = vidcomic_attached_glow_texture_list[vidcomic_attached_glow_variant_texture];
    }
    age_phase = cycle_phase_curve(1, 0, 0, (f32)*(s16 *)(particle + 0xA), (f32)*(s16 *)(data + 8), 1.0f);
    *(q_00350050 *)(particle + 0x10) = *(q_00350050 *)(owner + 0x10);
    if (is_variant) {
        *(f32 *)(particle + 0x14) += vidcomic_attached_glow_variant_lift;
    }
    size_scale = vidcomic_attached_glow_shrink_scale * (1.0f - age_phase);
    if (1.0f < size_scale) {
        size_scale = 1.0f;
    }
    *(f32 *)(particle + 0xC) = size_scale * vidcomic_attached_glow_size * 210000.0f;
    if (is_variant) {
        color_from = vidcomic_attached_glow_variant_color_from;
        color_to = vidcomic_attached_glow_variant_color_to;
        *(f32 *)(particle + 0xC) *= vidcomic_attached_glow_variant_size_scale;
    } else {
        color_from = vidcomic_attached_glow_color_from;
        color_to = vidcomic_attached_glow_color_to;
    }
    *(s32 *)(particle + 4) = colour_lerp(color_from, color_to, age_phase);
    particle[8] = data[0xE];
}
/* localdecomp:end func_L30_00350050 */
