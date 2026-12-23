#include "common.h"

typedef struct S_00680198 {
    u8 pad[0x68];
    s32 f68;
    s32 f6C;
    s32 f70;
} S_00680198;

/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 func_L01_00516AA0(s32, s32, s32);
s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* localdecomp:start func_L39_00681130 */
/*
 * Class method of the image widget class (vtable D_L39_0047B990: two sprite elements at +0x64
 * and +0x68 that take turns, a colour at +0x80, the image index at +0x7C): forgets both sprite
 * elements (ids -1) and releases the image buffer (func_L39_00681330).
 */
void func_L39_00681330(void *);

void func_L39_00681130(void *self) {
    *(s32 *)((u8 *)self + 0x64) = -1;
    *(s32 *)((u8 *)self + 0x68) = -1;
    func_L39_00681330(self);
}
/* localdecomp:end func_L39_00681130 */

/* localdecomp:start func_L39_00681158 */
/*
 * mp_image_widget_load: Gives the image widget a texture buffer and loads its image. There are
 * two buffers in the arena (D_001DBE00 and D_L39_00247514, set up by func_L39_006813F8), each
 * used by one widget at a time (D_001DBE08 and the entry after D_L39_00247514 record the
 * owners). A widget whose flag +0x6C is set tries to take both (it fades between the two
 * sprites) and drops the flag when it cannot; otherwise it takes whichever is free. It unpacks
 * the image from the image bank (func_003B4528, base D_001F0A00 +0x4954) into the buffer,
 * attaches it to the sprite element and selects the image (the index +0x7C plus 1,
 * gui_element_set_sprite). Does nothing if it already holds a buffer (+0x70 not negative) or
 * the active sprite does not exist.
 */
__asm__(".extern D_L39_00247514, 16");
struct S_006814B0;
extern s32 *func_003B42F8(s32);
s32 func_003B4528(void *, s32, s32, s32, s32);
s32 func_003E8710(s32, s32);
s32 func_L01_00517190(s32, s32);
typedef struct S_00681158 {
    u8 pad0[0x4954];
    s32 f4954;
    u8 f4958[1];
} S_00681158;
typedef struct O_00681158 {
    u8 pad0[0x64];
    s32 sprite_ids[2];
    u8 fading;
    s32 buffer_slot;
    s32 active_sprite;
    s32 f78;
    s32 image_index;
} O_00681158;
extern s32 D_001DBE08_sda[2];
extern s32 D_001DBE00_sda;
extern s32 D_L39_00247514;
extern S_00681158 D_001F0A00;

void func_L39_00681158(struct S_006814B0 *widget) {
    O_00681158 *self = (O_00681158 *)widget;
    s32 *buffers;

    if (self->buffer_slot >= 0) {
        return;
    }
    if (self->sprite_ids[self->active_sprite] < 0) {
        return;
    }
    if (self->fading) {
        if (D_001DBE08_sda[0] == 0 && ((void **)&D_L39_00247514)[2] == 0) {
            D_001DBE08_sda[0] = (s32)self;
            ((void **)&D_L39_00247514)[2] = self;
            func_003B4528((void *)func_003B42F8(0), D_001DBE00_sda, 0, D_001F0A00.f4954, (s32)D_001F0A00.f4958);
            func_003B4528((void *)func_003B42F8(1), D_L39_00247514, 0, D_001F0A00.f4954, (s32)D_001F0A00.f4958);
            func_003E8710(self->sprite_ids[0], (s32)func_003B42F8(0));
            func_003E8710(self->sprite_ids[1], (s32)func_003B42F8(1));
            func_L01_00517190(self->sprite_ids[self->active_sprite], self->image_index + 1);
            self->buffer_slot = 0;
        } else {
            self->fading = 0;
        }
        if (self->fading) {
            return;
        }
    }
    if (D_001DBE08_sda[0] == 0) {
        self->buffer_slot = 0;
    } else if (((void **)&D_L39_00247514)[2] == 0) {
        self->buffer_slot = 1;
    }
    if (self->buffer_slot >= 0) {
        buffers = &D_001DBE00_sda;
        D_001DBE08_sda[self->buffer_slot] = (s32)self;
        func_003B4528((void *)func_003B42F8(self->buffer_slot), buffers[self->buffer_slot], 0, D_001F0A00.f4954, (s32)D_001F0A00.f4958);
        func_003E8710(self->sprite_ids[0], (s32)func_003B42F8(self->buffer_slot));
        func_L01_00517190(self->sprite_ids[0], self->image_index + 1);
    }
}
/* localdecomp:end func_L39_00681158 */

