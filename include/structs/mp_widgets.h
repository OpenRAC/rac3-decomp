#ifndef STRUCTS_MP_WIDGETS_H
#define STRUCTS_MP_WIDGETS_H

/*
 * The widgets of the multiplayer menus (docs/game/ui.md). All of them start with the same
 * 0x64 bytes, which mp_menu_widget_init fills in from the item of the menu. The ids are numbers
 * of GUI elements, and -1 means that the element is not there.
 */

#include "common.h"

struct MpWidget;

/* The virtual functions of a widget that the matched code calls by name. */
struct MpWidgetMethods {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ void (*on_state_change)(void *widget, s32 state);
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ void (*get_position)(void *widget, f32 *x, f32 *y); /* on the screen */
    /* 0x34 */ void (*get_size)(void *widget, f32 *width, f32 *height);
};

/* What all widgets have. */
struct MpWidget {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u8 changed; /* set when an input changed the value */
    /* 0x0D */ u8 unk_0D[3];
    /* 0x10 */ struct MpWidget *parent;
    /* 0x14 */ u8 name[0x34];
    /* 0x48 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x4C */ f32 clip_width;
    /* 0x50 */ f32 x; /* from the parent */
    /* 0x54 */ f32 y;
    /* 0x58 */ f32 width;
    /* 0x5C */ f32 height;
    /* 0x60 */ struct MpWidgetMethods *vtable;
};

/* A line of text. */
struct MpLabel {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u8 changed; /* set when an input changed the value */
    /* 0x0D */ u8 unk_0D[3];
    /* 0x10 */ struct MpWidget *parent;
    /* 0x14 */ u8 name[0x34];
    /* 0x48 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x4C */ f32 clip_width;
    /* 0x50 */ f32 x; /* from the parent */
    /* 0x54 */ f32 y;
    /* 0x58 */ f32 width;
    /* 0x5C */ f32 height;
    /* 0x60 */ struct MpWidgetMethods *vtable;
    /* 0x64 */ s32 text_id;
    /* 0x68 */ u32 colour; /* 0: its own colors */
};

/* A text in a frame. */
struct MpButton {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u8 changed; /* set when an input changed the value */
    /* 0x0D */ u8 unk_0D[3];
    /* 0x10 */ struct MpWidget *parent;
    /* 0x14 */ u8 name[0x34];
    /* 0x48 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x4C */ f32 clip_width;
    /* 0x50 */ f32 x; /* from the parent */
    /* 0x54 */ f32 y;
    /* 0x58 */ f32 width;
    /* 0x5C */ f32 height;
    /* 0x60 */ struct MpWidgetMethods *vtable;
    /* 0x64 */ s32 text_id;
    /* 0x68 */ s32 frame_id;
    /* 0x6C */ s32 highlight_id;
    /* 0x70 */ s32 shadow_id;
    /* 0x74 */ s32 style;
};

/* A name and a value that is on or off. */
struct MpToggleRow {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u8 changed; /* set when an input changed the value */
    /* 0x0D */ u8 unk_0D[3];
    /* 0x10 */ struct MpWidget *parent;
    /* 0x14 */ u8 name[0x34];
    /* 0x48 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x4C */ f32 clip_width;
    /* 0x50 */ f32 x; /* from the parent */
    /* 0x54 */ f32 y;
    /* 0x58 */ f32 width;
    /* 0x5C */ f32 height;
    /* 0x60 */ struct MpWidgetMethods *vtable;
    /* 0x64 */ u8 is_on;
    /* 0x65 */ u8 unk_65[3];
    /* 0x68 */ s32 label_id;
    /* 0x6C */ s32 separator_id;
    /* 0x70 */ s32 value_id;
};

/* The name of one option of a choice. */
struct MpChoiceOption {
    /* 0x00 */ char name[0x50];
};

/* A name and one of up to 0x40 options. */
struct MpChoiceRow {
    /* 0x0000 */ s32 id;
    /* 0x0004 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x0008 */ u8 unk_08[4];
    /* 0x000C */ u8 changed; /* set when an input changed the value */
    /* 0x000D */ u8 unk_0D[3];
    /* 0x0010 */ struct MpWidget *parent;
    /* 0x0014 */ u8 name[0x34];
    /* 0x0048 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x004C */ f32 clip_width;
    /* 0x0050 */ f32 x; /* from the parent */
    /* 0x0054 */ f32 y;
    /* 0x0058 */ f32 width;
    /* 0x005C */ f32 height;
    /* 0x0060 */ struct MpWidgetMethods *vtable;
    /* 0x0064 */ s32 count;
    /* 0x0068 */ struct MpChoiceOption options[0x40];
    /* 0x1468 */ s32 selected;
    /* 0x146C */ s32 previous_selected;
    /* 0x1470 */ s32 label_id;
    /* 0x1474 */ s32 separator_id;
    /* 0x1478 */ s32 value_id;
    /* 0x147C */ s32 value_offset_set; /* 1: the value stands at `width` from the name */
};

