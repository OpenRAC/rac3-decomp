#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L28_003095F8 */
typedef struct {
    /* 0x00 */ s32 a, b, c, d;
} CollectibleIconColors;
__asm__(".extern D_001DC5A0_sda, 4");
__asm__(".extern D_001DC584_sda, 4");
__asm__(".extern D_001DC5A8_sda, 4");
__asm__(".extern D_001DC5A4_sda, 4");
__asm__(".extern D_001DC5AC_sda, 4");
__asm__(".extern D_001DC580_sda, 4");
__asm__(".extern D_001DC578_sda, 4");
__asm__(".extern D_001DC594_sda, 4");
__asm__(".extern D_001DC598_sda, 4");
extern struct Moby *D_001DC5A0_sda;
extern f32 D_001DC584_sda;
extern s32 D_001DC5A8_sda;
extern s32 D_001DC5A4_sda;
extern f32 D_001DC5AC_sda;
extern f32 D_001DC580_sda;
extern f32 D_001DC578_sda;
extern s32 D_001DC594_sda;
extern s32 D_001DC598_sda;
extern s32 gui_aspect_mode_aquatos_sewers_us;
extern f32 screen_scale_y_aquatos_sewers_us;
extern u8 *hud_object_aquatos_sewers_us;
extern s32 screen_height_us;
extern CollectibleIconColors collectible_icon_colors_us;
extern char collectible_count_format_us[];
extern void gs_state_packet_add_1d9d80(void);
extern s32 func_L28_003E3B08(void);
extern void view_fov_reset(void);
extern s32 widget3d_archive_find_us(u8 *, s32);
extern void widget3d_draw_scaled_us(s32, s32, f32, f32, f32, f32, f32);
extern void func_L28_003E3B38(void);
extern s32 collectible_icon_frame(void);
extern s32 hud_get_texture_us(s32, s32);
extern void hud_draw_sprite_gradient_us(s32, s32, s32, s32, s32, void *);
extern void libc_sprintf(char *, char *, s32);
extern s32 libc_strlen(char *);
extern s32 font_draw_centered_no_shadow(s32, s32, unsigned long, char *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
} CollectibleCounterDrawData;


static inline s32 sy_003095F8(f32 v, f32 o) {
    return (s32)(v * screen_scale_y_aquatos_sewers_us + 0.5f + (gui_aspect_mode_aquatos_sewers_us == 1 ? o : 0.0f));
}

/* Draws a HUD element: advances a fade value to 1, draws a icon and sprites if loaded, then a bar
 * of width scaled by the fade and a number formatted into a text buffer; returns 0. */
s32 collectible_counter_draw_us(void) {
    CollectibleCounterDrawData *s = D_001DC5A0_sda->pvar;
#ifdef VERSION_KR
    f32 f21;
    s32 h;
    s32 icon;
    f32 k;
    f32 f20;
    s32 x;
    CollectibleIconColors col;
    s32 y;
#else
    f32 f20;
    f32 f21;
    s32 h;
    s32 w;
    s32 x;
    s32 y;
    f32 k;
    CollectibleIconColors col;
#endif
    char buf[16];

    gs_state_packet_add_1d9d80();
    k = 32.0f;
    s->unk_04 += D_001DC584_sda;
    if (s->unk_04 > 1.0f) {
        s->unk_04 = 1.0f;
    }
    if (hud_object_aquatos_sewers_us != 0) {
        func_L28_003E3B08();
        view_fov_reset();
        h = widget3d_archive_find_us(hud_object_aquatos_sewers_us + 0x7090, 0x77);
        widget3d_draw_scaled_us(h, 0x411465B7, (f32)D_001DC5A4_sda,
                      (f32)sy_003095F8((f32)D_001DC5A8_sda, 0.0f), 1.0f, 1.0f, D_001DC5AC_sda);
        h = widget3d_archive_find_us(hud_object_aquatos_sewers_us + 0x7090, 0x76);
        widget3d_draw_scaled_us(h, 0x462299DE, (f32)D_001DC5A4_sda,
                      (f32)sy_003095F8((f32)D_001DC5A8_sda, 0.0f), 1.0f, 1.0f, D_001DC5AC_sda);
        func_L28_003E3B38();
    }
    f20 = k * (1.0f - s->unk_04) * 0.5f;
    f21 = (f32)(screen_height_us - sy_003095F8(D_001DC580_sda, 0.0f));
    col = collectible_icon_colors_us;
#ifdef VERSION_KR
    icon = collectible_icon_frame();
    icon = hud_get_texture_us(0xEAA2, icon);
    hud_draw_sprite_gradient_us(icon, (s32)(D_001DC578_sda + f20), (s32)f21, (s32)(k * s->unk_04), sy_003095F8((f32)(s32)(k * s->unk_04), 0.0f), &col);
#else
    h = collectible_icon_frame();
    h = hud_get_texture_us(0xEAA2, h);
    w = (s32)(k * s->unk_04);
    hud_draw_sprite_gradient_us(h, (s32)(D_001DC578_sda + f20), (s32)f21, w, sy_003095F8((f32)w, 0.0f), &col);
#endif
    libc_sprintf(buf, collectible_count_format_us, *(s32 *)s);
    x = (s32)(D_001DC578_sda + (f32)D_001DC594_sda);
    y = (s32)f21 + sy_003095F8((f32)D_001DC598_sda, 4.0f);
    font_draw_centered_no_shadow(x, y, 0x80F0F0F0, buf, libc_strlen(buf));
    return 0;
}
/* localdecomp:end func_L28_003095F8 */
