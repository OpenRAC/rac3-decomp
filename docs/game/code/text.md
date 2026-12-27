# Code index: text

Every file with functions of this system, with one line about the main function of each. How the system works is in
[ui.md](../ui.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/text/`

| File | Functions | What it has |
|---|---:|---|
| `draw_sliding_text_line.c` | 1 | from rac2-decomp's func_L00_002E30B8 |
| `draw_text_at.c` | 1 | Draws a string at integer screen coordinates at scale 1, without shadow. |
| `draw_text_in_box_mp.c` | 1 | Prints length characters of text in font 1 inside the w by h box at (x, y) with the given color and a shadow, restores the previous font and returns the height of the text. |
| `font_colour_codes_enable.c` | 1 | Stores a into the byte flag `font_colour_codes_enabled_level`. |
| `font_colour_codes_enable_default.c` | 1 | from rac2-decomp's func_0034F3B8, renamed |
| `font_draw_centered_no_shadow.c` | 1 | Draws len characters of str in the given color, centered horizontally on x with its top at y and no drop shadow. |
| `font_draw_centered_no_shadow_l01.c` | 2 | Draws len characters of str in the given color, centered horizontally on x with its top at y and no drop shadow. |
| `font_fit_scale_thunk.c` | 2 | Forwards its arguments unchanged to `font_fit_scale`, which returns the scale that fits a string into a width. |
| `font_print_centered_mp.c` | 2 | Prints length characters of text, centered horizontally at (x, y), at a uniform scale. |
| `font_print_scaled_mp.c` | 1 | Prints length characters of text with its top left corner at (x, y), at a uniform scale. |
| `font_print_scaled_no_shadow.c` | 1 | Draws len characters of str in the given color with its top left at (x, y), scaled by z in both directions, without a drop shadow. |
| `font_print_window_mp.c` | 2 | Prints word-wrapped text in a window: up to len characters, with per-line color codes, optional centering and shadow. |
| `mp_text_buffer_clear.c` | 5 | Clears the 512 byte GUI text buffer of a context. |
| `text_box_draw_dark_shadow.c` | 1 | Calls `text_box_draw` (probably a variant of the word-wrapped text box drawer) at scale 1 with a half-opaque black shadow color. |
| `text_box_draw_unscaled.c` | 1 | Draws str word-wrapped into a text box through `text_box_draw`, at scale 1 with a half-opaque black shadow color. |
| `text_box_widget_get_bounds_mp.c` | 1 | Computes a widget's rectangle (left, top, right, bottom) inside parent_rect: its position is a fraction of the parent and its size is taken as is, centered on the position unless use_alignment lets the widget's alignment bits choose an edge. |
| `text_fit_width.c` | 5 | Copies the localized string `text_id` into `buf` (at most 63 characters plus the terminator). |
| `text_screen_enter.c` | 21 | from rac2-decomp's func_00278EB0 |
| `text_screen_enter_callback.c` | 4 | Forwards its arguments unchanged to `text_screen_enter`. |
| `text_widget_get_bounds_mp.c` | 1 | Computes a text widget's rectangle from the width of its string and the line height, anchored at its position by its alignment bits, and stores the final x and y scale (shrunk to fit the width limit, or multiplied by global factors with flag 0x2000). |
| `text_width_font1.c` | 8 | Returns the width in pixels of the first len characters of str in font 1 at scale 1.0, then restores the previously selected font. |

## `src/boot_elf/text/text/`

| File | Functions | What it has |
|---|---:|---|
| `font_draw_string.c` | 3 | Draws up to len bytes of a string with the current font. align picks the anchor at (x, y): 0 top left, 1 center x, 2 right, 3 center y, 4 both centers, 5 right and center y, 6 bottom, 7 center x and bottom, 8 bottom right. |
| `font_get_line_metrics.c` | 1 | Gets a glyph height and its vertical offset (in quarter pixels, returned in pixels) for the current font: from glyph 0x41 ('A') if mode is nonzero, otherwise from the tallest glyph. |
| `font_glyph_count.c` | 1 | Returns the number of glyphs in the current font (the word before its glyph table), or -1 if no font is selected. |
| `font_select.c` | 1 | Makes font `index` current: its texture header, glyph table, kerning lists and uploaded texture and palette handles. |
| `font_set_color_codes.c` | 3 | Enables or disables the in-string color codes (bytes 8 to 15) used by the text drawing functions. |
| `font_textures_invalidate.c` | 1 | Marks the uploaded fonts as out of date, so the next `font_textures_upload` call uploads them again. |
| `language_name_text_id.c` | 3 | Returns the text id of the current language's name. |
| `text_box_draw.c` | 2 | Word-wraps a string into a text box and draws it line by line, storing the measured width and height in the box. |
| `text_box_draw_list.c` | 1 | Draws a list of strings, word-wrapped, inside a text box, with the selected one in selected_color. |
| `text_box_widget_get_bounds.c` | 1 | Computes a text box's screen rectangle inside its parent rectangle from its relative position and size. |
| `text_box_widget_update.c` | 5 | Calls the function stored at +8 of the element's text block, if there is one, with arg. |
| `text_decode_glyph.c` | 2 | Reads the glyph code at text[pos] into *code. |
| `text_fit_scale.c` | 21 | Forwards its arguments to `font_fit_scale` (scale to fit a width). |
| `text_variant_id.c` | 4 | Looks up the string for the id `text_id_resolve_alternate` chooses; the id is passed through in a0. |
| `text_widget_destroy.c` | 6 | Destructor of the text widget: restores its vtable and runs the base widget destructor. |
| `text_widget_get_bounds.c` | 6 | Computes a text element's screen rectangle, as fractions of the screen, inside its parent rectangle. |
| `text_widget_init.c` | 1 | Initializes a text widget: base setup, default font `default_text_font`, no string, centered alignment and scale 1. |

## `src/frontbin/text/`

| File | Functions | What it has |
|---|---:|---|
| `text_box_draw.c` | 1 | Returns the kerning adjustment listed for character c in the kerning list k, or 0 when k is null or has no entry for it. |
