#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/hero/clank_ring_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00395858 */
typedef struct {
    u8 pad0[0x58];
    s32 f58;
    u8 pad5C[0x14];
    u8 f70;
    u8 f71;
    u8 pad72[2];
    s32 selected_slot;
} ClankRingMenu;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x14];
} ClankRingEntry;

typedef struct {
    s32 c[4];
} ClankRingColours;

extern s16 clank_ring_bot_count;
extern s16 clank_ring_command_counts[4];
extern s32 hud_gui;
extern s32 gui_aspect_mode;
extern f32 gui_y_scale;
extern s32 ring_slot_count;
extern ClankRingEntry **ring_slot_tables;
extern s32 quick_select_page;
extern u8 clank_ring_blink_frames;
extern s32 clank_ring_x;
extern s32 clank_ring_y;
extern s32 clank_ring_radius_x;
extern s32 clank_ring_radius_y;
extern ClankRingColours clank_ring_shadow_colours;
extern ClankRingColours clank_ring_label_text_ids;
__asm__(".extern D_001D9EB4, 16");
__asm__(".extern D_001D9EB6, 16");
__asm__(".extern D_001D5C78, 16");
__asm__(".extern D_001DA070, 16");
__asm__(".extern D_001DA074, 16");
__asm__(".extern D_001D9EE8, 16");
__asm__(".extern D_001D9EF0, 16");
__asm__(".extern D_001D5D8C, 16");
__asm__(".extern D_001D5D94, 16");
__asm__(".extern D_001D5CAC, 4");
__asm__(".extern D_001D5DA8, 1");
__asm__(".extern D_001D5D88, 4");
__asm__(".extern D_001D5D90, 4");

/* Screen y in the HUD's scale, rounded; the video-mode test (`gui_aspect_mode` == 1) picks one of two
   offsets that are both zero, which leaves retail's li 1 / lw `gui_aspect_mode` before each rounding. */
static __inline__ s32 Round_00395858(f32 v) {
    f32 z0 = 0.0f, z1 = 0.0f;

    return (s32)(v * gui_y_scale + 0.5f + (gui_aspect_mode == 1 ? z0 : z1));
}

extern void widget3d_set_aspect_correction(u8);
extern s32 widget3d_archive_find(u8 *, s32);
/* `widget3d_draw_scaled` under this caller's alias: its prototype here takes (tex, x, y, col, ...), the order
   src/frontbin/3AC638.c uses, so the RTL loads $f12 before $a1 as retail. */
