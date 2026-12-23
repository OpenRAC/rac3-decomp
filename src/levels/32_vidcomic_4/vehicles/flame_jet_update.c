#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct FlameJetVars {
    u8 pad00[4];
    u8 f04[8];
    f32 f0C;
    f32 f10;
    u8 pad14[0x28];
    s32 f3C;
} FlameJetVars;
typedef struct S_003BED60_arg {
    u8 pad00[0x68];
    FlameJetVars *f68;
} S_003BED60_arg;

/* localdecomp:start func_L32_003BE008 */
void flame_jet_init();
void flame_jet_warmup(void *);
void flame_jet_burn(void *);
void flame_jet_draw(void *);
void draw_callback_add(void *, void *);
void moby_set_state(void *, s32, s32);

/* Update of a flame jet: initializes it, then runs its warm-up (state 1) or burning (state 2)
   handler and queues its draw callback. */
void flame_jet_update(void *moby) {
    u8 initial_state = *(volatile u8 *)((u8 *)moby + 0x20);
    u8 state;
    if (initial_state != 0) {
        state = *(u8 *)((u8 *)moby + 0x20);
    } else {
        do {
            flame_jet_init();
        } while (0);
        moby_set_state(moby, 1, -1);
        state = *(u8 *)((u8 *)moby + 0x20);
    }
    switch (state) {
    case 1:
        flame_jet_warmup(moby);
        break;
    case 2:
        flame_jet_burn(moby);
        break;
    }
    draw_callback_add(flame_jet_draw, moby);
}
/* localdecomp:end func_L32_003BE008 */

/* localdecomp:start func_L32_003BE098 */
extern s32 flame_jet_burn_frames;
extern s32 flame_jet_flare_frames;
extern s32 flame_jet_fade_end_frames;
extern f32 flame_jet_ribbon_half_widths[] __attribute__((section(".sdata")));
extern f32 flame_jet_ribbon_v_scales[] __attribute__((section(".sdata")));
extern f32 flame_jet_ribbon_offsets_x[] __attribute__((section(".sdata")));
extern f32 flame_jet_ribbon_offsets_y[] __attribute__((section(".sdata")));
extern f32 flame_jet_ribbon_scroll_speeds[] __attribute__((section(".sdata")));
extern f32 flame_jet_ribbon_v_offsets[] __attribute__((section(".sdata")));
extern f32 flame_jet_ribbon_heights[] __attribute__((section(".sdata")));
extern f32 flame_jet_ribbon_u_left[] __attribute__((section(".sdata")));
extern f32 flame_jet_ribbon_u_widths[] __attribute__((section(".sdata")));
extern u32 flame_jet_ribbon_colors[] __attribute__((section(".sdata")));
extern u32 flame_jet_ribbon_textures[] __attribute__((section(".sdata")));
extern u32 flame_jet_ribbon_blend_flags[] __attribute__((section(".sdata")));
__asm__(".extern D_L32_001DF1C8, 4");
__asm__(".extern D_L32_001DF1D4, 4");
__asm__(".extern D_L32_001DF1D0, 4");
__asm__(".extern D_L32_001DF310, 4");
__asm__(".extern D_L32_001DF280, 4");
__asm__(".extern D_L32_001DF328, 4");
__asm__(".extern D_L32_001DF268, 4");
__asm__(".extern D_L32_001DF2C8, 4");
__asm__(".extern D_L32_001DF2B0, 4");
__asm__(".extern D_L32_001DF250, 4");
__asm__(".extern D_L32_001DF298, 4");
__asm__(".extern D_L32_001DF2E0, 4");
__asm__(".extern D_L32_001DF200, 4");
__asm__(".extern D_L32_001DF2F8, 4");
__asm__(".extern D_L32_001DF1E8, 4");
extern f32 flame_jet_ribbon_vertices[16][3];
extern f32 flame_jet_ribbon_uvs[16][2];
extern u32 flame_jet_ribbon_vertex_colors[16] __attribute__((section(".sdata")));
__asm__(".extern D_L32_001E25B0, 64");
/* Draws the burning jet's five upright curved ribbons with scrolling textures, fading in at the
   start and out at the end of the burn. */
/* Five fading ribbons of 16 vertices (positions, alpha gradient, scrolling UVs), each sent with
   `fx_strip`. `flame_jet_ribbon_vertex_colors` is a section(".sdata") extern with a 64-byte .extern hint, so its
   address is one unsplit `la` (retail's lui/addiu into the same register for the giv init and the
   last call's a2); with split HIGH/LO_SUM pairs m loses $fp to the (n+1)*12 row giv by one insn. */
