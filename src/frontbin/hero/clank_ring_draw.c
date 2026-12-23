#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/hero/clank_ring_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 394F48.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u8 pad[0x58]; s32 w; s32 h; union { s32 flags; u8 c; } u; } S_38EDE8;
extern void hud_counter_init(void *);
extern s32 hud_apply_anchor(S_38EDE8 *p, s32 *x, s32 *y);
extern void hud_counter_init(void *arg);

/* localdecomp:start func_00395478 */
typedef struct {
    u8 pad0[0x58];
    s32 f58;
    u8 pad5C[0x14];
    u8 f70;
    u8 f71;
    u8 pad72[2];
    s32 f74;
} ClankCommandRing;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x14];
} ClankRingSlot;

typedef struct {
    s32 c[4];
} CornerColors;

extern s16 clank_ring_bot_count;
extern s16 D_001D9EB6[4];
extern s32 gui_memory_map;
extern s32 gui_widescreen_enabled;
extern f32 gui_aspect_scale_x;
extern s32 front_ring_slot_count;
extern ClankRingSlot **ring_slot_tables;
extern s32 quick_select_page;
extern u8 clank_ring_flash_timer;
extern s32 clank_ring_center_x;
extern s32 clank_ring_center_y;
extern s32 clank_ring_radius_x;
extern s32 clank_ring_radius_y;
extern CornerColors clank_ring_shadow_colors;
extern CornerColors clank_ring_command_text_ids;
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

/* Screen y in the HUD's scale, rounded; the video-mode test (`gui_widescreen_enabled` == 1) picks one of two
   offsets that are both zero, which leaves retail's li 1 / lw `gui_widescreen_enabled` before each rounding. */
