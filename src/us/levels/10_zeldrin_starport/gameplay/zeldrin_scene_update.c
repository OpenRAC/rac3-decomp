#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L10_004048F0 */
extern CutscenePlayback cutscene_scene_us;
extern u8 *D_L10_002387F0[];
extern u8 D_L10_001D6AE0_004048F0[4];
extern u8 D_L10_001D6AE4_004048F0[4];
extern u8 D_L10_001D6AE8_004048F0[4];
extern s32 level_current_us;
__asm__(".extern D_L10_001D6AE0_004048F0, 4");
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(void *, s32);
extern void func_003A26D0(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_joint2_glow_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void cutscene_seed_random_on_frame_1(void);
extern void scene_explosion_spawn(void *, f32, f32, f32);
extern s32 rand_below_us(s32);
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
extern void sequence_span_set_at_frame_us(s32, s32);
extern void scene_moby_burst_spawn_us(s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void scene_spark_timeline_us(void *);
extern f32 rand_range_us(f32, f32);
extern void level_chunk_load(s32, s32);
extern void scene_moby_exhaust_emit(s32, s32, f32);
extern void gfx_set_clamped_view_distance(float);
extern void moby_group_share_lighting(void);
extern void explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Level init pass over the loaded mobys: flags class 0xE29, sets up class 0xD54, applies per-class
 * glow settings or draw callbacks; then, by cutscene mode 1 to 7 of the level, runs that mode's
 * per-frame effects and timers. */
void zeldrin_scene_update_us(void) {
    s32 i;
    struct Moby *o;
    s32 t;
    s32 i2;
    u8 **p;
    CutscenePlayback *g;
    vu0_v4 d;

    cutscene_joint_scale_by_class();
    for (i = 0; i < cutscene_scene_us.actor_count; i++) {
        o = cutscene_scene_us.actors[i];
        if (o != 0 && o->oclass == 0xE29) {
            o->mode_flags |= 0x800;
        }
        if (o->oclass == 0xD54) {
            o->metal_dist = 0;
            for (i2 = 0; D_L10_002387F0[i2] != 0; i2++) {
                if (D_L10_002387F0[i2][0x63] != 0) {
                    D_L10_002387F0[i2][0x63] = 1;
                }
            }
            update_ship_moby_us(o, 0);
            draw_callback_add(func_003A26D0, o);
        }
        if (o == 0) {
            continue;
        }
        t = o->oclass;
        if (t == 0xFA0) {
            if (o->pvar != 0) {
                moby_colour_pulse(o, (u8 *)o->pvar + 0xC, 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
            }
        } else if (t == 0x1DEE || t == 0x19BC) {
            moby_colour_pulse(o, D_L10_001D6AE0_004048F0, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1977) {
            moby_colour_pulse(o, D_L10_001D6AE4_004048F0, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1766) {
            moby_colour_pulse(o, D_L10_001D6AE8_004048F0, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, o);
        }
    }
    if (level_current_us == 0xA) {
        g = &cutscene_scene_us;
        if (g->slot == 1) {
            sequence_span_set_at_frame_us(0x1BE, 0x29E);
        } else if (g->slot == 2) {
            cutscene_seed_random_on_frame_1();
            if (g->frame == 0xE1A) {
                qzero(&d);
                d.z += 2.0f;
                scene_moby_burst_spawn_us(3, &d, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, 0x80204080, 1.0f, 1.0f);
            } else if (g->frame == 0xC9E) {
                qzero(&d);
                d.z += 1.0f;
                scene_moby_burst_spawn_us(4, &d, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, 0x80204080, 1.0f, 1.0f);
            }
            D_L10_001D6C50_004048F0 = D_L10_001D6C58_004048F0;
            scene_spark_timeline_us(D_L10_001D6C98_004048F0);
        } else if (g->slot == 3) {
            if ((g->frame % 50 == 0 && rand_below_us(2) == 0) || g->frame == 0x1E || g->frame == 0x113 || g->frame == 0x1C2) {
                *(vu0_q *)&d = 0;
                d.x = 20.0f;
                d.z = 2.0f;
                scene_explosion_spawn(&d, 15.0f, 0.1f, rand_range_us(2.0f, 5.0f));
            }
        } else if (g->slot == 5) {
            f32 f;
            if (g->frame == 1) {
                level_chunk_load(2, 0);
            }
            f = 1.0f;
            if (g->frame >= 0x29E) {
                f = 0.8f;
            }
            scene_moby_exhaust_emit(0, 1, f);
        } else if (g->slot == 6) {
            gfx_set_clamped_view_distance(4096.0f);
            if (g->frame == 0xF) {
                d = ((struct Moby *)g->actors[0])->position;
                explosion_spawn_us(&d, 0, 0, 0, 0, 5, 0, 0, 3.0f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            if (g->frame >= 0x64) {
                if (g->frame == 0x64) {
                    D_L10_001D6C2C_004048F0 = 9999.0f;
                }
                scene_moby_exhaust_emit(0, 1, 1.0f);
            }
            if (cutscene_scene_us.frame >= 0x1CC) {
                screen_fade_level_starport_us = (f32)(cutscene_scene_us.frame - 0x1CC) / 240.0f;
            }
        } else if (g->slot == 7) {
            moby_group_share_lighting();
            D_L10_001D6C50_004048F0 = D_L10_001D6C58_004048F0;
            scene_spark_timeline_us(D_L10_001D6CC0_004048F0);
        }
    }
}
/* localdecomp:end func_L10_004048F0 */
