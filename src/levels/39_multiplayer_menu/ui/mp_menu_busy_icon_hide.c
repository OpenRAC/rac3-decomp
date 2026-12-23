#include "common.h"

/* localdecomp:start func_L39_00689610 */
/*
 * mp_menu_busy_icon_hide: Hides the six busy icon elements. The manager calls it at the start
 * of every update.
 */
extern s32 D_L39_003D2880[];
extern void func_L01_00516AA0();
void func_L39_00689610(void) {
    s32 i;
    s32 *element;
    if (D_L39_003D2880[0x260 / 4] > 0) {
        element = &D_L39_003D2880[0x260 / 4];
        for (i = 5; i >= 0; i--) {
            func_L01_00516AA0(*element, 1, 0);
            element++;
        }
    }
}
/* localdecomp:end func_L39_00689610 */

/* localdecomp:start func_L39_00689670 */
/*
 * mp_menu_build_items: Builds a screen's widgets from its item table. The screen takes its
 * frame rectangle (+0x50 to +0x5C) from the table (+0x38 to +0x44), the count (+0x4C) and the
 * item descriptions (+0x50). For each item the kind (the first word) picks the widget class and
 * its object size, made in the screen's arena (+0x2A4): 0 base widget, 1 label, 2 toggle row, 3
 * choice row, 4 image, 5 list box, 6 number spinner, 7 text row, 8 text field, 9 text line, 10
 * slider, 11 button, 12 panel. Each widget gets state 3 (or 1 for the images, buttons and
 * panels) through its vtable method +0x1C and a back pointer to the screen. Then the arena end
 * and size are recorded (+0x294, +0x298), the first selectable widget is highlighted
 * (mp_menu_select_item) and, the first time, the shared frame is built (func_L39_006888B8).
 */
typedef struct S_00689670 S_00689670;
typedef struct {
    u8 pad0[0x1C];
    s32 (*set_state)(S_00689670 *, s32, s32);
} VT_00689670;
struct S_00689670 {
    u8 pad0[0x10];
    void *screen;
    u8 pad14[0x50 - 0x14];
    f32 frame_x;
    f32 frame_y;
    f32 frame_width;
    f32 frame_height;
    VT_00689670 *vtable;
    u8 pad64[0x10C - 0x64];
    s32 widget_count;
    S_00689670 *widgets[0x60];
    s32 highlighted;
    s32 arena_end;
    s32 arena_used;
    u8 pad29C[8];
    s32 arena;
};
typedef struct {
    s32 kind;
} Item_00689670;
typedef struct {
    u8 pad0[0x38];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    u8 pad48[4];
    s32 count;
    Item_00689670 *items[0x60];
} Src_00689670;
extern s32 func_L01_00521C90(s32, s32);
extern void *func_L39_0067EE40(void *, void *);
extern void *func_L39_0067FAE8(void *, void *);
extern void *func_L39_0067FE78(void *, void *);
extern void *func_L39_006805A0(void *, void *);
extern void *func_L39_00680F08(void *, void *);
extern void *func_L39_00685BC8(void *, void *);
extern void *func_L39_00681758(void *, void *);
extern void *func_L39_00682840(void *, void *);
extern void *func_L39_00683550(void *, void *);
extern void *func_L39_00682FC0(void *, void *);
extern void *func_L39_00683A30(void *, void *);
extern void *func_L39_00684860(void *, void *);
extern void *func_L39_006844E0(void *, void *);
extern s32 func_L39_0068B178(void *);
extern s32 func_L39_0068B2F8(void *, s32, s32);
extern void func_L39_0067F030(void *);
extern void func_L39_0067F060(s32, s32);
extern void func_L39_0067F050(s32);
extern void func_L39_006888B8(void);
extern u8 D_001DC30A_sda;
void func_L39_00689670(S_00689670 *menu, Src_00689670 *layout) {
    s32 arena_next;
    s32 i;
    s32 first;
    arena_next = menu->arena;
    menu->frame_x = layout->x;
    menu->frame_y = layout->y;
    menu->frame_width = layout->width;
    menu->frame_height = layout->height;
    menu->widget_count = layout->count;
    for (i = 0; i < menu->widget_count; i++) {
        if (layout->items[i]->kind == 0) {
            menu->widgets[i] = func_L39_0067EE40((void *)func_L01_00521C90(0x64, arena_next), layout->items[i]);
            arena_next += 0x64;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 1) {
            menu->widgets[i] = func_L39_0067FAE8((void *)func_L01_00521C90(0x6C, arena_next), layout->items[i]);
            arena_next += 0x6C;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 2) {
            menu->widgets[i] = func_L39_0067FE78((void *)func_L01_00521C90(0x74, arena_next), layout->items[i]);
            arena_next += 0x74;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 3) {
            menu->widgets[i] = func_L39_006805A0((void *)func_L01_00521C90(0x1494, arena_next), layout->items[i]);
            arena_next += 0x1494;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 4) {
            menu->widgets[i] = func_L39_00680F08((void *)func_L01_00521C90(0x84, arena_next), layout->items[i]);
            arena_next += 0x84;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 1, 0);
        } else if (layout->items[i]->kind == 12) {
            menu->widgets[i] = func_L39_00685BC8((void *)func_L01_00521C90(0x84, arena_next), layout->items[i]);
            arena_next += 0x84;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 1, 0);
        } else if (layout->items[i]->kind == 5) {
            menu->widgets[i] = func_L39_00681758((void *)func_L01_00521C90(0x105A4, arena_next), layout->items[i]);
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
            arena_next += 0x105A4;
        } else if (layout->items[i]->kind == 6) {
            menu->widgets[i] = func_L39_00682840((void *)func_L01_00521C90(0xB8, arena_next), layout->items[i]);
            arena_next += 0xB8;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 11) {
            menu->widgets[i] = func_L39_00683550((void *)func_L01_00521C90(0x78, arena_next), layout->items[i]);
            arena_next += 0x78;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 1, 0);
        } else if (layout->items[i]->kind == 10) {
            menu->widgets[i] = func_L39_00682FC0((void *)func_L01_00521C90(0x88, arena_next), layout->items[i]);
            arena_next += 0x88;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 7) {
            menu->widgets[i] = func_L39_00683A30((void *)func_L01_00521C90(0xD0, arena_next), layout->items[i]);
            arena_next += 0xD0;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 8) {
            menu->widgets[i] = func_L39_00684860((void *)func_L01_00521C90(0x4A8, arena_next), layout->items[i]);
            arena_next += 0x4A8;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 9) {
            menu->widgets[i] = func_L39_006844E0((void *)func_L01_00521C90(0x470, arena_next), layout->items[i]);
            arena_next += 0x470;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        }
        menu->widgets[i]->screen = menu;
    }
    menu->arena_end = arena_next;
    menu->arena_used = arena_next - menu->arena;
    first = func_L39_0068B178(menu);
    func_L39_0068B2F8(menu, first, 0);
    if (!D_001DC30A_sda) {
        func_L39_0067F030(0);
        func_L39_0067F060(2, 0x200000);
        func_L39_0067F050(3);
        func_L39_006888B8();
        D_001DC30A_sda = 1;
    }
}
/* localdecomp:end func_L39_00689670 */

