#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_enter.h"

/* declared by functions of L39_0068A8F8.c, which this file was cut from */
extern u8 mp_menu_frame_elements[];

/* localdecomp:start func_L39_0068AAB8 */
/*
 * mp_menu_enter: Opens a menu screen (vtable +0xEC). A popup (+0x29C set) first gets a dark
 * backdrop panel (0x39000000) over its frame rectangle and runs its own open method (+0xF4).
 * Then every widget's create-elements method (+0xC) is called. A full screen instead creates
 * the shared cursor elements (six elements: panel, frame, highlight, two more and the busy
 * icon) into the shared frame table (ids 152 to 157) and hides the busy icon. At the end it
 * selects the first usable widget (`mp_menu_fix_highlight`) and sends the highlighted widget message
 * 4, and resets the cursor-hint flag.
 */
typedef struct S_0068AAB8_O S_0068AAB8_O;
typedef struct {
    char _p0[0xC];
    void (*create_elements)(S_0068AAB8_O *);
    char _p10[0xC];
    void (*message)(S_0068AAB8_O *, s32, s32);
} S_0068AAB8_OV;
struct S_0068AAB8_O {
    char _p0[0x60];
    S_0068AAB8_OV *vtable;
};
typedef struct S_0068AAB8_A S_0068AAB8_A;
typedef struct {
    char _p0[0xF4];
    void (*open_popup)(S_0068AAB8_A *);
} S_0068AAB8_AV;
struct S_0068AAB8_A {
    char _p0[0x50];
    f32 frame_x;
    f32 frame_y;
    f32 frame_width;
    f32 frame_height;
    S_0068AAB8_AV *vtable;
    char _p64[0x10C - 0x64];
    s32 widget_count;
    S_0068AAB8_O *widgets[(0x290 - 0x110) / 4];
    s32 highlighted;
    char _p294[0x8];
    u8 is_popup;
};

extern s32 mp_menu_widget_container_id;
extern s32 mp_menu_widget_container_id_sda;
extern u8 mp_menu_transition_pending;
__asm__(".extern D_001DC324_sda, 1");
__asm__(".extern D_001DBC5C_sda, 4");
s32 mp_menu_slot_next_id(void);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
void mp_menu_busy_icon_hide(void);
s32 mp_menu_fix_highlight();

void mp_menu_enter(S_0068AAB8_A *menu) {
    s32 *ids;
    s32 backdrop;
    s32 i;

    if (menu->is_popup) {
        backdrop = mp_menu_slot_next_id();
        gui_sprite_create(backdrop, 0x39000000, menu->frame_x + menu->frame_width * 0.5f, menu->frame_y + menu->frame_height * 0.5f, menu->frame_width, menu->frame_height, 0);
        gui_container_add(mp_menu_widget_container_id, backdrop);
        menu->vtable->open_popup(menu);
    }
    for (i = 0; i < menu->widget_count; i++) {
        menu->widgets[i]->vtable->create_elements(menu->widgets[i]);
    }
    if (!menu->is_popup) {
        s32 id = mp_menu_slot_next_id();
        ids = (s32 *)mp_menu_frame_elements;
        ids[152] = id;
        gui_sprite_create(ids[152], 0x60000000, 0.5f, 0.5f, 0.12f, 0.1475f, 0);
        gui_container_add(mp_menu_widget_container_id, ids[152]);
        ids[153] = mp_menu_slot_next_id();
        gui_sprite_create(ids[153], 0x331465B7, 0.5f, 0.5f, 0.12f, 0.1475f, 0);
        gui_container_add(mp_menu_widget_container_id, ids[153]);
        ids[154] = mp_menu_slot_next_id();
        gui_sprite_create(ids[154], 0, 0.0f, 0.0f, 0.0f, 0.0f, 0);
        gui_container_add(mp_menu_widget_container_id, ids[154]);
        ids[155] = mp_menu_slot_next_id();
        gui_outline_create(ids[155], 0x332299DE, 0.5f, 0.5f, 0.12f, 0.1475f, 0.004f, 0.005f);
        gui_container_add(mp_menu_widget_container_id, ids[155]);
        ids[156] = mp_menu_slot_next_id();
        gui_sprite_create(ids[156], 0, 0.0f, 0.0f, 0.0f, 0.0f, 0);
        gui_container_add(mp_menu_widget_container_id, ids[156]);
        ids[157] = mp_menu_slot_next_id();
        gui_sprite_create(ids[157], 0x80808080, 0.5f, 0.5f, 0.1f, 0.125f, 0);
        gui_element_set_sprite(ids[157], 0xED5C);
        gui_container_add(mp_menu_widget_container_id_sda, ids[157]);
        mp_menu_busy_icon_hide();
    }
    mp_menu_fix_highlight(menu);
    if (menu->highlighted >= 0) {
        S_0068AAB8_O *widget = menu->widgets[menu->highlighted];
        widget->vtable->message(widget, 4, 0);
    }
    mp_menu_transition_pending = 0;
}
/* localdecomp:end func_L39_0068AAB8 */

