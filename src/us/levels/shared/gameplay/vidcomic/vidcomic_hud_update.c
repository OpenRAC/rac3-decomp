#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_0035A678 */
extern s32 gui_element_set_flags(s32, s32, s32);
extern void vidcomic_hud_layout(void *);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 timer_tick_us(void *);
extern s32 vidcomic_health_upgrade_count(void);
extern s32 vidcomic_level_time(void *);
extern s32 libc_sprintf();
extern char vidcomic_hud_number_format_us[];
extern char vidcomic_hud_time_format_us[];
extern char vidcomic_hud_time_over_text_us[];
extern char D_L30_001E1460_0035A678[8];
extern char D_L30_001E1468_0035A678[8];
extern char D_L30_001E1470_0035A678[8];
extern char D_L30_001E1478_0035A678[8];
extern f32 D_L30_001E1410_0035A678;
__asm__(".extern D_L30_001E1410_0035A678, 16");
extern f32 D_L30_001E1414_0035A678;
__asm__(".extern D_L30_001E1414_0035A678, 16");
extern f32 D_L30_001E1418_0035A678;
__asm__(".extern D_L30_001E1418_0035A678, 16");
extern f32 D_L30_001E141C_0035A678;
__asm__(".extern D_L30_001E141C_0035A678, 16");
extern f32 D_L30_001E1420_0035A678;
__asm__(".extern D_L30_001E1420_0035A678, 16");
extern f32 D_L30_001E1424_0035A678;
__asm__(".extern D_L30_001E1424_0035A678, 16");
typedef struct {
    /* 0x000 */ u8 unk_00[0xE4];
    /* 0x0E4 */ s32 tokens_collected;
    /* 0x0E8 */ s32 tokens_total;
    /* 0x0EC */ u8 unk_EC[0x24];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 fastest_target_seconds;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 timer;
    /* 0x128 */ s32 ammo;
    /* 0x12C */ s32 timer2;
} VidcomicHudVars;
extern struct Hero hero_us;
extern f32 D_L30_001DDB18_0035A678;
__asm__(".extern D_L30_001DDB18_0035A678, 4");
extern s32 D_L30_001DDB50_0035A678;
__asm__(".extern D_L30_001DDB50_0035A678, 4");
extern s32 D_L30_001DDB54_0035A678;
__asm__(".extern D_L30_001DDB54_0035A678, 4");
extern s32 D_L30_001DDB58_0035A678;
__asm__(".extern D_L30_001DDB58_0035A678, 4");
extern s32 D_L30_001DDB5C_0035A678;
__asm__(".extern D_L30_001DDB5C_0035A678, 4");
extern s32 D_L30_001DDB60_0035A678;
__asm__(".extern D_L30_001DDB60_0035A678, 4");
extern s32 D_L30_001DDB64_0035A678;
__asm__(".extern D_L30_001DDB64_0035A678, 4");
extern s32 D_L30_001DDB68_0035A678;
__asm__(".extern D_L30_001DDB68_0035A678, 4");
extern f32 D_L30_001DDB6C_0035A678;
__asm__(".extern D_L30_001DDB6C_0035A678, 4");
extern f32 D_L30_001DDB70_0035A678;
__asm__(".extern D_L30_001DDB70_0035A678, 4");
extern f32 D_L30_001DDB7C_0035A678;
__asm__(".extern D_L30_001DDB7C_0035A678, 4");
extern f32 D_L30_001DDB80_0035A678;
__asm__(".extern D_L30_001DDB80_0035A678, 4");
extern f32 D_L30_001DDB84_0035A678;
__asm__(".extern D_L30_001DDB84_0035A678, 4");
extern f32 D_L30_001DDB88_0035A678;
__asm__(".extern D_L30_001DDB88_0035A678, 4");
extern f32 D_L30_001DDB8C_0035A678;
__asm__(".extern D_L30_001DDB8C_0035A678, 4");
extern f32 D_L30_001DDB90_0035A678;
__asm__(".extern D_L30_001DDB90_0035A678, 4");
extern s32 D_L30_001DDB94_0035A678;
__asm__(".extern D_L30_001DDB94_0035A678, 4");
extern f32 D_L30_001DDB98_0035A678;
__asm__(".extern D_L30_001DDB98_0035A678, 4");
extern f32 D_L30_001DDBA0_0035A678;
__asm__(".extern D_L30_001DDBA0_0035A678, 4");
extern f32 D_L30_001DDBAC_0035A678;
__asm__(".extern D_L30_001DDBAC_0035A678, 4");
extern f32 D_L30_001DDBB0_0035A678;
__asm__(".extern D_L30_001DDBB0_0035A678, 4");
extern f32 D_L30_001DDBBC_0035A678;
__asm__(".extern D_L30_001DDBBC_0035A678, 4");
extern f32 D_L30_001DDBC8_0035A678;
__asm__(".extern D_L30_001DDBC8_0035A678, 4");
extern s32 D_L30_001DDBCC_0035A678;
__asm__(".extern D_L30_001DDBCC_0035A678, 4");
extern f32 D_L30_001DDBDC_0035A678;
__asm__(".extern D_L30_001DDBDC_0035A678, 4");
extern f32 D_L30_001DDBEC_0035A678;
__asm__(".extern D_L30_001DDBEC_0035A678, 4");
extern f32 D_L30_001DDBF0_0035A678;
__asm__(".extern D_L30_001DDBF0_0035A678, 4");
extern s32 D_L30_001DDC00_0035A678;
__asm__(".extern D_L30_001DDC00_0035A678, 4");
extern s32 D_L30_001DDC04_0035A678;
__asm__(".extern D_L30_001DDC04_0035A678, 4");
extern s32 D_L30_001DDC08_0035A678;
__asm__(".extern D_L30_001DDC08_0035A678, 4");
extern s32 D_L30_001DDC0C_0035A678;
__asm__(".extern D_L30_001DDC0C_0035A678, 4");
extern s32 D_L30_001DDC10_0035A678;
__asm__(".extern D_L30_001DDC10_0035A678, 4");
extern s32 D_L30_001DDC14_0035A678;
__asm__(".extern D_L30_001DDC14_0035A678, 4");
extern f32 D_L30_001DDC1C_0035A678;
__asm__(".extern D_L30_001DDC1C_0035A678, 4");
extern f32 D_L30_001DDC24_0035A678;
__asm__(".extern D_L30_001DDC24_0035A678, 4");
extern s32 D_L30_001DDC2C_0035A678;
__asm__(".extern D_L30_001DDC2C_0035A678, 4");
extern s32 D_L30_001DDC30_0035A678;
__asm__(".extern D_L30_001DDC30_0035A678, 4");
extern f32 D_L30_001DDC34_0035A678;
__asm__(".extern D_L30_001DDC34_0035A678, 4");
extern f32 D_L30_001DDC40_0035A678;
__asm__(".extern D_L30_001DDC40_0035A678, 4");
extern f32 D_L30_001DDC44_0035A678;
__asm__(".extern D_L30_001DDC44_0035A678, 4");
extern f32 vidcomic_hud_health_segment_step_us;
__asm__(".extern D_L30_001DDC54, 4");
extern s32 vidcomic_hud_relayout_us;
__asm__(".extern D_L30_001DDC84, 4");

