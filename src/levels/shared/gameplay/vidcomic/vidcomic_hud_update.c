#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_hud_update.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_0035B780 */
extern s32 gui_element_set_flags(s32, s32, s32);
extern void vidcomic_hud_layout(void *);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 timer_tick(void *);
extern s32 vidcomic_health_upgrade_count(void);
extern s32 vidcomic_level_time(void *);
extern s32 libc_sprintf();
extern char vidcomic_hud_number_format[];
extern char vidcomic_hud_time_format[];
extern char vidcomic_hud_time_over_text[];
extern char vidcomic_hud_ammo_text[8];
extern char vidcomic_hud_tokens_text[8];
extern char vidcomic_hud_tokens_total_text[8];
extern char vidcomic_hud_time_text[8];
extern f32 vidcomic_hud_bar1_value;
__asm__(".extern D_L30_001E1410, 16");
extern f32 vidcomic_hud_bar1_max;
__asm__(".extern D_L30_001E1414, 16");
extern f32 vidcomic_hud_bar2_value;
__asm__(".extern D_L30_001E1418, 16");
extern f32 vidcomic_hud_bar2_max;
__asm__(".extern D_L30_001E141C, 16");
extern f32 vidcomic_hud_bar3_value;
__asm__(".extern D_L30_001E1420, 16");
extern f32 vidcomic_hud_bar3_max;
__asm__(".extern D_L30_001E1424, 16");
typedef struct {
    /* 0x000 */ u8 unk_00[0xE4];
    /* 0x0E4 */ s32 tokens_collected;
    /* 0x0E8 */ s32 tokens_total;
    /* 0x0EC */ u8 unk_EC[0x24];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 fastest_target_seconds;
    /* 0x120 */ s32 tokens_collected2;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 ammo;
    /* 0x12C */ s32 unk_12C;
} VidcomicHudVars;
extern struct Hero hero;
extern f32 vidcomic_hud_aspect;
__asm__(".extern D_L30_001DDAD8, 4");
extern s32 vidcomic_hud_time_color_slow;
__asm__(".extern D_L30_001DDB10, 4");
extern s32 vidcomic_hud_time_color_mid;
__asm__(".extern D_L30_001DDB14, 4");
extern s32 vidcomic_hud_token_pop_color;
__asm__(".extern D_L30_001DDB18, 4");
extern s32 vidcomic_hud_text_color;
__asm__(".extern D_L30_001DDB1C, 4");
extern s32 vidcomic_hud_ammo_pop_color;
__asm__(".extern D_L30_001DDB20, 4");
extern s32 vidcomic_hud_time_color_late;
__asm__(".extern D_L30_001DDB24, 4");
extern s32 vidcomic_hud_sprite_color;
__asm__(".extern D_L30_001DDB28, 4");
extern f32 vidcomic_hud_margin_x;
__asm__(".extern D_L30_001DDB2C, 4");
extern f32 vidcomic_hud_margin_y;
__asm__(".extern D_L30_001DDB30, 4");
extern f32 vidcomic_hud_wrench_icon_size;
__asm__(".extern D_L30_001DDB3C, 4");
extern f32 vidcomic_hud_wrench_icon_offset_x;
__asm__(".extern D_L30_001DDB40, 4");
extern f32 vidcomic_hud_weapon_cap_width;
__asm__(".extern D_L30_001DDB44, 4");
extern f32 vidcomic_hud_weapon_cap_height;
__asm__(".extern D_L30_001DDB48, 4");
extern f32 vidcomic_hud_weapon_icon_area_width;
__asm__(".extern D_L30_001DDB4C, 4");
extern f32 vidcomic_hud_ammo_pop_scale;
__asm__(".extern D_L30_001DDB50, 4");
extern s32 vidcomic_hud_ammo_pop_frames;
__asm__(".extern D_L30_001DDB54, 4");
extern f32 vidcomic_hud_weapon4_icon_offset_x;
__asm__(".extern D_L30_001DDB58, 4");
extern f32 vidcomic_hud_weapon_icon_size;
__asm__(".extern D_L30_001DDB60, 4");
extern f32 vidcomic_hud_ammo_scale_x;
__asm__(".extern D_L30_001DDB6C, 4");
extern f32 vidcomic_hud_ammo_scale_y;
__asm__(".extern D_L30_001DDB70, 4");
extern f32 vidcomic_hud_token_cap_width;
__asm__(".extern D_L30_001DDB7C, 4");
extern f32 vidcomic_hud_token_pop_scale;
__asm__(".extern D_L30_001DDB88, 4");
extern s32 vidcomic_hud_token_pop_frames;
__asm__(".extern D_L30_001DDB8C, 4");
extern f32 vidcomic_hud_token_icon_size;
__asm__(".extern D_L30_001DDB9C, 4");
extern f32 vidcomic_hud_token_scale_x;
__asm__(".extern D_L30_001DDBAC, 4");
extern f32 vidcomic_hud_token_scale_y;
__asm__(".extern D_L30_001DDBB0, 4");
extern s32 vidcomic_hud_bar1_color_end;
__asm__(".extern D_L30_001DDBC0, 4");
extern s32 vidcomic_hud_bar2_color_end;
__asm__(".extern D_L30_001DDBC4, 4");
extern s32 vidcomic_hud_bar3_color_end;
__asm__(".extern D_L30_001DDBC8, 4");
extern s32 vidcomic_hud_bar1_color_start;
__asm__(".extern D_L30_001DDBCC, 4");
extern s32 vidcomic_hud_bar2_color_start;
__asm__(".extern D_L30_001DDBD0, 4");
extern s32 vidcomic_hud_bar3_color_start;
__asm__(".extern D_L30_001DDBD4, 4");
extern f32 vidcomic_hud_bar_height;
__asm__(".extern D_L30_001DDBDC, 4");
extern f32 vidcomic_hud_bar_width;
__asm__(".extern D_L30_001DDBE4, 4");
extern s32 vidcomic_hud_health_color_low;
__asm__(".extern D_L30_001DDBEC, 4");
extern s32 vidcomic_hud_health_color_full;
__asm__(".extern D_L30_001DDBF0, 4");
extern f32 vidcomic_hud_health_cap_width;
__asm__(".extern D_L30_001DDBF4, 4");
extern f32 vidcomic_hud_health_bar_offset_x;
__asm__(".extern D_L30_001DDC00, 4");
extern f32 vidcomic_hud_health_bar_height;
__asm__(".extern D_L30_001DDC04, 4");
extern f32 vidcomic_hud_health_segment_step;
__asm__(".extern D_L30_001DDC14, 4");
extern s32 vidcomic_hud_relayout;
__asm__(".extern D_L30_001DDC44, 4");

