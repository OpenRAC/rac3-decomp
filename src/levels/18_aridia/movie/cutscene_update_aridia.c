#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L18_00436E90 */
typedef struct { u8 p0[0x34]; u16 mode_flags; u8 p36[0x2D]; u8 b63; u8 p64[4]; u8 *pvars; u8 p6C[0x3E]; s16 class_id; } AridiaCutsceneMoby;
typedef struct { u8 p0[0x30]; s32 scene_num; s32 scene_frame; u8 p38[0xC]; s16 moby_count; u8 p46[0x15A]; AridiaCutsceneMoby *mobys[1]; } AridiaPlayingScene;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_436E90;
typedef int q_436E90 __attribute__((mode(TI)));
extern AridiaPlayingScene playing_scene;
extern AridiaCutsceneMoby *ship_part_mobys_aridia[];
extern u8 scene_pulse_phase_class_1dee[4];
__asm__(".extern D_L18_001D6AE0, 4");
extern u8 scene_pulse_phase_class_1977[4];
extern u8 scene_pulse_phase_class_1766[4];
extern s32 level_current;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(void *, s32);
extern void draw_callback_add(void *, void *);
extern void draw_ship_glass(void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void scene_moby_burst_spawn(s32, void *, s32, s32, s32, s32, s32, s32, f32, f32, s32);
/* Per-frame update of the Aridia cutscenes: applies class-specific fix-ups to the playing
   scene's mobys (hidden parts, color pulses, draw callbacks) and triggers a burst effect on two
   frames of scene 0. */
void cutscene_update_aridia(void) {
    s32 i;
    cutscene_joint_scale_by_class();
    for (i = 0; i < playing_scene.moby_count; ) {
        s32 ship_class = 0xD54;
        AridiaCutsceneMoby *moby = playing_scene.mobys[i];
        s32 next;
        if (moby != 0 && moby->class_id == 0xE29) moby->mode_flags |= 0x800;
        next = i + 1;
        if (moby->class_id == ship_class) {
            moby->b63 = 0;
            {
                s32 k;
                for (k = 0; ship_part_mobys_aridia[k] != 0; k++) {
                    if (ship_part_mobys_aridia[k]->b63 != 0) ship_part_mobys_aridia[k]->b63 = 1;
                }
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby != 0) {
            s32 class_id = moby->class_id;
            if (class_id == 0xFA0) {
                if (moby->pvars != 0) moby_colour_pulse(moby, moby->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.07330383f);
            } else if (class_id == 0x1DEE || class_id == 0x19BC) {
                moby_colour_pulse(moby, scene_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
            } else if (class_id == 0x1977) {
                moby_colour_pulse(moby, scene_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (class_id == 0x1766) {
                moby_colour_pulse(moby, scene_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, moby);
            }
        }
        i = next;
    }
    if (level_current == 0x12 && playing_scene.scene_num == 0 && (playing_scene.scene_frame == 0x63 || playing_scene.scene_frame == 0x8A)) {
        V4_436E90 offset;
        *(q_436E90 *)&offset = 0;
        offset.z = 1.0f;
        scene_moby_burst_spawn(1, &offset, 0x19, 0x19, 0x96, 0x64, 0x50204080, 0x50204080, 1.0f, 1.0f, 0x50204080);
    }
}
/* localdecomp:end func_L18_00436E90 */
