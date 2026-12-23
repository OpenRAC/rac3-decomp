#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_00317D00 (src/levels/09_tyhrranosis/L09_00317D00.c) */
extern u8 *moby_array_base_tyhrranosis_us;
extern void radar_l09_draw_us(void);

/* localdecomp:start func_L09_003179E0 */
#include "vu0.h"

typedef struct { u8 _p0[0x25C0]; u8 *x25C0; s32 x25C4; } RadarHeroView;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00317D00;
typedef struct { V_00317D00 r[3]; } RadarAngleMatrix;
typedef struct { s32 c[4]; f32 x, y; } RadarDialSprite;

extern u8 *tyhrranosis_objective_moby_us;
__asm__(".extern D_L09_001DC750, 4");
extern RadarHeroView hero_us;
extern V_00317D00 radar_reference_axis_tyhrranosis_us;
extern s32 radar_dial_colour_tyhrranosis_us;
__asm__(".extern D_L09_001DC75C, 16");
extern f32 widescreen_y_scale_tyhrranosis_us;
extern s32 D_L09_001E12A0;
extern s32 screen_width_us;
__asm__(".extern D_001D4BC0, 16");
extern s32 screen_height_us;
__asm__(".extern D_001D4BC4, 16");
extern u8 *D_L09_001E011C_2 __attribute__((section(".sdata")));
extern u8 *moby_array_base_tyhrranosis_us;
__asm__(".extern D_L09_001E011C, 16");
extern s32 moby_group_last_index_tyhrranosis_us __attribute__((section(".sdata")));
extern u16 *moby_groups_tyhrranosis_us[];
extern u32 popup_seen_bits_us[];
extern u8 tyhrranosis_boss_defeated_flag_us[];
extern long func_00384EC0(s32);
extern void func_00388BD0(void *, void *);
extern void func_00388758(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388EB8(void *, void *, void *);
extern void matrix_invert_rotation(void *, void *);
extern s32 func_00392108(s32, s32);
extern void func_00392A40(s32, void *, f32, f32, f32, f32, f32);
extern void radar_l09_draw_blip(void *, s32, void *, void *, long);
extern void radar_draw_marker(void *, void *, long);

void radar_l09_draw_us(void) {
    V_00317D00 pos;
    V_00317D00 rot;
    RadarAngleMatrix mtx;
    V_00317D00 dir;
    V_00317D00 a;
    V_00317D00 b;
    RadarDialSprite s;
    u8 *st = *(u8 **)(tyhrranosis_objective_moby_us + 0x68);
    long t = func_00384EC0(0x3B);
    f32 fx, fy;
    f32 sx, sy;
    s32 c;
    s32 y;
    s32 h;
    s32 idx;
    u16 *p;
    u8 *e;

    qzero(&rot);
    rot.z = -1.57079637f;
    func_00388BD0(&mtx, &rot);
    pos = *(V_00317D00 *)(hero_us.x25C0 + 0xE0);
    a = radar_reference_axis_tyhrranosis_us;
    b = pos;
    func_00388758(&dir, &a, &b);
    func_00388830(&dir, &dir, 1.0f);
    func_00388EB8(&dir, &dir, &mtx);
    matrix_invert_rotation(&dir, &dir);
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
    s.c[3] = c;
    s.c[2] = c;
    s.c[1] = c;
    s.c[0] = c;
    func_00392A40(func_00392108(0xE99A, 3), &s, s.x, s.y, sx, sy, 0.0f);

    if (hero_us.x25C4 != 0x31) {
        idx = *(s32 *)(st + 0x68);
        if (idx != -1) {
            e = D_L09_001E011C_2 + (idx << 8);
            if (e != 0 && e[0x20] != 0xFE && e[0x20] != 0xFD) {
                radar_l09_draw_blip(e, 1, &pos, &dir, t);
            }
        }
    }

    for (p = moby_groups_tyhrranosis_us[*(s32 *)(st + 4)];
         (*(s32 *)(st + 4) & 0xFF) != 0xFF && *(s32 *)(st + 4) <= moby_group_last_index_tyhrranosis_us && p != 0 &&
         ((s16)p[-1] >= 0 || p == moby_groups_tyhrranosis_us[*(s32 *)(st + 4)]);
         p++) {
        u8 *m = moby_array_base_tyhrranosis_us + ((*p & 0x7FFF) << 8);
        if (m == 0) {
            break;
        }
        if (m[0x20] == 0xFE) {
            continue;
        }
        if (m[0x20] == 0xFD) {
            continue;
        }
        radar_l09_draw_blip(m, 3, &pos, &dir, t);
    }

    if ((popup_seen_bits_us[0x94 / 4] & 0x800000) && tyhrranosis_boss_defeated_flag_us[0] == 0) {
        radar_draw_marker(&pos, &dir, t);
    }
}
/* localdecomp:end func_L09_003179E0 */
