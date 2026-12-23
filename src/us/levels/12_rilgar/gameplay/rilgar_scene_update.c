#include "common.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L12_00425A50 (src/levels/12_rilgar/L12_00425A50.c): 0.0733038 -> 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538; 776 -> 931 */
/* localdecomp:start func_L12_00422B10 */
typedef int u128_t_425A50 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_425A50;
typedef struct {
    u8 pad0[0x30];
    s32 mode;
    s32 timer;
    u8 pad38[0xC];
    s16 count;
    u8 pad46[0x1A0 - 0x46];
    u8 *mobys[1];
} PlayingScene;
extern PlayingScene rilgar_playing_scene_us;
extern u8 *D_L12_0023AA30[];
extern u8 D_L12_001D6AE0_00422B10[4];
extern u8 D_L12_001D6AE4_00422B10[4];
extern u8 D_L12_001D6AE8_00422B10[4];
extern s32 level_current_us;
extern u8 rilgar_camera_position_us[];
__asm__(".extern D_L12_001D6AE0_00422B10, 4");
extern void cutscene_joint_scale_by_class(void);
extern void func_003A04A0(void *, s32);
extern void func_003A26D0(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_joint2_glow_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void func_L01_004210C0(void);
extern void scene_explosion_spawn(void *, f32, f32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_0037E1D8(s32);
extern void rilgar_scene_bolt_fire(u8 *, void *, void *, void *);

/* Runs once over the level's registered mobys (`rilgar_playing_scene_us`) and, by class, sets flag bits, adds
 * draw callbacks and calls `moby_colour_pulse` with per-class colours and sizes. */
void rilgar_scene_update_us(void) {
    s32 i;
    u8 *o;
    s32 t;
    s32 i2;
    u8 **p;
    PlayingScene *g;
    V4_425A50 a;
    V4_425A50 b;
    V4_425A50 c;
    V4_425A50 d;

    cutscene_joint_scale_by_class();
    for (i = 0; i < rilgar_playing_scene_us.count; i++) {
        o = rilgar_playing_scene_us.mobys[i];
        if (o != 0 && *(s16 *)(o + 0xAA) == 0xE29) {
            *(u16 *)(o + 0x34) |= 0x800;
        }
        if (*(s16 *)(o + 0xAA) == 0xD54) {
            o[0x63] = 0;
            for (i2 = 0; D_L12_0023AA30[i2] != 0; i2++) {
                if (D_L12_0023AA30[i2][0x63] != 0) {
                    D_L12_0023AA30[i2][0x63] = 1;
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
                moby_colour_pulse(o, *(u8 **)(o + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.061086528f);
            }
        } else if (t == 0x1DEE || t == 0x19BC) {
            moby_colour_pulse(o, D_L12_001D6AE0_00422B10, 0x80505080, 0x80404038, 0.031997703f);
        } else if (t == 0x1977) {
            moby_colour_pulse(o, D_L12_001D6AE4_00422B10, 0x8080AAAA, 0x80464646, 0.0378154702f);
        } else if (t == 0x1766) {
            moby_colour_pulse(o, D_L12_001D6AE8_00422B10, 0x80AAAAFF, 0x80646496, 0.110537529f);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, o);
        }
    }
    if (level_current_us == 0xC) {
        g = &rilgar_playing_scene_us;
        if (g->mode == 2) {
            for (i = 0; i < rilgar_playing_scene_us.count; i++) {
                *(s16 *)(rilgar_playing_scene_us.mobys[i] + 0xB4) = 1;
            }
        } else if (g->mode == 3 && g->timer < 0x3A3) {
            func_L01_004210C0();
            func_00388830(&a, rilgar_camera_position_us, 10.0f);
            if (func_0037E1D8(2) == 0) {
                func_00388830(&b, rilgar_camera_position_us + 0x10, -15.0f);
                func_00388830(&c, rilgar_camera_position_us + 0x10, -25.0f);
            } else {
                func_00388830(&b, rilgar_camera_position_us + 0x10, 15.0f);
                func_00388830(&c, rilgar_camera_position_us + 0x10, 25.0f);
            }
            if (func_0037E1D8(5) == 0) {
                rilgar_scene_bolt_fire(rilgar_playing_scene_us.mobys[0], &a, &b, &c);
            }
            if (rilgar_playing_scene_us.timer % 20 == 0 && func_0037E1D8(3) == 0) {
                *(u128_t_425A50 *)&d = 0;
                d.x = 18.0f;
                d.z = -2.0f;
                scene_explosion_spawn(&d, 8.0f, 0.5f, 2.0f);
            }
        }
    }
}
/* localdecomp:end func_L12_00422B10 */