/* Refreshes the vid-comic HUD from the current state: weapon icon and ammo, token counts, the
   three bars, health segments and the level time, with short pop animations when ammo or the
   token count changes and time colored against the level's targets. */
void vidcomic_hud_update_us(struct Moby *a0) {
    VidcomicHudVars *s;
    struct Hero *g;
    struct Hero *h;
    struct Hero *h2;
    s32 w;
    f32 t;
    f32 r;
    s32 v;
    s32 v2;
    s32 v3;
    s32 q1;
    s32 q2;
    s32 q3;
    s32 n;
    s32 i;
    s32 k;
    s32 c0;
    s32 c1;
    f32 pos[2];

    s = a0->pvar;
    gui_element_set_flags(0x100012, 1, 1);
    if (vidcomic_hud_relayout_us != 0) {
        vidcomic_hud_layout(a0);
    }
    g = (&hero_us);
    w = g->vidcomic_ammo;
    if (s->ammo != w) {
        s->ammo = w;
        s->timer2 = D_L30_001DDB94_0035A678;
    }
    if (g->vidcomic_weapon != 0) {
        gui_element_set_flags(0x100013, 1, 1);
        t = fast_sin_us((f32)s->timer2 * 1.5707964f / (f32)D_L30_001DDB94_0035A678);
        v = colour_lerp_us(D_L30_001DDB5C_0035A678, D_L30_001DDB60_0035A678, t);
        libc_sprintf(D_L30_001E1460_0035A678, vidcomic_hud_number_format_us, g->vidcomic_ammo);
        gui_element_set_text(0x100019, D_L30_001E1460_0035A678);
        gui_element_set_colour(0x100019, v);
        gui_element_set_size(0x100019, D_L30_001DDBAC_0035A678 + D_L30_001DDB90_0035A678 * t, D_L30_001DDBB0_0035A678 + D_L30_001DDB90_0035A678 * t);
        switch (g->vidcomic_weapon) {
        case 1:
            gui_element_set_position(0x100015, D_L30_001DDB6C_0035A678 + D_L30_001DDB8C_0035A678 * 0.5f + D_L30_001DDB80_0035A678, 1.0f - D_L30_001DDB70_0035A678 - D_L30_001DDB88_0035A678 * 0.5f);
            gui_element_set_size(0x100015, D_L30_001DDB7C_0035A678 + (D_L30_001DDB84_0035A678 - D_L30_001DDB7C_0035A678) * t, D_L30_001DDB18_0035A678 * (D_L30_001DDB7C_0035A678 + (D_L30_001DDB84_0035A678 - D_L30_001DDB7C_0035A678) * t));
            gui_element_set_sprite(0x100015, 0xED94);
            break;
        case 2:
            gui_element_set_position(0x100015, D_L30_001DDB6C_0035A678 + D_L30_001DDB8C_0035A678 * 0.5f, 1.0f - D_L30_001DDB70_0035A678 - D_L30_001DDB88_0035A678 * 0.5f);
            gui_element_set_size(0x100015, D_L30_001DDBA0_0035A678 + (D_L30_001DDB84_0035A678 - D_L30_001DDBA0_0035A678) * t, D_L30_001DDB18_0035A678 * (D_L30_001DDBA0_0035A678 + (D_L30_001DDB84_0035A678 - D_L30_001DDBA0_0035A678) * t));
            gui_element_set_sprite(0x100015, 0xED97);
            break;
        case 3:
            gui_element_set_position(0x100015, D_L30_001DDB6C_0035A678 + D_L30_001DDB8C_0035A678 * 0.5f, 1.0f - D_L30_001DDB70_0035A678 - D_L30_001DDB88_0035A678 * 0.5f);
            gui_element_set_size(0x100015, D_L30_001DDBA0_0035A678 + (D_L30_001DDB84_0035A678 - D_L30_001DDBA0_0035A678) * t, D_L30_001DDB18_0035A678 * (D_L30_001DDBA0_0035A678 + (D_L30_001DDB84_0035A678 - D_L30_001DDBA0_0035A678) * t));
            gui_element_set_sprite(0x100015, 0xED96);
            break;
        case 4:
            gui_element_set_position(0x100015, D_L30_001DDB6C_0035A678 + D_L30_001DDB8C_0035A678 * 0.5f + D_L30_001DDB98_0035A678, 1.0f - D_L30_001DDB70_0035A678 - D_L30_001DDB88_0035A678 * 0.5f);
            gui_element_set_size(0x100015, D_L30_001DDBA0_0035A678 + (D_L30_001DDB84_0035A678 - D_L30_001DDBA0_0035A678) * t, D_L30_001DDB18_0035A678 * (D_L30_001DDBA0_0035A678 + (D_L30_001DDB84_0035A678 - D_L30_001DDBA0_0035A678) * t));
            gui_element_set_sprite(0x100015, 0xED95);
            break;
        }
    } else {
        gui_element_set_flags(0x100013, 1, 0);
    }
    timer_tick_us(&s->timer2);
    if (s->unk_120 != s->tokens_collected) {
        s->unk_120 = s->tokens_collected;
        s->timer = D_L30_001DDBCC_0035A678;
    }
    t = fast_sin_us((f32)s->timer * 1.5707964f / (f32)D_L30_001DDBCC_0035A678);
    v2 = colour_lerp_us(D_L30_001DDB5C_0035A678, D_L30_001DDB58_0035A678, t);
    libc_sprintf(D_L30_001E1468_0035A678, vidcomic_hud_number_format_us, s->tokens_collected);
    gui_element_set_text(0x100021, D_L30_001E1468_0035A678);
    gui_element_set_colour(0x100021, v2);
    gui_element_set_size(0x100021, D_L30_001DDBEC_0035A678 + D_L30_001DDBC8_0035A678 * t, D_L30_001DDBF0_0035A678 + D_L30_001DDBC8_0035A678 * t);
    libc_sprintf(D_L30_001E1470_0035A678, vidcomic_hud_number_format_us, s->tokens_total);
    gui_element_set_text(0x100022, D_L30_001E1470_0035A678);
    gui_element_set_colour(0x100022, v2);
    gui_element_set_size(0x100022, D_L30_001DDBEC_0035A678 + D_L30_001DDBC8_0035A678 * t, D_L30_001DDBF0_0035A678 + D_L30_001DDBC8_0035A678 * t);
    gui_element_set_size(0x10001C, D_L30_001DDBDC_0035A678 + (D_L30_001DDBBC_0035A678 - D_L30_001DDBDC_0035A678) * t, D_L30_001DDB18_0035A678 * (D_L30_001DDBDC_0035A678 + (D_L30_001DDBBC_0035A678 - D_L30_001DDBDC_0035A678) * t));
    timer_tick_us(&s->timer);
    if (D_L30_001E1414_0035A678 <= 0.0f) {
        gui_element_set_flags(0x100023, 1, 0);
    } else {
        gui_element_set_flags(0x100023, 1, 1);
        gui_element_set_size(0x100026, D_L30_001E1410_0035A678 * D_L30_001DDC24_0035A678 / D_L30_001E1414_0035A678, D_L30_001DDC1C_0035A678);
        q1 = colour_lerp_us(D_L30_001DDC00_0035A678, D_L30_001DDC0C_0035A678, D_L30_001E1410_0035A678 / D_L30_001E1414_0035A678);
        gui_element_set_corner_colours(0x100026, q1, D_L30_001DDC00_0035A678, q1, D_L30_001DDC00_0035A678);
        gui_element_set_size(0x100027, D_L30_001E1418_0035A678 * D_L30_001DDC24_0035A678 / D_L30_001E141C_0035A678, D_L30_001DDC1C_0035A678);
        q2 = colour_lerp_us(D_L30_001DDC04_0035A678, D_L30_001DDC10_0035A678, D_L30_001E1418_0035A678 / D_L30_001E141C_0035A678);
        gui_element_set_corner_colours(0x100027, q2, D_L30_001DDC04_0035A678, q2, D_L30_001DDC04_0035A678);
        gui_element_set_size(0x100028, D_L30_001E1420_0035A678 * D_L30_001DDC24_0035A678 / D_L30_001E1424_0035A678, D_L30_001DDC1C_0035A678);
        q3 = colour_lerp_us(D_L30_001DDC08_0035A678, D_L30_001DDC14_0035A678, D_L30_001E1420_0035A678 / D_L30_001E1424_0035A678);
        gui_element_set_corner_colours(0x100028, q3, D_L30_001DDC08_0035A678, q3, D_L30_001DDC08_0035A678);
    }
    n = vidcomic_health_upgrade_count() + 5;
    k = vidcomic_health_upgrade_count();
    h = (&hero_us);
    r = (f32)h->health / ((f32)k * 20.0f + 100.0f);
    v3 = colour_lerp_us(D_L30_001DDC2C_0035A678, D_L30_001DDC30_0035A678, r);
    for (i = 0; i < 10; i++) {
        gui_element_set_flags(0x10002E + i, 1, i < n);
    }
    gui_element_get_position(0x100038, &pos[0], &pos[1]);
    gui_element_set_position(0x100038, D_L30_001DDB6C_0035A678 + D_L30_001DDC34_0035A678 + D_L30_001DDC40_0035A678 + (f32)n * vidcomic_hud_health_segment_step_us, pos[1]);
    h2 = (&hero_us);
    gui_element_set_size(0x10002D, (f32)h2->health / 200.0f * 10.0f * vidcomic_hud_health_segment_step_us, D_L30_001DDC44_0035A678);
    gui_element_set_corner_colours(0x10002D, D_L30_001DDC2C_0035A678, v3, D_L30_001DDC2C_0035A678, v3);
    if (0.8f < r) {
        gui_element_set_sprite(0x10002B, 0xED8E);
    } else if (0.6f < r) {
        gui_element_set_sprite(0x10002B, 0xED8F);
    } else if (0.4f < r) {
        gui_element_set_sprite(0x10002B, 0xED90);
    } else if (0.2f < r) {
        gui_element_set_sprite(0x10002B, 0xED91);
    } else {
        gui_element_set_sprite(0x10002B, 0xED92);
    }
    k = vidcomic_level_time(a0);
    c1 = s->fastest_target_seconds;
    c0 = k / 60;
    if (c0 < c1) {
        gui_element_set_colour(0x10003D, colour_lerp_us(D_L30_001DDB68_0035A678, D_L30_001DDB5C_0035A678, (f32)(c1 - c0) / (f32)c1));
    } else if (c0 < s->unk_118) {
        gui_element_set_colour(0x10003D, colour_lerp_us(D_L30_001DDB54_0035A678, D_L30_001DDB68_0035A678, (f32)(s->unk_118 - c0) / (f32)(s->unk_118 - c1)));
    } else if (c0 < s->unk_114) {
        gui_element_set_colour(0x10003D, colour_lerp_us(D_L30_001DDB64_0035A678, D_L30_001DDB54_0035A678, (f32)(s->unk_114 - c0) / (f32)(s->unk_114 - s->unk_118)));
    } else if (c0 < s->unk_110) {
        gui_element_set_colour(0x10003D, colour_lerp_us(D_L30_001DDB50_0035A678, D_L30_001DDB64_0035A678, (f32)(s->unk_110 - c0) / (f32)(s->unk_110 - s->unk_114)));
    } else {
        gui_element_set_colour(0x10003D, colour_lerp_us(D_L30_001DDB60_0035A678, D_L30_001DDB50_0035A678, (f32)(600 - c0) / (f32)(600 - s->unk_110)));
    }
    if (k <= 0x8C9E) {
        libc_sprintf(D_L30_001E1478_0035A678, vidcomic_hud_time_format_us, k / 3600, k / 60 % 60);
    } else {
        libc_sprintf(D_L30_001E1478_0035A678, vidcomic_hud_time_over_text_us);
    }
    gui_element_set_text(0x10003D, D_L30_001E1478_0035A678);
}
/* localdecomp:end func_L30_0035A678 */