/* localdecomp:start func_L39_00681330 */
/*
 * mp_image_widget_release: Gives the image widget's texture buffers back: calls the buffers'
 * class method at +0x4 of their vtable on each one it holds (both for the fading widget, else
 * the one at +0x70), clears the owner records and sets +0x70 to -1. Does nothing when it holds
 * none. The long comment in the source records the match work.
 */
/* LOG func_L39_00681330 (best: 4 diff, branch 1 only: retail order is sw gp; sw 751c; b; li in delay slot,
   mine has sw gp in the delay slot and li before b; the else branch and both vtable calls match).
   - vt temp (vt = o->vtbl; vt->fn(o)) fixes lw v1,4(v0) before move a0,v0 in all three calls
   - tbl = D_001DBE08_sda after the call -> addiu s0,gp (else branch)
   - fn pointer of type s32 (*)(void *) (a void one gave idx in v0 and -1 in v1): else branch then matches
   - D_L39_0024751C needs __asm__(".extern .., 16") and NO section attribute to give lui $at
   - -1 stored in both arms (a single store after the if/else gives 25 diff)
   - all 6 orders of the three stores in arm 1 tried: only (751c, sda, -1) is crossjumped into the shared sw
   - vperm: VM slots stayed busy; one run on an earlier draft only found the fn-temp idea */
__asm__(".extern D_L39_00247514, 16");
typedef struct V_00681330 {
    u8 pad[0xC];
    s32 (*fn)(void *);
} V_00681330;
typedef struct S_00681330 {
    u8 pad[4];
    V_00681330 *vtbl;
} S_00681330;
extern s32 *func_003B42F8(s32);
extern s32 D_001DBE08_sda[2];
extern s32 D_L39_00247514;
void func_L39_00681330(void *self) {
    s32 (*fn)(void *);
    S_00681330 *buffer;
    V_00681330 *buffer_class;
    s32 *owners;
    if (*(s32 *)((u8 *)self + 0x70) >= 0) {
        if (*(u8 *)((u8 *)self + 0x6C) != 0) {
            buffer = (S_00681330 *)func_003B42F8(0);
            buffer_class = buffer->vtbl;
            buffer_class->fn(buffer);
            buffer = (S_00681330 *)func_003B42F8(1);
            buffer_class = buffer->vtbl;
            fn = buffer_class->fn;
            fn(buffer);
            D_001DBE08_sda[0] = 0;
            ((s32 *)&D_L39_00247514)[2] = 0;
            *(s32 *)((u8 *)self + 0x70) = -1;
        } else {
            buffer = (S_00681330 *)func_003B42F8(*(s32 *)((u8 *)self + 0x70));
            owners = D_001DBE08_sda;
            buffer_class = buffer->vtbl;
            fn = buffer_class->fn;
            fn(buffer);
            owners[*(s32 *)((u8 *)self + 0x70)] = 0;
            *(s32 *)((u8 *)self + 0x70) = -1;
        }
    }
}
/* localdecomp:end func_L39_00681330 */