/* An image. A new one is loaded into the other sprite and swapped in. */
struct MpImageWidget {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u8 changed; /* set when an input changed the value */
    /* 0x0D */ u8 unk_0D[3];
    /* 0x10 */ struct MpWidget *parent;
    /* 0x14 */ u8 name[0x34];
    /* 0x48 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x4C */ f32 clip_width;
    /* 0x50 */ f32 x; /* from the parent */
    /* 0x54 */ f32 y;
    /* 0x58 */ f32 width;
    /* 0x5C */ f32 height;
    /* 0x60 */ struct MpWidgetMethods *vtable;
    /* 0x64 */ s32 sprite_ids[2];
    /* 0x6C */ u8 fading;
    /* 0x6D */ u8 unk_6D[3];
    /* 0x70 */ s32 buffer; /* below 0: none */
    /* 0x74 */ s32 active_sprite;
    /* 0x78 */ u8 swap_pending;
    /* 0x79 */ u8 unk_79[3];
    /* 0x7C */ u32 image;
    /* 0x80 */ s32 colour;
};

/* A list of up to 256 names, which shows the selected one. */
struct MpListBox {
    /* 0x00000 */ s32 id;
    /* 0x00004 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x00008 */ u8 unk_08[4];
    /* 0x0000C */ u8 changed; /* set when an input changed the value */
    /* 0x0000D */ u8 unk_0D[3];
    /* 0x00010 */ struct MpWidget *parent;
    /* 0x00014 */ u8 name[0x34];
    /* 0x00048 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x0004C */ f32 clip_width;
    /* 0x00050 */ f32 x; /* from the parent */
    /* 0x00054 */ f32 y;
    /* 0x00058 */ f32 width;
    /* 0x0005C */ f32 height;
    /* 0x00060 */ struct MpWidgetMethods *vtable;
    /* 0x00064 */ s32 count;
    /* 0x00068 */ u8 names[256][0x100];
    /* 0x10068 */ u8 empty_text[0x100];
    /* 0x10168 */ s32 cursor;
    /* 0x1016C */ s32 previous_cursor;
    /* 0x10170 */ s32 label_id;
    /* 0x10174 */ s32 label_shadow_id;
    /* 0x10178 */ s32 text_id;
    /* 0x1017C */ u8 unk_1017C[0x400];
    /* 0x1057C */ s32 visible_rows;
    /* 0x10580 */ s32 first_visible;
    /* 0x10584 */ u8 unk_10584;
    /* 0x10585 */ u8 selects_on_enter; /* entering selects the first or last entry (assumed) */
    /* 0x10586 */ u8 unk_10586[0x16];
    /* 0x1059C */ s32 font_mode;
    /* 0x105A0 */ f32 scale;
};

/* A sprite. */
struct MpPanel {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u8 changed; /* set when an input changed the value */
    /* 0x0D */ u8 unk_0D[3];
    /* 0x10 */ struct MpWidget *parent;
    /* 0x14 */ u8 name[0x34];
    /* 0x48 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x4C */ f32 clip_width;
    /* 0x50 */ f32 x; /* from the parent */
    /* 0x54 */ f32 y;
    /* 0x58 */ f32 width;
    /* 0x5C */ f32 height;
    /* 0x60 */ struct MpWidgetMethods *vtable;
    /* 0x64 */ s32 element_id;
    /* 0x68 */ s32 sprite;
    /* 0x6C */ s32 colour;
    /* 0x70 */ f32 rotation;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
};

/* A name and a thumb on a track. */
struct MpSlider {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u8 changed; /* set when an input changed the value */
    /* 0x0D */ u8 unk_0D[3];
    /* 0x10 */ struct MpWidget *parent;
    /* 0x14 */ u8 name[0x34];
    /* 0x48 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x4C */ f32 clip_width;
    /* 0x50 */ f32 x; /* from the parent */
    /* 0x54 */ f32 y;
    /* 0x58 */ f32 width;
    /* 0x5C */ f32 height;
    /* 0x60 */ struct MpWidgetMethods *vtable;
    /* 0x64 */ s32 label_id;
    /* 0x68 */ s32 value_id;
    /* 0x6C */ s32 track_id;
    /* 0x70 */ s32 thumb_id;
    /* 0x74 */ s32 thumb_highlight_id;
    /* 0x78 */ s32 minimum;
    /* 0x7C */ s32 maximum;
    /* 0x80 */ s32 value;
    /* 0x84 */ s32 step;
};

/* A name and a number. */
struct MpSpinner {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u8 changed; /* set when an input changed the value */
    /* 0x0D */ u8 unk_0D[3];
    /* 0x10 */ struct MpWidget *parent;
    /* 0x14 */ u8 name[0x34];
    /* 0x48 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x4C */ f32 clip_width;
    /* 0x50 */ f32 x; /* from the parent */
    /* 0x54 */ f32 y;
    /* 0x58 */ f32 width;
    /* 0x5C */ f32 height;
    /* 0x60 */ struct MpWidgetMethods *vtable;
    /* 0x64 */ s32 value;
    /* 0x68 */ s32 shown_value;
    /* 0x6C */ s32 minimum;
    /* 0x70 */ s32 maximum;
    /* 0x74 */ s32 step;
    /* 0x78 */ char value_text[0x28];
    /* 0xA0 */ s32 label_id;
    /* 0xA4 */ s32 label_shadow_id;
    /* 0xA8 */ s32 value_id;
    /* 0xAC */ s32 text_for_zero; /* text numbers, for the value 0, 1 and any other */
    /* 0xB0 */ s32 text_for_one;
    /* 0xB4 */ s32 text_for_many;
};

