#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_003F2740(s32, s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AB260 */
extern s32 D_001DA070;
/* Returns the GUI aspect mode flag. */
s32 func_003AB260(void) {
    return D_001DA070;
}
/* localdecomp:end func_003AB260 */

/* localdecomp:start func_003AB268 */
/* Returns the widget's size block (the pointer at +0x4). */
s32 func_003AB268(void *widget) {
    return *(s32 *)((u8 *)widget + 0x4);
}
/* localdecomp:end func_003AB268 */

/* localdecomp:start func_003AB270 */
/* Returns the widget's color block (the pointer at +0xC). */
s32 func_003AB270(void *widget) {
    return *(s32 *)((u8 *)widget + 0xC);
}
/* localdecomp:end func_003AB270 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB278);

/* localdecomp:start func_003AB288 */
/* Sets the four floats of the widget's position block. */
void func_003AB288(void *widget, f32 x, f32 y, f32 z, f32 w) {
    *(f32 *)((u8 *)(*(void **)widget) + 0) = x;
    *(f32 *)((u8 *)(*(void **)widget) + 4) = y;
    *(f32 *)((u8 *)(*(void **)widget) + 8) = z;
    *(f32 *)((u8 *)(*(void **)widget) + 0xc) = w;
}
/* localdecomp:end func_003AB288 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB2B0);

/* localdecomp:start func_003AB2B8 */
/* Shows or hides a widget by writing 1.0 or 0 to its visibility block. */
void func_003AB2B8(void *widget, s32 visible) {
    s32 *visibility = *(s32 **)((u8 *)widget + 0x10);
    if (visible != 0) {
        *(f32 *)visibility = 1.0f;
    } else {
        *visibility = 0;
    }
}
/* localdecomp:end func_003AB2B8 */

/* localdecomp:start func_003AB2D8 */
typedef struct { s32 x0; s32 size; u8 pad[0xD]; u8 size_borrowed; u8 pad2[0xA]; s32 pool; } S_3A5978;
extern void func_003AC300();
/* Makes the widget use another size block. Its own block is first returned to the pool, and it
   is marked as not owning the size any more. */
void func_003AB2D8(S_3A5978 *widget, s32 size) {
    if (size != widget->size) {
        if (widget->pool && !widget->size_borrowed) {
            func_003AC300(widget->pool, widget->size);
            widget->size_borrowed = 1;
        }
        widget->size = size;
    }
}
/* localdecomp:end func_003AB2D8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB340);

/* localdecomp:start func_003AB348 */
typedef struct { u8 pad[0x10]; s32 visibility; u8 pad2[4]; u8 visibility_borrowed; u8 pad3[7]; s32 pool; } S_3A59E8;
extern void func_003AC300();
/* Makes the widget use another visibility block. Its own block is first returned to the pool,
   and it is marked as not owning it any more. */
void func_003AB348(S_3A59E8 *widget, s32 visibility) {
    if (visibility == widget->visibility) return;
    if (widget->pool != 0 && widget->visibility_borrowed == 0) {
        func_003AC300(widget->pool, widget->visibility);
        widget->visibility_borrowed = 1;
    }
    widget->visibility = visibility;
}
/* localdecomp:end func_003AB348 */

/* localdecomp:start func_003AB3B0 */
/* Sets the four floats of the widget's size (scale) block. */
void func_003AB3B0(void *widget, f32 width, f32 height, f32 z, f32 w) {
    *(f32 *)((u8 *)(*(void **)((u8 *)widget + 4)) + 0) = width;
    *(f32 *)((u8 *)(*(void **)((u8 *)widget + 4)) + 4) = height;
    *(f32 *)((u8 *)(*(void **)((u8 *)widget + 4)) + 8) = z;
    *(f32 *)((u8 *)(*(void **)((u8 *)widget + 4)) + 0xc) = w;
}
/* localdecomp:end func_003AB3B0 */

extern s32 D_001D8218[];

/* localdecomp:start func_003AB3D8 */
extern s32 D_001D8218[];
/* Base widget constructor: stores the base vtable and returns the widget. */
u8 *func_003AB3D8(u8 *widget) { *(s32 **)(widget + 0x24) = D_001D8218; return widget; }
/* localdecomp:end func_003AB3D8 */

