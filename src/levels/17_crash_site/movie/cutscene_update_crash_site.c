#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_17.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L17_003FF6B8 */
typedef struct { u8 p0[0x30]; s32 scene_num; s32 scene_frame; u8 p38[0xC]; s16 moby_count; u8 p46[0x15A]; u8 *mobys[3]; u8 *f1AC; } CrashSiteSceneViewUs;
extern CrashSiteSceneViewUs playing_scene;
extern u8 *ship_part_mobys_crash_site[];
__asm__(".extern D_L17_001D6A90, 4");
extern f32 scene_pulse_phase_class_1dee;
extern f32 scene_pulse_phase_class_1977;
extern f32 scene_pulse_phase_class_1766;
extern s32 level_current;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(u8 *, s32);
extern void draw_ship_glass(void);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(u8 *, f32 *, s32, s32, f32);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void moby_joint_smoke_emit(u8 *, s32);

/* Per-frame update of the level 17 cutscenes: applies class-specific fix-ups to the playing
   scene's mobys (hidden parts, color pulses, draw callbacks) and, early in scene 2, adds smoke
   puffs to one of them. */
void cutscene_update_crash_site(void) {
    s32 i;
    u8 *moby;
    s32 j;
    s16 class_id;

    cutscene_joint_scale_by_class();
    for (i = 0; i < playing_scene.moby_count; i++) {
        moby = playing_scene.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) *(u16 *)(moby + 0x34) |= 0x800;
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; ship_part_mobys_crash_site[j] != 0; j++) {
                if (ship_part_mobys_crash_site[j][0x63] != 0) ship_part_mobys_crash_site[j][0x63] = 1;
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby == 0) continue;
        class_id = *(s16 *)(moby + 0xAA);
        if (class_id == 0xFA0) {
            if (*(u8 **)(moby + 0x68) != 0) {
                moby_colour_pulse(moby, (f32 *)(*(u8 **)(moby + 0x68) + 0xC), 0x80AAAAD2, 0x80396464, 0.07330383f);
            }
        } else if (class_id == 0x1DEE || class_id == 0x19BC) {
            moby_colour_pulse(moby, &scene_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
        } else if (class_id == 0x1977) {
            moby_colour_pulse(moby, &scene_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (class_id == 0x1766) {
            moby_colour_pulse(moby, &scene_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, moby);
        }
    }
    if (level_current == 0x11 && playing_scene.scene_num == 2 && playing_scene.scene_frame < 0x43C) {
        moby = playing_scene.f1AC;
        if (moby != 0) {
            moby_joint_smoke_emit(moby, 0);
            moby_joint_smoke_emit(moby, 1);
        }
    }
}
/* localdecomp:end func_L17_003FF6B8 */