/* A name and a text that the player types. */
struct MpTextField {
    /* 0x000 */ s32 id;
    /* 0x004 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x008 */ u8 unk_08[4];
    /* 0x00C */ u8 changed; /* set when an input changed the value */
    /* 0x00D */ u8 unk_0D[3];
    /* 0x010 */ struct MpWidget *parent;
    /* 0x014 */ u8 name[0x34];
    /* 0x048 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x04C */ f32 clip_width;
    /* 0x050 */ f32 x; /* from the parent */
    /* 0x054 */ f32 y;
    /* 0x058 */ f32 width;
    /* 0x05C */ f32 height;
    /* 0x060 */ struct MpWidgetMethods *vtable;
    /* 0x064 */ u8 text[0xC8];
    /* 0x12C */ s32 max_length;
    /* 0x130 */ s32 label_id;
    /* 0x134 */ s32 label_shadow_id;
    /* 0x138 */ s32 before_id; /* the text before the cursor, the cursor, and the text after it */
    /* 0x13C */ s32 cursor_id;
    /* 0x140 */ s32 after_id;
    /* 0x144 */ u8 allowed_chars[0x20]; /* one bit for each character */
    /* 0x164 */ u8 editing;
    /* 0x165 */ u8 edited_text[0xCB];
    /* 0x230 */ s32 length;
    /* 0x234 */ s32 cursor;
    /* 0x238 */ s32 blink;
    /* 0x23C */ s32 value_offset_set; /* 1: the text stands at `width` from the name */
    /* 0x240 */ s32 font_mode;
    /* 0x244 */ u8 unk_244[4];
    /* 0x248 */ u8 shrink_to_fit;
    /* 0x249 */ char before[0xC8];
    /* 0x311 */ char cursor_text[2];
    /* 0x313 */ char after[0xC8];
    /* 0x3DB */ u8 masked;
    /* 0x3DC */ u8 masked_text[0xC8]; /* one mask character for each letter */
    /* 0x4A4 */ u8 unk_4A4;
    /* 0x4A5 */ u8 unk_4A5;
};

/* What a menu's table gives for a text field, behind the start that all items have. */
struct MpTextFieldItem {
    /* 0x000 */ u8 unk_00[0x48];
    /* 0x048 */ u8 text[0xC8];
    /* 0x110 */ s32 max_length;
    /* 0x114 */ u8 masked;
    /* 0x115 */ u8 unk_115;
    /* 0x116 */ u8 unk_116;
};

/* A text box. */
struct MpTextLine {
    /* 0x000 */ s32 id;
    /* 0x004 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x008 */ u8 unk_08[4];
    /* 0x00C */ u8 changed; /* set when an input changed the value */
    /* 0x00D */ u8 unk_0D[3];
    /* 0x010 */ struct MpWidget *parent;
    /* 0x014 */ u8 name[0x34];
    /* 0x048 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x04C */ f32 clip_width;
    /* 0x050 */ f32 x; /* from the parent */
    /* 0x054 */ f32 y;
    /* 0x058 */ f32 width;
    /* 0x05C */ f32 height;
    /* 0x060 */ struct MpWidgetMethods *vtable;
    /* 0x064 */ u8 text[0x400];
    /* 0x464 */ s32 other_text; /* shown in place of `text` (assumed) */
    /* 0x468 */ s32 element_id;
    /* 0x46C */ s32 font_mode;
};

/* A name and a value. */
struct MpTextRow {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 state; /* 0: hidden, 3 and above: can be selected, 4 and above: lit up */
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u8 changed; /* set when an input changed the value */
    /* 0x0D */ u8 unk_0D[3];
    /* 0x10 */ struct MpWidget *parent;
    /* 0x14 */ u8 name[0x34];
    /* 0x48 */ s32 clipping; /* 1: too long a value ends in "..." */
    /* 0x4C */ f32 clip_width;
    /* 0x50 */ f32 x; /* from the parent */
    /* 0x54 */ f32 y;
    /* 0x58 */ f32 width;
    /* 0x5C */ f32 height;
    /* 0x60 */ struct MpWidgetMethods *vtable;
    /* 0x64 */ u8 value[0x50];
    /* 0xB4 */ s32 label_id;
    /* 0xB8 */ s32 label_shadow_id;
    /* 0xBC */ s32 value_id;
    /* 0xC0 */ s32 value_offset_set; /* 1: the value stands at `width` from the name */
    /* 0xC4 */ s32 font_mode;
    /* 0xC8 */ s32 colour;
    /* 0xCC */ u8 shrink_to_fit;
};

#endif
