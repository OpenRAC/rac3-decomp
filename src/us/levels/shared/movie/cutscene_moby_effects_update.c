#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/movie_types.h"

/*
 * NTSC-U version of `cutscene_moby_effects_update`. Constants changed from PAL to NTSC-U:
 * 0.0733038 -> 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538.
 */
/* localdecomp:start func_L06_00405228 */

extern CutsceneSceneMobys D_L06_001E5A40_00405228;
extern u8 *D_L06_002380B0_00405228[];
extern f32 D_L06_001D6A90_00405228;
__asm__(".extern D_L06_001D6A90_00405228, 4");
extern f32 D_L06_001D6A94_00405228;
__asm__(".extern D_L06_001D6A94_00405228, 16");
extern f32 D_L06_001D6A98_00405228;
__asm__(".extern D_L06_001D6A98_00405228, 16");
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(void *, s32);
extern void func_003A26D0(void *);
extern void draw_callback_add(void *, void *);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Per-frame special cases for the mobys of the playing cutscene: flags and draw settings by
   class, pulsing colors, and extra draw callbacks. */
void cutscene_moby_effects_update_us(void) {
    s32 i;
    struct Moby *m;
    s16 id;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < D_L06_001E5A40_00405228.count; i++) {
        m = D_L06_001E5A40_00405228.mobys[i];
        if (m != 0 && m->oclass == 0xE29) {
            m->mode_flags |= 0x800;
        }
        if (m->oclass == 0xD54) {
            m->metal_dist = 0;
            for (j = 0; D_L06_002380B0_00405228[j] != 0; j++) {
                if (D_L06_002380B0_00405228[j][0x63] != 0) {
                    D_L06_002380B0_00405228[j][0x63] = 1;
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
                moby_colour_pulse(m, &D_L06_001D6A90_00405228, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x1977) {
                moby_colour_pulse(m, &D_L06_001D6A94_00405228, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x1766) {
                moby_colour_pulse(m, &D_L06_001D6A98_00405228, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x195B || id == 0x1B58 || id == 0x195C || id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, m);
            }
        }
    }
}
/* localdecomp:end func_L06_00405228 */
