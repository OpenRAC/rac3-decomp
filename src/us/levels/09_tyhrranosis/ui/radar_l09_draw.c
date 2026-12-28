#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/tyhrranosis_records.h"
#include "structs/moby.h"
#include "structs/ui_types.h"

extern u8 *moby_array_base_tyhrranosis_us;
extern void radar_l09_draw_us(void);

/* localdecomp:start func_L09_003179E0 */
#include "vu0.h"


extern struct Moby *tyhrranosis_objective_moby_us;
__asm__(".extern D_L09_001DC750, 4");
extern struct Hero hero_us;
extern vu0_v4 radar_reference_axis_tyhrranosis_us;
extern s32 radar_dial_colour_tyhrranosis_us;
__asm__(".extern D_L09_001DC75C, 16");
extern f32 widescreen_y_scale_tyhrranosis_us;
extern s32 D_L09_001E12A0;
extern s32 screen_width_us;
__asm__(".extern D_001D4BC0, 16");
extern s32 screen_height_us;
__asm__(".extern D_001D4BC4, 16");
extern u8 *D_L09_001E011C_2 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001E011C, 16");
extern s32 moby_group_last_index_tyhrranosis_us __attribute__((section(".sdata")));
extern u16 *moby_groups_tyhrranosis_us[];
extern u32 popup_seen_bits_us[];
extern u8 tyhrranosis_boss_defeated_flag_us[];
extern long fx_tex0_us(s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void matrix_multiply_us(void *, void *, void *);
extern void matrix_invert_rotation(void *, void *);
extern s32 hud_get_texture_us(s32, s32);
extern void hud_draw_sprite_rotated_us(s32, void *, f32, f32, f32, f32, f32);
extern void radar_l09_draw_blip(void *, s32, void *, void *, long);
extern void radar_draw_marker(void *, void *, long);

/* Draws the radar: the dial, then a blip for the moby in pvar +0x68 (unless the hero is in state
   0x31), one for each live moby of the group in pvar +0x04, and the fixed marker when its flag is
   set. */
void radar_l09_draw_us(void) {
    vu0_v4 pos;
    vu0_v4 rot;
    RadarAngleMatrix mtx;
    vu0_v4 dir;
    vu0_v4 a;
    vu0_v4 b;
    RadarDialSprite s;
    struct RadarL09Vars *st = tyhrranosis_objective_moby_us->pvar;
    long t = fx_tex0_us(0x3B);
    f32 fx, fy;
    f32 sx, sy;
    s32 c;
    s32 y;
    s32 h;
    s32 idx;
    u16 *p;
    u8 *e;

    qzero(&rot);
    rot.z = -DEG_TO_RAD(90.0f);
    mat3_from_euler_vu0_us(&mtx, &rot);
    pos = hero_us.body_moby->matrix[2];
    a = radar_reference_axis_tyhrranosis_us;
    b = pos;
    vec3_cross_us(&dir, &a, &b);
    vec_set_length_us(&dir, &dir, 1.0f);
    matrix_multiply_us(&dir, &dir, &mtx);
    matrix_invert_rotation(&dir, &dir);
#ifdef VERSION_ASIA
    /* the Asian discs do not correct the radar for a wide picture */
    s.x = (f32)screen_width_us * 0.86650002f;
    s.y = (f32)screen_height_us * 0.838999987f;
    sx = (f32)screen_width_us * 0.0130000003f;
    sy = (f32)screen_height_us * 0.0160000008f;
    c = radar_dial_colour_tyhrranosis_us;
#else
    s.x = (f32)screen_width_us * 0.86650002f;
    {
        f32 z0 = 0.0f, z1 = 0.0f;
        y = (s32)((f32)screen_height_us * 0.838999987f * widescreen_y_scale_tyhrranosis_us + 0.5f + (D_L09_001E12A0 == 1 ? z0 : z1));
    }
    sx = (f32)screen_width_us * 0.0130000003f;
    s.y = (f32)y;
    {
        f32 z0 = 0.0f, z1 = 0.0f;
        h = (s32)((f32)screen_height_us * 0.0160000008f * widescreen_y_scale_tyhrranosis_us + 0.5f + (D_L09_001E12A0 == 1 ? z0 : z1));
    }
    c = radar_dial_colour_tyhrranosis_us;
    sy = (f32)h;
#endif
    s.c[3] = c;
    s.c[2] = c;
    s.c[1] = c;
    s.c[0] = c;
    hud_draw_sprite_rotated_us(hud_get_texture_us(0xE99A, 3), &s, s.x, s.y, sx, sy, 0.0f);

    if (hero_us.state != 0x31) {
        idx = st->moby_index;
        if (idx != -1) {
            e = D_L09_001E011C_2 + (idx << 8);
            if (e != 0 && e[0x20] != 0xFE && e[0x20] != 0xFD) {
                radar_l09_draw_blip(e, 1, &pos, &dir, t);
            }
        }
    }

    for (p = moby_groups_tyhrranosis_us[st->moby_group_index];
         (st->moby_group_index & 0xFF) != 0xFF && st->moby_group_index <= moby_group_last_index_tyhrranosis_us && p != 0 &&
         ((s16)p[-1] >= 0 || p == moby_groups_tyhrranosis_us[st->moby_group_index]);
         p++) {
        struct Moby *m = moby_array_base_tyhrranosis_us + ((*p & 0x7FFF) << 8);
        if (m == 0) {
            break;
        }
        if (m->state == 0xFE) {
            continue;
        }
        if (m->state == 0xFD) {
            continue;
        }
        radar_l09_draw_blip(m, 3, &pos, &dir, t);
    }

    if ((popup_seen_bits_us[0x94 / 4] & 0x800000) && tyhrranosis_boss_defeated_flag_us[0] == 0) {
        radar_draw_marker(&pos, &dir, t);
    }
}
/* localdecomp:end func_L09_003179E0 */
