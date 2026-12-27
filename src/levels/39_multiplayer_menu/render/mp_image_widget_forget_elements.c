#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/render/mp_image_widget_forget_elements.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"
#include "structs/globals_ui.h"


/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00681130 */
void mp_image_widget_release(struct MpImageWidget *);

/* Forgets the GUI elements of an image widget and gives back its image buffer. */
void mp_image_widget_forget_elements(struct MpImageWidget *self) {
    self->sprite_ids[0] = -1;
    self->sprite_ids[1] = -1;
    mp_image_widget_release(self);
}
/* localdecomp:end func_L39_00681130 */

/* localdecomp:start func_L39_00681158 */
__asm__(".extern D_L39_00247514, 16");
struct MpImageWidget;
extern s32 *image_loader_get(s32);
s32 image_loader_configure(void *, s32, s32, s32, s32);
s32 gui_sprite_set_image_loader_by_id(s32, s32);
s32 gui_element_set_sprite(s32, s32);
extern s32 mp_image_buffer_owner_first[2];
extern s32 mp_image_texture_buffer_first;
extern s32 mp_image_texture_buffer_second;
extern struct MpDiscDirectory mp_disc_directory;

/*
 * Points the image loader at the widget's image and gives it to the sprite. There are two buffers
 * in the arena (`mp_image_texture_buffer_first` and `mp_image_texture_buffer_second`, set up by
 * `mp_image_buffers_init`), each used by one widget at a time (`mp_image_buffer_owner_first` and
 * the entry after `mp_image_texture_buffer_second` record the owners).
 */
void mp_image_widget_load(struct MpImageWidget *widget) {
    struct MpImageWidget *self = widget;
    s32 *buffers;

    if (self->buffer >= 0) {
        return;
    }
    if (self->sprite_ids[self->active_sprite] < 0) {
        return;
    }
    if (self->fading) {
        if (mp_image_buffer_owner_first[0] == 0 && ((void **)&mp_image_texture_buffer_second)[2] == 0) {
            mp_image_buffer_owner_first[0] = (s32)self;
            ((void **)&mp_image_texture_buffer_second)[2] = self;
            image_loader_configure(image_loader_get(0), mp_image_texture_buffer_first, 0, mp_disc_directory.base_4954, (s32)(&mp_disc_directory.images));
            image_loader_configure(image_loader_get(1), mp_image_texture_buffer_second, 0, mp_disc_directory.base_4954, (s32)(&mp_disc_directory.images));
            gui_sprite_set_image_loader_by_id(self->sprite_ids[0], (s32)image_loader_get(0));
            gui_sprite_set_image_loader_by_id(self->sprite_ids[1], (s32)image_loader_get(1));
            gui_element_set_sprite(self->sprite_ids[self->active_sprite], self->image + 1);
            self->buffer = 0;
        } else {
            self->fading = 0;
        }
        if (self->fading) {
            return;
        }
    }
    if (mp_image_buffer_owner_first[0] == 0) {
        self->buffer = 0;
    } else if (((void **)&mp_image_texture_buffer_second)[2] == 0) {
        self->buffer = 1;
    }
    if (self->buffer >= 0) {
        buffers = &mp_image_texture_buffer_first;
        mp_image_buffer_owner_first[self->buffer] = (s32)self;
        image_loader_configure(image_loader_get(self->buffer), buffers[self->buffer], 0, mp_disc_directory.base_4954, (s32)(&mp_disc_directory.images));
        gui_sprite_set_image_loader_by_id(self->sprite_ids[0], (s32)image_loader_get(self->buffer));
        gui_element_set_sprite(self->sprite_ids[0], self->image + 1);
    }
}
/* localdecomp:end func_L39_00681158 */

/* localdecomp:start func_L39_00681330 */
__asm__(".extern D_L39_00247514, 16");
typedef struct MpImageBufferMethods {
    u8 pad[0xC];
    s32 (*fn)(void *);
} MpImageBufferMethods;
typedef struct MpImageBuffer {
    u8 pad[4];
    MpImageBufferMethods *vtbl;
} MpImageBuffer;
/*
 * Stops the image loaders and gives the image buffer of the widget back. Does nothing when it
 * holds none. The long comment in the source records the match work.
 */