/* localdecomp:start func_L39_00689A70 */
/*
 * mp_menu_elements_free: Frees the shared frame elements (func_L39_006121B0 with 2) and marks the frame as not built.
 */
void func_L39_006121B0(s32);
extern u8 D_001DC30A_sda;

void func_L39_00689A70(void) {
    func_L39_006121B0(2);
    D_001DC30A_sda = 0;
}
/* localdecomp:end func_L39_00689A70 */

/* localdecomp:start func_L39_00689A90 */
/*
 * Hides the element D_L39_003D28C0[0] when func_0038CAD0 reports its condition (the cursor
 * hint).
 */
extern s32 D_001DC310_sda;
extern int D_L39_003D28C0[];
extern int func_0038CAD0(char *);
extern void func_L01_00516AA0();
void func_L39_00689A90(void)
{
    /* The element hidden here is shared frame id 0x10, the status line. */
    if (func_0038CAD0((char *)&D_001DC310_sda)) {
        func_L01_00516AA0(D_L39_003D28C0[0], 1, 0);
    }
}
/* localdecomp:end func_L39_00689A90 */

/* localdecomp:start func_L39_00689AC8 */
/*
 * mp_menu_status_line_set: Shows the status line (element 0x10 of the shared frame) with text
 * 0xF69 formatted with val, and starts its timer at 0x96 frames. Does nothing before the frame
 * is built. a0 is not used.
 */
extern s32 D_L39_00247A20 __attribute__((section(".sdata")));
extern u8 D_001DC30A_sda;
extern s32 D_L39_003D2880[];
extern u8 D_L39_00247A68[];
extern s32 D_L39_0024D7B0;
__asm__(".extern D_L39_0024D7B0, 32");
extern void func_L01_00516AA0();
extern char *func_00381FF0(s32);
extern void func_L01_00516FD8(s32, u8 *);
extern s32 func_00120048(u8 *, u8 *, ...);

void func_L39_00689AC8(s32 unused, s32 message) {
    if (D_001DC30A_sda != 0) {
        D_L39_00247A20 = 0x96;
        func_L01_00516AA0(D_L39_003D2880[0x10], 1, 1);
        func_00120048((u8 *)&D_L39_0024D7B0, D_L39_00247A68, func_00381FF0(0xF69), message);
        func_L01_00516FD8(D_L39_003D2880[0x10], (u8 *)&D_L39_0024D7B0);
    }
}
/* localdecomp:end func_L39_00689AC8 */

/* localdecomp:start func_L39_00689B58 */
/*
 * If the frame is built, passes its arguments to func_L01_00516470 for the element
 * D_L39_003D28C0[0] (places it).
 */
extern int D_L39_003D28C0[];
extern void func_L01_00516470(int);

void func_L39_00689B58(void) {
    if (*(unsigned char *)&D_001DC30A_sda != 0)
        func_L01_00516470(D_L39_003D28C0[0]);
}
/* localdecomp:end func_L39_00689B58 */

/* localdecomp:start func_L39_00689B80 */
/*
 * If the frame is built, hides the element D_L39_003D28C0[0].
 */
extern int D_L39_003D28C0[];
extern void func_L01_00516AA0();
__asm__(".extern D_L39_003D28C0, 16");
void func_L39_00689B80(void)
{
    if (D_001DC30A_sda)
        func_L01_00516AA0(D_L39_003D28C0[0], 1, 0);
}
/* localdecomp:end func_L39_00689B80 */

/* localdecomp:start func_L39_00689BB0 */
/*
 * libc_localeconv: Passes its arguments to gui_element_set_flags for the element D_L39_003D28B0[0] (the existing
 * table name for it is wrong: this function does not read a locale).
 */
extern s32 D_L39_003D28B0[];
void func_L01_00516AA0(s32);

void func_L39_00689BB0(void) {
    /* gui_element_set_flags on shared frame id 0xC, the title text; the mask and value arguments
       pass straight through. */
    func_L01_00516AA0(D_L39_003D28B0[0]);
}
/* localdecomp:end func_L39_00689BB0 */
