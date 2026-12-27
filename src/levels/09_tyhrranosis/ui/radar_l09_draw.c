#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"
#include "structs/ui_types.h"

/* declared by functions of L09_00317798.c, which this file was cut from */
extern u8 *moby_array;
extern void radar_l09_draw(void);

/* localdecomp:start func_L09_00317D00 */
#include "vu0.h"


extern struct Moby *tyhrranosis_objective_moby;
__asm__(".extern D_L09_001DC710, 4");
extern struct Hero hero;
extern vu0_v4 radar_reference_axis;
extern s32 radar_dial_color;
__asm__(".extern D_L09_001DC71C, 16");
extern s32 screen_width;
__asm__(".extern D_001D4BC0, 16");
extern s32 screen_height;
__asm__(".extern D_001D4BC4, 16");
extern u8 *D_L09_001E009C_sda __attribute__((section(".sdata")));
__asm__(".extern D_L09_001E009C, 16");
extern s32 D_L09_001E00D8_sda __attribute__((section(".sdata")));
extern u16 *moby_groups[];
extern u32 popup_seen_bits[];
extern u8 tyhrranosis_boss_defeated_flag[];
extern long fx_tex0(s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void matrix_multiply(void *, void *, void *);
extern void matrix_invert_rotation(void *, void *);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite_rotated(s32, void *, f32, f32, f32, f32, f32);
extern void radar_l09_draw_blip(void *, s32, void *, void *, long);
extern void radar_draw_marker(void *, void *, long);

/* Draws the radar: the dial, then a blip for the moby in pvar +0x68 (unless the hero is in state
   0x31), one for each live moby of the group in pvar +0x04, and the fixed marker when its flag
   is set. */
void radar_l09_draw(void) {
    vu0_v4 hero_up;
    vu0_v4 angles;
    RadarAngleMatrix angle_matrix;
    vu0_v4 radar_matrix;
    vu0_v4 reference_axis;
    vu0_v4 up_row;
    RadarDialSprite dial;
    struct RadarL09Vars *pvars = tyhrranosis_objective_moby->pvar;
    long texture = fx_tex0(0x3B);
    f32 display_width, display_height;
    f32 half_width, half_height;
    s32 color;
    s32 moby_index;
    u16 *member;
    struct Moby *target;

    qzero(&angles);
    angles.z = -1.57079637f;
    mat3_from_euler_vu0(&angle_matrix, &angles);
    hero_up = *(vu0_v4 *)&hero.body_moby->matrix[2];
    reference_axis = radar_reference_axis;
    up_row = hero_up;
    /* radar_matrix, reference_axis and up_row are used together as the three rows of one matrix. */
    vec3_cross(&radar_matrix, &reference_axis, &up_row);
    vec_set_length(&radar_matrix, &radar_matrix, 1.0f);
    matrix_multiply(&radar_matrix, &radar_matrix, &angle_matrix);
    matrix_invert_rotation(&radar_matrix, &radar_matrix);
    display_width = (f32)screen_width;
    display_height = (f32)screen_height;
    color = radar_dial_color;
    dial.c[3] = color;
    dial.c[2] = color;
    dial.c[1] = color;
    dial.c[0] = color;
    dial.x = display_width * 0.86650002f;
    dial.y = display_height * 0.838999987f;
    half_width = display_width * 0.0130000003f;
    half_height = display_height * 0.0160000008f;
    hud_draw_sprite_rotated(hud_get_texture(0xE99A, 3), &dial, dial.x, dial.y, half_width, half_height, 0.0f);

    if (hero.state != 0x31) {
        moby_index = pvars->moby_index;
        if (moby_index != -1) {
            target = D_L09_001E009C_sda + (moby_index << 8);
            if (target != 0 && target->state != 0xFE && target->state != 0xFD) {
                radar_l09_draw_blip(target, 1, &hero_up, &radar_matrix, texture);
            }
        }
    }

    for (member = moby_groups[pvars->moby_group_index];
         (pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= D_L09_001E00D8_sda && member != 0 &&
         ((s16)member[-1] >= 0 || member == moby_groups[pvars->moby_group_index]);
         member++) {
        struct Moby *member_moby = moby_array + ((*member & 0x7FFF) << 8);
        if (member_moby == 0) {
            break;
        }
        if (member_moby->state == 0xFE) {
            continue;
        }
        if (member_moby->state == 0xFD) {
            continue;
        }
        radar_l09_draw_blip(member_moby, 3, &hero_up, &radar_matrix, texture);
    }

    if ((popup_seen_bits[0x94 / 4] & 0x800000) && tyhrranosis_boss_defeated_flag[0] == 0) {
        radar_draw_marker(&hero_up, &radar_matrix, texture);
    }
}
/* localdecomp:end func_L09_00317D00 */