void mp_image_widget_release(struct MpImageWidget *self) {
    s32 (*fn)(void *);
    MpImageBuffer *buffer;
    MpImageBufferMethods *buffer_class;
    s32 *owners;
    if (self->buffer >= 0) {
        if (self->fading != 0) {
            buffer = (MpImageBuffer *)image_loader_get(0);
            buffer_class = buffer->vtbl;
            buffer_class->fn(buffer);
            buffer = (MpImageBuffer *)image_loader_get(1);
            buffer_class = buffer->vtbl;
            fn = buffer_class->fn;
            fn(buffer);
            mp_image_buffer_owner_first[0] = 0;
            ((s32 *)&mp_image_texture_buffer_second)[2] = 0;
            self->buffer = -1;
        } else {
            buffer = (MpImageBuffer *)image_loader_get(self->buffer);
            owners = mp_image_buffer_owner_first;
            buffer_class = buffer->vtbl;
            fn = buffer_class->fn;
            fn(buffer);
            owners[self->buffer] = 0;
            self->buffer = -1;
        }
    }
}
/* localdecomp:end func_L39_00681330 */

/* localdecomp:start func_L39_006813F8 */
__asm__(".extern D_L39_0024B9C8, 16");
__asm__(".extern D_L39_00247514, 16");
__asm__(".extern D_L39_0024CAD8, 16");
extern s32 memory_slots_mp[];
extern s32 mp_menu_frame_count;
extern s32 display_list_size_limit_mp;
extern s32 mp_menu_image_load_address;
void packet_wait_flags(s32);
void packet_buffers_reset(void);
s32 mp_sce_gs_sync_v(s32);

/* Takes memory for the menu images from two of the level's memory slots. */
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
extern s32 mp_image_texture_buffer_second __attribute__((section(".data")));
extern void packet_wait_flags(s32);
extern void packet_buffers_reset(void);
extern void mp_video_buffers_init(void);

/* Gives back the memory of the menu images and restores the video buffers. */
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
extern void mp_image_widget_load(struct MpImageWidget *);
extern s32 gui_element_set_sprite(s32, s32);

/*
 * Changes the image. With fading on, the other sprite loads it and is swapped in later. Returns 1
 * if it is already shown, 0 if the sprite elements are missing.
 */
s32 mp_image_widget_set_image(struct MpImageWidget *self, s32 image) {
    if (self->image == image) {
        return 1;
    }
    if (self->sprite_ids[0] == -1) {
        return 0;
    }
    if (self->sprite_ids[1] == -1) {
        return 0;
    }
    self->image = image;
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
    return gui_element_set_sprite(self->sprite_ids[self->active_sprite], self->image + 1);
}
/* localdecomp:end func_L39_006814B0 */

/* localdecomp:start func_L39_00681598 */
s32 gui_element_set_colour(s32, s32);

/*
 * Sets the color of the sprite that is shown. Sets the colour arg1 (stored) on the active sprite.
 * Returns 0 without an element.
 */
s32 mp_image_widget_set_colour(struct MpImageWidget *self, s32 colour) {
    s32 *active;
    s32 *elements;

    elements = (&self->sprite_ids[0]);
    active = elements + self->active_sprite;
    if (*active == -1) {
        return 0;
    }
    self->colour = colour;
    return gui_element_set_colour(*active, colour);
}
/* localdecomp:end func_L39_00681598 */

/* localdecomp:start func_L39_006815F0 */
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);

/* Per-frame update: swaps the sprites when the new image is loaded, then places and shows them.
   */
void mp_image_widget_update(struct MpImageWidget *self) {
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
        self->vtable->get_position(self, &x, &y);
        gui_element_set_position(self->sprite_ids[0], x, y);
        gui_element_set_position(self->sprite_ids[1], x, y);
        gui_element_set_size(self->sprite_ids[0], self->width, self->height);
        gui_element_set_size(self->sprite_ids[1], self->width, self->height);
    }
}
/* localdecomp:end func_L39_006815F0 */