static __inline__ s32 Round_00395478(f32 v) {
    f32 z0 = 0.0f, z1 = 0.0f;

    return (s32)(v * gui_aspect_scale_x + 0.5f + (gui_widescreen_enabled == 1 ? z0 : z1));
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
s32 clank_ring_draw(ClankCommandRing *ring) {
    s32 colors[4];
    s32 colors2[4];
    CornerColors base;
    CornerColors frame;
    f32 open_fraction;
    f32 name_fraction;
    f32 f;
    s32 active_count;
    s32 selected_available;
    s32 last_available;
    s32 i;
    s32 selection;
    u8 *fade = &ring->f70;

    open_fraction = fade[0] * 0.125f;
    active_count = D_001D9EB6[1] + D_001D9EB6[3] + D_001D9EB6[2];
    if (1.0f < open_fraction) {
        open_fraction = 1.0f;
    } else if (open_fraction < 0.0f) {
        open_fraction = 0.0f;
    }
    name_fraction = fade[1] * 0.125f;
    if (1.0f < name_fraction) {
        name_fraction = 1.0f;
    } else if (name_fraction < 0.0f) {
        name_fraction = 0.0f;
    }
    widget3d_set_aspect_correction(1);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(gui_memory_map + 0x7090), 0x88), 129.0f, (f32)Round_00395478(208.0f), 0x41083471, 1.0f, 1.0f, 0.0f);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(gui_memory_map + 0x7090), 0x88), 129.0f, (f32)Round_00395478(208.0f), 0x41083471, -1.0f, 1.0f, 0.0f);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(gui_memory_map + 0x7090), 0x87), 129.0f, (f32)Round_00395478(208.0f), 0x462299DE, 1.0f, 1.0f, 0.0f);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(gui_memory_map + 0x7090), 0x87), 129.0f, (f32)Round_00395478(208.0f), 0x462299DE, -1.0f, 1.0f, 0.0f);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(gui_memory_map + 0x7090), 0x86), 129.0f, (f32)Round_00395478(208.0f), 0x462299DE, 1.0f, 1.0f, 0.0f);
    widget3d_draw_scaled(widget3d_archive_find((u8 *)(gui_memory_map + 0x7090), 0x86), 129.0f, (f32)Round_00395478(208.0f), 0x462299DE, -1.0f, 1.0f, 0.0f);
    if (ring->f74 >= 0) {
        colors[0] = color_pulse_blend(0x80442D00, 0x80FFDE8D, 0x19, 0, 0, 0);
        f = (f32)(ring->f74 - 1);
        if (f < 0.0f) {
            f = 3.0f;
        }
        widget3d_draw_scaled(widget3d_archive_find((u8 *)(gui_memory_map + 0x7090), 0x89), 129.0f, (f32)Round_00395478(208.0f), colors[0], 1.0f, 1.0f, f);
    }
    clank_ring_flash_timer++;
    selected_available = 0;
    base = clank_ring_shadow_colors;
    last_available = 0;
    i = 0;
    for (; i < front_ring_slot_count; i++) {
        f32 ang;
        s32 x;
        s32 y;
        s32 type;
        s32 has_highlight;
        s32 available;
        s32 tint;

        ang = angle_add(((f32)i + (f32)i) * 3.1415927f / (f32)front_ring_slot_count - 3.1415927f + 0.0f, 1.5707964f);
        x = clank_ring_center_x + (s32)((f32)clank_ring_radius_x * fast_cos(ang));
        y = clank_ring_center_y + (s32)((f32)clank_ring_radius_y * fast_sin(ang));
        if (ring_slot_tables[quick_select_page][i].f0 == 0) {
            continue;
        }
        type = ring_slot_tables[quick_select_page][i].f4;
        has_highlight = 0;
        if (type == 6 && D_001D9EB6[0] == 0) {
            type = 7;
        }
        available = 0;
        switch (type) {
        case 2:
            if (clank_ring_bot_count != 0) {
                if (i == ring->f74) selected_available = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x6000FF00;
                available = 1; has_highlight = 1;
            }
            break;
        case 3:
            if (clank_ring_bot_count != 0) {
                if (i == ring->f74) selected_available = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x6029A1FF;
                has_highlight = 1; available = 1;
            }
            break;
        case 0:
            if (clank_ring_bot_count != 0 && active_count < clank_ring_bot_count) {
                if (i == ring->f74) selected_available = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x600000FF;
                has_highlight = 1; available = 1;
            }
            break;
        case 1:
            if (clank_ring_bot_count != 0 && active_count < clank_ring_bot_count) {
                if (i == ring->f74) selected_available = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x60FF0000;
                has_highlight = 1; available = 1;
            }
            break;
        case 6: case 7:
            if (D_001D9EB6[1] != 0) { if (i == ring->f74) selected_available = 1; available = 1; }
            break;
        case 4:
            if (D_001D9EB6[2] != 0) { if (i == ring->f74) selected_available = 1; available = 1; }
            break;
        case 8:
            if (D_001D9EB6[3] != 0) { if (i == ring->f74) selected_available = 1; available = 1; }
            break;
        case 9:
            if (clank_ring_bot_count != 0) { if (i == ring->f74) selected_available = 1; available = 1; }
            break;
        }
        if (has_highlight) {
            hud_draw_sprite_gradient(hud_get_texture(ring_slot_tables[quick_select_page][i].f0, 10), x + 2, Round_00395478((f32)(y + 2)), Round_00395478(28.0f), 0x1A, colors);
        }
        if (available) {
            if (ring->f74 == i) {
                s32 c = (clank_ring_flash_timer & 0x10) ? 0x80FFFFFF : 0x706EC8FF;

                colors2[3] = colors2[2] = colors2[1] = colors2[0] = c;
                goto drawn;
            }
            tint = 0x706EC8FF;
        } else {
            tint = 0x40808080;
        }
        colors2[3] = colors2[2] = colors2[1] = colors2[0] = tint;
    drawn:
        hud_draw_sprite_gradient(hud_get_texture(ring_slot_tables[quick_select_page][i].f0, type), x + 2, Round_00395478((f32)(y + 2)), Round_00395478(30.0f), 0x1C, base.c);
        hud_draw_sprite_gradient(hud_get_texture(ring_slot_tables[quick_select_page][i].f0, type), x, Round_00395478((f32)y), Round_00395478(30.0f), 0x1C, colors2);
        last_available = available;
    }
    {
        s32 c = 0x7069C3F0;

        if (last_available) {
            if (clank_ring_flash_timer & 0x10) {
                c = 0x80FFFFFF;
            }
        } else {
            c = 0x3869C3F0;
        }
        frame.c[3] = frame.c[2] = frame.c[1] = frame.c[0] = c;
    }
    hud_draw_sprite_gradient(hud_get_texture(0xED47, 0), clank_ring_center_x + 2, Round_00395478((f32)(clank_ring_center_y + 2)), Round_00395478(30.0f), 0x1C, base.c);
    hud_draw_sprite_gradient(hud_get_texture(0xED47, 0), clank_ring_center_x, Round_00395478((f32)clank_ring_center_y), Round_00395478(30.0f), 0x1C, frame.c);
    selection = ring->f74;
    if (selected_available && selection >= 0 && selection < 4) {
        char *name;

        frame = clank_ring_command_text_ids;
        name = (char *)text_get(frame.c[selection]);
        if (name != 0 && libc_strlen(name) != 0) {
            s32 text_color;
            s32 shadow_color;

            f = name_fraction * open_fraction;
            text_color = colour_lerp(0x0066CCFF, 0x8066CCFF, f);
            shadow_color = colour_lerp(0, 0x80000000, f);
            font_draw_centered(0x83, Round_00395478(287.0f), shadow_color, name, -1);
            font_draw_centered(0x81, Round_00395478(285.0f), text_color, name, -1);
        }
    }
    /* FAKEMATCH: do { } while (0) group, as rac2 src/pal/game/0034F068-menu-g8.c: its loop notes
       make flow count self's last read at a deeper loop level, so global allocates self ($s4)
       before y + 2 ($s5), as retail. (rac2's own copy of this panel, src/pal/game/0028DC40-g8.c,
       has a do-while(0) group too.) A group anywhere else moves code: its LOOP_BEG aligns the next
       label, and only this block's next label (the epilogue's) is already 8-byte aligned. */
    do {
        return ring->f58;
    } while (0);
}
/* localdecomp:end func_00395478 */

LINKER_REMNANT("asm/remnants", func_00396240);
