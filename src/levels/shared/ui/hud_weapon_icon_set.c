#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/hud_weapon_icon_set.h"

typedef struct {
    s32 v[3];
} Ids3;
typedef struct { u8 b[16]; } HudWeaponScreens;

/* localdecomp:start func_L01_0047B798 */
extern Ids3 hud_weapon_icon_ids;
extern void gui_element_set_sprite(s32 a0, s32 a1);
extern void gui_element_set_flags(s32 a0, s32 a1, s32 a2);
/* Sets the sprite of weapon HUD icon slot a1 (0-2) and hides the element when the sprite is 0. */
void hud_weapon_icon_set(s32 sprite, s32 slot) {
    Ids3 ids;
    ids = hud_weapon_icon_ids;
    gui_element_set_sprite(ids.v[slot], sprite);
    if (sprite == 0) {
        gui_element_set_flags(ids.v[slot], 1, 0);
    } else {
        gui_element_set_flags(ids.v[slot], 1, 1);
    }
}
/* localdecomp:end func_L01_0047B798 */

/* localdecomp:start func_L01_0047B820 */
__asm__(".extern D_L01_001D80E4, 4");
extern f32 hud_weapon_ammo_pulse_phase;
extern char hud_weapon_ammo_buffer[] __attribute__((section(".sdata")));
extern char hud_weapon_ammo_blank_format[];
extern char hud_weapon_ammo_count_format[];
extern char hud_weapon_ammo_format[];
extern s32 libc_sprintf(char *, char *, ...);

void hud_weapon_ammo_text(s32 ammo, s32 max_ammo) {
    if (max_ammo == 0) {
        if (ammo == 0) {
            libc_sprintf(hud_weapon_ammo_buffer, hud_weapon_ammo_blank_format);
        } else {
            libc_sprintf(hud_weapon_ammo_buffer, hud_weapon_ammo_count_format, ammo);
        }
        hud_weapon_ammo_pulse_phase = 0.0f;
        return;
    }
    if ((f32)ammo < (f32)max_ammo * 0.15f) {
        hud_weapon_ammo_pulse_phase = hud_weapon_ammo_pulse_phase + 0.060000002f;
        if (2.0f <= hud_weapon_ammo_pulse_phase) {
            hud_weapon_ammo_pulse_phase = hud_weapon_ammo_pulse_phase - 2.0f;
        }
    } else {
        if (1.0f < hud_weapon_ammo_pulse_phase) {
            hud_weapon_ammo_pulse_phase = 2.0f - hud_weapon_ammo_pulse_phase;
        }
        hud_weapon_ammo_pulse_phase = hud_weapon_ammo_pulse_phase * 0.94f;
    }
    libc_sprintf(hud_weapon_ammo_buffer, hud_weapon_ammo_format, ammo, max_ammo);
}
/* localdecomp:end func_L01_0047B820 */

/* localdecomp:start func_L01_0047B948 */
__asm__(".extern D_L01_001D80CD, 1");
extern u8 hud_weapon_built;
extern void gui_element_set_flags(s32, s32, s32);
extern s32 hud_weapon_screen(s32);
extern s32 gui_screen_pause(s32);
/* If the weapon HUD is built, hides its container and moves its screen from state 1 to 2.
   Returns whether it did. */
s32 hud_weapon_dismiss(void) {
    if (hud_weapon_built != 0) {
        gui_element_set_flags(0x20000, 1, 0);
        return gui_screen_pause(hud_weapon_screen(0));
    }
    return 0;
}
/* localdecomp:end func_L01_0047B948 */

/* localdecomp:start func_L01_0047B990 */
s32 hud_weapon_screen(s32);
s32 gui_screen_resume(s32);

/* Moves the weapon HUD screen from state 2 back to 1. */
void hud_weapon_resume(void) {
    gui_screen_resume(hud_weapon_screen(0));
}
/* localdecomp:end func_L01_0047B990 */

