#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `florana_cutscene_update`. Constants changed from PAL to NTSC-U: 0.0733038 ->
 * 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538; 1197 -> 1437;
 * 0.01 -> 0.00833333; 67 -> 80; 717 -> 860.
 */
#include "vu0.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L02_003F9890 */
extern CutscenePlayback cutscene_scene_florana_us;
extern u8 *D_L02_00237D30[];
__asm__(".extern D_L02_001D6A90_003F9890, 4");
extern f32 D_L02_001D6A90_003F9890;
extern f32 D_L02_001D6A94_003F9890;
extern f32 D_L02_001D6A98_003F9890;
extern s32 level_current_us;
extern u8 fog_red_florana_us;
extern u8 fog_green_florana_us;
extern u8 fog_blue_florana_us;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(struct Moby *, s32);
extern void func_003A26D0(void);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(struct Moby *, f32 *, s32, s32, f32);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void moby_frame_rotation_matrix(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Level init pass over the loaded mobys: flags class 0xE29, sets up class 0xD54, applies per-class
 * glow settings or draw callbacks; in one level case also spawns smoke puffs and sets three colour
 * bytes. */
void florana_cutscene_update_us(void) {
    s32 i;
    struct Moby *m;
    s32 j;
    s16 t;

    cutscene_joint_scale_by_class();
    for (i = 0; i < cutscene_scene_florana_us.actor_count; i++) {
        m = cutscene_scene_florana_us.actors[i];
        if (m != 0 && m->oclass == 0xE29) m->mode_flags |= 0x800;
        if (m->oclass == 0xD54) {
            m->metal_dist = 0;
            for (j = 0; D_L02_00237D30[j] != 0; j++) {
                if (D_L02_00237D30[j][0x63] != 0) D_L02_00237D30[j][0x63] = 1;
            }
            update_ship_moby_us(m, 0);
            draw_callback_add(func_003A26D0, m);
        }
        if (m == 0) continue;
        t = m->oclass;
        if (t == 0xFA0) {
            if (m->pvar != 0) {
                moby_colour_pulse(m, (f32 *)((u8 *)m->pvar + 0xC), 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
            }
        } else if (t == 0x1DEE || t == 0x19BC) {
            moby_colour_pulse(m, &D_L02_001D6A90_003F9890, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1977) {
            moby_colour_pulse(m, &D_L02_001D6A94_003F9890, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1766) {
            moby_colour_pulse(m, &D_L02_001D6A98_003F9890, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, m);
        }
    }
    if (level_current_us == 2) {
        CutscenePlayback *g = &cutscene_scene_florana_us;
        if (g->slot == 1) {
            if (g->frame == 0x59D) {
                vu0_v4 v, off, dir[3];
                u8 *h = g->actors[0];
                moby_frame_rotation_matrix(h, dir);
                vec_scale_us(&off, dir, 0.2f);
                vec_add_ab(&off, h + 0x10, &off);
                off.z += 1.1f;
                for (j = 0x18; j >= 0; j--) {
                    qzero(&v);
                    vec_jitter_us(&v, 0.00833333377f);
                    particle_spawn_smoke_puff(&off, &v, 0xC0507080, 0x253040, 0x50, 0x1E, 0x32, 0);
                }
            }
            return;
        } else if (g->slot == 2) {
            if (g->frame != 0x35C) return;
        } else if (g->slot == 3) {
            if (g->frame != 1) return;
        } else {
            return;
        }
        fog_red_florana_us = 0x9F;
        g->scene_fog_red = 0x9F;
        fog_green_florana_us = 0xAA;
        g->scene_fog_green = 0xAA;
        fog_blue_florana_us = 0x77;
        g->scene_fog_blue = 0x77;
    }
}
/* localdecomp:end func_L02_003F9890 */
