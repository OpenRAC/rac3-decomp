#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_00317890 */
#include "vu0.h"

extern u8 hero_position[];
extern f32 gui_screen_width_tyhrranosis;
extern f32 gui_screen_height_tyhrranosis;
__asm__(".extern D_001DC718, 8");
extern s32 radar_blip_colors_tyhrranosis[] __attribute__((section(".sdata")));

extern u8 *moby_damage_record(void *);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/* Draws one radar blip for a moby. Its offset from the hero is flattened against the up vector
   and turned by the radar matrix; the distance, clamped to 8 to 64 units, sets how far from the
   radar's center it lands. The kind picks the color, and for kinds other than 1 the size also
   follows the damage record. */
void radar_l09_draw_blip(u8 *moby, s32 kind, void *up_vector, void *radar_matrix, long texture) {
    vu0_v4 offset;
    vu0_v4 vertical;
    vu0_v4 screen_pos;
    f32 half_size;
    f32 distance;
    f32 s;
    u8 *damage_record;

    half_size = 0.009f;
    if (kind != 1) {
        half_size = 0.0065f;
        damage_record = moby_damage_record(moby);
        if (damage_record != 0) {
            switch (damage_record[8]) {
            case 0:
                half_size = 0.004f;
                break;
            case 2:
                half_size = 0.009f;
                break;
            case 3:
                half_size = 0.0115f;
                break;
            }
        }
        if (kind == 3) {
            half_size += 0.001f;
        }
    }
    vec_sub_ab(&offset, moby + 0x10, hero_position);
    s = vec3_dot(&offset, up_vector);
    vec_scale(&vertical, up_vector, s);
    vec_sub_ab(&offset, &offset, &vertical);
    distance = vec_length(&offset);
    if (distance > 64.0f) {
        distance = 64.0f;
    } else if (distance < 8.0f) {
        distance = 8.0f;
    }
    s = distance * 0.015625f;
    vec_rotate_by_matrix(&offset, &offset, radar_matrix);
    vec_set_length(&screen_pos, &offset, s * 0.085f);
    screen_pos.x = screen_pos.x + 0.865f - half_size;
    screen_pos.y = screen_pos.y * 1.25f + 0.84f - half_size;
    fx_screen_rect_textured((s32)(screen_pos.x * gui_screen_width_tyhrranosis), (s32)(screen_pos.y * gui_screen_height_tyhrranosis), (s32)((half_size + half_size) * gui_screen_width_tyhrranosis), (s32)((half_size + half_size) * gui_screen_height_tyhrranosis), 0, 0, 16, 16, radar_blip_colors_tyhrranosis[kind], texture);
}
/* localdecomp:end func_L09_00317890 */

/* localdecomp:start func_L09_00317B20 */
#include "vu0.h"
extern u8 hero_position[];
extern vu0_v4 radar_marker_position_tyhrranosis __attribute__((section(".sdata")));
__asm__(".extern D_001DC730, 4");
extern u8 mirror_mode_active;
extern f32 gui_screen_width_tyhrranosis;
extern f32 gui_screen_height_tyhrranosis;
extern s32 radar_marker_color_tyhrranosis;
__asm__(".extern D_001DC098, 16");
__asm__(".extern D_001DC09C, 16");
__asm__(".extern D_001DC720, 16");
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/* Draws the radar blip of a fixed world point (`radar_marker_position_tyhrranosis`), placed like a moby's blip. The
   blip's x is mirrored when `mirror_mode_active` is set, probably mirror mode. */
void radar_draw_marker(void *up_vector, void *radar_matrix, long texture) {
    vu0_v4 offset;
    vu0_v4 vertical;
    vu0_v4 screen_pos;
    f32 height;
    f32 distance;
    f32 s;
    f32 half_size = 0.0115f;

    vec_sub_ba(&offset, &radar_marker_position_tyhrranosis, hero_position);
    height = vec3_dot(&offset, up_vector);
    vec_scale(&vertical, up_vector, height);
    vec_sub_ab(&offset, &offset, &vertical);
    distance = vec_length(&offset);
    if (distance > 64.0f) {
        distance = 64.0f;
    } else if (distance < 8.0f) {
        distance = 8.0f;
    }
    s = distance * 0.015625f;
    vec_rotate_by_matrix(&offset, &offset, radar_matrix);
    vec_set_length(&screen_pos, &offset, s * 0.085f);
    if (mirror_mode_active) {
        screen_pos.x = -screen_pos.x;
    }
    screen_pos.x = screen_pos.x + 0.865f - half_size;
    screen_pos.y = screen_pos.y * 1.25f + 0.84f - half_size;
    fx_screen_rect_textured((s32)(screen_pos.x * gui_screen_width_tyhrranosis), (s32)(screen_pos.y * gui_screen_height_tyhrranosis), (s32)(half_size * 2.0f * gui_screen_width_tyhrranosis),
                  (s32)(half_size * 2.0f * gui_screen_height_tyhrranosis), 0, 0, 0x10, 0x10, radar_marker_color_tyhrranosis, texture);
}
/* localdecomp:end func_L09_00317B20 */
