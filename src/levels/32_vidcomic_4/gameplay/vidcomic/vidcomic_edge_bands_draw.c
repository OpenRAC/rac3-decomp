#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L32_003554C0 */
typedef struct {
    u8 pad0[0x78];
    long tex0;
    u8 pad80[0x8];
    long unk_88;
} VidcomicEdgeBandSprite;

extern struct Hero hero;
extern VidcomicEdgeBandSprite vidcomic_edge_band_sprite;
__asm__(".extern D_L32_001DD6A0, 4");
__asm__(".extern D_L32_001DD6A8, 4");
extern f32 vidcomic_edge_band_height_scale;
extern s32 vidcomic_edge_band_texture;
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void quad_set_rect(f32 *m, s32 a1, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void fx_quad_set_colors(void *, s32, s32, s32, s32);
extern void fx_quad_set_render_state(void *);
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, void *, s32);

/* Draws a textured band along the top and the bottom edge of the vid-comic view, just in front
   of the hero's plane; their height grows with the value at pvars +0xD0. */
void vidcomic_edge_bands_draw(struct Moby *moby) {
    f32 left, right, bottom, top;
    f32 height;
    struct Hero *ratchet;
    struct VidcomicEdgeBandsVars *pvars = moby->pvar;

    vidcomic_view_bounds(&left, &right, &bottom, &top, 1.0f);
    height = pvars->unk_D0 * vidcomic_edge_band_height_scale * (top - bottom);
    quad_set_rect((f32 *)&vidcomic_edge_band_sprite, 1, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    fx_quad_set_colors(&vidcomic_edge_band_sprite, 0x80808080, -1, -1, -1);
    fx_quad_set_render_state(&vidcomic_edge_band_sprite);
    vidcomic_edge_band_sprite.tex0 = fx_tex0(vidcomic_edge_band_texture);
    vidcomic_edge_band_sprite.unk_88 = (0x8000L << 24) | 0x8A;
    ratchet = &hero;
    quad_set_rect((f32 *)&vidcomic_edge_band_sprite, 0, left, right, top, top - height, ratchet->pos.y - 3.0f);
    fx_quad_draw(&vidcomic_edge_band_sprite, 0, 0);
    quad_set_rect((f32 *)&vidcomic_edge_band_sprite, 0, left, right, bottom + height, bottom, ratchet->pos.y - 3.0f);
    fx_quad_draw(&vidcomic_edge_band_sprite, 0, 0);
}
/* localdecomp:end func_L32_003554C0 */