/* Refreshes the vid-comic HUD from the current state: weapon icon and ammo, token counts, the
   three bars, health segments and the level time, with short pop animations when ammo or the
   token count changes and time colored against the level's targets. */
void vidcomic_hud_update(struct Moby *controller) {
    VidcomicHudVars *vars;
    struct Hero *ratchet;
    struct Hero *hero_for_health;
    struct Hero *hero_for_bar;
    s32 ammo;
    f32 t;
    f32 health_fraction;
    s32 v;
    s32 v2;
    s32 v3;
    s32 q1;
    s32 q2;
    s32 q3;
    s32 segment_count;
    s32 i;
    s32 k;
    s32 seconds;
    s32 fastest_target_seconds;
    f32 pos[2];

    vars = controller->pvar;
    gui_element_set_flags(0x100012, 1, 1);
    if (vidcomic_hud_relayout != 0) {
        vidcomic_hud_layout(controller);
    }
    ratchet = (&hero);
    ammo = ratchet->vidcomic_ammo;
    if (vars->ammo != ammo) {
        vars->ammo = ammo;
        vars->unk_12C = vidcomic_hud_ammo_pop_frames;
    }
    if (ratchet->vidcomic_weapon != 0) {
        gui_element_set_flags(0x100013, 1, 1);
        t = fast_sin((f32)vars->unk_12C * 1.5707964f / (f32)vidcomic_hud_ammo_pop_frames);
        v = colour_lerp(vidcomic_hud_text_color, vidcomic_hud_ammo_pop_color, t);
        libc_sprintf(vidcomic_hud_ammo_text, vidcomic_hud_number_format, ratchet->vidcomic_ammo);
        gui_element_set_text(0x100019, vidcomic_hud_ammo_text);
        gui_element_set_colour(0x100019, v);
        gui_element_set_size(0x100019, vidcomic_hud_ammo_scale_x + vidcomic_hud_ammo_pop_scale * t, vidcomic_hud_ammo_scale_y + vidcomic_hud_ammo_pop_scale * t);
        switch (ratchet->vidcomic_weapon) {
        case 1:
            gui_element_set_position(0x100015, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width * 0.5f + vidcomic_hud_wrench_icon_offset_x, 1.0f - vidcomic_hud_margin_y - vidcomic_hud_weapon_cap_height * 0.5f);
            gui_element_set_size(0x100015, vidcomic_hud_wrench_icon_size + (vidcomic_hud_weapon_cap_width - vidcomic_hud_wrench_icon_size) * t, vidcomic_hud_aspect * (vidcomic_hud_wrench_icon_size + (vidcomic_hud_weapon_cap_width - vidcomic_hud_wrench_icon_size) * t));
            gui_element_set_sprite(0x100015, 0xED94);
            break;
        case 2:
            gui_element_set_position(0x100015, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width * 0.5f, 1.0f - vidcomic_hud_margin_y - vidcomic_hud_weapon_cap_height * 0.5f);
            gui_element_set_size(0x100015, vidcomic_hud_weapon_icon_size + (vidcomic_hud_weapon_cap_width - vidcomic_hud_weapon_icon_size) * t, vidcomic_hud_aspect * (vidcomic_hud_weapon_icon_size + (vidcomic_hud_weapon_cap_width - vidcomic_hud_weapon_icon_size) * t));
            gui_element_set_sprite(0x100015, 0xED97);
            break;
        case 3:
            gui_element_set_position(0x100015, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width * 0.5f, 1.0f - vidcomic_hud_margin_y - vidcomic_hud_weapon_cap_height * 0.5f);
            gui_element_set_size(0x100015, vidcomic_hud_weapon_icon_size + (vidcomic_hud_weapon_cap_width - vidcomic_hud_weapon_icon_size) * t, vidcomic_hud_aspect * (vidcomic_hud_weapon_icon_size + (vidcomic_hud_weapon_cap_width - vidcomic_hud_weapon_icon_size) * t));
            gui_element_set_sprite(0x100015, 0xED96);
            break;
        case 4:
            gui_element_set_position(0x100015, vidcomic_hud_margin_x + vidcomic_hud_weapon_icon_area_width * 0.5f + vidcomic_hud_weapon4_icon_offset_x, 1.0f - vidcomic_hud_margin_y - vidcomic_hud_weapon_cap_height * 0.5f);
            gui_element_set_size(0x100015, vidcomic_hud_weapon_icon_size + (vidcomic_hud_weapon_cap_width - vidcomic_hud_weapon_icon_size) * t, vidcomic_hud_aspect * (vidcomic_hud_weapon_icon_size + (vidcomic_hud_weapon_cap_width - vidcomic_hud_weapon_icon_size) * t));
            gui_element_set_sprite(0x100015, 0xED95);
            break;
        }
    } else {
        gui_element_set_flags(0x100013, 1, 0);
    }
    timer_tick(&vars->unk_12C);
    if (vars->tokens_collected2 != vars->tokens_collected) {
        vars->tokens_collected2 = vars->tokens_collected;
        vars->unk_124 = vidcomic_hud_token_pop_frames;
    }
    t = fast_sin((f32)vars->unk_124 * 1.5707964f / (f32)vidcomic_hud_token_pop_frames);
    v2 = colour_lerp(vidcomic_hud_text_color, vidcomic_hud_token_pop_color, t);
    libc_sprintf(vidcomic_hud_tokens_text, vidcomic_hud_number_format, vars->tokens_collected);
    gui_element_set_text(0x100021, vidcomic_hud_tokens_text);
    gui_element_set_colour(0x100021, v2);
    gui_element_set_size(0x100021, vidcomic_hud_token_scale_x + vidcomic_hud_token_pop_scale * t, vidcomic_hud_token_scale_y + vidcomic_hud_token_pop_scale * t);
    libc_sprintf(vidcomic_hud_tokens_total_text, vidcomic_hud_number_format, vars->tokens_total);
    gui_element_set_text(0x100022, vidcomic_hud_tokens_total_text);
    gui_element_set_colour(0x100022, v2);
    gui_element_set_size(0x100022, vidcomic_hud_token_scale_x + vidcomic_hud_token_pop_scale * t, vidcomic_hud_token_scale_y + vidcomic_hud_token_pop_scale * t);
    gui_element_set_size(0x10001C, vidcomic_hud_token_icon_size + (vidcomic_hud_token_cap_width - vidcomic_hud_token_icon_size) * t, vidcomic_hud_aspect * (vidcomic_hud_token_icon_size + (vidcomic_hud_token_cap_width - vidcomic_hud_token_icon_size) * t));
    timer_tick(&vars->unk_124);
    if (vidcomic_hud_bar1_max <= 0.0f) {
        gui_element_set_flags(0x100023, 1, 0);
    } else {
        gui_element_set_flags(0x100023, 1, 1);
        gui_element_set_size(0x100026, vidcomic_hud_bar1_value * vidcomic_hud_bar_width / vidcomic_hud_bar1_max, vidcomic_hud_bar_height);
        q1 = colour_lerp(vidcomic_hud_bar1_color_end, vidcomic_hud_bar1_color_start, vidcomic_hud_bar1_value / vidcomic_hud_bar1_max);
        gui_element_set_corner_colours(0x100026, q1, vidcomic_hud_bar1_color_end, q1, vidcomic_hud_bar1_color_end);
        gui_element_set_size(0x100027, vidcomic_hud_bar2_value * vidcomic_hud_bar_width / vidcomic_hud_bar2_max, vidcomic_hud_bar_height);
        q2 = colour_lerp(vidcomic_hud_bar2_color_end, vidcomic_hud_bar2_color_start, vidcomic_hud_bar2_value / vidcomic_hud_bar2_max);
        gui_element_set_corner_colours(0x100027, q2, vidcomic_hud_bar2_color_end, q2, vidcomic_hud_bar2_color_end);
        gui_element_set_size(0x100028, vidcomic_hud_bar3_value * vidcomic_hud_bar_width / vidcomic_hud_bar3_max, vidcomic_hud_bar_height);
        q3 = colour_lerp(vidcomic_hud_bar3_color_end, vidcomic_hud_bar3_color_start, vidcomic_hud_bar3_value / vidcomic_hud_bar3_max);
        gui_element_set_corner_colours(0x100028, q3, vidcomic_hud_bar3_color_end, q3, vidcomic_hud_bar3_color_end);
    }
    segment_count = vidcomic_health_upgrade_count() + 5;
    k = vidcomic_health_upgrade_count();
    hero_for_health = (&hero);
    health_fraction = (f32)hero_for_health->health / ((f32)k * 20.0f + 100.0f);
    v3 = colour_lerp(vidcomic_hud_health_color_low, vidcomic_hud_health_color_full, health_fraction);
    for (i = 0; i < 10; i++) {
        gui_element_set_flags(0x10002E + i, 1, i < segment_count);
    }
    gui_element_get_position(0x100038, &pos[0], &pos[1]);
    gui_element_set_position(0x100038, vidcomic_hud_margin_x + vidcomic_hud_health_cap_width + vidcomic_hud_health_bar_offset_x + (f32)segment_count * vidcomic_hud_health_segment_step, pos[1]);
    hero_for_bar = (&hero);
    gui_element_set_size(0x10002D, (f32)hero_for_bar->health / 200.0f * 10.0f * vidcomic_hud_health_segment_step, vidcomic_hud_health_bar_height);
    gui_element_set_corner_colours(0x10002D, vidcomic_hud_health_color_low, v3, vidcomic_hud_health_color_low, v3);
    if (0.8f < health_fraction) {
        gui_element_set_sprite(0x10002B, 0xED8E);
    } else if (0.6f < health_fraction) {
        gui_element_set_sprite(0x10002B, 0xED8F);
    } else if (0.4f < health_fraction) {
        gui_element_set_sprite(0x10002B, 0xED90);
    } else if (0.2f < health_fraction) {
        gui_element_set_sprite(0x10002B, 0xED91);
    } else {
        gui_element_set_sprite(0x10002B, 0xED92);
    }
    k = vidcomic_level_time(controller);
    fastest_target_seconds = vars->fastest_target_seconds;
    seconds = k / 50;
    if (seconds < fastest_target_seconds) {
        gui_element_set_colour(0x10003D, colour_lerp(vidcomic_hud_sprite_color, vidcomic_hud_text_color, (f32)(fastest_target_seconds - seconds) / (f32)fastest_target_seconds));
    } else if (seconds < vars->unk_118) {
        gui_element_set_colour(0x10003D, colour_lerp(vidcomic_hud_time_color_mid, vidcomic_hud_sprite_color, (f32)(vars->unk_118 - seconds) / (f32)(vars->unk_118 - fastest_target_seconds)));
    } else if (seconds < vars->unk_114) {
        gui_element_set_colour(0x10003D, colour_lerp(vidcomic_hud_time_color_late, vidcomic_hud_time_color_mid, (f32)(vars->unk_114 - seconds) / (f32)(vars->unk_114 - vars->unk_118)));
    } else if (seconds < vars->unk_110) {
        gui_element_set_colour(0x10003D, colour_lerp(vidcomic_hud_time_color_slow, vidcomic_hud_time_color_late, (f32)(vars->unk_110 - seconds) / (f32)(vars->unk_110 - vars->unk_114)));
    } else {
        gui_element_set_colour(0x10003D, colour_lerp(vidcomic_hud_ammo_pop_color, vidcomic_hud_time_color_slow, (f32)(600 - seconds) / (f32)(600 - vars->unk_110)));
    }
    if (k <= 0x8C9E) {
        libc_sprintf(vidcomic_hud_time_text, vidcomic_hud_time_format, k / 3000, k / 50 % 60);
    } else {
        libc_sprintf(vidcomic_hud_time_text, vidcomic_hud_time_over_text);
    }
    gui_element_set_text(0x10003D, vidcomic_hud_time_text);
}
/* localdecomp:end func_L30_0035B780 */
