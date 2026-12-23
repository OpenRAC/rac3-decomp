#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/render/mp_image_widget_forget_elements.h"

typedef struct MpToggleRowWidget {
    u8 pad[0x68];
    s32 f68;
    s32 f6C;
    s32 f70;
} MpToggleRowWidget;

/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00681130 */
/*
 * Class method of the image widget class (vtable `mp_image_widget_vtable`: two sprite elements at +0x64
 * and +0x68 that take turns, a colour at +0x80, the image index at +0x7C): forgets both sprite
 * elements (ids -1) and releases the image buffer (`mp_image_widget_release`).
 */
void mp_image_widget_release(void *);

void mp_image_widget_forget_elements(void *self) {
    *(s32 *)((u8 *)self + 0x64) = -1;
    *(s32 *)((u8 *)self + 0x68) = -1;
    mp_image_widget_release(self);
}
/* localdecomp:end func_L39_00681130 */

/* localdecomp:start func_L39_00681158 */
/*
 * mp_image_widget_load: Gives the image widget a texture buffer and loads its image. There are
 * two buffers in the arena (`mp_image_texture_buffer_first` and `mp_image_texture_buffer_second`, set up by `mp_image_buffers_init`), each
 * used by one widget at a time (`mp_image_buffer_owner_first` and the entry after `mp_image_texture_buffer_second` record the
 * owners). A widget whose flag +0x6C is set tries to take both (it fades between the two
 * sprites) and drops the flag when it cannot; otherwise it takes whichever is free. It unpacks
 * the image from the image bank (`image_loader_configure`, base `mp_disc_directory` +0x4954) into the buffer,
 * attaches it to the sprite element and selects the image (the index +0x7C plus 1,
 * gui_element_set_sprite). Does nothing if it already holds a buffer (+0x70 not negative) or
 * the active sprite does not exist.
 */
__asm__(".extern D_L39_00247514, 16");
struct MpImageWidgetSelection;
extern s32 *image_loader_get(s32);
s32 image_loader_configure(void *, s32, s32, s32, s32);
s32 gui_sprite_set_image_loader_by_id(s32, s32);
s32 gui_element_set_sprite(s32, s32);
typedef struct MpImageBankDirectory {
    u8 pad0[0x4954];
    s32 f4954;
    u8 f4958[1];
} MpImageBankDirectory;
typedef struct MpImageWidgetLoadState {
    u8 pad0[0x64];
    s32 sprite_ids[2];
    u8 fading;
    s32 buffer_slot;
    s32 active_sprite;
    s32 f78;
    s32 image_index;
} MpImageWidgetLoadState;
extern s32 mp_image_buffer_owner_first[2];
extern s32 mp_image_texture_buffer_first;
extern s32 mp_image_texture_buffer_second;
extern MpImageBankDirectory mp_disc_directory;