/* localdecomp:start func_L39_0068ADC8 */
/*
 * mp_menu_close: Closes a menu screen (vtable +0xF0). Sends the highlighted widget message 3
 * when its state is 4 or more, re-selects it (`mp_menu_fix_highlight`), calls every widget's free-
 * elements method (+0x10), hides the busy icon (the sound and fade state is saved around it,
 * func_L01_004D2110), and for a full screen forgets the six shared cursor elements. Finally it
 * releases the frame (`stream_pump_mp`) and the shared draw record `mp_gui_manager`.
 */
typedef struct S_0068ADC8_O S_0068ADC8_O;
typedef struct {
    char _p0[0x10];
    void (*free_elements)(S_0068ADC8_O *);
    char _p14[0x8];
    void (*message)(S_0068ADC8_O *, s32, s32);
} S_0068ADC8_V;
struct S_0068ADC8_O {
    char _p0[0x4];
    s32 state;
    char _p8[0x58];
    S_0068ADC8_V *vtable;
};
typedef struct {
    char _p0[0x10C];
    s32 widget_count;
    S_0068ADC8_O *widgets[(0x290 - 0x110) / 4];
    s32 highlighted;
    char _p294[0x8];
    u8 is_popup;
} S_0068ADC8_A;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_0068ADC8_Q;

extern S_0068ADC8_Q mp_gui_manager;
s32 mp_menu_fix_highlight();
extern s32 func_L05_0050D800_0068ADC8(void);
extern void func_L01_004D2110(void);
extern void mp_menu_busy_icon_hide(void);
extern s16 stream_pump_mp(s32);
extern void *gui_manager_init();
extern void gui_manager_update_image_sources(void *);

void mp_menu_close(S_0068ADC8_A *menu) {
    S_0068ADC8_O *widget;
    S_0068ADC8_Q *draw_record;
    void *record_data;
    s32 *cursor_id;
    s32 saved_mode;
    s32 i;
    s32 j;

    if (menu->highlighted >= 0) {
        widget = menu->widgets[menu->highlighted];
        if (widget->state >= 4) {
            widget->vtable->message(widget, 3, 0);
        }
    }
    mp_menu_fix_highlight(menu);
    for (i = 0; i < menu->widget_count; i++) {
        menu->widgets[i]->vtable->free_elements(menu->widgets[i]);
    }
    saved_mode = func_L05_0050D800_0068ADC8();
    ((void (*)(s32))func_L01_004D2110)(0);
    mp_menu_busy_icon_hide();
    ((void (*)(s32))func_L01_004D2110)(saved_mode);
    if (!menu->is_popup) {
        cursor_id = (s32 *)mp_menu_frame_elements;
        cursor_id += 152;
        for (j = 5; j >= 0; j--) {
            *cursor_id++ = 0;
        }
    }
    stream_pump_mp(1);
    draw_record = &mp_gui_manager;
    if (draw_record->f4 != 0) {
        record_data = draw_record;
    } else {
        record_data = gui_manager_init(draw_record);
    }
    gui_manager_update_image_sources(record_data);
}
/* localdecomp:end func_L39_0068ADC8 */
