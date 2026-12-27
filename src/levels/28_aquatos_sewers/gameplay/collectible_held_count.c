#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L28_003098F0 */
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern s16 sewer_crystals_carried[];
extern s32 D_001426A4[];
/* Returns how many of the level's collectible the player is carrying: the sewer crystals on
   level 28, a second count on level 19, 0 elsewhere. */
s32 collectible_held_count(void) {
    if (level_current == 0x1C) return sewer_crystals_carried[0];
    if (level_current == 0x13) return D_001426A4[0];
    return 0;
}
/* localdecomp:end func_L28_003098F0 */

/* localdecomp:start func_L28_00309928 */
__asm__(".extern D_001D545C, 16");

/* from rac2-decomp's func_L08_003DB4E8 */
/* Returns the frame of the collectible counter's HUD icon for the current level: 2 on level 19,
   otherwise 1. */
s32 collectible_icon_frame(void)
{
    s32 level = level_current;
    s32 frame = 1;
    if (level == 8)
        return 1;
    if (level == 0x13)
        frame = 2;
    return frame;
}
/* localdecomp:end func_L28_00309928 */

/* localdecomp:start func_L28_00309958 */
extern s32 collectible_icon_frame(void);
typedef struct {
    u8 b[16];
} CollectibleIconColors;

__asm__(".extern D_L28_001DC560, 4");
__asm__(".extern D_L28_001DC544, 4");
__asm__(".extern D_L28_001DC564, 4");
__asm__(".extern D_L28_001DC568, 4");
__asm__(".extern D_L28_001DC56C, 4");
__asm__(".extern D_L28_001DC540, 4");
__asm__(".extern D_L28_001DC538, 4");
__asm__(".extern D_L28_001DC554, 4");
__asm__(".extern D_L28_001DC558, 4");
extern u8 *collectible_counter_moby;
extern f32 collectible_icon_grow_rate;
extern s32 collectible_model_x;
extern s32 collectible_model_y;
extern f32 collectible_model_anim_time;
extern f32 collectible_icon_y_from_bottom;
extern f32 collectible_icon_x;
extern s32 collectible_count_text_offset_x;
extern s32 collectible_count_text_offset_y;
extern u8 *hud_object;
extern s32 screen_height;
extern f32 screen_scale_y;
extern s32 gui_aspect_mode_aquatos_sewers;
extern CollectibleIconColors collectible_icon_colors[];
extern char collectible_count_format[];
extern void gs_state_packet_add_1d9d80(void);
extern s32 view_fov_save(void);
extern void view_fov_reset(void);
extern int view_fov_restore(void);
extern void *widget3d_archive_find(void *, s32);
extern void widget3d_draw_scaled(void *, s32, f32, f32, f32, f32, f32);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite_gradient(s32, s32, s32, s32, s32, void *);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 libc_strlen(char *);
extern s32 font_draw_centered_no_shadow(s32, s32, unsigned long, char *, s32);

static __inline__ s32 collectible_screen_y(f32 v, f32 off) {
    return v * screen_scale_y + 0.5f + (gui_aspect_mode_aquatos_sewers == 1 ? off : 0.0f);
}

/* HUD draw callback for the collectible counter: grows the icon in, then draws it with the
   number held (pvars +0) beside it. Returns 0. */
s32 collectible_counter_draw(void) {
    CollectibleIconColors colors;
    char text[16];
    struct CollectibleCounterVars *pvars;
    f32 icon_size;
    f32 inset;
    f32 y;
    s32 texture;
    s32 size;
    void *model;

    pvars = ((struct Moby *)collectible_counter_moby)->pvar;
    gs_state_packet_add_1d9d80();
    icon_size = 32.0f;
    *(f32 *)&pvars->unk_04 += collectible_icon_grow_rate * 1.2f;
    if (1.0f < *(f32 *)&pvars->unk_04) {
        *(f32 *)&pvars->unk_04 = 1.0f;
    }
    if (hud_object != 0) {
        view_fov_save();
        view_fov_reset();
        model = widget3d_archive_find(hud_object + 0x7090, 0x77);
        widget3d_draw_scaled(model, 0x411465B7, collectible_model_x, collectible_screen_y(collectible_model_y, 0.0f), 1.0f, 1.0f, collectible_model_anim_time);
        model = widget3d_archive_find(hud_object + 0x7090, 0x76);
        widget3d_draw_scaled(model, 0x462299DE, collectible_model_x, collectible_screen_y(collectible_model_y, 0.0f), 1.0f, 1.0f, collectible_model_anim_time);
        view_fov_restore();
    }
    inset = icon_size * (1.0f - *(f32 *)&pvars->unk_04) * 0.5f;
    y = screen_height - collectible_screen_y(collectible_icon_y_from_bottom, 0.0f);
    colors = collectible_icon_colors[0];
    texture = hud_get_texture(0xEAA2, collectible_icon_frame());
    size = icon_size * *(f32 *)&pvars->unk_04;
    hud_draw_sprite_gradient(texture, collectible_icon_x + inset, y, size, collectible_screen_y(size, 0.0f), &colors);
    libc_sprintf(text, collectible_count_format, pvars->held);
    font_draw_centered_no_shadow(collectible_icon_x + collectible_count_text_offset_x, (s32)y + collectible_screen_y(collectible_count_text_offset_y, 4.0f),
                      0x80F0F0F0, text, libc_strlen(text));
    return 0;
}
/* localdecomp:end func_L28_00309958 */

/* localdecomp:start func_L28_00309CE8 */
__asm__(".extern D_L28_001DC560, 4");
__asm__(".extern D_L28_001D6694, 4");
extern vu0_q hero_position;
extern s32 level_frame_count;
extern s32 game_mode_current;
extern s32 collectible_counter_draw(void);
extern s32 hud_draw_callback_set(s32 a, void *b, s32 c);

/* from rac2-decomp's func_L08_003DB8E8 */
/*
 * Ps2EeAs uses $gp for these only if it knows they are small before the first use;
 * `level_frame_count` stays unknown, so its delay-slot copy is the only $gp read of it. Update of
 * the moby that shows the collectible counter: moves the displayed number one step towards the
 * real count every 10 frames, and keeps the draw callback registered while the count is above 0
 * and the game mode is not 2.
 */
void collectible_counter_update(struct Moby *moby) {
    struct CollectibleCounterVars *pvars = moby->pvar;
    s32 held;
    s32 displayed;

    *(vu0_q *)&moby->position = hero_position;
    held = collectible_held_count();
    if (moby->state == 0) {
        moby->state = 1;
        pvars->held = held;
        pvars->unk_04 = 0;
        moby->update_dist = 0xFF;
        collectible_counter_moby = moby;
    }
    if (level_frame_count % 10 == 0) {
        displayed = pvars->held;
        if (displayed < held) {
            pvars->unk_04 = 0;
            pvars->held = displayed + 1;
        } else if (held < displayed) {
            pvars->held = displayed - 1;
        }
    }
    if (held > 0 && game_mode_current != 2 && (moby->state == 1 || moby->state == 2)) {
        moby->state = 2;
        hud_draw_callback_set(0, collectible_counter_draw, 2);
        return;
    }
    if ((held <= 0 || game_mode_current == 2) && moby->state == 2) {
        hud_draw_callback_set(0, 0, 2);
        moby->state = 1;
    }
}
/* localdecomp:end func_L28_00309CE8 */