void mp_image_widget_load(struct MpImageWidgetSelection *widget) {
    MpImageWidgetLoadState *self = (MpImageWidgetLoadState *)widget;
    s32 *buffers;

    if (self->buffer_slot >= 0) {
        return;
    }
    if (self->sprite_ids[self->active_sprite] < 0) {
        return;
    }
    if (self->fading) {
        if (mp_image_buffer_owner_first[0] == 0 && ((void **)&mp_image_texture_buffer_second)[2] == 0) {
            mp_image_buffer_owner_first[0] = (s32)self;
            ((void **)&mp_image_texture_buffer_second)[2] = self;
            image_loader_configure((void *)image_loader_get(0), mp_image_texture_buffer_first, 0, mp_disc_directory.f4954, (s32)mp_disc_directory.f4958);
            image_loader_configure((void *)image_loader_get(1), mp_image_texture_buffer_second, 0, mp_disc_directory.f4954, (s32)mp_disc_directory.f4958);
            gui_sprite_set_image_loader_by_id(self->sprite_ids[0], (s32)image_loader_get(0));
            gui_sprite_set_image_loader_by_id(self->sprite_ids[1], (s32)image_loader_get(1));
            gui_element_set_sprite(self->sprite_ids[self->active_sprite], self->image_index + 1);
            self->buffer_slot = 0;
        } else {
            self->fading = 0;
        }
        if (self->fading) {
            return;
        }
    }
    if (mp_image_buffer_owner_first[0] == 0) {
        self->buffer_slot = 0;
    } else if (((void **)&mp_image_texture_buffer_second)[2] == 0) {
        self->buffer_slot = 1;
    }
    if (self->buffer_slot >= 0) {
        buffers = &mp_image_texture_buffer_first;
        mp_image_buffer_owner_first[self->buffer_slot] = (s32)self;
        image_loader_configure((void *)image_loader_get(self->buffer_slot), buffers[self->buffer_slot], 0, mp_disc_directory.f4954, (s32)mp_disc_directory.f4958);
        gui_sprite_set_image_loader_by_id(self->sprite_ids[0], (s32)image_loader_get(self->buffer_slot));
        gui_element_set_sprite(self->sprite_ids[0], self->image_index + 1);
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
/* LOG `mp_image_widget_release` (best: 4 diff, branch 1 only: retail order is sw gp; sw 751c; b; li in delay slot,
   mine has sw gp in the delay slot and li before b; the else branch and both vtable calls match).
   - vt temp (vt = o->vtbl; vt->fn(o)) fixes lw v1,4(v0) before move a0,v0 in all three calls
   - tbl = `mp_image_buffer_owner_first` after the call -> addiu s0,gp (else branch)
   - fn pointer of type s32 (*)(void *) (a void one gave idx in v0 and -1 in v1): else branch then matches
   - `mp_image_buffer_owner_second` needs __asm__(".extern .., 16") and NO section attribute to give lui $at
   - -1 stored in both arms (a single store after the if/else gives 25 diff)
   - all 6 orders of the three stores in arm 1 tried: only (751c, sda, -1) is crossjumped into the shared sw
   - vperm: VM slots stayed busy; one run on an earlier draft only found the fn-temp idea */
__asm__(".extern D_L39_00247514, 16");
typedef struct MpImageBufferMethods {
    u8 pad[0xC];
    s32 (*fn)(void *);
} MpImageBufferMethods;
typedef struct MpImageBuffer {
    u8 pad[4];
    MpImageBufferMethods *vtbl;
} MpImageBuffer;
extern s32 *image_loader_get(s32);
extern s32 mp_image_buffer_owner_first[2];
extern s32 mp_image_texture_buffer_second;
void mp_image_widget_release(void *self) {
    s32 (*fn)(void *);
    MpImageBuffer *buffer;
    MpImageBufferMethods *buffer_class;
    s32 *owners;
    if (*(s32 *)((u8 *)self + 0x70) >= 0) {
        if (*(u8 *)((u8 *)self + 0x6C) != 0) {
            buffer = (MpImageBuffer *)image_loader_get(0);
            buffer_class = buffer->vtbl;
            buffer_class->fn(buffer);
            buffer = (MpImageBuffer *)image_loader_get(1);
            buffer_class = buffer->vtbl;
            fn = buffer_class->fn;
            fn(buffer);
            mp_image_buffer_owner_first[0] = 0;
            ((s32 *)&mp_image_texture_buffer_second)[2] = 0;
            *(s32 *)((u8 *)self + 0x70) = -1;
        } else {
            buffer = (MpImageBuffer *)image_loader_get(*(s32 *)((u8 *)self + 0x70));
            owners = mp_image_buffer_owner_first;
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
 * mp_image_buffers_init: Sets up the arena for the image widgets: runs `packet_wait_flags`(1) and
 * `mp_sce_gs_sync_v`(0), counts a frame (`mp_menu_frame_count`), places the two 0x40000-byte texture
 * buffers `mp_image_texture_buffer_first` and `mp_image_texture_buffer_second` in the arena at `memory_slots_mp`[3] + 0x80000 and the
 * third area D_001DBE10 at `memory_slots_mp`[4] + 0x80000, sets `display_list_size_limit_mp` to 0x80000 and
 * calls `packet_buffers_reset`.
 */
__asm__(".extern D_L39_0024B9C8, 16");
__asm__(".extern D_L39_00247514, 16");
__asm__(".extern D_L39_0024CAD8, 16");
extern s32 memory_slots_mp[];
extern s32 mp_menu_frame_count;
extern s32 mp_image_texture_buffer_second;
extern s32 display_list_size_limit_mp;
extern s32 mp_image_texture_buffer_first;
extern s32 mp_menu_image_load_address;
void packet_wait_flags(s32);
void packet_buffers_reset(void);
s32 mp_sce_gs_sync_v(s32);

void mp_image_buffers_init(void) {
    packet_wait_flags(1);
    mp_sce_gs_sync_v(0);
    mp_menu_frame_count++;
    mp_image_texture_buffer_first = memory_slots_mp[3] + 0x80000;
    mp_image_texture_buffer_second = mp_image_texture_buffer_first + 0x40000;
    mp_menu_image_load_address = memory_slots_mp[4] + 0x80000;
    display_list_size_limit_mp = 0x80000;
    packet_buffers_reset();
}
/* localdecomp:end func_L39_006813F8 */

/* localdecomp:start func_L39_00681470 */
/*
 * mp_image_buffers_free: Undoes mp_image_buffers_init (`mp_image_buffers_init`): clears `mp_image_texture_buffer_first`,
 * `mp_image_texture_buffer_second` and D_001DBE10 and runs `packet_wait_flags`(1), `mp_video_buffers_init` and `packet_buffers_reset`.
 */
extern s32 mp_image_texture_buffer_first;
extern s32 mp_menu_image_load_address;
extern s32 mp_image_texture_buffer_second __attribute__((section(".data")));
extern void packet_wait_flags(s32);
extern void packet_buffers_reset(void);
extern void mp_video_buffers_init(void);

void mp_image_buffers_free(void) {
    mp_image_texture_buffer_first = 0;
    mp_image_texture_buffer_second = 0;
    mp_menu_image_load_address = 0;
    packet_wait_flags(1);
    mp_video_buffers_init();
    packet_buffers_reset();
}
/* localdecomp:end func_L39_00681470 */

/* localdecomp:start func_L39_006814B0 */
/*
 * mp_image_widget_set_image: Class method of the image widget class (vtable `mp_image_widget_vtable`: two
 * sprite elements at +0x64 and +0x68 that take turns, a colour at +0x80, the image index at
 * +0x7C): selects image arg1. Returns 1 if it is already shown, 0 if the sprite elements are
 * missing. Otherwise a fading widget (+0x6C set) swaps its active sprite (+0x74), both sprites
 * get flag 0x8000 cleared or set by +0x6C, the buffer is loaded (`mp_image_widget_load`) and the
 * active sprite shows image arg1 + 1.
 */
typedef struct MpImageWidgetSelection {
    u8 pad[0x64];
    s32 sprite_ids[2];
    u8 fading;
    u8 pad2[5];
    s32 active_sprite;
    u8 swap_pending;
    u8 pad3[3];
    s32 image_index;
} MpImageWidgetSelection;

extern s32 gui_element_set_flags(s32, s32, s32);
extern void mp_image_widget_load(MpImageWidgetSelection *);
extern s32 gui_element_set_sprite(s32, s32);

s32 mp_image_widget_set_image(MpImageWidgetSelection *self, s32 image) {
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
        gui_element_set_flags(self->sprite_ids[0], 0x8000, self->fading ^ 1);
    }
    if (self->sprite_ids[1] >= 0) {
        gui_element_set_flags(self->sprite_ids[1], 0x8000, self->fading ^ 1);
    }
    mp_image_widget_load(self);
    return gui_element_set_sprite(self->sprite_ids[self->active_sprite], self->image_index + 1);
}
/* localdecomp:end func_L39_006814B0 */

/* localdecomp:start func_L39_00681598 */
/*
 * Class method of the image widget class (vtable `mp_image_widget_vtable`: two sprite elements at +0x64
 * and +0x68 that take turns, a colour at +0x80, the image index at +0x7C): sets the colour arg1
 * (stored at +0x80) on the active sprite. Returns 0 without an element.
 */
s32 gui_element_set_colour(s32, s32);

s32 mp_image_widget_set_colour(void *self, s32 colour) {
    s32 *active;
    s32 *elements;

    elements = (s32 *)((u8 *)self + 0x64);
    active = elements + *(s32 *)((u8 *)self + 0x74);
    if (*active == -1) {
        return 0;
    }
    *(s32 *)((u8 *)self + 0x80) = colour;
    return gui_element_set_colour(*active, colour);
}
/* localdecomp:end func_L39_00681598 */

/* localdecomp:start func_L39_006815F0 */
/*
 * mp_image_widget_update: Per-frame update of the image widget class (vtable `mp_image_widget_vtable`).
 * When the widget's state (+4) is 0 it hides both sprite elements; otherwise it shows them,
 * places both at the widget's absolute position (class method +0x30) and sets their size from
 * its scale (+0x58, +0x5C). Before that, when a swap is pending (+0x78, set by the set-image
 * method) and the active sprite's buffer is ready, it gives the active sprite the colour at
 * +0x80 and the other sprite the colour 0, which completes the swap.
 */
typedef struct MpImageWidget MpImageWidget;
typedef struct MpImageWidgetMethods {
    u8 pad[0x30];
    void (*get_position)(MpImageWidget *, f32 *, f32 *);
} MpImageWidgetMethods;
struct MpImageWidget {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x50];
    f32 scale_x;
    f32 scale_y;
    MpImageWidgetMethods *vt;
    s32 sprite_ids[2];
    u8 fading;
    u8 pad2[7];
    s32 active_sprite;
    u8 swap_pending;
    u8 pad3[7];
    s32 colour;
};

extern s32 *image_loader_get(s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);

void mp_image_widget_update(MpImageWidget *self) {
    f32 x, y;

    if (self->sprite_ids[0] == -1) {
        return;
    }
    if (self->swap_pending != 0 && self->fading != 0 && (*image_loader_get(self->active_sprite) ^ 2) == 0) {
        gui_element_set_colour(self->sprite_ids[self->active_sprite], self->colour);
        gui_element_set_colour(self->sprite_ids[(self->active_sprite + 1) % 2], 0);
        self->swap_pending = 0;
    }
    if (self->state == 0) {
        gui_element_set_flags(self->sprite_ids[0], 1, 0);
        gui_element_set_flags(self->sprite_ids[1], 1, 0);
    } else {
        gui_element_set_flags(self->sprite_ids[0], 1, 1);
        gui_element_set_flags(self->sprite_ids[1], 1, 1);
        self->vt->get_position(self, &x, &y);
        gui_element_set_position(self->sprite_ids[0], x, y);
        gui_element_set_position(self->sprite_ids[1], x, y);
        gui_element_set_size(self->sprite_ids[0], self->scale_x, self->scale_y);
        gui_element_set_size(self->sprite_ids[1], self->scale_x, self->scale_y);
    }
}
/* localdecomp:end func_L39_006815F0 */

