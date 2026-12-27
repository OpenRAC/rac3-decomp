#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_sprites_draw.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

void copy_qwords(void *, void *, s32);
s32 func_00381C88(void *, s32, s32, s32);
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern void vec_scale(f32 *, void *, f32);
extern void copy_qwords();
extern s32 split_screen_mode;
extern void fog_update_from_volume();
extern s32 screen_center_x, screen_center_y, screen_offset_x_00385400, screen_offset_y_00385400;
extern void world_to_screen(f32 *, void *);
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;

LINKER_REMNANT("asm/boot_elf/remnants", func_00386100);

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 size;
    /* 0x14 */ u8 unk_14[0xC];
    /* 0x20 */ HudSpriteOwner *owner;
    /* 0x24 */ u8 has_point;
    /* 0x25 */ u8 view;
    /* 0x26 */ u8 unk_26[0xA];
    /* 0x30 */ f32 screen_x;
    /* 0x34 */ f32 screen_y;
    /* 0x38 */ u8 unk_38[8];
} QueuedHudSprite;
typedef struct {
    /* 0x000 */ QueuedHudSprite e[14];
    /* 0x380 */ s32 n;
} HudSpriteQueue;
extern HudSpriteQueue D_00224BC0_00386108;
extern s32 hero_state[];
extern s32 screen_width, screen_height, screen_offset_x_00386108, screen_offset_y_00386108;
extern void lock_reticle(void);
extern void reticle_marker_draw(void *, f32, f32);
/* localdecomp:start func_00386108 */
/* Draws the reticle, then the queued HUD sprites that belong to view a and whose owner object is
   still alive; each is placed either at a projected world position or at a fraction of the
   screen size. Hero state 0x74 discards the queue instead. The queue is emptied afterwards
   unless `split_screen_mode` is set. */
void reticle_markers_draw(s32 view) {
    f32 screen_pos[2];
    s32 i;
    QueuedHudSprite *sprite;
    if (hero_state[0] == 0x74) {
        D_00224BC0_00386108.n = 0;
        return;
    }
    lock_reticle();
    if (D_00224BC0_00386108.n == 0) return;
    for (i = 0; i < D_00224BC0_00386108.n; i++) {
        sprite = &D_00224BC0_00386108.e[i];
        if (sprite->view != view || sprite->owner == 0 || sprite->owner->unk_20 == 0xFE || sprite->owner->unk_20 == 0xFD) continue;
        if (sprite->has_point != 0) {
            world_to_screen(screen_pos, sprite);
            screen_pos[0] = (screen_pos[0] - (f32)screen_offset_x_00386108) * 0.0625f;
            screen_pos[1] = (screen_pos[1] - (f32)screen_offset_y_00386108) * 0.0625f;
        } else {
            screen_pos[0] = (f32)screen_width * sprite->screen_x;
            screen_pos[1] = (f32)screen_height * sprite->screen_y;
        }
        if (split_screen_mode != 0) sprite->size *= 0.75f;
        reticle_marker_draw(sprite, screen_pos[0], screen_pos[1]);
    }
    if (split_screen_mode == 0) D_00224BC0_00386108.n = 0;
}
/* localdecomp:end func_00386108 */

extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
/* localdecomp:start func_003862D0 */
extern struct EnvFogVolumes env_fog_volumes[];
extern s32 find_camera_environment_region(void *, f32 *, s32 *);
/* Retail stores these through `lui $at`: the assembler's expansion of a store to a global it
   does not know to be small (SN's single-pass Ps2EeAs had not seen their sizes yet). Each is
   declared sized (gcc leaves the store to the assembler as one macro) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). */
extern u8 fog_color_r_003862D0, fog_color_g, fog_color_b;
extern f32 fog_near_distance_003862D0, fog_far_distance, fog_near_intensity, fog_far_intensity;
__asm__(".extern D_001D9C44_003862D0, 16");
__asm__(".extern D_001D9C45, 16");
__asm__(".extern D_001D9C46, 16");
__asm__(".extern D_001D9C48_003862D0, 16");
__asm__(".extern D_001D9C4C, 16");
__asm__(".extern D_001D9C50, 16");
__asm__(".extern D_001D9C54, 16");