/* localdecomp:start func_L01_0047B9B8 */
typedef struct {
    s32 v[10];
} WeaponLevelLabels;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x66];
    s32 f68;
    u8 pad6C[0xF0 - 0x6C];
} WeaponRow;
extern u8 item_weapon_rows[];
extern s32 item_xp[];
extern WeaponRow weapon_table_l01[];
__asm__(".extern D_L01_001D80D0, 4");
extern f32 hud_weapon_xp_bar_width;
extern WeaponLevelLabels hud_weapon_level_labels;
extern s32 weapon_set_level(s32, s32);
extern void gui_model_set_bar_frame(s32, s32, s32, f32, f32);
extern s32 gui_element_set_text(s32, s32);
extern void gui_element_set_visible(s32, s32);

/* Updates the weapon HUD's XP bar and level label for an item: the XP gathered within the
   current level, or full at the last one. Items whose row starts with 0 get an empty bar and no
   label. */
void hud_weapon_xp_update(s32 item) {
    WeaponLevelLabels labels;
    s32 previous_total;
    s32 level;
    u8 *item_row;
    WeaponRow *row;
    WeaponRow *current_row;

    item_row = item_weapon_rows + item;
    row = weapon_table_l01 + *item_row;
    if (row->b0 != 0) {
        level = row->b1;
        if (row->f68 > 0) {
            previous_total = 0;
            if (level != 0) {
                weapon_set_level(item, level - 1);
                previous_total = weapon_table_l01[*item_row].f68;
                weapon_set_level(item, level);
            }
            current_row = weapon_table_l01 + *item_row;
            gui_model_set_bar_frame(0x20007, (item_xp[item] >> 5) - previous_total, current_row->f68 - previous_total, hud_weapon_xp_bar_width, 0.009f);
        } else {
            gui_model_set_bar_frame(0x20007, 1, 1, hud_weapon_xp_bar_width, 0.009f);
        }
        labels = hud_weapon_level_labels;
        gui_element_set_text(0x2000B, labels.v[level]);
        gui_element_set_visible(0x2000B, 1);
    } else {
        gui_model_set_bar_frame(0x20007, 0, 1, hud_weapon_xp_bar_width, 0.009f);
        gui_element_set_visible(0x2000B, 0);
    }
}
/* localdecomp:end func_L01_0047B9B8 */

/* localdecomp:start func_L01_0047BB98 */
extern void gui_model_set_frame(s32, f32);

/* Sets the frame of the weapon HUD's two background models to 0.07. */
void hud_weapon_background_set(void) {
    gui_model_set_frame(0x20001, 0.07f);
    gui_model_set_frame(0x20002, 0.07f);
}
/* localdecomp:end func_L01_0047BB98 */

