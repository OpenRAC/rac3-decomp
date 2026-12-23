#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/math/interpolate_track_vector.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 operator_new_placement(s32, s32);
extern void gui_set_aspect_mode(s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AA9D8 */
extern char gui_keyframe_track_vtable[];
extern void gui_behavior_destroy();
/* Destructor of a behavior class (vtable `gui_keyframe_track_vtable`): sets its vtable and runs the base
   destructor. */
void gui_keyframe_behavior_destroy(u8 *behavior) {
    *(void **)(behavior + 4) = gui_keyframe_track_vtable;
    gui_behavior_destroy(behavior);
}
/* localdecomp:end func_003AA9D8 */

typedef struct K_3A54A0 { struct K_3A54A0 *next; u8 p4[4]; f32 t; f32 v[4]; } K_3A54A0;
typedef struct { u8 p0[0xC]; K_3A54A0 *k; u32 n; s32 mode; } H_3A54A0;
typedef struct { u8 p0[8]; H_3A54A0 *h; } O_3A54A0;
/* localdecomp:start func_003AAA00 */
typedef struct InterpolatorKey {
    struct InterpolatorKey *next;
    int unknown;
    float time;
    float value[4];
} InterpolatorKey;
typedef struct { char pad[12]; InterpolatorKey *first; unsigned int count; int mode; } InterpolatorKeyTrack;
typedef struct { char pad[8]; InterpolatorKeyTrack *track; } InterpolatorKeyOwner;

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
extern u8 gui_interpolator_vtable[];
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
void lerp_color4_method(f32 t, s32 x, s32 *out, s32 *a, s32 *b) {
    out[0] = colour_lerp(t, a[0], b[0]);
    out[1] = colour_lerp(t, a[1], b[1]);
    out[2] = colour_lerp(t, a[2], b[2]);
    out[3] = colour_lerp(t, a[3], b[3]);
}
/* localdecomp:end func_003AAC20 */

LINKER_REMNANT("asm/remnants", func_003AACB0);

/* localdecomp:start func_003AACC0 */
extern f32 hermite_interpolate(f32, f32, f32, f32, f32);
/* Evaluates a Hermite easing curve from 0 to 1 at `t`, using the two tangents stored in the
   object, and writes the result to `out`. */
void ease_hermite_evaluate(u8 *curve, f32 *out, f32 t) {
    *out = hermite_interpolate(t, 0.0f, *(f32 *)(curve + 8), *(f32 *)(curve + 0xC), 1.0f);
}
/* localdecomp:end func_003AACC0 */

LINKER_REMNANT("asm/remnants", func_003AAD00);

/* localdecomp:start func_003AAD10 */
extern u8 gui_lerp_float4_pairs_vtable[];
extern void pool_free();
extern void gui_behavior_destroy();
/* Destructor of a pooled behavior (vtable `gui_lerp_float4_pairs_vtable`): returns its block at +0x28 to the pool at
   +0x2C, then runs the base behavior destructor. */
void gui_pooled_behavior_destroy(u8 *behavior, s32 flags) {
    *(void **)(behavior + 4) = gui_lerp_float4_pairs_vtable;
    pool_free(*(void **)(behavior + 0x2C), *(s32 *)(behavior + 0x28));
    gui_behavior_destroy(behavior, flags);
}
/* localdecomp:end func_003AAD10 */

/* localdecomp:start func_003AAD60 */
/* Interpolates four channels by `t` into `out`, each between a pair of values stored in the
   object from offset 8 on. */
void lerp_float4_pairs_method(f32 *object, f32 *out, f32 t) {
    f32 inv_t = 1.0f - t;
    out[0] = inv_t * object[2] + t * object[3];
    out[1] = inv_t * object[4] + t * object[5];
    out[2] = inv_t * object[6] + t * object[7];
    out[3] = inv_t * object[8] + t * object[9];
}
/* localdecomp:end func_003AAD60 */

LINKER_REMNANT("asm/remnants", func_003AADD0);

/* localdecomp:start func_003AADE0 */
extern void gui_behavior_destroy();
/* Destructor of a derived behavior: only runs the base behavior destructor. */
void func_003AADE0(void) {
    gui_behavior_destroy();
}
/* localdecomp:end func_003AADE0 */

/* localdecomp:start func_003AAE00 */
extern void gui_behavior_destroy();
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
extern void gui_interpolator_destroy();
/* Destructor of the interpolator with vtable `gui_lerp_float4_vtable` (probably the float one): sets that
   vtable, then runs the base destructor. */
void lerp_float4_destroy(void **interpolator, s32 flags) {
    *interpolator = gui_lerp_float4_vtable;
    gui_interpolator_destroy(interpolator, flags);
}
/* localdecomp:end func_003AAE20 */

extern s32 gui_lerp_color4_vtable[];
extern void gui_interpolator_destroy();
/* localdecomp:start func_003AAE40 */
__asm__(".extern D_001D8100, 8");
extern s32 gui_lerp_color4_vtable[2];
extern void gui_interpolator_destroy();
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
extern s32 gui_widescreen_enabled;
/* Returns the GUI aspect mode flag. */
s32 gui_get_aspect_mode(void) {
    return gui_widescreen_enabled;
}
/* localdecomp:end func_003AAEA8 */

/* localdecomp:start func_003AAEB0 */
/* Returns the widget's size block (the pointer at +0x4). */
s32 widget_get_size(void *widget) {
    return *(s32 *)((u8 *)widget + 0x4);
}
/* localdecomp:end func_003AAEB0 */

/* localdecomp:start func_003AAEB8 */
/* Returns the widget's color block (the pointer at +0xC). */
s32 widget_get_color(void *widget) {
    return *(s32 *)((u8 *)widget + 0xC);
}
/* localdecomp:end func_003AAEB8 */

LINKER_REMNANT("asm/remnants", func_003AAEC0);

/* localdecomp:start func_003AAED0 */
/* Sets the four floats of the widget's position block. */
void widget_set_position(void *widget, f32 x, f32 y, f32 z, f32 w) {
    *(f32 *)((u8 *)(*(void **)widget) + 0) = x;
    *(f32 *)((u8 *)(*(void **)widget) + 4) = y;
    *(f32 *)((u8 *)(*(void **)widget) + 8) = z;
    *(f32 *)((u8 *)(*(void **)widget) + 0xc) = w;
}
/* localdecomp:end func_003AAED0 */

LINKER_REMNANT("asm/remnants", func_003AAEF8);

/* localdecomp:start func_003AAF00 */
/* Shows or hides a widget by writing 1.0 or 0 to its visibility block. */
void widget_set_visible(void *widget, s32 visible) {
    s32 *visibility = *(s32 **)((u8 *)widget + 0x10);
    if (visible != 0) {
        *(f32 *)visibility = 1.0f;
    } else {
        *visibility = 0;
    }
}
/* localdecomp:end func_003AAF00 */

/* localdecomp:start func_003AAF20 */
typedef struct { s32 x0; s32 size; u8 pad[0xD]; u8 size_borrowed; u8 pad2[0xA]; s32 pool; } GuiWidgetSizeSlot;
extern void pool_free();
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
typedef struct { u8 pad[0x10]; s32 visibility; u8 pad2[4]; u8 visibility_borrowed; u8 pad3[7]; s32 pool; } GuiWidgetVisibilitySlot;
extern void pool_free();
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
void widget_set_size(void *widget, f32 width, f32 height, f32 z, f32 w) {
    *(f32 *)((u8 *)(*(void **)((u8 *)widget + 4)) + 0) = width;
    *(f32 *)((u8 *)(*(void **)((u8 *)widget + 4)) + 4) = height;
    *(f32 *)((u8 *)(*(void **)((u8 *)widget + 4)) + 8) = z;
    *(f32 *)((u8 *)(*(void **)((u8 *)widget + 4)) + 0xc) = w;
}
/* localdecomp:end func_003AAFF8 */

extern s32 widget_vtable[];
/* localdecomp:start func_003AB020 */
extern s32 widget_vtable[];
/* Base widget constructor: stores the base vtable and returns the widget. */
u8 *widget_construct(u8 *widget) { *(s32 **)(widget + 0x24) = widget_vtable; return widget; }
/* localdecomp:end func_003AB020 */

/* localdecomp:start func_003AB038 */
typedef struct { s32 *position; s32 *size; s32 *p8; s32 *color; s32 *visibility; u8 position_borrowed; u8 size_borrowed; u8 b16; u8 color_borrowed; u8 visibility_borrowed; u8 pad[3]; s32 name; s32 pool; } GuiWidget;
/* Initializes a base widget with name `widget_name` and memory pool `pool`: allocates zeroed
   blocks for its five properties (none without a pool), marks them as owned and makes it
   visible. */
void widget_init(widget, widget_name, pool) GuiWidget *widget; s32 widget_name; s32 pool; {
    s32 *block; s32 x;
    widget->pool = pool;
    if (pool != 0) {
        block = (s32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
        x = widget->pool;
        widget->position = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
        block = (s32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        x = widget->pool;
        widget->p8 = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
        block = (s32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        x = widget->pool;
        widget->size = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
        block = (s32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        x = widget->pool;
        widget->color = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
        block = (s32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(x));
        widget->visibility = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
    }
    widget->name = widget_name;
    widget->color_borrowed = 0; widget->position_borrowed = 0; widget->b16 = 0; widget->size_borrowed = 0; widget->visibility_borrowed = 0;
    widget_set_visible(widget, 1);
}
/* localdecomp:end func_003AB038 */

LINKER_REMNANT("asm/remnants", func_003AB160);

extern void pool_free();
extern s32 operator_delete();
extern s32 widget_vtable[];
/* localdecomp:start func_003AB168 */
/* Base widget destructor: returns the position, size, color and third property blocks it owns to
   the pool, and frees the widget when bit 0 of `flags` is set. */
void widget_destroy(u8 *widget, s32 flags) {
    *(s32 **)(widget + 0x24) = widget_vtable;
    if (*(s32 *)(widget + 0x20) != 0) {
        if (widget[0x14] == 0) pool_free(*(s32 *)(widget + 0x20), *(s32 *)(widget + 0));
        if (widget[0x16] == 0) pool_free(*(s32 *)(widget + 0x20), *(s32 *)(widget + 8));
        if (widget[0x15] == 0) pool_free(*(s32 *)(widget + 0x20), *(s32 *)(widget + 4));
        if (widget[0x17] == 0) pool_free(*(s32 *)(widget + 0x20), *(s32 *)(widget + 0xC));
    }
    if (flags & 1) operator_delete(widget);
}
/* localdecomp:end func_003AB168 */

/* localdecomp:start func_003AB218 */
extern u8 *widget_construct(u8 *);
extern u8 widget3d_vtable[];
/* Constructor of the 3D model widget: builds the base widget and stores the model widget vtable. */
u8 *widget3d_construct_front(u8 *widget) {
    widget_construct(widget);
    *(u8 **)(widget + 0x24) = widget3d_vtable;
    return widget;
}
/* localdecomp:end func_003AB218 */

/* localdecomp:start func_003AB250 */
typedef struct {
    u8 pad0[4];
    f32 *size;
    u8 pad8[0x18];
    s32 pool;
    u8 pad24[4];
    s32 *first;
    s32 *anim_time;
    u8 pad30[8];
    u8 flag38;
    u8 flag39;
    u8 flag3A;
} Object_003A5CA8;

extern void widget_init();
extern void *widget_pool_alloc();
extern s32 operator_new_placement(s32, s32);

/* Initializes a 3D model widget: base setup (the name and pool arguments pass straight through),
   then blocks for a third property and the animation time, with the size set to 1. */
void widget3d_init(Object_003A5CA8 *widget) {
    s32 *block;
    s32 pool;
    register f32 *size;

    widget_init(widget);
    if (widget->pool != 0) {
        block = (s32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(widget->pool));
        pool = widget->pool;
        widget->first = block;
        block[1] = 0;
        block[2] = 0;
        block[3] = 0;
        block[0] = 0;

        block = (s32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
        size = widget->size;
        widget->anim_time = block;
        block[1] = 0;
        block[2] = 0;
        block[3] = 0;
        block[0] = 0;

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

/* PAL candidate for `widget3d_destroy` (frontbin, file 3AA9D8.c).
   The US draft stored &D_001D8200_003AB168, a `s32` extern, so -G8 made the
   compiler reach it through $gp (addiu $v0, $gp, ...). Retail materialises the
   address with lui/addiu, so the global is used through its incomplete-array
   declaration (extern u8 `widget3d_vtable`[], as elsewhere in this file): an unknown
   size keeps it out of small data. */

/* localdecomp:start func_003AB308 */
extern void widget_destroy();
extern void pool_free();
extern u8 widget3d_vtable[];

/* Destructor of the 3D model widget: returns its two extra blocks to the pool unless borrowed,
   then runs the base widget destructor. */
void widget3d_destroy(void *widget, s32 flags) {
    s32 pool;

    *(u8 **)((u8 *)(widget) + 0x24) = widget3d_vtable;
    pool = (*(s32 *)((u8 *)(widget) + 0x20));
    if (pool != 0) {
        if ((*(u8 *)((u8 *)(widget) + 0x38)) == 0) {
            pool_free(pool, (*(s32 *)((u8 *)(widget) + 0x28)));
        }
        if ((*(u8 *)((u8 *)(widget) + 0x39)) == 0) {
            pool_free((*(s32 *)((u8 *)(widget) + 0x20)), (*(s32 *)((u8 *)(widget) + 0x2C)));
        }
    }
    widget_destroy(widget, flags);
}
/* localdecomp:end func_003AB308 */

LINKER_REMNANT("asm/remnants", func_003AB380);

/* localdecomp:start func_003AB390 */
/* Returns the widget's pointer at +0x2C, which for a 3D model widget is its animation time. */
s32 widget3d_get_anim_time(void *widget) {
    return *(s32 *)((u8 *)widget + 0x2C);
}
/* localdecomp:end func_003AB390 */

/* localdecomp:start func_003AB398 */
typedef struct { f32 x, y; } GuiVec2;
typedef struct { GuiVec2 *position; GuiVec2 *size; u8 p8[4]; s32 *color; f32 *visibility; u8 p14[0x18]; f32 *anim_time; u8 p30[4]; s32 model; } GuiWidget3d;
extern void widget3d_draw_scaled(s32, s32, f32, f32, f32, f32, f32);
extern f32 gui_aspect_y_factor[];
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
void widget3d_set_model(u8 *widget, u8 *archive, s32 model_id) {
    *(s32 *)(widget + 0x34) = widget3d_archive_find(archive, model_id);
}
/* localdecomp:end func_003AB428 */

/* localdecomp:start func_003AB458 */
/* Sets a 3D model widget's animation time. */
void widget3d_set_anim_time(void *widget, f32 time) {
    **(f32 **)((u8 *)widget + 0x2C) = time;
}
/* localdecomp:end func_003AB458 */

/* localdecomp:start func_003AB468 */
extern u8 *widget_construct(u8 *);
extern u8 bar_widget_vtable[];
/* Constructor of the bar (slider) widget: builds the base widget and stores the bar vtable. */
u8 *bar_widget_construct(u8 *widget) {
    widget_construct(widget);
    *(u8 **)(widget + 0x24) = bar_widget_vtable;
    return widget;
}
/* localdecomp:end func_003AB468 */

/* localdecomp:start func_003AB4A0 */
typedef struct { u8 pad[0x28]; u8 b; u8 pad2[7]; s32 full_width; s32 max_value; s32 back_color; } GuiBarWidgetSetup;
extern void widget_init();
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

extern u8 bar_widget_vtable[];
/* localdecomp:start func_003AB508 */
/* Destructor of the bar widget: restores its vtable and runs the base widget destructor. */
void bar_widget_destroy(u8 *widget) {
    *(void **)(widget + 0x24) = bar_widget_vtable;
    ((void (*)(void *))widget_destroy)(widget);
}
/* localdecomp:end func_003AB508 */

/* localdecomp:start func_003AB530 */
/* Sets the first two colors of the widget's color block. */
void widget_set_color_pair(void *widget, s32 color0, s32 color1) {
    *(s32 *)((u8 *)(*(void **)((u8 *)widget + 0xc)) + 0) = color0;
    *(s32 *)((u8 *)(*(void **)((u8 *)widget + 0xc)) + 4) = color1;
}
/* localdecomp:end func_003AB530 */

/* localdecomp:start func_003AB548 */
/* Sets the last two colors of the widget's color block. */
void widget_set_color_pair2(void *widget, s32 color2, s32 color3) {
    *(s32 *)((u8 *)(*(void **)((u8 *)widget + 0xc)) + 8) = color2;
    *(s32 *)((u8 *)(*(void **)((u8 *)widget + 0xc)) + 0xc) = color3;
}
/* localdecomp:end func_003AB548 */

LINKER_REMNANT("asm/remnants", func_003AB560);

/* localdecomp:start func_003AB570 */
typedef struct { f32 *position; f32 *size; u8 p8[4]; s32 *color; f32 *visibility; u8 p14[0x1C]; u32 full_width; u8 p34[4]; s32 back_color; } GuiBarWidget;
extern s32 bar_widget_depth;
extern void draw_gradient_rect(s32, s32, s32, s32, unsigned long, s32);
/* Draws a visible bar widget: a background rectangle at full width, then the filled part at the
   current width (clamped to the full width). */
void bar_widget_draw(GuiBarWidget *widget) {
    f32 x; f32 y; f32 w; f32 h; unsigned long depth; s32 colors[2]; s32 bottom;
    f32 *pos; f32 *size;
    if (*widget->visibility != 0.0f) {
        pos = widget->position;
        size = widget->size;
        x = pos[0];
        y = pos[1];
        depth = bar_widget_depth;
        size[0] = ((f32)widget->full_width < size[0]) ? (f32)widget->full_width : widget->size[0];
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
extern u8 *widget_construct(u8 *);
extern u8 sprite_widget_vtable[];
/* Constructor of the 2D sprite widget: builds the base widget and stores the sprite vtable. */
u8 *sprite_widget_construct(u8 *widget) {
    widget_construct(widget);
    *(u8 **)(widget + 0x24) = sprite_widget_vtable;
    return widget;
}
/* localdecomp:end func_003AB738 */

LINKER_REMNANT("asm/remnants", func_003AB770);

/* localdecomp:start func_003AB778 */
void widget_init();
void *operator_new_placement_003AB778(s32, void *);                  /* extern */

/* Initializes a sprite widget (base setup, the name and pool pass through): allocates its sprite
   id block when there is a pool, clears the id, and sets position (100, 100) and size 64 by 64. */
void sprite_widget_init(void *widget, s32 arg1, s32 pool) {
    void *sprite;

    widget_init();
    if (pool != 0) {
        sprite = operator_new_placement_003AB778(0x10, widget_pool_alloc((*(s32 *)((u8 *)(widget) + 0x20))));
        (*(void **)((u8 *)(widget) + 0x28)) = sprite;
        (*(s32 *)((u8 *)(sprite) + 4)) = 0;
        (*(s32 *)((u8 *)(sprite) + 8)) = 0;
        (*(s32 *)((u8 *)(sprite) + 0xC)) = 0;
        (*(s32 *)((u8 *)(sprite) + 0)) = 0;
    }
    (*(s32 *)((u8 *)((*(void **)((u8 *)(widget) + 0x28))) + 0)) = 0;
    (*(s32 *)((u8 *)((*(void **)((u8 *)(widget) + 0x28))) + 4)) = 0;
    (*(f32 *)((u8 *)((*(void **)((u8 *)(widget) + 0))) + 0)) = 100.0f;
    (*(f32 *)((u8 *)((*(void **)((u8 *)(widget) + 0))) + 4)) = 100.0f;
    (*(f32 *)((u8 *)((*(void **)((u8 *)(widget) + 4))) + 0)) = 64.0f;
    (*(f32 *)((u8 *)((*(void **)((u8 *)(widget) + 4))) + 4)) = 64.0f;
    (*(s8 *)((u8 *)(widget) + 0x2C)) = 0;
}
/* localdecomp:end func_003AB778 */

/* localdecomp:start func_003AB820 */
/* Returns the sprite widget's sprite id block (+0x28). */
s32 sprite_widget_get_sprite_front(void *widget) {
    return *(s32 *)((u8 *)widget + 0x28);
}
/* localdecomp:end func_003AB820 */

LINKER_REMNANT("asm/remnants", func_003AB828);

extern void pool_free();
extern s32 sprite_widget_vtable_003AB168;
/* localdecomp:start func_003AB830 */
/* Adapted from the NTSC decomp draft (GPL-3.0; THIRD_PARTY_NOTICES.md). */
extern void widget_destroy();
extern void pool_free();
extern s32 sprite_widget_vtable_003AB830[];

/* Destructor of the sprite widget: returns the sprite id block to the pool unless borrowed, then
   runs the base widget destructor. */
void sprite_widget_destroy(void *widget, s32 flags) {
    s32 pool;

    (*(s32 **)((u8 *)(widget) + 0x24)) = sprite_widget_vtable_003AB830;
    pool = (*(s32 *)((u8 *)(widget) + 0x20));
    if ((pool != 0) && ((*(u8 *)((u8 *)(widget) + 0x2C)) == 0)) {
        pool_free(pool, (*(s32 *)((u8 *)(widget) + 0x28)));
    }
    widget_destroy(widget, flags);
}
/* localdecomp:end func_003AB830 */

/* localdecomp:start func_003AB890 */
typedef struct { f32 *position; f32 *size; u8 p8[4]; u32 *color; f32 *visibility; u8 p14[0x14]; f32 *sprite; } GuiSpriteWidget;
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
void sprite_widget_set_sprite(u8 *widget, s32 sprite_id, s32 variant) {
    (*(f32 **)(widget + 0x28))[0] = sprite_id;
    (*(f32 **)(widget + 0x28))[1] = variant;
}
/* localdecomp:end func_003AB988 */

/* localdecomp:start func_003AB9B8 */
extern u8 *widget_construct(u8 *);
extern s32 text_widget_vtable[];
/* Constructor of the text widget: builds the base widget and stores the text widget vtable. */
u8 *text_widget_construct(u8 *widget) {
    widget_construct(widget);
    *(u8 **)(widget + 0x24) = (u8 *)text_widget_vtable;
    return widget;
}
/* localdecomp:end func_003AB9B8 */

LINKER_REMNANT("asm/remnants", func_003AB9F0);
