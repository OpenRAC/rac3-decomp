#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_widget_has_flags */
/* mp_widget_has_flags: Return 1 if the widget's flag word at offset 0xC contains any requested
   mask bit. Otherwise return 0. */
s32 mp_widget_has_flags(void *widget, s32 mask) {
    return (*(s32 *)((u8 *)widget + 0xC) & mask) != 0;
}
/* localdecomp:end mp_widget_has_flags */

LINKER_REMNANT("asm/mp_core/remnants", func_0029FDF8);

/* localdecomp:start mp_widget_rect_hook_stub */
/* mp_widget_rect_hook_stub: Empty hook between computing a widget's rectangle and drawing it. */
void mp_widget_rect_hook_stub(void *widget, f32 *rect) {
}
/* localdecomp:end mp_widget_rect_hook_stub */

LINKER_REMNANT("asm/mp_core/remnants", func_0029FE40);

/* localdecomp:start mp_draw_widget_sprite */
extern f32 func_002809C8(f32);
extern s32 mp_hud_frame_index(s32, s32);
extern s32 mp_hud_frame_index();
extern s32 mp_widget_has_flags();
extern s32 mp_widget_has_flags(void *, s32);
s32 mp_widget_has_flags(void *p, s32 mask);
#include "structs/sprite.h"
typedef struct {
    u8 pad0[0x20];
    f32 shadowX, shadowY;
    u32 shadowColour;
    f32 depth;
    u8 pad30[8];
    u32 colour0, colour1, colour2, colour3;
    u16 animation, frame;
} SpriteWidget;
extern f32 mp_widget_x_scale_0029FF28;
extern f32 mp_widget_y_scale_0029FF28;
/* fill_3EF698: Return the same packed colour for every sprite vertex. */
static __inline__ SpriteVertexColors fill_3EF698(u32 colour) {
    return (SpriteVertexColors){ colour, colour, colour, colour };
}
/* draw_3EF698: Draw the texture with the given vertex colours and depth. Convert rectangle
   corners to the center and half extents in screen units. */
static __inline__ void draw_3EF698(s32 texture, SpriteVertexColors colours, f32 left, f32 top, f32 right, f32 bottom, f32 depth) {
    extern f32 func_002809C8(f32);
    extern void mp_draw_hud_sprite_shaded(s32, f32, f32, f32, f32, const SpriteVertexColors *, f32);
    f32 halfWidth = (right - left) * 0.5f;
    f32 halfHeight = (bottom - top) * 0.5f;
    mp_draw_hud_sprite_shaded(texture, (f32)(s32)((left + halfWidth) * mp_widget_x_scale_0029FF28), (f32)(s32)((top + halfHeight) * mp_widget_y_scale_0029FF28),
                  (f32)(s32)(halfWidth * mp_widget_x_scale_0029FF28), (f32)(s32)(halfHeight * mp_widget_y_scale_0029FF28), &colours, func_002809C8(depth));
}
/* drawp_3EF698: Copy four vertex colours from the pointer and draw the textured rectangle at
   the requested depth. */
static __inline__ void drawp_3EF698(s32 texture, SpriteVertexColors *colours, f32 left, f32 top, f32 right, f32 bottom, f32 depth) {
    draw_3EF698(texture, (SpriteVertexColors){ colours->c0, colours->c1, colours->c2, colours->c3 }, left, top, right, bottom, depth);
}
/* mp_draw_widget_sprite: Resolve the widget's HUD animation frame and draw it in the supplied
   rectangle. Flag 0x40 adds an offset shadow before the coloured sprite. */
void mp_draw_widget_sprite(SpriteWidget *widget, f32 *rect) {
    extern s32 mp_hud_frame_index(s32, s32);
    extern s32 mp_widget_has_flags(void *, s32);
    s32 texture = mp_hud_frame_index(widget->animation, widget->frame);
    SpriteVertexColors colours = (SpriteVertexColors){ widget->colour0, widget->colour1, widget->colour2, widget->colour3 };
    if (mp_widget_has_flags(widget, 0x40)) {
        SpriteVertexColors shadow = fill_3EF698(widget->shadowColour);
        {
            drawp_3EF698(texture, &shadow, rect[0] + widget->shadowX, rect[1] + widget->shadowY, rect[2] + widget->shadowX, rect[3] + widget->shadowY, widget->depth);
        }
    }
    drawp_3EF698(texture, &colours, rect[0], rect[1], rect[2], rect[3], widget->depth);
}
/* localdecomp:end mp_draw_widget_sprite */

