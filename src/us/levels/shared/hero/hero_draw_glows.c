#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "common.h"
extern struct Hero hero_us;
extern s32 hero_item_in_slot(s32 slot);
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_004DF4E0 */
extern s32 game_mode_current_us;
extern u8 D_001D5464[] __attribute__((section(".sdata")));
extern u8 hero_glow_point_us[];


extern void fx_billboard_draw_us(void *, s32, f32, f32);
static inline void flush(void) {
    s32 i;
    for (i = 0; i < ((HeroGlowQueue *)&(*(struct Hero *)&hero_us))->count; i++)
        fx_billboard_draw_us(&((HeroGlowQueue *)&(*(struct Hero *)&hero_us))->q[i], ((HeroGlowQueue *)&(*(struct Hero *)&hero_us))->i[i],
                      ((HeroGlowQueue *)&(*(struct Hero *)&hero_us))->a[i], ((HeroGlowQueue *)&(*(struct Hero *)&hero_us))->b[i]);
}
/*
 * Draw callback for the hero's glows. Outside game modes 2 and 6 it first draws a fading screen
 * overlay while the halfword runs, then a glow at the point +0x22C0 chosen by body kind (probably
 * Clank's antenna for kind 1); it always ends by drawing, or in kind 0 only there, the queued glow
 * quads.
 */
void hero_draw_glows_us(void) {
    extern void fx_billboard_draw_us(void *, s32, f32, f32);
    extern f32 fast_sin_us(f32);
    extern void fill_screen_rgba_us(s32, s32, s32, s32);
    extern void random_point_near_us(s32, unsigned long);
    extern s32 hero_item_in_slot(s32);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern void landing_marker_draw_us(u8 *, u8 *, s32, s32, f32);
    extern f32 approach_float_us(f32 *, f32, f32);
    struct HeroDrawGlowsRatchet *h;
    s32 i;
    f32 scale;
    if (game_mode_current_us == 2 || game_mode_current_us == 6) {
        flush();
    } else {
        h = (struct HeroDrawGlowsRatchet *)&(*(struct Hero *)&hero_us);
        if (h->unk_21C) {
            fill_screen_rgba_us(170, 0, 0, (s32)((fast_sin_us(h->unk_21C * 3.1415927f / 18.0f) * 0.5f + 0.5f) * 80.0f));
            random_point_near_us(71, 0x5360B);
        }
        if (h->body_kind == 0) {
            if ((hero_item_in_slot(3) == 3 || hero_item_in_slot(3) == 2) && !h->pack_moves_locked) {
                if (h->unk_2888) {
                    scale = 1.0f;
                    if (scale < h->glow_scale_22D0) scale = h->glow_scale_22D0;
                    if (scale < h->glow_scale_22D4) scale = h->glow_scale_22D4;
                    if (scale < h->glow_scale_22D8) scale = h->glow_scale_22D8;
                    colour_lerp_us(0xC0000028, 40, scale);
                }
                fx_billboard_draw_us(hero_glow_point_us, 0xC0000028, 0.057f, 0.08f);
            }
            flush();
        } else if (h->body_kind == 2) {
            fx_billboard_draw_us(h->glow_pos, 0x300000C0, 0.25f, 0.08f);
        } else if (h->body_kind == 1) {
            if (h->unk_1A54)
                landing_marker_draw_us(h->throw_landing, h->unk_1A40, 0, 1, 0.5f);
            scale = 0.07f;
            if (h->unk_28A8) scale = 0.101500005f;
            if (D_001D5464[12]) scale *= 1.7f;
            approach_float_us(&h->unk_1A2C, scale, 0.00300000003f);
            fx_billboard_draw_us(h->glow_pos, h->unk_28AC, h->unk_1A2C, 0.08f);
        }
    }
}
/* localdecomp:end func_L01_004DF4E0 */
