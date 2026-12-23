#include "common.h"

/* declared by functions of L39_0068A8F8.c, which this file was cut from */
extern u8 D_L39_003D2880[];

/* localdecomp:start func_L39_0068AAB8 */
/*
 * mp_menu_enter: Opens a menu screen (vtable +0xEC). A popup (+0x29C set) first gets a dark
 * backdrop panel (0x39000000) over its frame rectangle and runs its own open method (+0xF4).
 * Then every widget's create-elements method (+0xC) is called. A full screen instead creates
 * the shared cursor elements (six elements: panel, frame, highlight, two more and the busy
 * icon) into the shared frame table (ids 152 to 157) and hides the busy icon. At the end it
 * selects the first usable widget (func_L39_0068B3C0) and sends the highlighted widget message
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

extern s32 D_L39_0024736C;
extern s32 D_001DBC5C_sda;
extern u8 D_001DC324_sda;
__asm__(".extern D_001DC324_sda, 1");
__asm__(".extern D_001DBC5C_sda, 4");
s32 func_L39_0067F1B0(void);
extern s32 func_003E9138(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8630(s32, s32);
extern s32 func_L01_00517190(s32, s32);
void func_L39_00689610(void);
s32 func_L39_0068B3C0();

void func_L39_0068AAB8(S_0068AAB8_A *menu) {
    s32 *ids;
    s32 backdrop;
    s32 i;

    if (menu->is_popup) {
        backdrop = func_L39_0067F1B0();
        func_003E9138(backdrop, 0x39000000, menu->frame_x + menu->frame_width * 0.5f, menu->frame_y + menu->frame_height * 0.5f, menu->frame_width, menu->frame_height, 0);
        func_003E8630(D_L39_0024736C, backdrop);
        menu->vtable->open_popup(menu);
    }
    for (i = 0; i < menu->widget_count; i++) {
        menu->widgets[i]->vtable->create_elements(menu->widgets[i]);
    }
    if (!menu->is_popup) {
        s32 id = func_L39_0067F1B0();
        ids = (s32 *)D_L39_003D2880;
        ids[152] = id;
        func_003E9138(ids[152], 0x60000000, 0.5f, 0.5f, 0.12f, 0.1475f, 0);
        func_003E8630(D_L39_0024736C, ids[152]);
        ids[153] = func_L39_0067F1B0();
        func_003E9138(ids[153], 0x331465B7, 0.5f, 0.5f, 0.12f, 0.1475f, 0);
        func_003E8630(D_L39_0024736C, ids[153]);
        ids[154] = func_L39_0067F1B0();
        func_003E9138(ids[154], 0, 0.0f, 0.0f, 0.0f, 0.0f, 0);
        func_003E8630(D_L39_0024736C, ids[154]);
        ids[155] = func_L39_0067F1B0();
        func_003E9270(ids[155], 0x332299DE, 0.5f, 0.5f, 0.12f, 0.1475f, 0.004f, 0.005f);
        func_003E8630(D_L39_0024736C, ids[155]);
        ids[156] = func_L39_0067F1B0();
        func_003E9138(ids[156], 0, 0.0f, 0.0f, 0.0f, 0.0f, 0);
        func_003E8630(D_L39_0024736C, ids[156]);
        ids[157] = func_L39_0067F1B0();
        func_003E9138(ids[157], 0x80808080, 0.5f, 0.5f, 0.1f, 0.125f, 0);
        func_L01_00517190(ids[157], 0xED5C);
        func_003E8630(D_001DBC5C_sda, ids[157]);
        func_L39_00689610();
    }
    func_L39_0068B3C0(menu);
    if (menu->highlighted >= 0) {
        S_0068AAB8_O *widget = menu->widgets[menu->highlighted];
        widget->vtable->message(widget, 4, 0);
    }
    D_001DC324_sda = 0;
}
/* localdecomp:end func_L39_0068AAB8 */

/* localdecomp:start func_L39_0068ADC8 */
/*
 * mp_menu_close: Closes a menu screen (vtable +0xF0). Sends the highlighted widget message 3
 * when its state is 4 or more, re-selects it (func_L39_0068B3C0), calls every widget's free-
 * elements method (+0x10), hides the busy icon (the sound and fade state is saved around it,
 * func_L01_004D2110), and for a full screen forgets the six shared cursor elements. Finally it
 * releases the frame (func_L39_005C2B10) and the shared draw record D_L39_0024CD50.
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

extern S_0068ADC8_Q D_L39_0024CD50;
s32 func_L39_0068B3C0();
extern s32 func_L05_0050D800_0068ADC8(void);
extern void func_L01_004D2110(void);
extern void func_L39_00689610(void);
extern s16 func_L39_005C2B10(s32);
extern void *func_003E6C08();
extern void func_003E69F8(void *);

void func_L39_0068ADC8(S_0068ADC8_A *menu) {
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
    func_L39_0068B3C0(menu);
    for (i = 0; i < menu->widget_count; i++) {
        menu->widgets[i]->vtable->free_elements(menu->widgets[i]);
    }
    saved_mode = func_L05_0050D800_0068ADC8();
    ((void (*)(s32))func_L01_004D2110)(0);
    func_L39_00689610();
    ((void (*)(s32))func_L01_004D2110)(saved_mode);
    if (!menu->is_popup) {
        cursor_id = (s32 *)D_L39_003D2880;
        cursor_id += 152;
        for (j = 5; j >= 0; j--) {
            *cursor_id++ = 0;
        }
    }
    func_L39_005C2B10(1);
    draw_record = &D_L39_0024CD50;
    if (draw_record->f4 != 0) {
        record_data = draw_record;
    } else {
        record_data = func_003E6C08(draw_record);
    }
    func_003E69F8(record_data);
}
/* localdecomp:end func_L39_0068ADC8 */
