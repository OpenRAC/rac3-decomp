#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L10_00407D40 */
typedef int u128_t_407D40 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_407D40;
typedef struct {
    u8 pad0[0x30];
    s32 mode;
    s32 timer;
    u8 pad38[0xC];
    s16 count;
    u8 pad46[0x1A0 - 0x46];
    u8 *mobys[1];
} PlayingScene;
extern PlayingScene cutscene_scene;
extern u8 *D_L10_00238770[];
extern u8 zeldrin_pulse_phase_class_1dee[4];
extern u8 zeldrin_pulse_phase_class_1977[4];
extern u8 zeldrin_pulse_phase_class_1766[4];
extern s32 level_current;
extern u8 rilgar_camera_position[];
__asm__(".extern D_L10_001D6AE0, 4");
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(void *, s32);
extern void draw_ship_glass(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_joint2_glow_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void func_L01_00423DF0(void);
extern void scene_explosion_spawn(void *, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern u8 D_L10_001D6C58[8];
extern u8 zeldrin_spark_timeline_scene2[8];
extern u8 zeldrin_spark_timeline_scene7[8];
extern u8 *scene_arc_curve_params_zeldrin;
extern f32 exhaust_trail_restart_marker;
extern f32 screen_fade_level;
__asm__(".extern D_L10_001D6C58, 8");
__asm__(".extern D_L10_001D6C98, 8");
__asm__(".extern D_L10_001D6CC0, 8");
__asm__(".extern D_L10_001DEC50, 4");
extern void func_L03_00411778(s32, s32);
extern void scene_moby_burst_spawn(s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void scene_spark_timeline(void *);
extern f32 rand_range(f32, f32);
extern void level_chunk_load(s32, s32);
extern void scene_moby_exhaust_emit(s32, s32, f32);
extern void func_L10_003E5E68(float);
extern void moby_group_share_lighting(void);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Level 10's per-frame scene hook: fixes up and draws effects for particular classes among the
   playing scene's mobys, then, in level 10, runs the timed effects of the scene selected by the
   mode word (explosions, sparks, exhaust trails) according to its frame counter. */
void zeldrin_scene_update(void) {
    s32 i;
    u8 *moby;
    s32 class_id;
    s32 i2;
    u8 **p;
    PlayingScene *scene;
    V4_407D40 d;

    cutscene_joint_scale_by_class();
    for (i = 0; i < cutscene_scene.count; i++) {
        moby = cutscene_scene.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (i2 = 0; D_L10_00238770[i2] != 0; i2++) {
                if (D_L10_00238770[i2][0x63] != 0) {
                    D_L10_00238770[i2][0x63] = 1;
                }
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby == 0) {
            continue;
        }
        class_id = *(s16 *)(moby + 0xAA);
        if (class_id == 0xFA0) {
            if (*(u8 **)(moby + 0x68) != 0) {
                moby_colour_pulse(moby, *(u8 **)(moby + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.073303834f);
            }
        } else if (class_id == 0x1DEE || class_id == 0x19BC) {
            moby_colour_pulse(moby, zeldrin_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
        } else if (class_id == 0x1977) {
            moby_colour_pulse(moby, zeldrin_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (class_id == 0x1766) {
            moby_colour_pulse(moby, zeldrin_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, moby);
        }
    }
    if (level_current == 0xA) {
        scene = &cutscene_scene;
        if (scene->mode == 1) {
            func_L03_00411778(0x1BE, 0x29E);
        } else if (scene->mode == 2) {
            func_L01_00423DF0();
            if (scene->timer == 0xBBF) {
                qzero(&d);
                d.z += 2.0f;
                scene_moby_burst_spawn(3, &d, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, 0x80204080, 1.0f, 1.0f);
            } else if (scene->timer == 0xA82) {
                qzero(&d);
                d.z += 1.0f;
                scene_moby_burst_spawn(4, &d, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, 0x80204080, 1.0f, 1.0f);
            }
            scene_arc_curve_params_zeldrin = D_L10_001D6C58;
            scene_spark_timeline(zeldrin_spark_timeline_scene2);
        } else if (scene->mode == 3) {
            if ((scene->timer % 50 == 0 && rand_below(2) == 0) || scene->timer == 0x19 || scene->timer == 0xE5 || scene->timer == 0x177) {
                *(u128_t_407D40 *)&d = 0;
                d.x = 20.0f;
                d.z = 2.0f;
                scene_explosion_spawn(&d, 15.0f, 0.1f, rand_range(2.0f, 5.0f));
            }
        } else if (scene->mode == 5) {
            f32 f;
            if (scene->timer == 1) {
                level_chunk_load(2, 0);
            }
            f = 1.0f;
            if (scene->timer >= 0x22E) {
                f = 0.8f;
            }
            scene_moby_exhaust_emit(0, 1, f);
        } else if (scene->mode == 6) {
            func_L10_003E5E68(4096.0f);
            if (scene->timer == 0xC) {
                d = *(V4_407D40 *)(scene->mobys[0] + 0x10);
                explosion_spawn(&d, 0, 0, 0, 0, 5, 0, 0, 3.0f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            if (scene->timer >= 0x53) {
                if (scene->timer == 0x53) {
                    exhaust_trail_restart_marker = 9999.0f;
                }
                scene_moby_exhaust_emit(0, 1, 1.0f);
            }
            if (cutscene_scene.timer >= 0x17F) {
                screen_fade_level = (f32)(cutscene_scene.timer - 0x17F) / 200.0f;
            }
        } else if (scene->mode == 7) {
            moby_group_share_lighting();
            scene_arc_curve_params_zeldrin = D_L10_001D6C58;
            scene_spark_timeline(zeldrin_spark_timeline_scene7);
        }
    }
}
/* localdecomp:end func_L10_00407D40 */
