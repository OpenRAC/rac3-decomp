#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby.h"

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


/*
 * Particle update callback that keeps a sprite on the emitting moby: it sets the position from
 * that moby, grows the size as the particle ages and fades the color. Bit 0 of the data halfword
 * selects a second variant, raised and with its own colors.
 */
void vidcomic_attached_glow_update(struct VidcomicAttachedGlowParticle *particle, struct VidcomicAttachedGlowRecord *data) {
    struct Moby *owner;
    s32 is_variant;
    f32 age_phase;
    f32 size_scale;
    s32 color_from;
    s32 color_to;
    s32 owner_valid;

    if (data == 0) {
        return;
    }
    owner = data->owner;
    owner_valid = data->owner_valid;
    if (owner == 0 || owner_valid == 0) {
        return;
    }
    is_variant = data->unk_0C & 1;
    if ((data->unk_0A & 1) && is_variant) {
        particle->unk_03 = vidcomic_attached_glow_variant_blend;
        particle->unk_02 = vidcomic_attached_glow_texture_list[vidcomic_attached_glow_variant_texture];
    }
    age_phase = cycle_phase_curve(1, 0, 0, (f32)particle->unk_0A, (f32)data->period, 1.0f);
    *(vu0_q *)&particle->unk_10 = *(vu0_q *)&owner->position;
    if (is_variant) {
        particle->unk_10.y += vidcomic_attached_glow_variant_lift;
    }
    size_scale = vidcomic_attached_glow_shrink_scale * (1.0f - age_phase);
    if (1.0f < size_scale) {
        size_scale = 1.0f;
    }
    particle->unk_0C = size_scale * vidcomic_attached_glow_size * 210000.0f;
    if (is_variant) {
        color_from = vidcomic_attached_glow_variant_color_from;
        color_to = vidcomic_attached_glow_variant_color_to;
        particle->unk_0C *= vidcomic_attached_glow_variant_size_scale;
    } else {
        color_from = vidcomic_attached_glow_color_from;
        color_to = vidcomic_attached_glow_color_to;
    }
    particle->color = colour_lerp(color_from, color_to, age_phase);
    particle->unk_08 = data->unk_0E;
}
/* localdecomp:end func_L30_00350050 */