/* localdecomp:start mp_draw_widget_picture */
#include "structs/sprite.h"
extern f32 mp_widget_x_scale_0029FF28;
extern f32 mp_widget_y_scale_0029FF28;
typedef struct { s32 status; s32 *methods; } WidgetImageSource;
typedef struct { u8 p0[8]; s32 width; s32 height; } WidgetPicture;
typedef struct { u8 pad0[0x20]; f32 shadowX, shadowY; s32 shadowColour; f32 angle; u8 pad1[0x8]; s32 colour; u8 pad2[0x14]; WidgetImageSource *source; } PictureWidget;
extern f32 mp_widget_x_scale_0029FF28 __attribute__((section(".rodata")));
extern f32 mp_widget_y_scale_0029FF28 __attribute__((section(".rodata")));
extern unsigned long mp_picture_tex0(s32);
extern void mp_draw_turned_glyph_quad(s32, s32, s32, s32, s32, s32, s32, s32, f32, unsigned long, unsigned long);
/* the same code as frontbin's func_003EF5E0 */
/* mp_draw_widget_picture: Draw a picture in the widget rectangle when its source reaches state
   2. Flag 0x40 adds the offset shadow. Return 0 to suppress the solid fill even while waiting. */
s32 mp_draw_widget_picture(PictureWidget *widget, f32 *rect) {
    WidgetImageSource *source = widget->source;
    s32 colour;
    if ((source->status ^ 2) == 0) {
        colour = widget->colour;
        if (mp_widget_has_flags(widget, 0x40)) {
            f32 rightOrWidth, bottomOrHeight, left, top, shadowX, shadowY, angle, width, height;
            s32 textureWidth, textureHeight, shadowColour;
            unsigned long tex0;
            WidgetPicture *picture;
            shadowX = widget->shadowX;
            shadowY = widget->shadowY;
            shadowColour = widget->shadowColour;
            /* The virtual method at 0x18 returns the current picture. */
            picture = (WidgetPicture *)((s32 (*)())*(s32 *)((u8 *)source->methods + 0x18))(source);
            left = rect[0] + shadowX;
            top = rect[1] + shadowY;
            rightOrWidth = rect[2] + shadowX;
            bottomOrHeight = rect[3] + shadowY;
            angle = widget->angle;
            textureWidth = picture->width;
            textureHeight = picture->height;
            width = rightOrWidth - left;
            height = bottomOrHeight - top;
            tex0 = mp_picture_tex0((s32)picture);
            mp_draw_turned_glyph_quad((s32)(left * mp_widget_x_scale_0029FF28), (s32)(top * mp_widget_y_scale_0029FF28), (s32)(width * mp_widget_x_scale_0029FF28), (s32)(height * mp_widget_y_scale_0029FF28), 0, 0, textureWidth, textureHeight, angle, (unsigned long)(u32)shadowColour, tex0);
        }
        {
            f32 rightOrWidth, bottomOrHeight, left, top, angle;
            s32 textureWidth, textureHeight;
            unsigned long tex0;
            WidgetPicture *picture;
            picture = (WidgetPicture *)((s32 (*)())*(s32 *)((u8 *)source->methods + 0x18))(source);
            left = rect[0];
            top = rect[1];
            rightOrWidth = rect[2] - left;
            bottomOrHeight = rect[3] - top;
            angle = widget->angle;
            textureWidth = picture->width;
            textureHeight = picture->height;
            tex0 = mp_picture_tex0((s32)picture);
            mp_draw_turned_glyph_quad((s32)(left * mp_widget_x_scale_0029FF28), (s32)(top * mp_widget_y_scale_0029FF28), (s32)(rightOrWidth * mp_widget_x_scale_0029FF28), (s32)(bottomOrHeight * mp_widget_y_scale_0029FF28), 0, 0, textureWidth, textureHeight, angle, (unsigned long)(u32)colour, tex0);
        }
    }
    return 0;
}
/* localdecomp:end mp_draw_widget_picture */

/* localdecomp:start mp_draw_image_widget */
typedef struct { u32 colour0, colour1, colour2, colour3; } WidgetColours;
typedef struct WidgetMethods {
    u8 pad[0x20];
    void (*getRect)(void *o, s32 a1, f32 *rect, s32 one);
} WidgetMethods;
typedef struct ImageMethods {
    u8 pad[8];
    void (*requestImage)(void *c, s32 v);
} ImageMethods;
typedef struct { s32 status; ImageMethods *methods; } ImageSource;
typedef struct {
    u8 pad0[8];
    WidgetMethods *methods;
    u8 padC[0x14];
    f32 shadowX, shadowY;
    u32 shadowColour;
    u8 pad2C[0xC];
    u32 colour0, colour1, colour2, colour3;
    u16 imageId;
    u8 pad4A[2];
    u8 fadeDuration, fadeFrame, fadeState;
    u8 pad4F;
    ImageSource *source;
} ImageWidget;
extern f32 mp_widget_x_scale;
extern f32 mp_widget_y_scale;
extern s32 mp_widget_has_flags(void *, s32);
extern void mp_widget_rect_hook_stub(void *, f32 *);
extern s32 mp_draw_widget_picture(PictureWidget *, f32 *);
extern void mp_draw_widget_sprite(SpriteWidget *, f32 *);
extern void mp_draw_shaded_rect(s32, s32, s32, s32, s32, WidgetColours);

/* colors_002A0440: Return four matching corner colours for a solid rectangle. */
static __inline__ WidgetColours colors_002A0440(u32 colour) {
    return (WidgetColours){ colour, colour, colour, colour };
}

