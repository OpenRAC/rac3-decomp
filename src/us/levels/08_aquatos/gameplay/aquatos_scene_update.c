#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L08_00404140 */
extern ZeldrinSceneUpdatePlayingScene D_L08_001E6080_00404140;
extern u8 *D_L08_002386F0_00404140[];
extern u8 D_L08_001D6A90_00404140[4];
extern u8 D_L08_001D6A94_00404140[4];
extern u8 D_L08_001D6A98_00404140[4];
__asm__(".extern D_L08_001D6A90_00404140, 4");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(void *, s32);
extern void func_003A26D0(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_joint2_glow_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void scene_moby_burst_spawn_us(s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32);

/* from `zeldrin_scene_update` (the same code in level 10) */
void aquatos_scene_update_us(void) {
    s32 i;
    struct Moby *o;
    s32 t;
    s32 i2;
    vu0_v4 d;

    cutscene_joint_scale_by_class();
    for (i = 0; i < D_L08_001E6080_00404140.count; i++) {
        o = D_L08_001E6080_00404140.mobys[i];
        if (o != 0 && o->oclass == 0xE29) {
            o->mode_flags |= 0x800;
        }
        if (o->oclass == 0xD54) {
            o->metal_dist = 0;
            for (i2 = 0; D_L08_002386F0_00404140[i2] != 0; i2++) {
                if (D_L08_002386F0_00404140[i2][0x63] != 0) {
                    D_L08_002386F0_00404140[i2][0x63] = 1;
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
            moby_colour_pulse(o, D_L08_001D6A90_00404140, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1977) {
            moby_colour_pulse(o, D_L08_001D6A94_00404140, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1766) {
            moby_colour_pulse(o, D_L08_001D6A98_00404140, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, o);
        }
    }
    if (level_current_us == 8) {
        if (D_L08_001E6080_00404140.mode == 1 && D_L08_001E6080_00404140.timer == 0x34F) {
            *(vu0_q *)&d = 0;
            d.x = -0.6f;
            d.z = -1.0f;
            scene_moby_burst_spawn_us(2, &d, 0xF, 5, 0x64, 0x32, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
        }
    }
}
/* localdecomp:end func_L08_00404140 */
