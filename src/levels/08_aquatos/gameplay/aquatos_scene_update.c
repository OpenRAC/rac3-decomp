#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_moby.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L08_00407380 */
extern CutscenePlayback aquatos_playing_scene;
extern u8 *D_L08_002386F0[];
extern u8 aquatos_pulse_phase_class_1dee[4];
extern u8 aquatos_pulse_phase_class_1977[4];
extern u8 aquatos_pulse_phase_class_1766[4];
__asm__(".extern D_L08_001D6A90, 4");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(void *, s32);
extern void draw_ship_glass(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_joint2_glow_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void scene_moby_burst_spawn(s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32);

/* from `zeldrin_scene_update` (the same code in level 10) */
void aquatos_scene_update(void) {
    s32 i;
    struct Moby *moby;
    s32 class_id;
    s32 j;
    vu0_v4 offset;

    cutscene_joint_scale_by_class();
    for (i = 0; i < aquatos_playing_scene.actor_count; i++) {
        moby = aquatos_playing_scene.actors[i];
        if (moby != 0 && moby->oclass == 0xE29) {
            moby->mode_flags |= 0x800;
        }
        if (moby->oclass == 0xD54) {
            moby->metal_dist = 0;
            for (j = 0; D_L08_002386F0[j] != 0; j++) {
                if (D_L08_002386F0[j][0x63] != 0) {
                    D_L08_002386F0[j][0x63] = 1;
                }
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby == 0) {
            continue;
        }
        class_id = moby->oclass;
        if (class_id == 0xFA0) {
            if (moby->pvar != 0) {
                moby_colour_pulse(moby, (u8 *)moby->pvar + 0xC, 0x80AAAAD2, 0x80396464, 0.073303834f);
            }
        } else if (class_id == 0x1DEE || class_id == 0x19BC) {
            moby_colour_pulse(moby, aquatos_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
        } else if (class_id == 0x1977) {
            moby_colour_pulse(moby, aquatos_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (class_id == 0x1766) {
            moby_colour_pulse(moby, aquatos_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, moby);
        }
    }
    if (level_current == 8) {
        if (aquatos_playing_scene.slot == 1 && aquatos_playing_scene.frame == 0x2C2) {
            *(vu0_q *)&offset = 0;
            offset.x = -0.6f;
            offset.z = -1.0f;
            scene_moby_burst_spawn(2, &offset, 0xF, 5, 0x64, 0x32, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
        }
    }
}
/* localdecomp:end func_L08_00407380 */