extern void widget3d_draw_scaled(s32, f32, f32, s32, f32, f32, f32);
extern s32 color_pulse_blend(s32, s32, s32, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite_gradient(s32, s32, s32, s32, s32, s32 *);
extern s32 text_get(s32);
extern s32 libc_strlen(char *);
extern s32 colour_lerp(s32, s32, f32);
extern void font_draw_centered(s32, s32, unsigned long, char *, s32);

/* Draws Clank's four-slot command ring. Unavailable commands appear gray. An available selection
   flashes and displays its label. The plain and the unavailable colours share one
   store group (the goto), which retail's register priorities need. */
s32 clank_ring_draw(ClankRingMenu *self) {
    s32 colors[4];
    s32 colors2[4];
    ClankRingColours base;
    ClankRingColours frame;
    f32 panel_fade;
    f32 label_fade;
    f32 factor;
    s32 sum;
    s32 selection_available;
    s32 last_available;
    s32 i;
    s32 selected_slot;
    u8 *fade = &self->f70;

    panel_fade = fade[0] * 0.125f;
    sum = clank_ring_command_counts[1] + clank_ring_command_counts[3] + clank_ring_command_counts[2];
    if (1.0f < panel_fade) {
        panel_fade = 1.0f;
    } else if (panel_fade < 0.0f) {
        panel_fade = 0.0f;
    }
    label_fade = fade[1] * 0.125f;
    if (1.0f < label_fade) {
        label_fade = 1.0f;
    } else if (label_fade < 0.0f) {
        label_fade = 0.0f;
    }
    widget3d_set_aspect_correction(1);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(hud_gui + 0x7090), 0x88), 129.0f, (f32)Round_00395858(208.0f), 0x41083471, 1.0f, 1.0f, 0.0f);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(hud_gui + 0x7090), 0x88), 129.0f, (f32)Round_00395858(208.0f), 0x41083471, -1.0f, 1.0f, 0.0f);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(hud_gui + 0x7090), 0x87), 129.0f, (f32)Round_00395858(208.0f), 0x462299DE, 1.0f, 1.0f, 0.0f);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(hud_gui + 0x7090), 0x87), 129.0f, (f32)Round_00395858(208.0f), 0x462299DE, -1.0f, 1.0f, 0.0f);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(hud_gui + 0x7090), 0x86), 129.0f, (f32)Round_00395858(208.0f), 0x462299DE, 1.0f, 1.0f, 0.0f);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(hud_gui + 0x7090), 0x86), 129.0f, (f32)Round_00395858(208.0f), 0x462299DE, -1.0f, 1.0f, 0.0f);
    if (self->selected_slot >= 0) {
        colors[0] = color_pulse_blend(0x80442D00, 0x80FFDE8D, 0x19, 0, 0, 0);
        factor = (f32)(self->selected_slot - 1);
        if (factor < 0.0f) {
            factor = 3.0f;
        }
        widget3d_draw_scaled(widget3d_archive_find((u8 *)(hud_gui + 0x7090), 0x89), 129.0f, (f32)Round_00395858(208.0f), colors[0], 1.0f, 1.0f, factor);
    }
    clank_ring_blink_frames++;
    selection_available = 0;
    base = clank_ring_shadow_colours;
    last_available = 0;
    i = 0;
    for (; i < ring_slot_count; i++) {
        f32 angle;
        s32 x;
        s32 y;
        s32 type;
        s32 draw_backdrop;
        s32 available;
        s32 col;

        angle = angle_add(((f32)i + (f32)i) * 3.1415927f / (f32)ring_slot_count - 3.1415927f + 0.0f, 1.5707964f);
        x = clank_ring_x + (s32)((f32)clank_ring_radius_x * fast_cos(angle));
        y = clank_ring_y + (s32)((f32)clank_ring_radius_y * fast_sin(angle));
        if (ring_slot_tables[quick_select_page][i].f0 == 0) {
            continue;
        }
        type = ring_slot_tables[quick_select_page][i].f4;
        draw_backdrop = 0;
        if (type == 6 && clank_ring_command_counts[0] == 0) {
            type = 7;
        }
        available = 0;
        switch (type) {
        case 2:
            if (clank_ring_bot_count != 0) {
                if (i == self->selected_slot) selection_available = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x6000FF00;
                available = 1; draw_backdrop = 1;
            }
            break;
        case 3:
            if (clank_ring_bot_count != 0) {
                if (i == self->selected_slot) selection_available = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x6029A1FF;
                draw_backdrop = 1; available = 1;
            }
            break;
        case 0:
            if (clank_ring_bot_count != 0 && sum < clank_ring_bot_count) {
                if (i == self->selected_slot) selection_available = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x600000FF;
                draw_backdrop = 1; available = 1;
            }
            break;
        case 1:
            if (clank_ring_bot_count != 0 && sum < clank_ring_bot_count) {
                if (i == self->selected_slot) selection_available = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x60FF0000;
                draw_backdrop = 1; available = 1;
            }
            break;
        case 6: case 7:
            if (clank_ring_command_counts[1] != 0) { if (i == self->selected_slot) selection_available = 1; available = 1; }
            break;
        case 4:
            if (clank_ring_command_counts[2] != 0) { if (i == self->selected_slot) selection_available = 1; available = 1; }
            break;
        case 8:
            if (clank_ring_command_counts[3] != 0) { if (i == self->selected_slot) selection_available = 1; available = 1; }
            break;
        case 9:
            if (clank_ring_bot_count != 0) { if (i == self->selected_slot) selection_available = 1; available = 1; }
            break;
        }
        if (draw_backdrop) {
            hud_draw_sprite_gradient(hud_get_texture(ring_slot_tables[quick_select_page][i].f0, 10), x + 2, Round_00395858((f32)(y + 2)), Round_00395858(28.0f), 0x1A, colors);
        }
        if (available) {
            if (self->selected_slot == i) {
                s32 c = (clank_ring_blink_frames & 0x10) ? 0x80FFFFFF : 0x706EC8FF;

                colors2[3] = colors2[2] = colors2[1] = colors2[0] = c;
                goto drawn;
            }
            col = 0x706EC8FF;
        } else {
            col = 0x40808080;
        }
        colors2[3] = colors2[2] = colors2[1] = colors2[0] = col;
    drawn:
        hud_draw_sprite_gradient(hud_get_texture(ring_slot_tables[quick_select_page][i].f0, type), x + 2, Round_00395858((f32)(y + 2)), Round_00395858(30.0f), 0x1C, base.c);
        hud_draw_sprite_gradient(hud_get_texture(ring_slot_tables[quick_select_page][i].f0, type), x, Round_00395858((f32)y), Round_00395858(30.0f), 0x1C, colors2);
        last_available = available;
    }
    {
        s32 c = 0x7069C3F0;

        if (last_available) {
            if (clank_ring_blink_frames & 0x10) {
                c = 0x80FFFFFF;
            }
        } else {
            c = 0x3869C3F0;
        }
        frame.c[3] = frame.c[2] = frame.c[1] = frame.c[0] = c;
    }
    hud_draw_sprite_gradient(hud_get_texture(0xED47, 0), clank_ring_x + 2, Round_00395858((f32)(clank_ring_y + 2)), Round_00395858(30.0f), 0x1C, base.c);
    hud_draw_sprite_gradient(hud_get_texture(0xED47, 0), clank_ring_x, Round_00395858((f32)clank_ring_y), Round_00395858(30.0f), 0x1C, frame.c);
    selected_slot = self->selected_slot;
    if (selection_available && selected_slot >= 0 && selected_slot < 4) {
        char *label;

        frame = clank_ring_label_text_ids;
        label = (char *)text_get(frame.c[selected_slot]);
        if (label != 0 && libc_strlen(label) != 0) {
            s32 c1;
            s32 c2;

            factor = label_fade * panel_fade;
            c1 = colour_lerp(0x0066CCFF, 0x8066CCFF, factor);
            c2 = colour_lerp(0, 0x80000000, factor);
            font_draw_centered(0x83, Round_00395858(287.0f), c2, label, -1);
            font_draw_centered(0x81, Round_00395858(285.0f), c1, label, -1);
        }
    }
    /* FAKEMATCH: do { } while (0) group, as rac2 src/pal/game/0034F068-menu-g8.c: its loop notes
       make flow count self's last read at a deeper loop level, so global allocates self ($s4)
       before y + 2 ($s5), as retail. (rac2's own copy of this panel, src/pal/game/0028DC40-g8.c,
       has a do-while(0) group too.) A group anywhere else moves code: its LOOP_BEG aligns the next
       label, and only this block's next label (the epilogue's) is already 8-byte aligned. */
    do {
        return self->f58;
    } while (0);
}
/* localdecomp:end func_00395858 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00396620);
