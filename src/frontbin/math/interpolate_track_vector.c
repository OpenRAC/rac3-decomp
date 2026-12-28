#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/math/interpolate_track_vector.h"
#include "structs/frontbin_records.h"
#include "structs/vector.h"
#include "structs/boot_elf_records.h"
#include "structs/math_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 operator_new_placement(s32, s32);
extern void gui_set_aspect_mode(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AA9D8 */
extern char gui_keyframe_track_vtable[];
extern void gui_behavior_destroy();
/* Destructor of a behavior class (vtable `gui_keyframe_track_vtable`): sets its vtable and runs the base
   destructor. */
void gui_keyframe_behavior_destroy(struct GuiBehavior2 *behavior) {
    behavior->unk_04 = gui_keyframe_track_vtable;
    gui_behavior_destroy(behavior);
}
/* localdecomp:end func_003AA9D8 */

/* localdecomp:start func_003AAA00 */

/* Samples a keyframe track at `time` into the four floats of `out`, interpolating linearly
   between the neighboring keys (track modes 0 and 1; mode 2 writes nothing). */
void keyframe_track_sample(InterpolatorKeyOwner *owner, float *out, float time) {
    InterpolatorKey *key, *prev;
    unsigned int i;
    float blend;
    if (owner->track->count == 0) return;
    if (owner->track->count == 1) {
        out[0] = owner->track->first->value[0];
        out[1] = owner->track->first->value[1];
        out[2] = owner->track->first->value[2];
        out[3] = owner->track->first->value[3];
        return;
    }
    key = owner->track->first;
    prev = key;
    for (i = 0; i < owner->track->count; i++) {
        if (key->next != 0 && key->time <= time) {
            prev = key;
            key = key->next;
        } else {
            break;
        }
    }
    blend = (time - prev->time) / (key->time - prev->time);
    switch (owner->track->mode) {
    case 0: case 1:
        out[0] = (1.0f-blend)*prev->value[0] + blend*key->value[0];
        out[1] = (1.0f-blend)*prev->value[1] + blend*key->value[1];
        out[2] = (1.0f-blend)*prev->value[2] + blend*key->value[2];
        out[3] = (1.0f-blend)*prev->value[3] + blend*key->value[3];
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_003AAA00 */

/* localdecomp:start func_003AAB68 */
extern u8 gui_interpolator_vtable[];

/* Constructor of the interpolator base class: stores its vtable pointer in the object. */
void gui_interpolator_init(void *interpolator) {
    register void *dest __asm__("$2");    // $v0 ($2)
    register s32 val __asm__("$3");       // $v1 ($3)

    // Force the exact 64-bit move instruction (daddu) at offset 0.
    // This generates the exact machine code bytes for 0x0080102d.
    __asm__ volatile("daddu %0, %1, $0" : "=r"(dest) : "r"(interpolator));

    val = (s32)&gui_interpolator_vtable;

    __asm__ volatile("" : : "r"(dest), "r"(val));

    *(s32 *)dest = val;
}
/* localdecomp:end func_003AAB68 */

/* localdecomp:start func_003AAB80 */
extern s32 operator_delete();
/* Base destructor of an interpolator: restores the base vtable and frees the object when bit 0
   of `flags` is set. */
void gui_interpolator_destroy(void **interpolator, s32 flags) { *interpolator = gui_interpolator_vtable; if (flags & 1) operator_delete(interpolator); }
/* localdecomp:end func_003AAB80 */

/* localdecomp:start func_003AABB0 */
/* Linearly interpolates four floats from `a` to `b` by `t` into `out`. */
void lerp_float4_method(s32 unused, f32 *out, f32 *a, f32 *b, f32 t) {
    f32 inv_t = 1.0f - t;
    out[0] = inv_t * a[0] + t * b[0];
    out[1] = inv_t * a[1] + t * b[1];
    out[2] = inv_t * a[2] + t * b[2];
    out[3] = inv_t * a[3] + t * b[3];
}
/* localdecomp:end func_003AABB0 */

/* localdecomp:start func_003AAC20 */
extern s32 colour_lerp(f32, s32, s32);
/* Interpolates four packed colors from `a` to `b` by `t` into `out`, one `colour_lerp` blend per
   color. */
void lerp_color4_method(f32 t, s32 x, struct LerpColor4MethodRecord2 *out, struct LerpColor4MethodRecord2 *a, struct LerpColor4MethodRecord2 *b) {
    out->color = colour_lerp(t, a->color, b->color);
    out->color2 = colour_lerp(t, a->color2, b->color2);
    out->color3 = colour_lerp(t, a->color3, b->color3);
    out->color4 = colour_lerp(t, a->color4, b->color4);
}
/* localdecomp:end func_003AAC20 */

LINKER_REMNANT("asm/remnants", func_003AACB0);

/* localdecomp:start func_003AACC0 */
extern f32 hermite_interpolate(f32, f32, f32, f32, f32);
/* Evaluates a Hermite easing curve from 0 to 1 at `t`, using the two tangents stored in the
   object, and writes the result to `out`. */
void ease_hermite_evaluate(struct EaseHermiteEvaluateCurve *curve, f32 *out, f32 t) {
    *out = hermite_interpolate(t, 0.0f, curve->unk_08, curve->unk_0C, 1.0f);
}
/* localdecomp:end func_003AACC0 */

LINKER_REMNANT("asm/remnants", func_003AAD00);

/* localdecomp:start func_003AAD10 */
extern u8 gui_lerp_float4_pairs_vtable[];
extern void pool_free();
/*
 * Destructor of a pooled behavior (vtable `gui_lerp_float4_pairs_vtable`): returns its block to
 * the pool, then runs the base behavior destructor.
 */
void gui_pooled_behavior_destroy(struct GuiBehavior2 *behavior, s32 flags) {
    behavior->unk_04 = gui_lerp_float4_pairs_vtable;
    pool_free(behavior->pool, behavior->block);
    gui_behavior_destroy(behavior, flags);
}
/* localdecomp:end func_003AAD10 */

/* localdecomp:start func_003AAD60 */
/* Interpolates four channels by `t` into `out`, each between a pair of values stored in the
   object from offset 8 on. */
void lerp_float4_pairs_method(struct LerpFloat4PairsObject2 *object, f32 *out, f32 t) {
    f32 inv_t = 1.0f - t;
    out[0] = inv_t * object->unk_08 + t * object->unk_0C;
    out[1] = inv_t * object->unk_10 + t * object->unk_14;
    out[2] = inv_t * object->unk_18 + t * object->unk_1C;
    out[3] = inv_t * object->unk_20 + t * object->unk_24;
}
/* localdecomp:end func_003AAD60 */

LINKER_REMNANT("asm/remnants", func_003AADD0);

/* localdecomp:start func_003AADE0 */
/* Destructor of a derived behavior: only runs the base behavior destructor. */
void keyframe_behavior_destroy(void) {
    gui_behavior_destroy();
}
/* localdecomp:end func_003AADE0 */

/* localdecomp:start func_003AAE00 */
/* Destructor of a derived behavior: only runs the base behavior destructor. */
void ease_hermite_destroy(void) {
    gui_behavior_destroy();
}
/* localdecomp:end func_003AAE00 */

extern s32 gui_lerp_float4_vtable[];
extern void gui_interpolator_destroy();
/* localdecomp:start func_003AAE20 */
__asm__(".extern D_001D8118, 8");
extern s32 gui_lerp_float4_vtable[2];
/* Destructor of the interpolator with vtable `gui_lerp_float4_vtable` (probably the float one): sets that
   vtable, then runs the base destructor. */
void lerp_float4_destroy(void **interpolator, s32 flags) {
    *interpolator = gui_lerp_float4_vtable;
    gui_interpolator_destroy(interpolator, flags);
}
/* localdecomp:end func_003AAE20 */

extern s32 gui_lerp_color4_vtable[];
/* localdecomp:start func_003AAE40 */
__asm__(".extern D_001D8100, 8");
extern s32 gui_lerp_color4_vtable[2];
/* Destructor of the interpolator with vtable `gui_lerp_color4_vtable` (probably the color one): sets that
   vtable, then runs the base destructor. */
void lerp_color4_destroy(void **interpolator, s32 flags) {
    *interpolator = gui_lerp_color4_vtable;
    gui_interpolator_destroy(interpolator, flags);
}
/* localdecomp:end func_003AAE40 */

/* localdecomp:start func_003AAE60 */
extern s32 gui_widescreen_enabled;
extern f32 gui_aspect_scale_x;
extern f32 gui_aspect_y_factor_003AAE60;
/* Turns the GUI's aspect adjustment on or off (probably for wide screen): stores the flag and
   sets the horizontal factor to 14/13 and the vertical factor to 0.9, or both to 1. */
void gui_set_aspect_mode(s32 on) {
    f32 factor = 1.0769230f;
    gui_widescreen_enabled = on;
    if (on == 0) factor = 1.0f;
    gui_aspect_scale_x = factor;
    factor = 0.9f;
    if (on == 0) factor = 1.0f;
    gui_aspect_y_factor_003AAE60 = factor;
}
/* localdecomp:end func_003AAE60 */

/* localdecomp:start func_003AAEA8 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ s32 *visibility;
} InterpolateTrackVectorWidget;

/* Returns the GUI aspect mode flag. */
s32 gui_get_aspect_mode(void) {
    return gui_widescreen_enabled;
}
/* localdecomp:end func_003AAEA8 */

/* localdecomp:start func_003AAEB0 */
/* Returns the widget's size block (the pointer). */
s32 widget_get_size(struct BarWidgetDestroyRecord2 *widget) {
    return widget->block_4;
}
/* localdecomp:end func_003AAEB0 */

/* localdecomp:start func_003AAEB8 */
/* Returns the widget's color block (the pointer). */
s32 widget_get_color(struct SpriteWidgetRecord2 *widget) {
    return widget->unk_0C;
}
/* localdecomp:end func_003AAEB8 */

LINKER_REMNANT("asm/remnants", func_003AAEC0);

/* localdecomp:start func_003AAED0 */
/* Sets the four floats of the widget's position block. */
void widget_set_position(void *widget, f32 x, f32 y, f32 z, f32 w) {
    *(f32 *)&((struct BarWidgetDestroyRecord2 *)*(void **)widget)->widget = x;
    *(f32 *)&((struct BarWidgetDestroyRecord2 *)*(void **)widget)->block_4 = y;
    *(f32 *)&((struct BarWidgetDestroyRecord2 *)*(void **)widget)->block_8 = z;
    *(f32 *)&((struct BarWidgetDestroyRecord2 *)*(void **)widget)->block_C = w;
}
/* localdecomp:end func_003AAED0 */

LINKER_REMNANT("asm/remnants", func_003AAEF8);

/* localdecomp:start func_003AAF00 */
/* Shows or hides a widget by writing 1.0 or 0 to its visibility block. */
void widget_set_visible(InterpolateTrackVectorWidget *widget, s32 visible) {
    s32 *visibility = widget->visibility;
    if (visible != 0) {
        *(f32 *)visibility = 1.0f;
    } else {
        *visibility = 0;
    }
}
/* localdecomp:end func_003AAF00 */

/* localdecomp:start func_003AAF20 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 size;
    /* 0x08 */ u8 pad[0xD];
    /* 0x15 */ u8 size_borrowed;
    /* 0x16 */ u8 pad2[0xA];
    /* 0x20 */ s32 pool;
} GuiWidgetSizeSlot;
/* Makes the widget use another size block. Its own block is first returned to the pool, and it
   is marked as not owning the size any more. */
void widget_share_size_front(GuiWidgetSizeSlot *widget, s32 size) {
    if (size != widget->size) {
        if (widget->pool && !widget->size_borrowed) {
            pool_free(widget->pool, widget->size);
            widget->size_borrowed = 1;
        }
        widget->size = size;
    }
}
/* localdecomp:end func_003AAF20 */

LINKER_REMNANT("asm/remnants", func_003AAF88);

/* localdecomp:start func_003AAF90 */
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
/* localdecomp:end func_003AAF90 */

/* localdecomp:start func_003AAFF8 */
/* Sets the four floats of the widget's size (scale) block. */
void widget_set_size(struct BarWidgetDestroyRecord2 *widget, f32 width, f32 height, f32 z, f32 w) {
    ((struct WidgetSetSizeRecord *)widget->block_4)->width = width;
    ((struct WidgetSetSizeRecord *)widget->block_4)->height = height;
    ((struct WidgetSetSizeRecord *)widget->block_4)->unk_08 = z;
    ((struct WidgetSetSizeRecord *)widget->block_4)->unk_0C = w;
}
/* localdecomp:end func_003AAFF8 */

extern s32 widget_vtable[];
/* localdecomp:start func_003AB020 */
/* Base widget constructor: stores the base vtable and returns the widget. */
struct Widget2 *widget_construct(struct Widget2 *widget) { widget->unk_24 = widget_vtable; return widget; }
/* localdecomp:end func_003AB020 */

/* localdecomp:start func_003AB038 */
/* Initializes a base widget with name `widget_name` and memory pool `pool`: allocates zeroed
   blocks for its five properties (none without a pool), marks them as owned and makes it
   visible. */
void widget_init(widget, widget_name, pool) GuiWidget *widget; s32 widget_name; s32 pool; {
    struct WidgetRecord2 *block; s32 x;
    widget->pool = pool;
    if (pool != 0) {
        block = (struct WidgetRecord2 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
        x = widget->pool;
        widget->position = block;
        block->unk_04 = 0; block->unk_08 = 0; block->unk_0C = 0; block->unk_00 = 0;
        block = (struct WidgetRecord2 *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        x = widget->pool;
        widget->unk_08 = block;
        block->unk_04 = 0; block->unk_08 = 0; block->unk_0C = 0; block->unk_00 = 0;
        block = (struct WidgetRecord2 *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        x = widget->pool;
        widget->size = block;
        block->unk_04 = 0; block->unk_08 = 0; block->unk_0C = 0; block->unk_00 = 0;
        block = (struct WidgetRecord2 *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        x = widget->pool;
        widget->color = block;
        block->unk_04 = 0; block->unk_08 = 0; block->unk_0C = 0; block->unk_00 = 0;
        block = (struct WidgetRecord2 *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        widget->visibility = block;
        block->unk_04 = 0; block->unk_08 = 0; block->unk_0C = 0; block->unk_00 = 0;
    }
    widget->name = widget_name;
    widget->color_borrowed = 0; widget->position_borrowed = 0; widget->unk_16 = 0; widget->size_borrowed = 0; widget->visibility_borrowed = 0;
    widget_set_visible(widget, 1);
}
/* localdecomp:end func_003AB038 */

LINKER_REMNANT("asm/remnants", func_003AB160);

/* localdecomp:start func_003AB168 */
/* Base widget destructor: returns the position, size, color and third property blocks it owns to
   the pool, and frees the widget when bit 0 of `flags` is set. */
void widget_destroy(struct BarWidgetDestroyRecord2 *widget, s32 flags) {
    widget->unk_24 = widget_vtable;
    if (widget->pool != 0) {
        if (widget->unk_14 == 0) pool_free(widget->pool, widget->widget);
        if (widget->unk_16 == 0) pool_free(widget->pool, widget->block_8);
        if (widget->unk_15 == 0) pool_free(widget->pool, widget->block_4);
        if (widget->unk_17 == 0) pool_free(widget->pool, widget->block_C);
    }
    if (flags & 1) operator_delete(widget);
}
/* localdecomp:end func_003AB168 */

/* localdecomp:start func_003AB218 */
extern struct Widget2 *widget_construct(struct Widget2 *);
extern u8 widget3d_vtable[];
/* Constructor of the 3D model widget: builds the base widget and stores the model widget vtable. */
struct Widget2 *widget3d_construct_front(struct Widget2 *widget) {
    widget_construct(widget);
    widget->unk_24 = widget3d_vtable;
    return widget;
}
/* localdecomp:end func_003AB218 */

/* localdecomp:start func_003AB250 */

extern void widget_init();
extern void *widget_pool_alloc();

/* Initializes a 3D model widget: base setup (the name and pool arguments pass straight through),
   then blocks for a third property and the animation time, with the size set to 1. */
void widget3d_init(InterpolateTrackVectorObject *widget) {
    struct Widget3dRecord2 *block;
    s32 pool;
    register f32 *size;

    widget_init(widget);
    if (widget->pool != 0) {
        block = (struct Widget3dRecord2 *)operator_new_placement(0x10, (s32)widget_pool_alloc(widget->pool));
        pool = widget->pool;
        widget->first = block;
        block->unk_04 = 0;
        block->unk_08 = 0;
        block->unk_0C = 0;
        block->unk_00 = 0;

        block = (struct Widget3dRecord2 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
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
/* localdecomp:end func_003AB250 */

LINKER_REMNANT("asm/remnants", func_003AB300);


/* localdecomp:start func_003AB308 */
extern void widget_destroy();

/* Destructor of the 3D model widget: returns its two extra blocks to the pool unless borrowed,
   then runs the base widget destructor. */
void widget3d_destroy(struct Widget3dDestroyWidget2 *widget, s32 flags) {
    s32 pool;

    widget->unk_24 = widget3d_vtable;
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
/* localdecomp:end func_003AB308 */

LINKER_REMNANT("asm/remnants", func_003AB380);

/* localdecomp:start func_003AB390 */
/* Returns the widget's pointer, which for a 3D model widget is its animation time. */
s32 widget3d_get_anim_time(struct Widget2 *widget) {
    return widget->unk_2C;
}
/* localdecomp:end func_003AB390 */

/* localdecomp:start func_003AB398 */
extern void widget3d_draw_scaled(s32, s32, f32, f32, f32, f32, f32);
extern f32 gui_aspect_y_factor[GP_COUNT_IN_KOREA];
extern s32 gui_widescreen_enabled_003AB398[];
/* Draws a 3D model widget with its position, color, size (times the GUI vertical factor) and
   animation time, if it is visible and has a model. */
void widget3d_widget_draw(GuiWidget3d *widget) {
    f32 zero = 0.0f;
    if (*widget->visibility != zero && widget->model != 0) {
        f32 z0 = zero, z1 = zero;
        f32 x = widget->position->x + zero;
        f32 y = widget->position->y + zero;
        s32 color = *widget->color;
        widget3d_draw_scaled(widget->model, color, x, y, widget->size->x, widget->size->y * gui_aspect_y_factor[0] + (gui_widescreen_enabled_003AB398[0] == 1 ? z0 : z1), *widget->anim_time);
    }
}
/* localdecomp:end func_003AB398 */

/* localdecomp:start func_003AB428 */
extern s32 widget3d_archive_find(u8 *, s32);
/* Gives a 3D model widget the model with id `model_id` from the model archive `archive`. */
void widget3d_set_model(struct Widget2 *widget, u8 *archive, s32 model_id) {
    widget->max_value = widget3d_archive_find(archive, model_id);
}
/* localdecomp:end func_003AB428 */

/* localdecomp:start func_003AB458 */
/* Sets a 3D model widget's animation time. */
void widget3d_set_anim_time(struct Widget2 *widget, f32 time) {
    *(f32 *)widget->unk_2C = time;
}
/* localdecomp:end func_003AB458 */

/* localdecomp:start func_003AB468 */
extern u8 bar_widget_vtable[];
/* Constructor of the bar (slider) widget: builds the base widget and stores the bar vtable. */
struct Widget2 *bar_widget_construct(struct Widget2 *widget) {
    widget_construct(widget);
    widget->unk_24 = bar_widget_vtable;
    return widget;
}
/* localdecomp:end func_003AB468 */

/* localdecomp:start func_003AB4A0 */
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ u8 b;
    /* 0x29 */ u8 pad2[7];
    /* 0x30 */ s32 full_width;
    /* 0x34 */ s32 max_value;
    /* 0x38 */ s32 back_color;
} GuiBarWidgetSetup;
/* Initializes a bar widget with full width `full_width`: base setup with name `widget_name` and
   pool `pool`, a maximum of 100 and a background color of 0x80000000. */
void bar_widget_init(GuiBarWidgetSetup *widget, s32 full_width, s32 b, s32 widget_name, s32 pool) {
    widget_init(widget, widget_name, pool);
    widget->full_width = full_width;
    widget->b = b;
    widget->max_value = 100;
    widget->back_color = 0x80000000;
}
/* localdecomp:end func_003AB4A0 */

LINKER_REMNANT("asm/remnants", func_003AB500);

/* localdecomp:start func_003AB508 */
/* Destructor of the bar widget: restores its vtable and runs the base widget destructor. */
void bar_widget_destroy(struct BarWidgetDestroyRecord2 *widget) {
    widget->unk_24 = bar_widget_vtable;
    ((void (*)(void *))widget_destroy)(widget);
}
/* localdecomp:end func_003AB508 */

/* localdecomp:start func_003AB530 */
/* Sets the first two colors of the widget's color block. */
void widget_set_color_pair(struct Widget2 *widget, s32 color0, s32 color1) {
    ((struct WidgetSetColorPairRecord *)*(void **)&widget->unk_00[12])->color = color0;
    ((struct WidgetSetColorPairRecord *)*(void **)&widget->unk_00[12])->color2 = color1;
}
/* localdecomp:end func_003AB530 */

/* localdecomp:start func_003AB548 */
/* Sets the last two colors of the widget's color block. */
void widget_set_color_pair2(struct Widget2 *widget, s32 color2, s32 color3) {
    ((struct WidgetSetColorPair2Record *)*(void **)&widget->unk_00[12])->color = color2;
    ((struct WidgetSetColorPair2Record *)*(void **)&widget->unk_00[12])->color2 = color3;
}
/* localdecomp:end func_003AB548 */

LINKER_REMNANT("asm/remnants", func_003AB560);

/* localdecomp:start func_003AB570 */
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
/* localdecomp:end func_003AB570 */

/* localdecomp:start func_003AB738 */
extern u8 sprite_widget_vtable[];
/* Constructor of the 2D sprite widget: builds the base widget and stores the sprite vtable. */
struct Widget2 *sprite_widget_construct(struct Widget2 *widget) {
    widget_construct(widget);
    widget->unk_24 = sprite_widget_vtable;
    return widget;
}
/* localdecomp:end func_003AB738 */

LINKER_REMNANT("asm/remnants", func_003AB770);

/* localdecomp:start func_003AB778 */
void widget_init();
struct SpriteWidgetRecord4 *operator_new_placement_003AB778(s32, void *);                  /* extern */

/* Initializes a sprite widget (base setup, the name and pool pass through): allocates its sprite
   id block when there is a pool, clears the id, and sets position (100, 100) and size 64 by 64. */
void sprite_widget_init(struct SpriteWidgetRecord2 *widget, s32 widget_name, s32 pool) {
    struct SpriteWidgetRecord4 *sprite;

    widget_init();
    if (pool != 0) {
        sprite = operator_new_placement_003AB778(0x10, widget_pool_alloc((widget->pool)));
        ((void *)widget->sprite) = sprite;
        (sprite->unk_04) = 0;
        (sprite->unk_08) = 0;
        (sprite->unk_0C) = 0;
        (sprite->unk_00) = 0;
    }
    (((struct SpriteWidgetRecord4 *)widget->sprite)->unk_00) = 0;
    (((struct SpriteWidgetRecord4 *)widget->sprite)->unk_04) = 0;
    (((struct SpriteWidgetRecord5 *)*(void **)widget->unk_00)->unk_00) = 100.0f;
    (((struct SpriteWidgetRecord5 *)*(void **)widget->unk_00)->unk_04) = 100.0f;
    (((struct SpriteWidgetRecord6 *)*(void **)&widget->unk_00[4])->unk_00) = 64.0f;
    (((struct SpriteWidgetRecord6 *)*(void **)&widget->unk_00[4])->unk_04) = 64.0f;
    (widget->unk_2C) = 0;
}
/* localdecomp:end func_003AB778 */

/* localdecomp:start func_003AB820 */
/* Returns the sprite widget's sprite id block. */
s32 sprite_widget_get_sprite_front(struct SpriteWidgetRecord2 *widget) {
    return widget->sprite;
}
/* localdecomp:end func_003AB820 */

LINKER_REMNANT("asm/remnants", func_003AB828);

/* localdecomp:start func_003AB830 */
/* Adapted from the NTSC decomp draft (GPL-3.0; THIRD_PARTY_NOTICES.md). */
extern s32 sprite_widget_vtable_003AB830[];

/* Destructor of the sprite widget: returns the sprite id block to the pool unless borrowed, then
   runs the base widget destructor. */
void sprite_widget_destroy(struct BarWidgetDestroyRecord2 *widget, s32 flags) {
    s32 pool;

    (widget->unk_24) = sprite_widget_vtable_003AB830;
    pool = (widget->pool);
    if ((pool != 0) && ((widget->unk_2C) == 0)) {
        pool_free(pool, (widget->block_28));
    }
    widget_destroy(widget, flags);
}
/* localdecomp:end func_003AB830 */

/* localdecomp:start func_003AB890 */
extern u8 sprite_widget_tint_on;
extern u32 sprite_widget_tint_rgb;
__asm__(".extern D_001D81AC_003AB890, 4");
__asm__(".extern D_001D81B0_003AB890, 4");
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
/* localdecomp:end func_003AB890 */

/* localdecomp:start func_003AB988 */
/* Sets the two values of the sprite widget's id block: the sprite number and a second lookup
   key. */
void sprite_widget_set_sprite(struct SpriteWidgetRecord2 *widget, s32 sprite_id, s32 variant) {
    ((vu0_v4 *) widget->sprite)->x = sprite_id;
    ((vu0_v4 *) widget->sprite)->y = variant;
}
/* localdecomp:end func_003AB988 */

/* localdecomp:start func_003AB9B8 */
extern s32 text_widget_vtable[];
/* Constructor of the text widget: builds the base widget and stores the text widget vtable. */
struct Widget2 *text_widget_construct(struct Widget2 *widget) {
    widget_construct(widget);
    widget->unk_24 = text_widget_vtable;
    return widget;
}
/* localdecomp:end func_003AB9B8 */

LINKER_REMNANT("asm/remnants", func_003AB9F0);
