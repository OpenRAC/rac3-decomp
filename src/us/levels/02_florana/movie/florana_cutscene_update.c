#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_003FCAE8 (src/levels/02_florana/L02_003FCAE8.c): 0.0733038 -> 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538; 1197 -> 1437; 0.01 -> 0.00833333; 67 -> 80; 717 -> 860 */
#include "vu0.h"

/* localdecomp:start func_L02_003F9890 */
typedef struct { u8 p0[0x30]; s32 f30; s32 f34; u8 p38[0xC]; s16 count; u8 p46[0x2A]; s32 f70; s32 f74; s32 f78; u8 p7C[0x124]; u8 *mobys[3]; u8 *f1AC; } FloranaCutsceneSceneUs;
extern FloranaCutsceneSceneUs cutscene_scene_florana_us;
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
extern void func_003A04A0(u8 *, s32);
extern void func_003A26D0(void);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(u8 *, f32 *, s32, s32, f32);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void moby_frame_rotation_matrix(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void func_003BF6A8(void *, f32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Level init pass over the loaded mobys: flags class 0xE29, sets up class 0xD54, applies per-class
 * glow settings or draw callbacks; in one level case also spawns smoke puffs and sets three colour
 * bytes. */
void florana_cutscene_update_us(void) {
    s32 i;
    u8 *m;
    s32 j;
    s16 t;

    cutscene_joint_scale_by_class();
    for (i = 0; i < cutscene_scene_florana_us.count; i++) {
        m = cutscene_scene_florana_us.mobys[i];
        if (m != 0 && *(s16 *)(m + 0xAA) == 0xE29) *(u16 *)(m + 0x34) |= 0x800;
        if (*(s16 *)(m + 0xAA) == 0xD54) {
            m[0x63] = 0;
            for (j = 0; D_L02_00237D30[j] != 0; j++) {
                if (D_L02_00237D30[j][0x63] != 0) D_L02_00237D30[j][0x63] = 1;
            }
            func_003A04A0(m, 0);
            draw_callback_add(func_003A26D0, m);
        }
        if (m == 0) continue;
        t = *(s16 *)(m + 0xAA);
        if (t == 0xFA0) {
            if (*(u8 **)(m + 0x68) != 0) {
                moby_colour_pulse(m, (f32 *)(*(u8 **)(m + 0x68) + 0xC), 0x80AAAAD2, 0x80396464, 0.061086528f);
            }
        } else if (t == 0x1DEE || t == 0x19BC) {
            moby_colour_pulse(m, &D_L02_001D6A90_003F9890, 0x80505080, 0x80404038, 0.031997703f);
        } else if (t == 0x1977) {
            moby_colour_pulse(m, &D_L02_001D6A94_003F9890, 0x8080AAAA, 0x80464646, 0.0378154702f);
        } else if (t == 0x1766) {
            moby_colour_pulse(m, &D_L02_001D6A98_003F9890, 0x80AAAAFF, 0x80646496, 0.110537529f);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, m);
        }
    }
    if (level_current_us == 2) {
        FloranaCutsceneSceneUs *g = &cutscene_scene_florana_us;
        if (g->f30 == 1) {
            if (g->f34 == 0x59D) {
                vu0_v4 v, off, dir[3];
                u8 *h = g->mobys[0];
                moby_frame_rotation_matrix(h, dir);
                func_003886E8(&off, dir, 0.2f);
                vec_add_ab(&off, h + 0x10, &off);
                off.z += 1.1f;
                for (j = 0x18; j >= 0; j--) {
                    qzero(&v);
                    func_003BF6A8(&v, 0.00833333377f);
                    particle_spawn_smoke_puff(&off, &v, 0xC0507080, 0x253040, 0x50, 0x1E, 0x32, 0);
                }
            }
            return;
        } else if (g->f30 == 2) {
            if (g->f34 != 0x35C) return;
        } else if (g->f30 == 3) {
            if (g->f34 != 1) return;
        } else {
            return;
        }
        fog_red_florana_us = 0x9F;
        g->f70 = 0x9F;
        fog_green_florana_us = 0xAA;
        g->f74 = 0xAA;
        fog_blue_florana_us = 0x77;
        g->f78 = 0x77;
    }
}
/* localdecomp:end func_L02_003F9890 */