/* localdecomp:start func_003AB3F0 */
typedef struct { s32 *position; s32 *size; s32 *p8; s32 *color; s32 *visibility; u8 position_borrowed; u8 size_borrowed; u8 b16; u8 color_borrowed; u8 visibility_borrowed; u8 pad[3]; s32 name; s32 pool; } O_A5A90;
/* Initializes a base widget with name `widget_name` and memory pool `pool`: allocates zeroed
   blocks for its five properties (none without a pool), marks them as owned and makes it
   visible. */
void func_003AB3F0(widget, widget_name, pool) O_A5A90 *widget; s32 widget_name; s32 pool; {
    s32 *block; s32 x;
    widget->pool = pool;
    if (pool != 0) {
        block = (s32 *)func_003F2740(0x10, (s32)func_003AC270(pool));
        x = widget->pool;
        widget->position = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
        block = (s32 *)func_003F2740(0x10, (s32)func_003AC270(x));
        x = widget->pool;
        widget->p8 = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
        block = (s32 *)func_003F2740(0x10, (s32)func_003AC270(x));
        x = widget->pool;
        widget->size = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
        block = (s32 *)func_003F2740(0x10, (s32)func_003AC270(x));
        x = widget->pool;
        widget->color = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
        block = (s32 *)func_003F2740(0x10, (s32)func_003AC270(x));
        widget->visibility = block;
        block[1] = 0; block[2] = 0; block[3] = 0; block[0] = 0;
    }
    widget->name = widget_name;
    widget->color_borrowed = 0; widget->position_borrowed = 0; widget->b16 = 0; widget->size_borrowed = 0; widget->visibility_borrowed = 0;
    func_003AB2B8(widget, 1);
}
/* localdecomp:end func_003AB3F0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB518);

extern void func_003AC300();
extern s32 func_003F2738();
extern s32 D_001D8218[];
/* localdecomp:start func_003AB520 */
/* Base widget destructor: returns the position, size, color and third property blocks it owns to
   the pool, and frees the widget when bit 0 of `flags` is set. */
void func_003AB520(u8 *widget, s32 flags) {
    *(s32 **)(widget + 0x24) = D_001D8218;
    if (*(s32 *)(widget + 0x20) != 0) {
        if (widget[0x14] == 0) func_003AC300(*(s32 *)(widget + 0x20), *(s32 *)(widget + 0));
        if (widget[0x16] == 0) func_003AC300(*(s32 *)(widget + 0x20), *(s32 *)(widget + 8));
        if (widget[0x15] == 0) func_003AC300(*(s32 *)(widget + 0x20), *(s32 *)(widget + 4));
        if (widget[0x17] == 0) func_003AC300(*(s32 *)(widget + 0x20), *(s32 *)(widget + 0xC));
    }
    if (flags & 1) func_003F2738(widget);
}
/* localdecomp:end func_003AB520 */

/* localdecomp:start func_003AB5D0 */
extern u8 *func_003AB3D8(u8 *);
extern u8 D_001D8200[];
/* Constructor of the 3D model widget: builds the base widget and stores the model widget vtable. */
u8 *func_003AB5D0(u8 *widget) {
    func_003AB3D8(widget);
    *(u8 **)(widget + 0x24) = D_001D8200;
    return widget;
}
/* localdecomp:end func_003AB5D0 */

/* localdecomp:start func_003AB608 */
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

extern void func_003AB3F0();
extern void *func_003AC270();
extern s32 func_003F2740(s32, s32);

/* Initializes a 3D model widget: base setup (the name and pool arguments pass straight through),
   then blocks for a third property and the animation time, with the size set to 1. */
