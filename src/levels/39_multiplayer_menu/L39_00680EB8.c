#include "common.h"

typedef struct S_00680198 {
    u8 pad[0x68];
    s32 f68;
    s32 f6C;
    s32 f70;
} S_00680198;

/* declared by functions of L39_0067FAE8.c, which this file was cut from */
extern void *func_L39_0067EE40(void *, void *);
extern void func_L39_0067EEC8(u8 *, s32);
s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* localdecomp:start func_L39_00680EB8 */
/* Class method of the choice row class (vtable D_L39_0047B8A0): sets the value column offset
   (+0x58) to offset and marks it as set (+0x147C = 1). */
void func_L39_00680EB8(void *self, f32 offset) {
    *(f32 *)((u8 *)self + 0x58) = offset;
    *(s32 *)((u8 *)self + 0x147C) = 1;
}
/* localdecomp:end func_L39_00680EB8 */

/* localdecomp:start func_L39_00680EC8 */
/*
 * Class method of the choice row class (vtable D_L39_0047B8A0): returns the selected option
 * index (+0x1468).
 */
s32 func_L39_00680EC8(void *self) {
    return (*(s32 *)((u8 *)self + 0x1468));
}
/* localdecomp:end func_L39_00680EC8 */

/* localdecomp:start func_L39_00680ED0 */
/*
 * Class method of the choice row class (vtable D_L39_0047B8A0): returns the name text of the
 * selected option (+0x68 plus index times 0x50).
 */
void *func_L39_00680ED0(void *self) {
    return self + (((*(s32 *)((u8 *)self + 0x1468)) * 0x50) + 0x68);
}
/* localdecomp:end func_L39_00680ED0 */

/* localdecomp:start func_L39_00680EE8 */
/*
 * Class method of the choice row class (vtable D_L39_0047B8A0): returns 1 when the selected
 * index differs from the previous one (+0x146C), that is, the player changed it.
 */
s32 func_L39_00680EE8(void *self) {
    return (*(s32 *)((u8 *)self + 0x1468)) != *(s32 *)((u8 *)self + 0x146C);
}
/* localdecomp:end func_L39_00680EE8 */

/* localdecomp:start func_L39_00680F00 */
/*
 * Class method of the choice row class (vtable D_L39_0047B8A0): returns the number of options
 * (+0x64).
 */
s32 func_L39_00680F00(void *self) {
    return (*(s32 *)((u8 *)self + 0x64));
}
/* localdecomp:end func_L39_00680F00 */

/* localdecomp:start func_L39_00680F08 */
/*
 * mp_image_widget_init: Constructor of the image widget class (vtable D_L39_0047B990: two
 * sprite elements at +0x64 and +0x68 that take turns, a colour at +0x80, the image index at
 * +0x7C). Runs the base constructor (func_L39_0067EE40), sets the vtable, clears both element
 * ids, takes the image index from the item's +0x4C and a flag byte (+0x6C) from its +0x48, and
 * sets the colour to 0x80808080.
 */
typedef struct {
    u8 pad[0x60];
    void *vtable;
    s32 sprite_id_0;
    s32 sprite_id_1;
    u8 fading;
    s32 buffer_slot;
    s32 active_sprite;
    u8 swap_pending;
    s32 image_index;
    s32 colour;
} S_00680F08;
typedef struct {
    u8 pad[0x48];
    u8 fading;
    s32 image_index;
} S_00680F08_b;
extern u8 D_L39_0047B990[];
void *func_L39_0067EE40(void *, void *);

void *func_L39_00680F08(u8 *widget, u8 *item_data) {
    S_00680F08 *self = (S_00680F08 *)widget;
    S_00680F08_b *item = (S_00680F08_b *)item_data;
    func_L39_0067EE40(widget, item_data);
    self->sprite_id_0 = -1;
    self->vtable = D_L39_0047B990;
    self->sprite_id_1 = -1;
    self->image_index = item->image_index;
    self->buffer_slot = -1;
    self->fading = item->fading;
    self->colour = 0x80808080;
    self->active_sprite = 0;
    self->swap_pending = 0;
    return widget;
}
/* localdecomp:end func_L39_00680F08 */

/* localdecomp:start func_L39_00680F80 */
/*
 * Destructor of the image widget class (vtable D_L39_0047B990: two sprite elements at +0x64 and
 * +0x68 that take turns, a colour at +0x80, the image index at +0x7C): sets the vtable and runs
 * the base destructor (func_L39_0067EEC8).
 */
extern u8 D_L39_0047B990[];
extern void func_L39_0067EEC8(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_00680F80(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = D_L39_0047B990;
    func_L39_0067EEC8(widget, flags);
}
/* localdecomp:end func_L39_00680F80 */

/* localdecomp:start func_L39_00680FA8 */
/*
 * Class method of the image widget class (vtable D_L39_0047B990: two sprite elements at +0x64
 * and +0x68 that take turns, a colour at +0x80, the image index at +0x7C): sets the flags (mask
 * arg1, value arg2) on both sprite elements with gui_element_set_flags. Always returns 1.
 */
s32 func_L01_00516AA0(s32, s32, s32);

s32 func_L39_00680FA8(void *self, s32 mask, s32 value) {
    if (*(s32 *)((u8 *)self + 0x64) != -1) {
        func_L01_00516AA0(*(s32 *)((u8 *)self + 0x64), mask, value);
    }
    if (*(s32 *)((u8 *)self + 0x68) != -1) {
        func_L01_00516AA0(*(s32 *)((u8 *)self + 0x68), mask, value);
    }
    return 1;
}
/* localdecomp:end func_L39_00680FA8 */
