#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"

/*
 * NTSC-U version of `holostar_scene_update`. Constants changed from PAL to NTSC-U: 0.0733038 ->
 * 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538.
 */
/* localdecomp:start func_L13_00402320 */
extern CutscenePlayback playing_scene_holostar_us;
extern u8 *D_L13_00238B70[];
extern s32 level_current_us;
__asm__(".extern D_L13_001D6A90_00402320, 4");
extern f32 D_L13_001D6A90_00402320;
extern f32 D_L13_001D6A94_00402320;
extern f32 D_L13_001D6A98_00402320;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(void *, s32);
extern void func_003A26D0(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void sequence_span_set_at_frame_us(s32 arg0, s32 arg1);

/* Per-frame hook of the playing cutscene: applies the class joint scales, updates and draws the
   player's ship, pulses the color of some classes and queues glow callbacks for others. On level
   13, scene mode 1 also calls `sequence_span_set_at_frame` for the span between frames 0x712 and
   0x788. */
void holostar_scene_update_us(void)
{
    s32 i;
    struct Moby *m;
    s16 id;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < playing_scene_holostar_us.actor_count; i++) {
        m = playing_scene_holostar_us.actors[i];
        if (m != 0 && m->oclass == 0xE29) {
            m->mode_flags |= 0x800;
        }
        if (m->oclass == 0xD54) {
            m->metal_dist = 0;
            for (j = 0; D_L13_00238B70[j] != 0; j++) {
                if (D_L13_00238B70[j][0x63] != 0) {
                    D_L13_00238B70[j][0x63] = 1;
                }
            }
            update_ship_moby_us(m, 0);
            draw_callback_add(func_003A26D0, m);
        }
        if (m != 0) {
            id = m->oclass;
            if (id == 0xFA0) {
                if (m->pvar != 0) {
                    moby_colour_pulse(m, (u8 *)m->pvar + 0xC, 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
                }
            } else if (id == 0x1DEE || id == 0x19BC) {
                moby_colour_pulse(m, &D_L13_001D6A90_00402320, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x1977) {
                moby_colour_pulse(m, &D_L13_001D6A94_00402320, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x1766) {
                moby_colour_pulse(m, &D_L13_001D6A98_00402320, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x195B || id == 0x1B58 || id == 0x195C || id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, m);
            }
        }
    }
    if (level_current_us == 0xD && playing_scene_holostar_us.slot == 1) {
        sequence_span_set_at_frame_us(0x712, 0x788);
    }
}
/* localdecomp:end func_L13_00402320 */