void func_003AB608(Object_003A5CA8 *widget) {
    s32 *block;
    s32 pool;
    register f32 *size;

    func_003AB3F0(widget);
    if (widget->pool != 0) {
        block = (s32 *)func_003F2740(0x10, (s32)func_003AC270(widget->pool));
        pool = widget->pool;
        widget->first = block;
        block[1] = 0;
        block[2] = 0;
        block[3] = 0;
        block[0] = 0;

        block = (s32 *)func_003F2740(0x10, (s32)func_003AC270(pool));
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
/* localdecomp:end func_003AB608 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB6B8);

/* PAL candidate for func_003AB6C0: the pointer stored at p+0x24 is the address
   of the byte array D_001D8200 (unknown size, so the compiler loads it with
   lui/addiu instead of a $gp-relative addiu, like the retail does). */

/* localdecomp:start func_003AB6C0 */
extern void func_003AB520();
extern void func_003AC300();
extern u8 D_001D8200[];

/* Destructor of the 3D model widget: returns its two extra blocks to the pool unless borrowed,
   then runs the base widget destructor. */
void func_003AB6C0(void *widget, s32 flags) {
    s32 pool;

    (*(u8 **)((u8 *)(widget) + 0x24)) = D_001D8200;
    pool = (*(s32 *)((u8 *)(widget) + 0x20));
    if (pool != 0) {
        if ((*(u8 *)((u8 *)(widget) + 0x38)) == 0) {
            func_003AC300(pool, (*(s32 *)((u8 *)(widget) + 0x28)));
        }
        if ((*(u8 *)((u8 *)(widget) + 0x39)) == 0) {
            func_003AC300((*(s32 *)((u8 *)(widget) + 0x20)), (*(s32 *)((u8 *)(widget) + 0x2C)));
        }
    }
    func_003AB520(widget, flags);
}
/* localdecomp:end func_003AB6C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB738);

/* localdecomp:start func_003AB748 */
/* Returns the widget's pointer at +0x2C, which for a 3D model widget is its animation time. */
s32 func_003AB748(void *widget) {
    return *(s32 *)((u8 *)widget + 0x2C);
}
/* localdecomp:end func_003AB748 */

/* localdecomp:start func_003AB750 */
typedef struct { f32 x, y; } V2_3A5DF0;
typedef struct { V2_3A5DF0 *position; V2_3A5DF0 *size; u8 p8[4]; s32 *color; f32 *visibility; u8 p14[0x18]; f32 *anim_time; u8 p30[4]; s32 model; } O_3A5DF0;
extern void func_003AA6D8(s32, s32, f32, f32, f32, f32, f32);
extern f32 D_001DA078[];
extern s32 D_001DA070_003AB750[];
/* Draws a 3D model widget with its position, color, size (times the GUI vertical factor) and
   animation time, if it is visible and has a model. */
void func_003AB750(O_3A5DF0 *widget) {
    f32 zero = 0.0f;
    if (*widget->visibility != zero && widget->model != 0) {
        f32 z0 = zero, z1 = zero;
        f32 x = widget->position->x + zero;
        f32 y = widget->position->y + zero;
        s32 color = *widget->color;
        func_003AA6D8(widget->model, color, x, y, widget->size->x, widget->size->y * D_001DA078[0] + (D_001DA070_003AB750[0] == 1 ? z0 : z1), *widget->anim_time);
    }
}
/* localdecomp:end func_003AB750 */

/* localdecomp:start func_003AB7E0 */
extern s32 func_003AC190(u8 *, s32);
/* Gives a 3D model widget the model with id `model_id` from the model archive `archive`. */
void func_003AB7E0(u8 *widget, u8 *archive, s32 model_id) {
    *(s32 *)(widget + 0x34) = func_003AC190(archive, model_id);
}
/* localdecomp:end func_003AB7E0 */

/* localdecomp:start func_003AB810 */
/* Sets a 3D model widget's animation time. */
void func_003AB810(void *widget, f32 time) {
    **(f32 **)((u8 *)widget + 0x2C) = time;
}
/* localdecomp:end func_003AB810 */

/* localdecomp:start func_003AB820 */
extern u8 *func_003AB3D8(u8 *);
extern u8 D_001D81B8[];
/* Constructor of the bar (slider) widget: builds the base widget and stores the bar vtable. */
u8 *func_003AB820(u8 *widget) {
    func_003AB3D8(widget);
    *(u8 **)(widget + 0x24) = D_001D81B8;
    return widget;
}
/* localdecomp:end func_003AB820 */

/* localdecomp:start func_003AB858 */
typedef struct { u8 pad[0x28]; u8 b; u8 pad2[7]; s32 full_width; s32 max_value; s32 back_color; } S_3A5EF8;
extern void func_003AB3F0();
/* Initializes a bar widget with full width `full_width`: base setup with name `widget_name` and
   pool `pool`, a maximum of 100 and a background color of 0x80000000. */
void func_003AB858(S_3A5EF8 *widget, s32 full_width, s32 b, s32 widget_name, s32 pool) {
    func_003AB3F0(widget, widget_name, pool);
    widget->full_width = full_width;
    widget->b = b;
    widget->max_value = 100;
    widget->back_color = 0x80000000;
}
/* localdecomp:end func_003AB858 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB8B8);

extern u8 D_001D81B8[];
/* localdecomp:start func_003AB8C0 */
/* Destructor of the bar widget: restores its vtable and runs the base widget destructor. */
void func_003AB8C0(u8 *widget) {
    *(void **)(widget + 0x24) = D_001D81B8;
    ((void (*)(void *))func_003AB520)(widget);
}
/* localdecomp:end func_003AB8C0 */

/* localdecomp:start func_003AB8E8 */
/* Sets the first two colors of the widget's color block. */
void func_003AB8E8(void *widget, s32 color0, s32 color1) {
    *(s32 *)((u8 *)(*(void **)((u8 *)widget + 0xc)) + 0) = color0;
    *(s32 *)((u8 *)(*(void **)((u8 *)widget + 0xc)) + 4) = color1;
}
/* localdecomp:end func_003AB8E8 */

/* localdecomp:start func_003AB900 */
/* Sets the last two colors of the widget's color block. */
void func_003AB900(void *widget, s32 color2, s32 color3) {
    *(s32 *)((u8 *)(*(void **)((u8 *)widget + 0xc)) + 8) = color2;
    *(s32 *)((u8 *)(*(void **)((u8 *)widget + 0xc)) + 0xc) = color3;
}
/* localdecomp:end func_003AB900 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AB918);

/* localdecomp:start func_003AB928 */
typedef struct { f32 *position; f32 *size; u8 p8[4]; s32 *color; f32 *visibility; u8 p14[0x1C]; u32 full_width; u8 p34[4]; s32 back_color; } O_3A5FC8;
extern s32 D_001D81A8;
extern void func_0038C6F0(s32, s32, s32, s32, unsigned long, s32);
/* Draws a visible bar widget: a background rectangle at full width, then the filled part at the
   current width (clamped to the full width). */
void func_003AB928(O_3A5FC8 *widget) {
    f32 x; f32 y; f32 w; f32 h; unsigned long depth; s32 colors[2]; s32 bottom;
    f32 *pos; f32 *size;
    if (*widget->visibility != 0.0f) {
        pos = widget->position;
        size = widget->size;
        x = pos[0];
        y = pos[1];
        depth = D_001D81A8;
        size[0] = ((f32)widget->full_width < size[0]) ? (f32)widget->full_width : widget->size[0];
        w = widget->size[0];
        h = widget->size[1];
        colors[0] = widget->back_color;
        colors[1] = widget->back_color;
        func_0038C6F0((s32)x, (s32)y, (s32)(x + (f32)widget->full_width), bottom = (s32)(y + h), depth, (s32)colors);
        colors[0] = widget->color[0];
        colors[1] = widget->color[1];
        func_0038C6F0((s32)x, (s32)y, (s32)(x + w), bottom, depth, (s32)colors);
    }
}
/* localdecomp:end func_003AB928 */

/* localdecomp:start func_003ABAF0 */
extern u8 *func_003AB3D8(u8 *);
extern u8 D_001D81E8[];
/* Constructor of the 2D sprite widget: builds the base widget and stores the sprite vtable. */
u8 *func_003ABAF0(u8 *widget) {
    func_003AB3D8(widget);
    *(u8 **)(widget + 0x24) = D_001D81E8;
    return widget;
}
/* localdecomp:end func_003ABAF0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003ABB28);

/* localdecomp:start func_003ABB30 */
void func_003AB3F0();
void *func_003F2740_003ABB30(s32, void *);                  /* extern */

/* Initializes a sprite widget (base setup, the name and pool pass through): allocates its sprite
   id block when there is a pool, clears the id, and sets position (100, 100) and size 64 by 64. */
void func_003ABB30(void *widget, s32 arg1, s32 pool) {
    void *sprite;

    func_003AB3F0();
    if (pool != 0) {
        sprite = func_003F2740_003ABB30(0x10, func_003AC270((*(s32 *)((u8 *)(widget) + 0x20))));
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
/* localdecomp:end func_003ABB30 */

/* localdecomp:start func_003ABBD8 */
/* Returns the sprite widget's sprite id block (+0x28). */
s32 func_003ABBD8(void *widget) {
    return *(s32 *)((u8 *)widget + 0x28);
}
/* localdecomp:end func_003ABBD8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003ABBE0);

extern void func_003AC300();

/* localdecomp:start func_003ABBE8 */
/* Destructor of the sprite widget: returns the sprite id block to the pool unless borrowed, then
   runs the base widget destructor. */
void func_003ABBE8(void *widget, s32 flags) {
    s32 pool;
    *(u8 **)((u8 *)widget + 0x24) = D_001D81E8;
    pool = (*(s32 *)((u8 *)(widget) + 0x20));
    if ((pool != 0) && ((*(u8 *)((u8 *)(widget) + 0x2C)) == 0)) {
        func_003AC300(pool, (*(s32 *)((u8 *)(widget) + 0x28)));
    }
    func_003AB520(widget, flags);
}
/* localdecomp:end func_003ABBE8 */

/* localdecomp:start func_003ABC48 */
typedef struct { f32 *position; f32 *size; u8 p8[4]; u32 *color; f32 *visibility; u8 p14[0x14]; f32 *sprite; } S_62E8;
extern u8 D_001D81AC_003ABC48;
extern u32 D_001D81B0_003ABC48;
__asm__(".extern D_001D81AC_003ABC48, 4");
__asm__(".extern D_001D81B0_003ABC48, 4");
extern s32 func_00396D48();
extern void func_00397230();
/* Draws a visible sprite widget as a textured rectangle in its color. When D_001D81AC is set,
   the color's RGB is first replaced by D_001D81B0, keeping the alpha. */
void func_003ABC48(S_62E8 *widget) {
    u32 colors[4];
    if (*widget->visibility != 0.0f) {
        if (D_001D81AC_003ABC48 != 0) {
            *widget->color = (*widget->color & 0xFF000000) | (D_001D81B0_003ABC48 & 0xFFFFFF);
        }
        colors[0] = *widget->color;
        colors[1] = *widget->color;
        colors[2] = *widget->color;
        colors[3] = *widget->color;
        func_00397230(func_00396D48((s32)widget->sprite[0], (s32)widget->sprite[1]), (s32)widget->position[0], (s32)widget->position[1], (s32)widget->size[0], (s32)widget->size[1], colors);
    }
}
/* localdecomp:end func_003ABC48 */

/* localdecomp:start func_003ABD40 */
/* Sets the two values of the sprite widget's id block: the sprite number and a second lookup
   key. */
void func_003ABD40(u8 *widget, s32 sprite_id, s32 variant) {
    (*(f32 **)(widget + 0x28))[0] = sprite_id;
    (*(f32 **)(widget + 0x28))[1] = variant;
}
/* localdecomp:end func_003ABD40 */

/* localdecomp:start func_003ABD70 */
extern u8 *func_003AB3D8(u8 *);
extern s32 D_001D81D0[];
/* Constructor of the text widget: builds the base widget and stores the text widget vtable. */
u8 *func_003ABD70(u8 *widget) {
    func_003AB3D8(widget);
    *(u8 **)(widget + 0x24) = (u8 *)D_001D81D0;
    return widget;
}
/* localdecomp:end func_003ABD70 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003ABDA8);