/* Sets the fog color, distances and intensities for position pos: if it lies in an environment
   volume that has fog, blends that volume's two fog settings by how far through it pos is.
   Otherwise the current values are kept. */
void fog_update_from_volume(struct FogUpdateFromCamera *pos) {
    f32 blend;
    s32 idx;
    struct EnvFogVolumes *volume;
    u32 weight1, weight0;
    s32 c0, c1;
    f32 inv_blend;
    u32 a, b;
    u32 r1, r0, g1, g0, b1, b0;
    f32 p6C, p5C, p74, p64, p70, p60, p78, p68;

    if (find_camera_environment_region(pos, &blend, &idx) == 0) {
        return;
    }
    volume = &env_fog_volumes[idx];
    if (!(volume->unk_50 & 2)) {
        return;
    }
    weight1 = (s32)(blend * 255.0f);
    weight0 = 255 - weight1;
    inv_blend = 1.0f - blend;
    c1 = volume->unk_58;
    c0 = volume->unk_54;
    r1 = (c1 & 0xFF) * weight1;
    g1 = ((c1 >> 8) & 0xFF) * weight1;
    b1 = (c1 >> 16) & 0xFF;
    r0 = (c0 & 0xFF) * weight0;
    g0 = ((c0 >> 8) & 0xFF) * weight0;
    b0 = (c0 >> 16) & 0xFF;
    p6C = volume->unk_6C * blend;
    p5C = volume->unk_5C * inv_blend;
    p74 = volume->unk_74 * blend;
    p64 = volume->unk_64 * inv_blend;
    p70 = volume->unk_70 * blend;
    p60 = volume->unk_60 * inv_blend;
    p78 = volume->unk_78 * blend;
    p68 = volume->unk_68 * inv_blend;
    a = (s32)(r1 + r0) >> 8;
    b = (s32)(g1 + g0) >> 8;
    fog_color_b = (s32)(b1 * weight1 + b0 * weight0) >> 8;
    fog_color_r_003862D0 = a;
    fog_color_g = b;
    fog_near_distance_003862D0 = (p6C + p5C) * 1024.0f;
    fog_far_distance = (p74 + p64) * 1024.0f;
    fog_near_intensity = 255.0f - (p70 + p60) * 255.0f;
    fog_far_intensity = 255.0f - (p78 + p68) * 255.0f;
}
/* localdecomp:end func_003862D0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00386448);

extern struct ViewMatrices view_matrices;
extern HudSpritesDrawView render_view_state;
extern void mat4_identity();
extern void mat4_multiply();
extern void vec4_transform();
/* localdecomp:start func_00386488 */
typedef struct {
    float unk_00;
    float unk_04;
    float unk_08;
} ScreenPoint;


/* Projects a world position to the screen: writes x and y in 1/16 pixel units and the depth
   divided by 1024 into the three floats at the first argument. */
void world_to_screen(f32 *screen_out_f, void *world_pos)
{
    ScreenPoint *screen_out = (ScreenPoint *)screen_out_f;
    WorldToScreenLocals L;
    float scale;
    float y;
    float x;
    mat4_identity(&L);
    L.unk_30 = -view_matrices.x * 1024.0f;
    L.unk_34 = -view_matrices.y * 1024.0f;
    L.unk_38 = -view_matrices.z * 1024.0f;
    mat4_multiply(&L.unk_40, view_matrices.unk_40, &L);
    vec_scale((f32 *)&L.blk80, world_pos, 1024.0f);
    L.unk_8C = 1.0f;
    vec4_transform(&L.unk_90, &L.blk80, &L.unk_40);
    scale = render_view_state.unk_220 / L.unk_9C;
    x = L.unk_90 * scale + render_view_state.unk_1A0;
    y = L.unk_94 * scale + render_view_state.unk_1A4;
    screen_out->unk_08 = L.unk_98 * 0.0009765625f;
    L.unk_90 = x;
    L.unk_94 = y;
    screen_out->unk_00 = x * 16.0f;
    screen_out->unk_04 = y * 16.0f;
}
/* localdecomp:end func_00386488 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003865C8);