void flame_jet_ribbons_draw(void *moby_ptr) {
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern long fx_tex0(u32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void fx_strip_vu1_setup(void);
    extern void fx_strip(s32, void *, void *, void *, s32);
    u8 *moby = moby_ptr;
    struct { s32 pad0; s32 timer; u8 pad8[0xC]; f32 phases[5]; } *pvars = *(void **)(moby + 0x68);
    f32 fade;
    f32 t, angle, value, phase;
    s32 i, vertex;
    u32 color;
    if (pvars->timer < flame_jet_burn_frames - flame_jet_flare_frames) {
        if (pvars->timer < flame_jet_fade_end_frames) fade = (f32)pvars->timer / (f32)flame_jet_fade_end_frames;
        else fade = 1.0f;
    } else fade = (f32)(flame_jet_burn_frames - pvars->timer) / (f32)flame_jet_flare_frames;
    for (i = 0; i < 5; i++) {
        for (vertex = 0; vertex < 16; vertex += 2) {
            flame_jet_ribbon_vertices[vertex+1][0] = flame_jet_ribbon_vertices[vertex][0] = *(f32 *)(moby + 0x10) + flame_jet_ribbon_offsets_x[i];
            flame_jet_ribbon_vertices[vertex+1][1] = flame_jet_ribbon_vertices[vertex][1] = *(f32 *)(moby + 0x14) + flame_jet_ribbon_offsets_y[i];
            t = vertex * 0.0625f;
            angle = t * 1.5707963705062866f;
            value = fast_sin(angle);
            flame_jet_ribbon_vertices[vertex+1][2] = flame_jet_ribbon_vertices[vertex][2] = *(f32 *)(moby + 0x18) + fade * flame_jet_ribbon_heights[i] * value;
            flame_jet_ribbon_vertices[vertex][0] -= flame_jet_ribbon_half_widths[i] * fast_cos(angle);
            value = fast_cos(angle);
            flame_jet_ribbon_vertices[vertex+1][0] += flame_jet_ribbon_half_widths[i] * value;
            color = (flame_jet_ribbon_colors[i] & 0xFFFFFF) | ((s32)((1.0f - t) * 128.0f) << 24);
            flame_jet_ribbon_vertex_colors[vertex] = flame_jet_ribbon_vertex_colors[vertex+1] = color;
            phase = pvars->phases[i] + flame_jet_ribbon_scroll_speeds[i];
            pvars->phases[i] = phase - cvtsw_asm(cvtws_asm(phase));
            flame_jet_ribbon_uvs[vertex][0] = flame_jet_ribbon_u_left[i];
            flame_jet_ribbon_uvs[vertex+1][0] = flame_jet_ribbon_u_left[i] + flame_jet_ribbon_u_widths[i];
            flame_jet_ribbon_uvs[vertex+1][1] = flame_jet_ribbon_uvs[vertex][1] = pvars->phases[i] + flame_jet_ribbon_v_offsets[i] + t * flame_jet_ribbon_v_scales[i];
        }
        packet_set_gs_register(6, fx_tex0(flame_jet_ribbon_textures[i]));
        packet_set_gs_register(8, 0);
        if (flame_jet_ribbon_blend_flags[i]) packet_set_gs_register(0x42, ((unsigned long)0x8000 << 24) | 0x44);
        else packet_set_gs_register(0x42, ((unsigned long)0x8000 << 24) | 0x48);
        fx_strip_vu1_setup();
        fx_strip(16, flame_jet_ribbon_vertices, flame_jet_ribbon_vertex_colors, flame_jet_ribbon_uvs, 1);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L32_003BE098 */

/* localdecomp:start func_L32_003BE498 */
void flame_jet_ribbons_draw(void *);
void flame_jet_base_sprites_draw();

/* Draw callback of the flame jet: draws its ground sprites and, while it is burning, its
   ribbons. */
void flame_jet_draw(void *moby) {
    if ((u8) (*(u8 *)((u8 *)moby + 0x20)) < 0xFDU) {
        flame_jet_base_sprites_draw();
        if ((*(u8 *)((u8 *)moby + 0x20)) == 2) {
            flame_jet_ribbons_draw(moby);
        }
    }
}
/* localdecomp:end func_L32_003BE498 */