/* fill_002A0440: Scale the rectangle edges to screen coordinates and draw with the supplied
   corner colours. */
static __inline__ void fill_002A0440(WidgetColours colours, f32 left, f32 top, f32 right, f32 bottom) {
    mp_draw_shaded_rect((s32)(left * mp_widget_x_scale), (s32)(top * mp_widget_y_scale),
                  (s32)(right * mp_widget_x_scale), (s32)(bottom * mp_widget_y_scale), 0, colours);
}

/* mp_draw_image_widget: Ask the widget for its rectangle in the supplied layout context. Draw a
   picture, HUD sprite or solid fill. Fade the old picture out before changing images and
   restore the stored colours after drawing. */
void mp_draw_image_widget(ImageWidget *widget, s32 layout)
{
    f32 rect[4];
    s32 invisible = 0;
    u32 savedColour0 = widget->colour0, savedColour1 = widget->colour1, savedColour2 = widget->colour2, savedColour3 = widget->colour3;
    u32 alpha0, alpha1, alpha2, alpha3;
    s32 visibleFrames;

    if (widget->source != 0) {
        alpha0 = savedColour0 >> 24;
        alpha1 = savedColour1 >> 24;
        alpha2 = savedColour2 >> 24;
        alpha3 = savedColour3 >> 24;
        switch (widget->fadeState) {
        case 0:
            widget->fadeFrame = 0;
            break;
        /* Count toward full transparency before requesting the new image. */
        case 4:
            widget->fadeFrame = widget->fadeFrame + 1;
            if (widget->fadeDuration < widget->fadeFrame) {
                widget->fadeFrame = widget->fadeDuration;
                widget->fadeState = 2;
            }
            goto fade;
        /* Image IDs start at one. The source expects a zero-based index. */
        case 2:
            widget->source->methods->requestImage(widget->source, widget->imageId - 1);
            widget->fadeState = 3;
        /* Stay transparent until the source reports ready, then start fading in. */
        case 3:
            widget->fadeFrame = widget->fadeDuration;
            if ((widget->source->status ^ 2) == 0) {
                widget->fadeState = 1;
            }
            alpha3 = 0;
            alpha2 = 0;
            alpha1 = 0;
            alpha0 = 0;
            break;
        case 1:
            widget->fadeFrame = widget->fadeFrame - 1;
            if (widget->fadeFrame == 0) {
                widget->fadeState = 0;
                widget->fadeFrame = 0;
            }
        fade:
            visibleFrames = widget->fadeDuration - widget->fadeFrame;
            alpha0 = (u8)((s32)(alpha0 * visibleFrames) / widget->fadeDuration);
            alpha1 = (u8)((s32)(alpha1 * visibleFrames) / widget->fadeDuration);
            alpha2 = (u8)((s32)(alpha2 * visibleFrames) / widget->fadeDuration);
            alpha3 = (u8)((s32)(alpha3 * visibleFrames) / widget->fadeDuration);
            break;
        }
        {
        s32 transparent = alpha0 == 0 && alpha1 == 0 && alpha2 == 0 && alpha3 == 0;
        widget->colour0 = (alpha0 << 24) | (savedColour0 & 0xFFFFFF);
        widget->colour1 = (alpha1 << 24) | (savedColour1 & 0xFFFFFF);
        widget->colour2 = (alpha2 << 24) | (savedColour2 & 0xFFFFFF);
        widget->colour3 = (alpha3 << 24) | (savedColour3 & 0xFFFFFF);
        invisible = transparent;
        }
    }

    widget->methods->getRect(widget, layout, rect, 1);
    mp_widget_rect_hook_stub(widget, rect);
    if (!invisible) {
        s32 drawFill = 1;

        if (widget->imageId != 0) {
            if (widget->source != 0) {
                drawFill = mp_draw_widget_picture(widget, rect);
            } else {
                mp_draw_widget_sprite(widget, rect);
                drawFill = 0;
            }
        }
        if (drawFill != 0) {
            if (mp_widget_has_flags(widget, 0x40)) {
                fill_002A0440(colors_002A0440(widget->shadowColour), rect[0] + widget->shadowX, rect[1] + widget->shadowY,
                              rect[2] + widget->shadowX, rect[3] + widget->shadowY);
            }
            fill_002A0440((WidgetColours){ widget->colour0, widget->colour1, widget->colour2, widget->colour3 },
                          rect[0], rect[1], rect[2], rect[3]);
        }
    }
    if (widget->source != 0) {
        /* Keep the next draw independent of this frame's alpha adjustment. */
        widget->colour0 = savedColour0;
        widget->colour1 = savedColour1;
        widget->colour2 = savedColour2;
        widget->colour3 = savedColour3;
    }
}

typedef struct { u8 bytes[16]; } WidgetBlock;
typedef struct { u8 pad[0x10]; f32 left, top, right, bottom, shadowX, shadowY; } WidgetBounds;
/* localdecomp:end mp_draw_image_widget */
LINKER_REMNANT("asm/mp_core/remnants", func_002A07F8);