/* localdecomp:start func_L39_006813F8 */
/*
 * mp_image_buffers_init: Sets up the arena for the image widgets: runs func_003A92F0(1) and
 * func_00139E08(0), counts a frame (D_L39_0024B9C8), places the two 0x40000-byte texture
 * buffers D_001DBE00 and D_L39_00247514 in the arena at D_L39_0025F680[3] + 0x80000 and the
 * third area D_001DBE10 at D_L39_0025F680[4] + 0x80000, sets D_L39_0024CAD8 to 0x80000 and
 * calls func_003A9108.
 */
__asm__(".extern D_L39_0024B9C8, 16");
__asm__(".extern D_L39_00247514, 16");
__asm__(".extern D_L39_0024CAD8, 16");
extern s32 D_L39_0025F680[];
extern s32 D_L39_0024B9C8;
extern s32 D_L39_00247514;
extern s32 D_L39_0024CAD8;
extern s32 D_001DBE00_sda;
extern s32 D_001DBE10_sda;
void func_003A92F0(s32);
void func_003A9108(void);
s32 func_00139E08(s32);

void func_L39_006813F8(void) {
    func_003A92F0(1);
    func_00139E08(0);
    D_L39_0024B9C8++;
    D_001DBE00_sda = D_L39_0025F680[3] + 0x80000;
    D_L39_00247514 = D_001DBE00_sda + 0x40000;
    D_001DBE10_sda = D_L39_0025F680[4] + 0x80000;
    D_L39_0024CAD8 = 0x80000;
    func_003A9108();
}
/* localdecomp:end func_L39_006813F8 */

/* localdecomp:start func_L39_00681470 */
/*
 * mp_image_buffers_free: Undoes mp_image_buffers_init (func_L39_006813F8): clears D_001DBE00,
 * D_L39_00247514 and D_001DBE10 and runs func_003A92F0(1), func_L39_005FCC58 and func_003A9108.
 */
extern s32 D_001DBE00_sda;
extern s32 D_001DBE10_sda;
extern s32 D_L39_00247514 __attribute__((section(".data")));
extern void func_003A92F0(s32);
extern void func_003A9108(void);
extern void func_L39_005FCC58(void);

void func_L39_00681470(void) {
    D_001DBE00_sda = 0;
    D_L39_00247514 = 0;
    D_001DBE10_sda = 0;
    func_003A92F0(1);
    func_L39_005FCC58();
    func_003A9108();
}
/* localdecomp:end func_L39_00681470 */

/* localdecomp:start func_L39_006814B0 */
/*
 * mp_image_widget_set_image: Class method of the image widget class (vtable D_L39_0047B990: two
 * sprite elements at +0x64 and +0x68 that take turns, a colour at +0x80, the image index at
 * +0x7C): selects image arg1. Returns 1 if it is already shown, 0 if the sprite elements are
 * missing. Otherwise a fading widget (+0x6C set) swaps its active sprite (+0x74), both sprites
 * get flag 0x8000 cleared or set by +0x6C, the buffer is loaded (func_L39_00681158) and the
 * active sprite shows image arg1 + 1.
 */
typedef struct S_006814B0 {
    u8 pad[0x64];
    s32 sprite_ids[2];
    u8 fading;
    u8 pad2[5];
    s32 active_sprite;
    u8 swap_pending;
    u8 pad3[3];
    s32 image_index;
} S_006814B0;

extern s32 func_L01_00516AA0(s32, s32, s32);
extern void func_L39_00681158(S_006814B0 *);
extern s32 func_L01_00517190(s32, s32);