/* localdecomp:start func_L01_0047BBE0 */
__asm__(".extern D_L01_001D80CD, 1");
__asm__(".extern D_L01_001D8170, 4");
__asm__(".extern D_L01_001D8174, 4");
__asm__(".extern D_L01_001DC1B0, 4");
extern u8 hud_weapon_built;
extern f32 hud_weapon_ammo_text_x;
extern f32 hud_weapon_ammo_text_y;
extern s32 gui_sprite_type_id_l01;
extern s32 gui_manager_l01[];
extern char hud_weapon_ammo_buffer[] __attribute__((section(".sdata")));
typedef struct GuiSpriteElement GuiSpriteElement;
typedef struct { u8 pad[16]; s32 (*test)(GuiSpriteElement *, s32); } GuiElementVtable;
struct GuiSpriteElement { u8 pad[8]; GuiElementVtable *vt; u8 padC[0x3E]; s16 f4A; };
extern void hud_weapon_icon_set(s32, s32);
extern void func_L01_00516468_0047BBE0(s32);
extern void fill_words(void *, s32, s32);
extern s32 gui_container_create(s32);
extern s32 gui_create_model(s32);
extern s32 gui_create_sprite(s32);
extern s32 gui_create_text(s32);
extern void gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern void gui_element_set_shadow_enabled(s32, s32);
extern s32 func_00392A18(void);
extern void func_L01_00517448(s32, s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_model_set_frame(s32, f32);
extern s32 gui_element_set_text(s32, s32);
extern void func_L01_00516B90(s32, s32, s32);
extern void gui_element_set_flags(s32, s32, s32);
extern s32 *gui_manager_init(void);
extern void *gui_manager_current_page(s32 *);
extern GuiSpriteElement *gui_page_find_element(void *, s32);
extern void gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern void gui_container_add(s32, s32);
extern void gui_slot_assign(s32, s32);
extern s32 gui_screen_set_state(s32, s32);

/* Start callback of the weapon HUD screen: creates its models, sprites and texts, places, sizes
   and colors them, clears the three weapon icons and adds everything to container 0x20000 in
   root slot 6. */
void hud_weapon_start(s32 screen) {
    f32 x0 = 0.074f;
    f32 x1 = 0.412f;
    f32 y1;
    f32 x2, y2, one, x3, y3;
    s32 *manager;
    GuiSpriteElement *element;
    GuiSpriteElement *sprite;

    hud_weapon_built = 1;
    func_L01_00516468_0047BBE0(1);
    fill_words(hud_weapon_ammo_buffer, 0, 0x18);
    y1 = 0.422f;
    x2 = 0.8f;
    gui_container_create(0x20000);
    y2 = 0.78f;
    one = 1.0f;
    x3 = 0.040599998f;
    gui_create_model(0x20001);
    y3 = 0.04996923f;
    gui_create_model(0x20002);
    gui_create_model(0x20008);
    gui_create_model(0x20009);
    gui_create_sprite(0x20004);
    gui_create_sprite(0x20005);
    gui_create_sprite(0x20006);
    gui_create_text(0x20003);
    gui_create_model(0x20007);
    gui_text_create(0x2000B, 0, 0x8066CCFF, 0.28f, 0.123f, 0.75f, 0.75f);
    gui_element_set_shadow_enabled(0x2000B, 1);
    func_L01_00517448(0x20002, func_00392A18(), 0x1F);
    func_L01_00517448(0x20001, func_00392A18(), 0x20);
    func_L01_00517448(0x20007, func_00392A18(), 0x6F);
    func_L01_00517448(0x20008, func_00392A18(), 0x4E);
    func_L01_00517448(0x20009, func_00392A18(), 0x4F);
    gui_element_set_position(0x20004, 0.0745f, 0.086666f);
    gui_element_set_position(0x20005, x0, 0.189f);
    gui_element_set_position(0x20006, x0, 0.258f);
    gui_element_set_position(0x20009, x1, y1);
    gui_element_set_position(0x20008, x1, y1);
    gui_element_set_position(0x20003, hud_weapon_ammo_text_x, hud_weapon_ammo_text_y);
    gui_element_set_position(0x20007, 0.4940f, 0.495f);
    gui_element_set_size(0x20009, x2, y2);
    gui_element_set_size(0x20008, x2, y2);
    gui_element_set_size(0x20001, one, one);
    gui_element_set_size(0x20002, one, one);
    gui_element_set_size(0x20004, 0.057749998f, 0.07107692f);
    gui_element_set_size(0x20005, x3, y3);
    gui_element_set_size(0x20006, x3, y3);
    gui_element_set_size(0x20003, one, one);
    gui_element_set_colour(0x20001, 0x331465B7);
    gui_element_set_colour(0x20002, 0x332299DE);
    gui_element_set_colour(0x20004, 0x706EC8FF);
    gui_element_set_colour(0x20003, 0x7075D5FF);
    gui_element_set_colour(0x20007, 0x706EC8FF);
    gui_element_set_colour(0x20009, 0x331465B7);
    gui_element_set_colour(0x20008, 0x332299DE);
    gui_element_set_colour(0x20005, 0x506EC8FF);
    gui_element_set_colour(0x20006, 0x306EC8FF);
    gui_model_set_frame(0x20007, 0.0f);
    gui_element_set_text(0x20003, (s32)hud_weapon_ammo_buffer);
    func_L01_00516B90(0x20003, 3, 1);
    gui_element_set_flags(0x20003, 0x40, 1);
    hud_weapon_icon_set(0, 0);
    hud_weapon_icon_set(0, 1);
    hud_weapon_icon_set(0, 2);
    manager = gui_manager_l01;
    if (manager[1] == 0) {
        manager = gui_manager_init();
    }
    element = gui_page_find_element(gui_manager_current_page(manager), 0x20004);
    sprite = (element != 0 && element->vt->test(element, gui_sprite_type_id_l01)) ? element : 0;
    sprite->f4A = 0;
    gui_sprite_create(0x2000A, 0x332299DE, 0, 0.074f, 0.224f, 0.05f, 0.005f);
    gui_container_add(0x20000, 0x20001);
    gui_container_add(0x20000, 0x20002);
    gui_container_add(0x20000, 0x20009);
    gui_container_add(0x20000, 0x20008);
    gui_container_add(0x20000, 0x2000A);
    gui_container_add(0x20000, 0x20004);
    gui_container_add(0x20000, 0x20005);
    gui_container_add(0x20000, 0x20006);
    gui_container_add(0x20000, 0x20003);
    gui_container_add(0x20000, 0x20007);
    gui_container_add(0x20000, 0x2000B);
    gui_slot_assign(6, 0x20000);
    gui_screen_set_state(screen, 1);
    func_L01_00516468_0047BBE0(0);
}
/* localdecomp:end func_L01_0047BBE0 */

/* localdecomp:start func_L01_0047C220 */
extern s32 hud_weapon_screen(s32);
extern s32 gui_screen_get_state(s32);
extern void gui_element_set_flags(s32, s32, s32);
__asm__(".extern D_L01_001D80C8, 4");
__asm__(".extern D_L01_001D80CC, 1");
extern s32 hud_weapon_timer;
extern u8 hud_weapon_hidden;

/* If the weapon HUD screen is running, shows it for the given number of frames; 0 hides it. */
void hud_weapon_show(s32 frames) {
    if (gui_screen_get_state(hud_weapon_screen(0)) == 1) {
        hud_weapon_timer = frames;
        hud_weapon_hidden = 0;
        gui_element_set_flags(0x20000, 1, frames != 0);
    }
}
/* localdecomp:end func_L01_0047C220 */

/* localdecomp:start func_L01_0047C278 */
__asm__(".extern D_L01_001D80C8, 4");
__asm__(".extern D_L01_001D80CC, 1");
__asm__(".extern D_L01_001D80E4, 4");
extern s32 hud_weapon_timer;
extern u8 hud_weapon_hidden;
extern f32 hud_weapon_ammo_pulse_phase;
extern f32 fast_cos(f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_element_set_flags(s32, s32, s32);
extern void hud_weapon_background_set(void);


/* Per-frame update of the weapon HUD: while its timer runs, colors the ammo text by the low-ammo
   pulse and counts down; afterwards it hides the container. Then sets the backgrounds. */
void hud_weapon_update(void) {
    f32 phase;
    f32 pulse;
    if (hud_weapon_timer != 0) {
        phase = hud_weapon_ammo_pulse_phase;
        if (1.0f < phase) {
            pulse = 2.0f - phase;
        } else {
            pulse = phase;
        }
        pulse = fast_cos(pulse * 3.1415927f);
        gui_element_set_colour(0x20003, colour_lerp(0x8066CCFF, 0x60202080, (1.0f - pulse) * 0.5f));
        hud_weapon_timer--;
    } else {
        ((s32 (*)(s32, s32, s32))gui_element_set_flags)(0x20000, 1, 0);
        hud_weapon_hidden = 1;
    }
    hud_weapon_background_set();
}
/* localdecomp:end func_L01_0047C278 */

/* localdecomp:start func_L01_0047C348 */
__asm__(".extern D_L01_001D80CD, 1");
extern u8 hud_weapon_built;
extern s32 gui_slot_release();

/* Stop callback of the weapon HUD screen: marks it as not built and releases root slot 6. */
void hud_weapon_stop(void) {
    hud_weapon_built = 0;
    gui_slot_release(6);
}
/* localdecomp:end func_L01_0047C348 */

/* localdecomp:start func_L01_0047C368 */
extern s32 hud_weapon_screen(s32);
extern void hud_weapon_update();

extern void hud_weapon_start(s32);
extern void hud_weapon_stop(void);
extern void hud_weapon_update(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
__asm__(".extern D_L01_001E0498, 4");
__asm__(".extern D_L01_001E04B8, 4");
__asm__(".extern D_L01_001E04D8, 4");
__asm__(".extern D_L01_001E04F8, 4");
__asm__(".extern D_L01_001E0480, 8");
__asm__(".extern D_L01_001E04A0, 8");
__asm__(".extern D_L01_001E04C0, 8");
__asm__(".extern D_L01_001E04E0, 8");
extern s32 hud_weapon_screen_ready_0;
extern s32 hud_weapon_screen_ready_1;
extern s32 hud_weapon_screen_ready_2;
extern s32 hud_weapon_screen_ready_3;
extern s32 hud_weapon_screen_record_0[2];
extern s32 hud_weapon_screen_record_1[2];
extern s32 hud_weapon_screen_record_2[2];
extern s32 hud_weapon_screen_record_3[2];
extern HudWeaponScreens hud_weapon_screens[];
/* Returns the weapon HUD screen record for index idx, constructing the four records with their
   start, stop and update callbacks on first use. */
s32 hud_weapon_screen(s32 index) {
    HudWeaponScreens screens;
    if (hud_weapon_screen_ready_0 == 0) {
        gui_screen_init(hud_weapon_screen_record_0, (s32)hud_weapon_start, (s32)hud_weapon_stop, (s32)hud_weapon_update, 0, 0);
        hud_weapon_screen_ready_0 = 1;
    }
    if (hud_weapon_screen_ready_1 == 0) {
        gui_screen_init(hud_weapon_screen_record_1, (s32)hud_weapon_start, (s32)hud_weapon_stop, (s32)hud_weapon_update, 0, 0);
        hud_weapon_screen_ready_1 = 1;
    }
    if (hud_weapon_screen_ready_2 == 0) {
        gui_screen_init(hud_weapon_screen_record_2, (s32)hud_weapon_start, (s32)hud_weapon_stop, (s32)hud_weapon_update, 0, 0);
        hud_weapon_screen_ready_2 = 1;
    }
    if (hud_weapon_screen_ready_3 == 0) {
        gui_screen_init(hud_weapon_screen_record_3, (s32)hud_weapon_start, (s32)hud_weapon_stop, (s32)hud_weapon_update, 0, 0);
        hud_weapon_screen_ready_3 = 1;
    }
    screens = hud_weapon_screens[0];
    return *(s32 *)(screens.b + (index << 2));
}
/* localdecomp:end func_L01_0047C368 */

/* localdecomp:start func_L01_0047C4A8 */
__asm__(".extern D_L01_001E0518, 8");
__asm__(".extern D_L01_001E0530, 4");
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern void hud_gauges_start_0047C4A8(void);
extern void hud_gauges_stop_0047C4A8(void);
extern void hud_gauges_update_0047C4A8(void);
extern s32 hud_gauges_screen_record[2];
extern s32 hud_gauges_screen_ready;
/* Returns the gauge HUD screen record, constructing it with its start, stop and update callbacks
   on first use. */
s32 *hud_gauges_screen(void) {
    if (hud_gauges_screen_ready == 0) {
        gui_screen_init(hud_gauges_screen_record, (s32)hud_gauges_start_0047C4A8, (s32)hud_gauges_stop_0047C4A8, (s32)hud_gauges_update_0047C4A8, 0, 0);
        hud_gauges_screen_ready = 1;
    }
    return hud_gauges_screen_record;
}
/* localdecomp:end func_L01_0047C4A8 */

/* localdecomp:start func_L01_0047C4F8 */
extern void hud_gauges_build_0047C4F8();

/* Start callback of the gauge screen: builds the gauges. */
void hud_gauges_start(void) {
    hud_gauges_build_0047C4F8();
}
/* localdecomp:end func_L01_0047C4F8 */

/* localdecomp:start func_L01_0047C518 */
extern void hud_gauges_release_slot_0047C518();

/* Stop callback of the gauge screen: releases its root slot. */
void hud_gauges_stop(void) {
    hud_gauges_release_slot_0047C518();
}
/* localdecomp:end func_L01_0047C518 */

/* localdecomp:start func_L01_0047C538 */
__asm__(".extern D_L01_001D8188_0047C538, 8");
__asm__(".extern D_L01_001D8198_0047C538, 8");
__asm__(".extern D_L01_001D81A8_0047C538, 8");
__asm__(".extern D_L01_001D81B8_0047C538, 4");
extern s32 hud_gauge_timers_0047C538[2];
extern s32 hud_gauge_icons_0047C538[2];
extern f32 hud_gauge_fractions_0047C538[2];
extern s32 hud_gauge_show_frames_0047C538;
extern s32 timer_tick(void *);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_sprite(s32 a0, s32 a1);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_model_set_frame(s32, f32);
extern void gui_sprite_set_image_and_param(s32, s32, s32);

/* Per-frame update of the four gauges: each one whose timer has run out is hidden; the others
   fade in with the timer, set their model frame from the fraction and show their icon sprite
   unless its value is -1. */
void hud_gauges_update(void) {
    s32 i;
    s32 element_id;
    s32 alpha;
    f32 fade;

    for (i = 0; i < 4; i++) {
        element_id = i * 5 + 0x550001;
        if (timer_tick(&hud_gauge_timers_0047C538[i]) != 0) {
            gui_element_set_visible(element_id, 0);
            gui_element_set_sprite(element_id + 4, 0);
        } else {
            gui_element_set_visible(element_id, 1);
            fade = (f32)hud_gauge_timers_0047C538[i] / (f32)(hud_gauge_show_frames_0047C538 - 1);
            alpha = (s32)(fade * 51.0f) << 24;
            gui_element_set_colour(element_id + 1, alpha | 0x1465B7);
            gui_element_set_colour(element_id + 2, alpha | 0x2299DE);
            gui_element_set_colour(element_id + 3, ((s32)(fade * 128.0f) << 24) | 0x66CCFF);
            gui_model_set_frame(element_id + 3, 1.0f - hud_gauge_fractions_0047C538[i]);
            if (hud_gauge_icons_0047C538[i] != -1) {
                gui_element_set_visible(element_id + 4, 1);
                gui_sprite_set_image_and_param(element_id + 4, 0xED59, hud_gauge_icons_0047C538[i]);
                gui_element_set_colour(element_id + 4, ((s32)(fade * 112.0f) << 24) | 0x6EC8FF);
            } else {
                gui_element_set_visible(element_id + 4, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_0047C538 */

/* localdecomp:start func_L01_0047C728 */
__asm__(".extern D_L01_001D81BC, 4");
__asm__(".extern D_L01_001D81C0, 4");
__asm__(".extern D_L01_001D81C4, 4");
__asm__(".extern D_L01_001D81C8, 4");
extern f32 hud_gauges_x;
extern f32 hud_gauges_y;
extern f32 hud_gauges_row_step_x;
extern f32 hud_gauges_row_step_y;
extern void gui_l01_container_create_0047C728(s32);
extern void hud_gauge_create(s32, f32, f32, f32);
extern void gui_container_add(s32, s32);
extern void gui_slot_assign(s32, s32);

/* Creates container 0x550000 with four gauges in two rows of mirrored pairs and puts it in root
   slot 12. */
void hud_gauges_build(void) {
    s32 i;
    s32 element_id = 0x550001;
    gui_l01_container_create_0047C728(0x550000);
    for (i = 0; i < 4; i++) {
        f32 row = (f32)(i >> 1);
        f32 x = hud_gauges_x + row * hud_gauges_row_step_x;
        f32 y = hud_gauges_y + row * hud_gauges_row_step_y;
        if (i & 1) {
            hud_gauge_create(element_id, 1.0f - x, y, -1.0f);
        } else {
            hud_gauge_create(element_id, x, y, 1.0f);
        }
        gui_container_add(0x550000, element_id);
        element_id += 5;
    }
    gui_slot_assign(12, 0x550000);
}
/* localdecomp:end func_L01_0047C728 */

/* localdecomp:start func_L01_0047C800 */
__asm__(".extern D_L01_001D81CC, 4");
__asm__(".extern D_L01_001D81D0, 4");
__asm__(".extern D_L01_001D81D4, 4");
extern f32 hud_gauge_icon_width;
extern f32 hud_gauge_icon_offset_x;
extern f32 hud_gauge_icon_offset_y;
extern void gui_l01_container_create_0047C800(s32);
extern void gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern void gui_container_add_four(s32, s32, s32, s32, s32);

/* Creates one gauge: a container with three models and a sprite at (x, y), mirrored by side (1
   or -1). */
void hud_gauge_create(s32 element_id, f32 x, f32 y, f32 side) {
    gui_l01_container_create_0047C800(element_id);
    gui_model_create(element_id + 1, 0x71, 0x331465B7, x, y, -side, -1.0f, 0.0f);
    gui_model_create(element_id + 2, 0x70, 0x332299DE, x, y, -side, -1.0f, 0.0f);
    gui_model_create(element_id + 3, 0x72, 0x8066CCFF, x, y, -side, -1.0f, 0.0f);
    gui_sprite_create(element_id + 4, 0x706EC8FF, 0, x + hud_gauge_icon_offset_x * side, y + hud_gauge_icon_offset_y * side, hud_gauge_icon_width, hud_gauge_icon_width * 1.2307693f);
    gui_container_add_four(element_id, element_id + 1, element_id + 2, element_id + 3, element_id + 4);
}
/* localdecomp:end func_L01_0047C800 */

/* localdecomp:start func_L01_0047C970 */
extern s32 gui_slot_release();
/* Releases root slot 12 of the GUI. */
void hud_gauges_release_slot(void) {
    ((void (*)(s32))gui_slot_release)(12);
}
/* localdecomp:end func_L01_0047C970 */

/* localdecomp:start func_L01_0047C990 */
__asm__(".extern D_L01_001D8188, 8");
__asm__(".extern D_L01_001D8198, 8");
__asm__(".extern D_L01_001D81A8, 8");
__asm__(".extern D_L01_001D81B8, 4");
extern s32 hud_gauge_timers[2];
extern s32 hud_gauge_icons[2];
extern f32 hud_gauge_fractions[2];
extern s32 hud_gauge_show_frames;

/* Keeps gauge idx visible: advances its timer by 2 up to the full time (half of it with flag
   set) and stores its fill fraction, clamped to 0..1, and its icon value (-1 for no icon). */
void hud_l01_gauge_show(s32 icon_value, s32 gauge, u8 flag, f32 fraction) {
    if (fraction > 1.0f) {
        fraction = 1.0f;
    }
    if (fraction < 0.0f) {
        fraction = 0.0f;
    }
    hud_gauge_timers[gauge] += 2;
    hud_gauge_fractions[gauge] = fraction;
    if (flag) {
        if (hud_gauge_show_frames >> 1 < hud_gauge_timers[gauge]) {
            hud_gauge_timers[gauge] = hud_gauge_show_frames >> 1;
        }
    } else {
        if (hud_gauge_show_frames < hud_gauge_timers[gauge]) {
            hud_gauge_timers[gauge] = hud_gauge_show_frames;
        }
    }
    hud_gauge_icons[gauge] = icon_value;
}
/* localdecomp:end func_L01_0047C990 */

LINKER_REMNANT("asm/levels", func_L01_0047CA30);
