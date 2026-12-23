#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_0040DA90 */
typedef struct {
    u8 pad_0[0x20];
    vu0_v4 *f20;
    f32 f24;
    f32 f28;
    u8 pad_2C[0x14];
    s32 f40[4];
} CutsceneScreenEffect;

typedef struct {
    u8 pad_0[0x34];
    s32 f34;
    u8 pad_38[0x18];
    CutsceneScreenEffect *f50;
    u8 pad_54[0x14C];
    s32 f1A0[1];
} Gl_40DA90;

extern Gl_40DA90 phoenix_playing_scene_us;
extern CutsceneScreenEffect phoenix_cutscene_screen_effect_us;
extern s32 phoenix_cutscene_screen_quad_buffer;
__asm__(".extern D_L03_001D6AD0, 4");
extern u8 phoenix_cutscene_screen_noise_full;
__asm__(".extern D_L03_001D6AC5, 1");

extern f32 func_00388800(void *, void *);
extern void cutscene_screen_picture_save(void *, s32 *);
extern void cutscene_screen_noise_save(void *, s32 *);
extern void draw_callback2_add(void (*)(void), s32);
extern void cutscene_screen_picture_draw(void);
extern void cutscene_screen_noise_draw_us(void);

/* Builds a draw-transform record from a quad's corner points (aspect ratios from vec_distance_xy),
 * submits it through up to two draw callbacks, and stores or clears the result in the global. */
void cutscene_screen_setup_corners_us(u8 *a, s32 *b, s32 *c, s32 d) {
    s32 ok = 1;
    s32 i;
    s32 j;
    f32 m1;
    f32 m2;

    if (phoenix_playing_scene_us.f34 >= *(s32 *)(a + 0x50) && phoenix_playing_scene_us.f34 <= *(s32 *)(a + 0x54)) {
        m1 = (func_00388800(a, a + 0x20) + func_00388800(a + 0x10, a + 0x30)) * 0.5f;
        m2 = (func_00388800(a, a + 0x10) + func_00388800(a + 0x10, a + 0x20)) * 0.5f;
        if (phoenix_cutscene_screen_effect_us.f20 == 0) {
            phoenix_cutscene_screen_effect_us.f20 = (vu0_v4 *)&phoenix_cutscene_screen_quad_buffer;
        }
        if (m2 < m1) {
            phoenix_cutscene_screen_effect_us.f24 = 1.0f;
            phoenix_cutscene_screen_effect_us.f28 = m2 / m1;
        } else {
            phoenix_cutscene_screen_effect_us.f28 = 1.0f;
            phoenix_cutscene_screen_effect_us.f24 = m1 / m2;
        }
        *(vu0_v4 *)&phoenix_cutscene_screen_effect_us = *(vu0_v4 *)(a + 0x40);
        for (i = 0; i < 4; i++) {
            phoenix_cutscene_screen_effect_us.f20[i] = ((vu0_v4 *)a)[i];
        }
        if (b != 0) {
            if (b[0] <= phoenix_playing_scene_us.f34 && phoenix_playing_scene_us.f34 <= b[1]) {
                cutscene_screen_picture_save(phoenix_cutscene_screen_effect_us.f20, b);
                draw_callback2_add(cutscene_screen_picture_draw, 0);
                if (b[5] == 0) {
                    ok = 0;
                }
            }
        }
        if (c != 0 && d != 0) {
            cutscene_screen_noise_save(phoenix_cutscene_screen_effect_us.f20, c);
            draw_callback2_add(cutscene_screen_noise_draw_us, 0);
            if (phoenix_cutscene_screen_noise_full != 0) {
                ok = 0;
            }
        }
    } else {
        ok = 0;
    }
    if (ok != 0 && *(s32 *)(a + 0x58) >= 0) {
        phoenix_playing_scene_us.f50 = &phoenix_cutscene_screen_effect_us;
        for (j = 0; j < 4; j++) {
            s32 idx = ((s32 *)(a + 0x58))[j];
            if (idx >= 0) {
                phoenix_playing_scene_us.f50->f40[j] = phoenix_playing_scene_us.f1A0[idx];
            } else {
                phoenix_playing_scene_us.f50->f40[j] = 0;
            }
        }
    } else {
        phoenix_playing_scene_us.f50 = 0;
    }
}
/* localdecomp:end func_L03_0040DA90 */