s32 func_L39_006814B0(S_006814B0 *self, s32 image) {
    if (self->image_index == image) {
        return 1;
    }
    if (self->sprite_ids[0] == -1) {
        return 0;
    }
    if (self->sprite_ids[1] == -1) {
        return 0;
    }
    self->image_index = image;
    if (self->fading != 0) {
        if (self->swap_pending == 0) {
            self->swap_pending = 1;
            self->active_sprite = (self->active_sprite + 1) % 2;
        }
    }
    if (self->sprite_ids[0] >= 0) {
        func_L01_00516AA0(self->sprite_ids[0], 0x8000, self->fading ^ 1);
    }
    if (self->sprite_ids[1] >= 0) {
        func_L01_00516AA0(self->sprite_ids[1], 0x8000, self->fading ^ 1);
    }
    func_L39_00681158(self);
    return func_L01_00517190(self->sprite_ids[self->active_sprite], self->image_index + 1);
}
/* localdecomp:end func_L39_006814B0 */

/* localdecomp:start func_L39_00681598 */
/*
 * Class method of the image widget class (vtable D_L39_0047B990: two sprite elements at +0x64
 * and +0x68 that take turns, a colour at +0x80, the image index at +0x7C): sets the colour arg1
 * (stored at +0x80) on the active sprite. Returns 0 without an element.
 */
s32 func_L01_005170B8(s32, s32);

s32 func_L39_00681598(void *self, s32 colour) {
    s32 *active;
    s32 *elements;

    elements = (s32 *)((u8 *)self + 0x64);
    active = elements + *(s32 *)((u8 *)self + 0x74);
    if (*active == -1) {
        return 0;
    }
    *(s32 *)((u8 *)self + 0x80) = colour;
    return func_L01_005170B8(*active, colour);
}
/* localdecomp:end func_L39_00681598 */

/* localdecomp:start func_L39_006815F0 */
/*
 * mp_image_widget_update: Per-frame update of the image widget class (vtable D_L39_0047B990).
 * When the widget's state (+4) is 0 it hides both sprite elements; otherwise it shows them,
 * places both at the widget's absolute position (class method +0x30) and sets their size from
 * its scale (+0x58, +0x5C). Before that, when a swap is pending (+0x78, set by the set-image
 * method) and the active sprite's buffer is ready, it gives the active sprite the colour at
 * +0x80 and the other sprite the colour 0, which completes the swap.
 */
typedef struct S_006815F0 S_006815F0;
typedef struct V_006815F0 {
    u8 pad[0x30];
    void (*get_position)(S_006815F0 *, f32 *, f32 *);
} V_006815F0;
struct S_006815F0 {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x50];
    f32 scale_x;
    f32 scale_y;
    V_006815F0 *vt;
    s32 sprite_ids[2];
    u8 fading;
    u8 pad2[7];
    s32 active_sprite;
    u8 swap_pending;
    u8 pad3[7];
    s32 colour;
};

extern s32 *func_003B42F8(s32);
extern void func_L01_00516470(s32, f32, f32);
extern void func_L01_00517538(s32, f32, f32);

void func_L39_006815F0(S_006815F0 *self) {
    f32 x, y;

    if (self->sprite_ids[0] == -1) {
        return;
    }
    if (self->swap_pending != 0 && self->fading != 0 && (*func_003B42F8(self->active_sprite) ^ 2) == 0) {
        func_L01_005170B8(self->sprite_ids[self->active_sprite], self->colour);
        func_L01_005170B8(self->sprite_ids[(self->active_sprite + 1) % 2], 0);
        self->swap_pending = 0;
    }
    if (self->state == 0) {
        func_L01_00516AA0(self->sprite_ids[0], 1, 0);
        func_L01_00516AA0(self->sprite_ids[1], 1, 0);
    } else {
        func_L01_00516AA0(self->sprite_ids[0], 1, 1);
        func_L01_00516AA0(self->sprite_ids[1], 1, 1);
        self->vt->get_position(self, &x, &y);
        func_L01_00516470(self->sprite_ids[0], x, y);
        func_L01_00516470(self->sprite_ids[1], x, y);
        func_L01_00517538(self->sprite_ids[0], self->scale_x, self->scale_y);
        func_L01_00517538(self->sprite_ids[1], self->scale_x, self->scale_y);
    }
}
/* localdecomp:end func_L39_006815F0 */

