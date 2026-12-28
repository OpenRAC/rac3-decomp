#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_get_aspect_mode.h"
#include "structs/boot_elf_records.h"
#include "structs/vector.h"
#include "structs/math_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 operator_new_placement(s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AB260 */
extern s32 gui_aspect_mode;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ s32 *visibility;
} GuiGetAspectModeWidget;

/* Returns the GUI aspect mode flag. */
s32 gui_get_aspect_mode(void) {
    return gui_aspect_mode;
}
/* localdecomp:end func_003AB260 */

/* localdecomp:start func_003AB268 */
/* Returns the widget's size block (the pointer). */
s32 widget_get_size(struct BarWidgetDestroyRecord *widget) {
    return widget->block_4;
}
/* localdecomp:end func_003AB268 */

/* localdecomp:start func_003AB270 */
/* Returns the widget's color block (the pointer). */
s32 widget_get_color(struct SpriteWidgetRecord *widget) {
    return widget->unk_0C;
}
/* localdecomp:end func_003AB270 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB278);

/* localdecomp:start func_003AB288 */
/* Sets the four floats of the widget's position block. */
void widget_set_position(void *widget, f32 x, f32 y, f32 z, f32 w) {
    *(f32 *)&((struct BarWidgetDestroyRecord *)*(void **)widget)->widget = x;
    *(f32 *)&((struct BarWidgetDestroyRecord *)*(void **)widget)->block_4 = y;
    *(f32 *)&((struct BarWidgetDestroyRecord *)*(void **)widget)->block_8 = z;
    *(f32 *)&((struct BarWidgetDestroyRecord *)*(void **)widget)->block_C = w;
}
/* localdecomp:end func_003AB288 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB2B0);

/* localdecomp:start func_003AB2B8 */
/* Shows or hides a widget by writing 1.0 or 0 to its visibility block. */
void widget_set_visible(GuiGetAspectModeWidget *widget, s32 visible) {
    s32 *visibility = widget->visibility;
    if (visible != 0) {
        *(f32 *)visibility = 1.0f;
    } else {
        *visibility = 0;
    }
}
/* localdecomp:end func_003AB2B8 */

/* localdecomp:start func_003AB2D8 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 size;
    /* 0x08 */ u8 pad[0xD];
    /* 0x15 */ u8 size_borrowed;
    /* 0x16 */ u8 pad2[0xA];
    /* 0x20 */ s32 pool;
} S_3A5978;
extern void pool_free();
/* Makes the widget use another size block. Its own block is first returned to the pool, and it
   is marked as not owning the size any more. */
void widget_share_size_front(S_3A5978 *widget, s32 size) {
    if (size != widget->size) {
        if (widget->pool && !widget->size_borrowed) {
            pool_free(widget->pool, widget->size);
            widget->size_borrowed = 1;
        }
        widget->size = size;
    }
}
/* localdecomp:end func_003AB2D8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB340);

/* localdecomp:start func_003AB348 */
/* Makes the widget use another visibility block. Its own block is first returned to the pool,
   and it is marked as not owning it any more. */
void widget_share_visibility(GuiWidgetVisibilitySlot *widget, s32 visibility) {
    if (visibility == widget->visibility) return;
    if (widget->pool != 0 && widget->visibility_borrowed == 0) {
        pool_free(widget->pool, widget->visibility);
        widget->visibility_borrowed = 1;
    }
    widget->visibility = visibility;
}
/* localdecomp:end func_003AB348 */

/* localdecomp:start func_003AB3B0 */
/* Sets the four floats of the widget's size (scale) block. */
void widget_set_size(struct BarWidgetDestroyRecord *widget, f32 width, f32 height, f32 z, f32 w) {
    ((struct WidgetSetSizeRecord *)widget->block_4)->width = width;
    ((struct WidgetSetSizeRecord *)widget->block_4)->height = height;
    ((struct WidgetSetSizeRecord *)widget->block_4)->unk_08 = z;
    ((struct WidgetSetSizeRecord *)widget->block_4)->unk_0C = w;
}
/* localdecomp:end func_003AB3B0 */

extern s32 widget_vtable[];

