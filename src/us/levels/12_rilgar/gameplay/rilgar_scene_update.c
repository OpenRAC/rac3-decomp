#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/cutscene.h"

/*
 * NTSC-U version of `rilgar_scene_update`. Constants changed from PAL to NTSC-U: 0.0733038 ->
 * 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538; 776 -> 931.
 */
/* localdecomp:start func_L12_00422B10 */
extern CutscenePlayback rilgar_playing_scene_us;
extern u8 *D_L12_0023AA30[];
extern u8 D_L12_001D6AE0_00422B10[4];
extern u8 D_L12_001D6AE4_00422B10[4];
extern u8 D_L12_001D6AE8_00422B10[4];
extern s32 level_current_us;
extern u8 rilgar_camera_position_us[];
__asm__(".extern D_L12_001D6AE0_00422B10, 4");
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(void *, s32);
extern void func_003A26D0(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_joint2_glow_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void cutscene_seed_random_on_frame_1(void);
extern void scene_explosion_spawn(void *, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern void rilgar_scene_bolt_fire(u8 *, void *, void *, void *);

/* Runs once over the level's registered mobys (`rilgar_playing_scene_us`) and, by class, sets flag bits, adds
 * draw callbacks and calls `moby_colour_pulse` with per-class colours and sizes. */
void rilgar_scene_update_us(void) {
    s32 i;
    struct Moby *o;
    s32 t;
    s32 i2;
    u8 **p;
    CutscenePlayback *g;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;

    cutscene_joint_scale_by_class();
    for (i = 0; i < rilgar_playing_scene_us.actor_count; i++) {
        o = rilgar_playing_scene_us.actors[i];
        if (o != 0 && o->oclass == 0xE29) {
            o->mode_flags |= 0x800;
        }
        if (o->oclass == 0xD54) {
            o->metal_dist = 0;
            for (i2 = 0; D_L12_0023AA30[i2] != 0; i2++) {
                if (D_L12_0023AA30[i2][0x63] != 0) {
                    D_L12_0023AA30[i2][0x63] = 1;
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
            moby_colour_pulse(o, D_L12_001D6AE0_00422B10, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1977) {
            moby_colour_pulse(o, D_L12_001D6AE4_00422B10, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1766) {
            moby_colour_pulse(o, D_L12_001D6AE8_00422B10, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, o);
        }
    }
    if (level_current_us == 0xC) {
        g = &rilgar_playing_scene_us;
        if (g->slot == 2) {
            for (i = 0; i < rilgar_playing_scene_us.actor_count; i++) {
                ((struct Moby *)rilgar_playing_scene_us.actors[i])->bolts = 1;
            }
        } else if (g->slot == 3 && g->frame < 0x3A3) {
            cutscene_seed_random_on_frame_1();
            vec_set_length_us(&a, rilgar_camera_position_us, 10.0f);
            if (rand_below_us(2) == 0) {
                vec_set_length_us(&b, rilgar_camera_position_us + 0x10, -15.0f);
                vec_set_length_us(&c, rilgar_camera_position_us + 0x10, -25.0f);
            } else {
                vec_set_length_us(&b, rilgar_camera_position_us + 0x10, 15.0f);
                vec_set_length_us(&c, rilgar_camera_position_us + 0x10, 25.0f);
            }
            if (rand_below_us(5) == 0) {
                rilgar_scene_bolt_fire(rilgar_playing_scene_us.actors[0], &a, &b, &c);
            }
            if (rilgar_playing_scene_us.frame % 20 == 0 && rand_below_us(3) == 0) {
                *(vu0_q *)&d = 0;
                d.x = 18.0f;
                d.z = -2.0f;
                scene_explosion_spawn(&d, 8.0f, 0.5f, 2.0f);
            }
        }
    }
}
/* localdecomp:end func_L12_00422B10 */
