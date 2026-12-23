#include "common.h"
#include "names/levels/data_06.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L06_00407DD0 */
typedef struct {
    u8 pad0[0x44];
    s16 count;
    u8 pad46[0x1A0 - 0x46];
    u8 *mobys[1];
} CutsceneSceneMobys;

extern CutsceneSceneMobys playing_scene_record_l06;
extern u8 *D_L06_002380B0[];
extern f32 cutscene_pulse_phase_class_1dee;
__asm__(".extern D_L06_001D6A90, 4");
extern f32 cutscene_pulse_phase_class_1977;
__asm__(".extern D_L06_001D6A94, 16");
extern f32 cutscene_pulse_phase_class_1766;
__asm__(".extern D_L06_001D6A98, 16");
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(void *, s32);
extern void draw_ship_glass(void *);
extern void draw_callback_add(void *, void *);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Per-frame special cases for the mobys of the playing cutscene: flags and draw settings by
   class, pulsing colors, and extra draw callbacks. */
void cutscene_moby_effects_update(void) {
    s32 i;
    u8 *moby;
    s16 class_id;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < playing_scene_record_l06.count; i++) {
        moby = playing_scene_record_l06.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L06_002380B0[j] != 0; j++) {
                if (D_L06_002380B0[j][0x63] != 0) {
                    D_L06_002380B0[j][0x63] = 1;
                }
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby != 0) {
            class_id = *(s16 *)(moby + 0xAA);
            if (class_id == 0xFA0) {
                if (*(u8 **)(moby + 0x68) != 0) {
                    moby_colour_pulse(moby, *(u8 **)(moby + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.073303834f);
                }
            } else if (class_id == 0x1DEE || class_id == 0x19BC) {
                moby_colour_pulse(moby, &cutscene_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
            } else if (class_id == 0x1977) {
                moby_colour_pulse(moby, &cutscene_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (class_id == 0x1766) {
                moby_colour_pulse(moby, &cutscene_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, moby);
            }
        }
    }
}
/* localdecomp:end func_L06_00407DD0 */

LINKER_REMNANT("asm/levels", func_L06_004281F0);
