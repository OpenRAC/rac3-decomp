#ifndef STRUCTS_GUI_H
#define STRUCTS_GUI_H

#include "common.h"

/* The method table of a GUI element. */
struct GuiElementMethods {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ void (*destroy)(void *, s32);
    /* 0x0C */ s32 (*get_kind)(void *);
    /* 0x10 */ s32 (*is_kind)(void *, s32); /* 1 when the element is of the kind or built on it */
    /* 0x14 */ s32 (*update)(void *, s32);
    /* 0x18 */ void (*center_on)(void *, s32);
    /* 0x1C */ void (*draw)(void *, s32);
    /* 0x20 */ void (*get_bounds)(void *, s32, f32 *, s32);
};

/*
 * What every GUI element starts with: containers, frames, sprites, texts, text boxes and models.
 * gui_element_init sets it up. Positions and sizes are parts of the screen, 0.0 to 1.0.
 */
struct GuiElement {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ struct GuiElementMethods *methods;
    /* 0x0C */ u32 flags; /* 0x600: horizontal alignment, 0x1800: vertical alignment */
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 shadow_x;
    /* 0x24 */ f32 shadow_y;
    /* 0x28 */ u32 shadow_colour;
};

/* A container: it holds other elements. */
struct GuiContainerElement {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ struct GuiElementMethods *methods;
    /* 0x0C */ u32 flags; /* 0x600: horizontal alignment, 0x1800: vertical alignment */
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 shadow_x;
    /* 0x24 */ f32 shadow_y;
    /* 0x28 */ u32 shadow_colour;
    /* 0x2C */ s32 children;
};

/* A 3D model. */
struct GuiModelElement {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ struct GuiElementMethods *methods;
    /* 0x0C */ u32 flags; /* 0x600: horizontal alignment, 0x1800: vertical alignment */
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 shadow_x;
    /* 0x24 */ f32 shadow_y;
    /* 0x28 */ u32 shadow_colour;
    /* 0x2C */ s32 children;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 on_update; /* a function to call each frame, or 0 */
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 frame; /* of the animation of the model */
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
};

/* A frame: the lines around a rectangle. */
struct GuiFrameElement {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ struct GuiElementMethods *methods;
    /* 0x0C */ u32 flags; /* 0x600: horizontal alignment, 0x1800: vertical alignment */
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 shadow_x;
    /* 0x24 */ f32 shadow_y;
    /* 0x28 */ u32 shadow_colour;
    /* 0x2C */ s32 children;
    /* 0x30 */ u32 colour;
    /* 0x34 */ f32 bar_width; /* the thickness of the lines */
    /* 0x38 */ f32 bar_height;
};

/* A screen of the menus. The functions may be 0. */
struct GuiScreen {
    /* 0x00 */ s32 state;
    /* 0x04 */ void (*enter)();
    /* 0x08 */ void (*leave)();
    /* 0x0C */ void (*update)();
    /* 0x10 */ void (*pre_draw)();
    /* 0x14 */ void (*post_draw)();
};

/* The functions of a GUI heap. A heap starts with a pointer to its table. */
struct GuiHeapMethods {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 (*alloc)(s32 heap, s32 size);
    /* 0x0C */ s32 (*free)(s32 heap, s32 block);
};

/* The functions of an image loader (image_loader_vtable). */
struct ImageLoaderMethods {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 (*request)(void *loader, s32 index);
    /* 0x0C */ s32 (*disable)(void *loader);
    /* 0x10 */ s32 (*update)(void *loader);
};

/* The image loader of a sprite: it reads the sprite's picture from the disc. */
struct GuiSpriteLoader {
    /* 0x00 */ s32 loader_state;
    /* 0x04 */ struct ImageLoaderMethods *methods;
};

/* A picture. */
struct GuiSpriteElement {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ struct GuiElementMethods *methods;
    /* 0x0C */ u32 flags; /* 0x600: horizontal alignment, 0x1800: vertical alignment */
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 shadow_x;
    /* 0x24 */ f32 shadow_y;
    /* 0x28 */ u32 shadow_colour;
    /* 0x2C */ s32 children;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ void *on_update; /* a function to call each frame, or 0 */
    /* 0x38 */ u32 colours[4]; /* of the corners */
    /* 0x48 */ u16 image;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ u8 fade_frames;
    /* 0x4D */ u8 fade_step;
    /* 0x4E */ u8 fade_state;
    /* 0x4F */ u8 unk_4F;
    /* 0x50 */ struct GuiSpriteLoader *loader;
};

/* A line of text. */
struct GuiTextElement {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ struct GuiElementMethods *methods;
    /* 0x0C */ u32 flags; /* 0x600: horizontal alignment, 0x1800: vertical alignment */
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 shadow_x;
    /* 0x24 */ f32 shadow_y;
    /* 0x28 */ u32 shadow_colour;
    /* 0x2C */ s32 children;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 on_update; /* a function to call each frame, or 0 */
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 text;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s8 unk_44;
    /* 0x45 */ u8 unk_45[0x3];
    /* 0x48 */ f32 max_width;
    /* 0x4C */ f32 min_scale;
    /* 0x50 */ u32 colour;
    /* 0x54 */ s8 unk_54;
    /* 0x55 */ u8 unk_55[0x3];
    /* 0x58 */ s32 state;
    /* 0x5C */ f32 scale_x;
    /* 0x60 */ f32 scale_y;
};

/* What a text box shows and how it scrolls. */
struct GuiTextBoxContent {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 text;
    /* 0x14 */ s32 cursor_text;
    /* 0x18 */ s16 cursor_length;
    /* 0x1A */ s16 cursor_index;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 scale;
    /* 0x2C */ f32 cursor_x;
    /* 0x30 */ f32 cursor_y;
    /* 0x34 */ u32 colour;
    /* 0x38 */ u32 cursor_colour;
    /* 0x3C */ f32 scroll_x;
    /* 0x40 */ f32 scroll_y;
    /* 0x44 */ f32 line_height;
    /* 0x48 */ u16 flags;
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 unk_4B;
    /* 0x4C */ u16 start_delay;
    /* 0x4E */ u16 unk_4E;
    /* 0x50 */ f32 scroll_speed;
    /* 0x54 */ u16 end_delay;
    /* 0x56 */ u16 scroll_timer;
    /* 0x58 */ u8 font;
    /* 0x59 */ u8 scroll_state;
    /* 0x5A */ u8 scrolled_once;
};

/* A box of text that can scroll. */
struct GuiTextBoxElement {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ struct GuiElementMethods *methods;
    /* 0x0C */ u32 flags; /* 0x600: horizontal alignment, 0x1800: vertical alignment */
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 shadow_x;
    /* 0x24 */ f32 shadow_y;
    /* 0x28 */ u32 shadow_colour;
    /* 0x2C */ struct GuiTextBoxContent *content;
    /* 0x30 */ u8 height_valid;
    /* 0x31 */ u8 unk_31[0x3];
    /* 0x34 */ f32 text_height;
};

#endif
