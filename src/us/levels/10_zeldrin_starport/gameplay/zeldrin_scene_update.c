#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L10_00407D40 (src/levels/10_zeldrin_starport/L10_00407D40.c) */
#include "vu0.h"

/* localdecomp:start func_L10_004048F0 */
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
extern PlayingScene cutscene_scene_us;
extern u8 *D_L10_002387F0[];
extern u8 D_L10_001D6AE0_004048F0[4];
extern u8 D_L10_001D6AE4_004048F0[4];
extern u8 D_L10_001D6AE8_004048F0[4];
extern s32 level_current_us;
__asm__(".extern D_L10_001D6AE0_004048F0, 4");
extern void cutscene_joint_scale_by_class(void);
extern void func_003A04A0(void *, s32);
extern void func_003A26D0(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_joint2_glow_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void func_L01_004210C0(void);
extern void scene_explosion_spawn(void *, f32, f32, f32);
extern s32 func_0037E1D8(s32);
extern u8 D_L10_001D6C58_004048F0[8];
extern u8 D_L10_001D6C98_004048F0[8];
extern u8 D_L10_001D6CC0_004048F0[8];
extern u8 *D_L10_001D6C50_004048F0;
extern f32 D_L10_001D6C2C_004048F0;
extern f32 screen_fade_level_starport_us;
__asm__(".extern D_L10_001D6C58_004048F0, 8");
__asm__(".extern D_L10_001D6C98_004048F0, 8");
__asm__(".extern D_L10_001D6CC0_004048F0, 8");
__asm__(".extern D_L10_001DECD0, 4");
extern void func_L03_0040E698(s32, s32);
extern void scene_moby_burst_spawn_us(s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void scene_spark_timeline(void *);
extern f32 func_0037E250(f32, f32);
extern void level_chunk_load(s32, s32);
extern void scene_moby_exhaust_emit(s32, s32, f32);
extern void func_L10_003E38B8(float);
extern void moby_group_share_lighting(void);
extern void func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Level init pass over the loaded mobys: flags class 0xE29, sets up class 0xD54, applies per-class
 * glow settings or draw callbacks; then, by cutscene mode 1 to 7 of the level, runs that mode's
 * per-frame effects and timers. */
void zeldrin_scene_update(void) {
    s32 i;
    u8 *o;
    s32 t;
    s32 i2;
    u8 **p;
    PlayingScene *g;
    V4_407D40 d;

    cutscene_joint_scale_by_class();
    for (i = 0; i < cutscene_scene_us.count; i++) {
        o = cutscene_scene_us.mobys[i];
        if (o != 0 && *(s16 *)(o + 0xAA) == 0xE29) {
            *(u16 *)(o + 0x34) |= 0x800;
        }
        if (*(s16 *)(o + 0xAA) == 0xD54) {
            o[0x63] = 0;
            for (i2 = 0; D_L10_002387F0[i2] != 0; i2++) {
                if (D_L10_002387F0[i2][0x63] != 0) {
                    D_L10_002387F0[i2][0x63] = 1;
                }
            }
            func_003A04A0(o, 0);
            draw_callback_add(func_003A26D0, o);
        }
        if (o == 0) {
            continue;
        }
        t = *(s16 *)(o + 0xAA);
        if (t == 0xFA0) {
            if (*(u8 **)(o + 0x68) != 0) {
                moby_colour_pulse(o, *(u8 **)(o + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.06108652800321579f);
            }
        } else if (t == 0x1DEE || t == 0x19BC) {
            moby_colour_pulse(o, D_L10_001D6AE0_004048F0, 0x80505080, 0x80404038, 0.03199770301580429f);
        } else if (t == 0x1977) {
            moby_colour_pulse(o, D_L10_001D6AE4_004048F0, 0x8080AAAA, 0x80464646, 0.03781547024846077f);
        } else if (t == 0x1766) {
            moby_colour_pulse(o, D_L10_001D6AE8_004048F0, 0x80AAAAFF, 0x80646496, 0.11053752899169922f);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, o);
        }
    }
    if (level_current_us == 0xA) {
        g = &cutscene_scene_us;
        if (g->mode == 1) {
            func_L03_0040E698(0x1BE, 0x29E);
        } else if (g->mode == 2) {
            func_L01_004210C0();
            if (g->timer == 0xE1A) {
                qzero(&d);
                d.z += 2.0f;
                scene_moby_burst_spawn_us(3, &d, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, 0x80204080, 1.0f, 1.0f);
            } else if (g->timer == 0xC9E) {
                qzero(&d);
                d.z += 1.0f;
                scene_moby_burst_spawn_us(4, &d, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, 0x80204080, 1.0f, 1.0f);
            }
            D_L10_001D6C50_004048F0 = D_L10_001D6C58_004048F0;
            scene_spark_timeline(D_L10_001D6C98_004048F0);
        } else if (g->mode == 3) {
            if ((g->timer % 50 == 0 && func_0037E1D8(2) == 0) || g->timer == 0x1E || g->timer == 0x113 || g->timer == 0x1C2) {
                *(u128_t_407D40 *)&d = 0;
                d.x = 20.0f;
                d.z = 2.0f;
                scene_explosion_spawn(&d, 15.0f, 0.1f, func_0037E250(2.0f, 5.0f));
            }
        } else if (g->mode == 5) {
            f32 f;
            if (g->timer == 1) {
                level_chunk_load(2, 0);
            }
            f = 1.0f;
            if (g->timer >= 0x29E) {
                f = 0.8f;
            }
            scene_moby_exhaust_emit(0, 1, f);
        } else if (g->mode == 6) {
            func_L10_003E38B8(4096.0f);
            if (g->timer == 0xF) {
                d = *(V4_407D40 *)(g->mobys[0] + 0x10);
                func_L01_0032FE90(&d, 0, 0, 0, 0, 5, 0, 0, 3.0f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            if (g->timer >= 0x64) {
                if (g->timer == 0x64) {
                    D_L10_001D6C2C_004048F0 = 9999.0f;
                }
                scene_moby_exhaust_emit(0, 1, 1.0f);
            }
            if (cutscene_scene_us.timer >= 0x1CC) {
                screen_fade_level_starport_us = (f32)(cutscene_scene_us.timer - 0x1CC) / 240.0f;
            }
        } else if (g->mode == 7) {
            moby_group_share_lighting();
            D_L10_001D6C50_004048F0 = D_L10_001D6C58_004048F0;
            scene_spark_timeline(D_L10_001D6CC0_004048F0);
        }
    }
}
/* localdecomp:end func_L10_004048F0 */