/* localdecomp:start func_003AB3D8 */
/* Base widget constructor: stores the base vtable and returns the widget. */
struct Widget *widget_construct(struct Widget *widget) { widget->unk_24 = widget_vtable; return widget; }
/* localdecomp:end func_003AB3D8 */

/* localdecomp:start func_003AB3F0 */
/* Initializes a base widget with name `widget_name` and memory pool `pool`: allocates zeroed
   blocks for its five properties (none without a pool), marks them as owned and makes it
   visible. */
void widget_init(widget, widget_name, pool) GuiWidget *widget; s32 widget_name; s32 pool; {
    struct WidgetRecord *block; s32 x;
    widget->pool = pool;
    if (pool != 0) {
        block = (struct WidgetRecord *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
        x = widget->pool;
        widget->position = block;
        block->unk_04 = 0; block->unk_08 = 0; block->unk_0C = 0; block->unk_00 = 0;
        block = (struct WidgetRecord *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        x = widget->pool;
        widget->unk_08 = block;
        block->unk_04 = 0; block->unk_08 = 0; block->unk_0C = 0; block->unk_00 = 0;
        block = (struct WidgetRecord *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        x = widget->pool;
        widget->size = block;
        block->unk_04 = 0; block->unk_08 = 0; block->unk_0C = 0; block->unk_00 = 0;
        block = (struct WidgetRecord *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        x = widget->pool;
        widget->color = block;
        block->unk_04 = 0; block->unk_08 = 0; block->unk_0C = 0; block->unk_00 = 0;
        block = (struct WidgetRecord *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        widget->visibility = block;
        block->unk_04 = 0; block->unk_08 = 0; block->unk_0C = 0; block->unk_00 = 0;
    }
    widget->name = widget_name;
    widget->color_borrowed = 0; widget->position_borrowed = 0; widget->unk_16 = 0; widget->size_borrowed = 0; widget->visibility_borrowed = 0;
    widget_set_visible(widget, 1);
}
/* localdecomp:end func_003AB3F0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB518);

extern s32 operator_delete();
/* localdecomp:start func_003AB520 */
/* Base widget destructor: returns the position, size, color and third property blocks it owns to
   the pool, and frees the widget when bit 0 of `flags` is set. */
void widget_destroy(struct BarWidgetDestroyRecord *widget, s32 flags) {
    widget->unk_24 = widget_vtable;
    if (widget->pool != 0) {
        if (widget->unk_14 == 0) pool_free(widget->pool, widget->widget);
        if (widget->unk_16 == 0) pool_free(widget->pool, widget->block_8);
        if (widget->unk_15 == 0) pool_free(widget->pool, widget->block_4);
        if (widget->unk_17 == 0) pool_free(widget->pool, widget->block_C);
    }
    if (flags & 1) operator_delete(widget);
}
/* localdecomp:end func_003AB520 */

/* localdecomp:start func_003AB5D0 */
extern struct Widget *widget_construct(struct Widget *);
extern u8 widget3d_vtable[];
/* Constructor of the 3D model widget: builds the base widget and stores the model widget vtable. */
struct Widget *widget3d_construct_front(struct Widget *widget) {
    widget_construct(widget);
    widget->unk_24 = widget3d_vtable;
    return widget;
}
/* localdecomp:end func_003AB5D0 */

/* localdecomp:start func_003AB608 */

extern void widget_init();
extern void *widget_pool_alloc();

/* Initializes a 3D model widget: base setup (the name and pool arguments pass straight through),
   then blocks for a third property and the animation time, with the size set to 1. */
void widget3d_init(InterpolateTrackVectorObject *widget) {
    struct Widget3dRecord *block;
    s32 pool;
    register f32 *size;

    widget_init(widget);
    if (widget->pool != 0) {
        block = (struct Widget3dRecord *)operator_new_placement(0x10, (s32)widget_pool_alloc(widget->pool));
        pool = widget->pool;
        widget->first = block;
        block->unk_04 = 0;
        block->unk_08 = 0;
        block->unk_0C = 0;
        block->unk_00 = 0;

        block = (struct Widget3dRecord *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
        size = widget->size;
        widget->anim_time = block;
        block->unk_04 = 0;
        block->unk_08 = 0;
        block->unk_0C = 0;
        block->unk_00 = 0;

        size[0] = 1.0f;
        widget->size[1] = 1.0f;
        widget->size[2] = 1.0f;
        widget->flag3A = 0;
    } else {
        widget->flag3A = 0;
    }
    widget->flag39 = 0;
    widget->flag38 = 0;
}
/* localdecomp:end func_003AB608 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB6B8);


/* localdecomp:start func_003AB6C0 */
extern void widget_destroy();

/* Destructor of the 3D model widget: returns its two extra blocks to the pool unless borrowed,
   then runs the base widget destructor. */
void widget3d_destroy(struct Widget3dDestroyWidget *widget, s32 flags) {
    s32 pool;

    (widget->unk_24) = widget3d_vtable;
    pool = (widget->pool);
    if (pool != 0) {
        if ((widget->unk_38) == 0) {
            pool_free(pool, (widget->block_28));
        }
        if ((widget->unk_39) == 0) {
            pool_free((widget->pool), (widget->block_2C));
        }
    }
    widget_destroy(widget, flags);
}
/* localdecomp:end func_003AB6C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB738);

/* localdecomp:start func_003AB748 */
/* Returns the widget's pointer, which for a 3D model widget is its animation time. */
s32 widget3d_get_anim_time(struct Widget *widget) {
    return widget->unk_2C;
}
/* localdecomp:end func_003AB748 */

/* localdecomp:start func_003AB750 */
extern void widget3d_draw_scaled(s32, s32, f32, f32, f32, f32, f32);
extern f32 gui_aspect_y_factor[GP_COUNT_IN_KOREA];
extern s32 gui_aspect_mode_003AB750[];
/* Draws a 3D model widget with its position, color, size (times the GUI vertical factor) and
   animation time, if it is visible and has a model. */
void widget3d_widget_draw(GuiWidget3d *widget) {
    f32 zero = 0.0f;
    if (*widget->visibility != zero && widget->model != 0) {
        f32 z0 = zero, z1 = zero;
        f32 x = widget->position->x + zero;
        f32 y = widget->position->y + zero;
        s32 color = *widget->color;
        widget3d_draw_scaled(widget->model, color, x, y, widget->size->x, widget->size->y * gui_aspect_y_factor[0] + (gui_aspect_mode_003AB750[0] == 1 ? z0 : z1), *widget->anim_time);
    }
}
/* localdecomp:end func_003AB750 */

/* localdecomp:start func_003AB7E0 */
extern s32 widget3d_archive_find(u8 *, s32);
/* Gives a 3D model widget the model with id `model_id` from the model archive `archive`. */
void widget3d_set_model(struct Widget *widget, u8 *archive, s32 model_id) {
    widget->max_value = widget3d_archive_find(archive, model_id);
}
/* localdecomp:end func_003AB7E0 */

/* localdecomp:start func_003AB810 */
/* Sets a 3D model widget's animation time. */
void widget3d_set_anim_time(struct Widget *widget, f32 time) {
    *(f32 *)widget->unk_2C = time;
}
/* localdecomp:end func_003AB810 */

/* localdecomp:start func_003AB820 */
extern u8 bar_widget_vtable[];
/* Constructor of the bar (slider) widget: builds the base widget and stores the bar vtable. */
struct Widget *bar_widget_construct(struct Widget *widget) {
    widget_construct(widget);
    widget->unk_24 = bar_widget_vtable;
    return widget;
}
/* localdecomp:end func_003AB820 */

/* localdecomp:start func_003AB858 */
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ u8 b;
    /* 0x29 */ u8 pad2[7];
    /* 0x30 */ s32 full_width;
    /* 0x34 */ s32 max_value;
    /* 0x38 */ s32 back_color;
} S_3A5EF8;
/* Initializes a bar widget with full width `full_width`: base setup with name `widget_name` and
   pool `pool`, a maximum of 100 and a background color of 0x80000000. */
void bar_widget_init(S_3A5EF8 *widget, s32 full_width, s32 b, s32 widget_name, s32 pool) {
    widget_init(widget, widget_name, pool);
    widget->full_width = full_width;
    widget->b = b;
    widget->max_value = 100;
    widget->back_color = 0x80000000;
}
/* localdecomp:end func_003AB858 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB8B8);

/* localdecomp:start func_003AB8C0 */
/* Destructor of the bar widget: restores its vtable and runs the base widget destructor. */
void bar_widget_destroy(struct BarWidgetDestroyRecord *widget) {
    widget->unk_24 = bar_widget_vtable;
    ((void (*)(void *))widget_destroy)(widget);
}
/* localdecomp:end func_003AB8C0 */

/* localdecomp:start func_003AB8E8 */
/* Sets the first two colors of the widget's color block. */
void widget_set_color_pair(struct Widget *widget, s32 color0, s32 color1) {
    ((struct WidgetSetColorPairRecord *)*(void **)&widget->unk_00[12])->color = color0;
    ((struct WidgetSetColorPairRecord *)*(void **)&widget->unk_00[12])->color2 = color1;
}
/* localdecomp:end func_003AB8E8 */

/* localdecomp:start func_003AB900 */
/* Sets the last two colors of the widget's color block. */
void widget_set_color_pair2(struct Widget *widget, s32 color2, s32 color3) {
    ((struct WidgetSetColorPair2Record *)*(void **)&widget->unk_00[12])->color = color2;
    ((struct WidgetSetColorPair2Record *)*(void **)&widget->unk_00[12])->color2 = color3;
}
/* localdecomp:end func_003AB900 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB918);

/* localdecomp:start func_003AB928 */
extern s32 bar_widget_depth;
extern void draw_gradient_rect(s32, s32, s32, s32, unsigned long, s32);
/* Draws a visible bar widget: a background rectangle at full width, then the filled part at the
   current width (clamped to the full width). */
void bar_widget_draw(GuiBarWidget *widget) {
    f32 x; f32 y; f32 w; f32 h; unsigned long depth; s32 colors[2]; s32 bottom;
    f32 *pos; f32 *size;
#ifdef VERSION_KR
    f32 limit;
#endif
    if (*widget->visibility != 0.0f) {
        pos = widget->position;
        size = widget->size;
        x = pos[0];
        y = pos[1];
        depth = bar_widget_depth;
#ifdef VERSION_KR
        limit = (f32)widget->full_width;
        size[0] = limit < widget->size[0] ? limit : widget->size[0];
#else
        size[0] = ((f32)widget->full_width < size[0]) ? (f32)widget->full_width : widget->size[0];
#endif
        w = widget->size[0];
        h = widget->size[1];
        colors[0] = widget->back_color;
        colors[1] = widget->back_color;
        draw_gradient_rect((s32)x, (s32)y, (s32)(x + (f32)widget->full_width), bottom = (s32)(y + h), depth, (s32)colors);
        colors[0] = widget->color[0];
        colors[1] = widget->color[1];
        draw_gradient_rect((s32)x, (s32)y, (s32)(x + w), bottom, depth, (s32)colors);
    }
}
/* localdecomp:end func_003AB928 */

/* localdecomp:start func_003ABAF0 */
extern u8 sprite_widget_vtable[];
/* Constructor of the 2D sprite widget: builds the base widget and stores the sprite vtable. */
struct Widget *sprite_widget_construct(struct Widget *widget) {
    widget_construct(widget);
    widget->unk_24 = sprite_widget_vtable;
    return widget;
}
/* localdecomp:end func_003ABAF0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003ABB28);

/* localdecomp:start func_003ABB30 */
void widget_init();
struct SpriteWidgetRecord3 *operator_new_placement_003ABB30(s32, void *);                  /* extern */

/* Initializes a sprite widget (base setup, the name and pool pass through): allocates its sprite
   id block when there is a pool, clears the id, and sets position (100, 100) and size 64 by 64. */
void sprite_widget_init(struct SpriteWidgetRecord *widget, s32 widget_name, s32 pool) {
    struct SpriteWidgetRecord3 *sprite;

    widget_init();
    if (pool != 0) {
        sprite = operator_new_placement_003ABB30(0x10, widget_pool_alloc((widget->pool)));
        ((void *)widget->sprite) = sprite;
        (sprite->unk_04) = 0;
        (sprite->unk_08) = 0;
        (sprite->unk_0C) = 0;
        (sprite->unk_00) = 0;
    }
    (((struct SpriteWidgetRecord3 *)widget->sprite)->unk_00) = 0;
    (((struct SpriteWidgetRecord3 *)widget->sprite)->unk_04) = 0;
    (((struct SpriteWidgetRecord5 *)*(void **)widget->unk_00)->unk_00) = 100.0f;
    (((struct SpriteWidgetRecord5 *)*(void **)widget->unk_00)->unk_04) = 100.0f;
    (((struct SpriteWidgetRecord6 *)*(void **)&widget->unk_00[4])->unk_00) = 64.0f;
    (((struct SpriteWidgetRecord6 *)*(void **)&widget->unk_00[4])->unk_04) = 64.0f;
    (widget->unk_2C) = 0;
}
/* localdecomp:end func_003ABB30 */

/* localdecomp:start func_003ABBD8 */
/* Returns the sprite widget's sprite id block. */
s32 sprite_widget_get_sprite_front(struct SpriteWidgetRecord *widget) {
    return widget->sprite;
}
/* localdecomp:end func_003ABBD8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003ABBE0);


/* localdecomp:start func_003ABBE8 */
/* Destructor of the sprite widget: returns the sprite id block to the pool unless borrowed, then
   runs the base widget destructor. */
void sprite_widget_destroy(struct BarWidgetDestroyRecord *widget, s32 flags) {
    s32 pool;
    widget->unk_24 = sprite_widget_vtable;
    pool = (widget->pool);
    if ((pool != 0) && ((widget->unk_2C) == 0)) {
        pool_free(pool, (widget->block_28));
    }
    widget_destroy(widget, flags);
}
/* localdecomp:end func_003ABBE8 */

/* localdecomp:start func_003ABC48 */
extern u8 sprite_widget_tint_on;
extern u32 sprite_widget_tint_rgb;
__asm__(".extern D_001D81AC_003ABC48, 4");
__asm__(".extern D_001D81B0_003ABC48, 4");
extern s32 hud_get_texture();
extern void hud_draw_sprite_gradient();
/* Draws a visible sprite widget as a textured rectangle in its color. When `sprite_widget_tint_on` is set,
   the color's RGB is first replaced by `sprite_widget_tint_rgb`, keeping the alpha. */
void sprite_widget_draw(GuiSpriteWidget *widget) {
    u32 colors[4];
    if (*widget->visibility != 0.0f) {
        if (sprite_widget_tint_on != 0) {
            *widget->color = (*widget->color & 0xFF000000) | (sprite_widget_tint_rgb & 0xFFFFFF);
        }
        colors[0] = *widget->color;
        colors[1] = *widget->color;
        colors[2] = *widget->color;
        colors[3] = *widget->color;
        hud_draw_sprite_gradient(hud_get_texture((s32)widget->sprite[0], (s32)widget->sprite[1]), (s32)widget->position[0], (s32)widget->position[1], (s32)widget->size[0], (s32)widget->size[1], colors);
    }
}
/* localdecomp:end func_003ABC48 */

/* localdecomp:start func_003ABD40 */
/* Sets the two values of the sprite widget's id block: the sprite number and a second lookup
   key. */
void sprite_widget_set_sprite(struct SpriteWidgetRecord *widget, s32 sprite_id, s32 variant) {
    ((vu0_v4 *) widget->sprite)->x = sprite_id;
    ((vu0_v4 *) widget->sprite)->y = variant;
}
/* localdecomp:end func_003ABD40 */

/* localdecomp:start func_003ABD70 */
extern s32 text_widget_vtable[];
/* Constructor of the text widget: builds the base widget and stores the text widget vtable. */
struct Widget *text_widget_construct(struct Widget *widget) {
    widget_construct(widget);
    widget->unk_24 = text_widget_vtable;
    return widget;
}
/* localdecomp:end func_003ABD70 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003ABDA8);
